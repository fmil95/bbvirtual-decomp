#!/usr/bin/env python3
"""Check which C functions of a source file match, without a full build.

    .venv/bin/python tools/match.py src/files.c              # one line per function
    .venv/bin/python tools/match.py src/files.c func_8001D390 # with a side by side diff
    .venv/bin/python tools/match.py src/*.c -q               # only what doesn't match

Compiles the file, applies the relocations at the original addresses and
compares the code with SLPS_012.19. References to the file's own .rodata
(strings, jump tables) can't be resolved this way and are shown as `~`: only
the full build (`ninja`) checks those.

Code under #ifdef NON_MATCHING is checked too (pass --plain to leave it out).
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import rabbitizer

ROOT = Path(__file__).resolve().parent.parent
VRAM, GP = 0x80010000, 0x8005F6C8
EXE = (ROOT / "SLPS_012.19").read_bytes()
HI16, LO16, J26, GPREL, ABS32 = 5, 6, 4, 7, 2


def orig(addr: int) -> int:
    return struct.unpack_from("<I", EXE, addr - VRAM + 0x800)[0]


def known_symbols() -> dict[str, int]:
    syms = {}
    mapf = ROOT / "build/main/main.map"
    if mapf.is_file():
        for a, n in re.findall(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_]\w*)", mapf.read_text(), re.M):
            syms[n] = int(a, 16) & 0xFFFFFFFF
    for n, a in re.findall(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", (ROOT / "config/symbol_addrs.main.txt").read_text(), re.M):
        syms[n] = int(a, 16)
    return syms


SYMS = known_symbols()


def address(name: str) -> int | None:
    m = re.fullmatch(r"(?:D|func)_([0-9A-F]{8})", name)
    return int(m.group(1), 16) if m else SYMS.get(name)


class Obj:
    def __init__(self, path: Path):
        d = self.d = path.read_bytes()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<3H", d, 0x2E)
        secs = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
        cstr = lambda o: d[o:d.index(b"\0", o)].decode()  # noqa: E731
        names = [cstr(secs[shstrndx][4] + s[0]) for s in secs]
        self.text_i = names.index(".text")
        t = secs[self.text_i]
        self.text = d[t[4]:t[4] + t[5]]
        sym = secs[names.index(".symtab")]
        strtab = secs[sym[6]][4]
        self.syms = []
        for i in range(sym[5] // 16):
            n, value, size, info, _, shndx = struct.unpack_from("<3IBBH", d, sym[4] + 16 * i)
            self.syms.append((names[shndx] if info & 15 == 3 else cstr(strtab + n), value, shndx, info & 15))
        self.relocs = {}
        if ".rel.text" in names:
            r = secs[names.index(".rel.text")]
            for i in range(r[5] // 8):
                off, info = struct.unpack_from("<2I", d, r[4] + 8 * i)
                self.relocs[off] = (info & 0xFF, self.syms[info >> 8])

    @property
    def asm(self) -> set[str]:
        """Functions that came from INCLUDE_ASM."""
        return {n[:-len(".NON_MATCHING")] for n, *_ in self.syms if n.endswith(".NON_MATCHING")}

    def functions(self) -> dict[str, tuple[int, int]]:
        at = sorted((v, n) for n, v, shndx, kind in self.syms
                    if shndx == self.text_i and kind != 3 and n and "." not in n and not n.startswith(("$", "__maspsx", "L")))
        return {n: (v, (at[i + 1][0] if i + 1 < len(at) else len(self.text))) for i, (v, n) in enumerate(at)}

    def resolve(self, start: int, end: int, base: int) -> list[tuple[int, int]]:
        """(word, mask of the bits that are known) of each instruction."""
        out = []
        last_hi: dict[str, list[int]] = {}
        for o in range(start, end, 4):
            w, = struct.unpack_from("<I", self.text, o)
            mask = 0xFFFFFFFF
            if o in self.relocs:
                kind, (name, value, shndx, stype) = self.relocs[o]
                if stype == 3 and name == ".text" or shndx == self.text_i and address(name) is None:
                    target = base - start + value  # local label
                else:
                    target = address(name)
                if target is None:
                    mask = 0xFC000000 if kind == J26 else 0xFFFF0000
                elif kind == J26:
                    w = w & 0xFC000000 | (target + ((w & 0x3FFFFFF) << 2) & 0xFFFFFFF) >> 2
                elif kind == GPREL:
                    w = w & 0xFFFF0000 | (target + ((w & 0xFFFF) ^ 0x8000) - 0x8000 - GP) & 0xFFFF
                elif kind == LO16:
                    full = target + ((w & 0xFFFF) ^ 0x8000) - 0x8000
                    w = w & 0xFFFF0000 | full & 0xFFFF
                    for i, hi in last_hi.pop(name, []):
                        full = target + (hi << 16) + ((struct.unpack_from("<I", self.text, o)[0] & 0xFFFF) ^ 0x8000) - 0x8000
                        out[i] = (out[i][0] & 0xFFFF0000 | (full + 0x8000 >> 16) & 0xFFFF, 0xFFFFFFFF)
                elif kind == HI16:
                    last_hi.setdefault(name, []).append((len(out), w & 0xFFFF))
            out.append((w, mask))
        return out


def dis(w: int, vram: int, mask: int = 0xFFFFFFFF) -> str:
    text = rabbitizer.Instruction(w, vram, category=rabbitizer.InstrCategory.R3000GTE).disassemble()
    return re.sub(r"\s+", " ", text) + ("" if mask == 0xFFFFFFFF else " ~")


def original_size(name: str, addr: int) -> int | None:
    f = next((ROOT / "asm/main/nonmatchings").rglob(f"{name}.s"), None)
    m = re.search(r"nonmatching \w+, (0x[0-9A-F]+)", f.read_text()) if f else None
    return int(m.group(1), 16) if m else None


def compile_file(src: Path, defs: str = "-DNON_MATCHING", obj: Path | None = None) -> tuple[Obj | None, str]:
    with tempfile.TemporaryDirectory() as tmp:
        out = obj or Path(tmp) / "x.o"
        r = subprocess.run(["tools/cc.sh", str(src), str(out), "8", "-O2"], cwd=ROOT, capture_output=True, text=True,
                           env={**os.environ, "PYTHON": sys.executable, "CPP_DEFS": defs})
        return (Obj(out), r.stderr) if r.returncode == 0 else (None, r.stderr)


def check(src: Path, defs: str = "-DNON_MATCHING") -> tuple[dict[str, tuple], str]:
    """name -> (differing instructions, size difference, mine, address)"""
    obj, err = compile_file(src, defs)
    if obj is None:
        return {}, err
    res = {}
    for name, (a, b) in obj.functions().items():
        base = address(name)
        if base is None or name in obj.asm:
            continue
        mine = obj.resolve(a, b, base)
        while len(mine) > 2 and mine[-1][0] == 0 and mine[-2][0] != 0x03E00008:
            mine.pop()  # alignment
        size = original_size(name, base)
        bad = sum((orig(base + 4 * i) ^ w) & m != 0 for i, (w, m) in enumerate(mine))
        res[name] = (bad, len(mine) - size // 4 if size else 0, mine, base)
    return res, err


def show(mine: list, base: int, extra: int) -> None:
    import difflib
    n = len(mine) - extra
    norm = lambda s: re.sub(r"\.L\w+|0x8\w{7}", "L", s)  # noqa: E731
    a = [dis(orig(base + 4 * i), base + 4 * i) for i in range(n)]
    b = [dis(w, base + 4 * i, m) for i, (w, m) in enumerate(mine)]
    sm = difflib.SequenceMatcher(None, [norm(x) for x in a], [norm(x.replace(" ~", "")) for x in b], autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            l = a[i1 + k] if i1 + k < i2 else ""
            r = b[j1 + k] if j1 + k < j2 else ""
            print(f"{4 * (i1 + k):5x} {' ' if tag == 'equal' else '|'} {l:<42} {r}")


def check_size(src: Path) -> None:
    """Report functions missing from a source file (its .text must fill its segment)."""
    starts = [(int(a, 16), n) for a, n in
              re.findall(r"^\s+- \[(0x[0-9A-Fa-f]+), (?:c|asm), ([\w/]+)\]", (ROOT / "config/main.yaml").read_text(), re.M)]
    want = next((b[0] - a[0] for a, b in zip(starts, starts[1:]) if a[1] == src.stem), None)
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "a.o"
        if compile_file(src, "", obj)[0] is None:
            return
        sizes = subprocess.run(["mipsel-linux-gnu-size", "-A", obj], capture_output=True, text=True).stdout
    out = int(re.search(r"^\.text\s+(\d+)", sizes, re.M).group(1))
    if want is not None and out != want:
        print(f"     {src.name}: .text is 0x{out:X} bytes instead of 0x{want:X}, a function is missing or differs in size")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+", help="source files, then functions to diff")
    ap.add_argument("-q", action="store_true")
    ap.add_argument("--plain", action="store_true", help="without NON_MATCHING code")
    args = ap.parse_args()
    files = [Path(f).resolve() for f in args.files if f.endswith(".c")]
    funcs = [f for f in args.files if not f.endswith(".c")]
    good = total = 0
    with ThreadPoolExecutor(8) as pool:
        for src, (res, err) in zip(files, pool.map(lambda f: check(f, "" if args.plain else "-DNON_MATCHING"), files)):
            if err and not (args.q and res):
                print(err.rstrip()[:4000])
            for name, (bad, extra, mine, base) in res.items():
                total += 1
                ok = not bad and not extra
                good += ok
                if name in funcs:
                    show(mine, base, extra)
                if not (args.q and ok) and (not funcs or name in funcs):
                    print(f"{'OK  ' if ok else 'DIFF'} {src.stem:<11} {name}"
                          + ("" if ok else f"  {bad} of {len(mine)} instructions differ, size {4 * extra:+d}"))
    print(f"{good} of {total} C functions match")
    if not funcs:
        for src in files:
            check_size(src)


if __name__ == "__main__":
    main()
