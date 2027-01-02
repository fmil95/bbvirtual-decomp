#!/usr/bin/env python3
"""Turn VNM scene modules (ROOM/nn/GAME00nn.BIN) into C source and splat configs.

    tools/vnm.py                # all modules without a source file yet
    tools/vnm.py 01 02 --force  # rewrite these, losing manual edits

Writes src/overlays/game00nn.c, config/overlays/game00nn.{yaml,sha1}. The
format is described in include/vnm.h.
"""

from __future__ import annotations

import argparse
import hashlib
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER_SIZE = 0x1AC


def header_constants(prefix: str) -> dict[int, str]:
    text = (ROOT / "include/vnm.h").read_text()
    return {int(v): n for n, v in re.findall(rf"\b({prefix}\w+) = (\d+)", text)}


COND, EFFECT, CMD = (header_constants(p) for p in ("COND_", "EFFECT_", "CMD_"))


class Module:
    def __init__(self, data: bytes):
        self.d = data
        self.blocks: dict[int, tuple[int, str, str, str]] = {}  # offset -> (size, type, name + dims, body)
        self.names: dict[int, str] = {}

    def u32(self, o: int) -> int:
        return struct.unpack_from("<I", self.d, o)[0]

    def unpack(self, fmt: str, o: int) -> tuple:
        return struct.unpack_from("<" + fmt, self.d, o)

    # -- formatting ---------------------------------------------------------
    @staticmethod
    def rows(items: list[str], per: int) -> str:
        return "".join("    " + ", ".join(items[i:i + per]) + ",\n" for i in range(0, len(items), per))

    def string(self, o: int, size: int) -> str:
        raw = self.d[o:o + size].rstrip(b"\0")
        return '"' + "".join(chr(c) if 32 <= c < 127 and c not in b'"\\' else f"\\{c:03o}" for c in raw) + '"'

    def rect(self, o: int) -> str:
        return "{ %d, %d, %d, %d }" % self.unpack("4h", o)

    def conds(self, o: int, indent: str, ops: dict[int, str] = COND) -> str:
        """An array of 8; trailing empty ones are left out."""
        c = [self.unpack("BBH", o + 4 * i) for i in range(8)]
        while c and c[-1] == (0, 0, 0):
            c.pop()
        if not c:
            return "{ { 0 } }"
        one = [f"{{ {ops.get(op, op)}, {a}, {b} }}" for op, a, b in c]
        if len(one) == 1:
            return f"{{ {one[0]} }}"
        return "{\n" + "".join(f"{indent}    {x},\n" for x in one) + indent + "}"

    # -- blocks -------------------------------------------------------------
    def add(self, o: int, size: int, ctype: str, name: str, dims: str, body: str) -> None:
        if size == 0 or o in self.blocks:  # empty, or shared
            return
        self.blocks[o] = (size, ctype, name + dims, body)
        self.names[o] = name

    def u32s(self, o: int, n: int, name: str) -> None:
        self.add(o, 4 * n, "u32", name, f"[{n}]", self.rows([str(self.u32(o + 4 * i)) for i in range(n)], 16))

    def u16s(self, o: int, n: int, name: str) -> None:
        self.add(o, 2 * n, "u16", name, f"[{n}]", self.rows([str(x) for x in self.unpack(f"{n}H", o)], 16))

    def rects(self, o: int, n: int, name: str) -> None:
        self.add(o, 8 * n, "VnmRect", name, f"[{n}]", self.rows([self.rect(o + 8 * i) for i in range(n)], 4))

    def commands(self, o: int, name: str) -> int:
        body, p = "", o
        while True:
            op, obj, time, x, y, arg = self.unpack("HHIhhI", p)
            body += f"    {{ {CMD.get(op, op)}, {obj}, {time}, {x}, {y}, {arg} }},\n" if op or any((obj, time, x, y, arg)) \
                else "    { CMD_END },\n"
            p += 16
            if not op:
                break
        self.add(o, p - o, "VnmCommand", name, f"[{(p - o) // 16}]", body)
        return p

    def ref(self, o: int, ctype: str = "") -> str:
        """The symbol at o. An empty table points at whatever comes after it."""
        if o in self.blocks:
            return self.names[o] if ctype in ("", self.blocks[o][1]) else f"({ctype}*){self.names[o]}"
        if o == len(self.d):
            last = max(self.blocks)
            return f"({ctype}*)(&{self.names[last]} + 1)"
        raise ValueError(f"pointer into the middle of something: {o:#x}")

    def table(self, count_at: int, size: int, ctype: str, name: str, row) -> None:
        n, o = self.u32(count_at), self.u32(count_at + 4)
        self.add(o, size * n, ctype, name, f"[{n}]", "".join(f"    {row(o + size * i, i)},\n" for i in range(n)))

    def parse(self) -> None:
        u = self.u32
        anims, count = u(0x16C), u(0x168)
        for i in range(count):
            n, frames, dur, hit, base = self.unpack("5I", anims + 20 * i)
            if n:
                self.u32s(frames, n, f"anim{i}Frames")
                self.u16s(dur, n, f"anim{i}Durations")
                self.rects(hit, n, f"anim{i}Hit")
                self.rects(base, n, f"anim{i}Base")

        # Cursor, inventory item and menu sprites are stored like animations,
        # but the header only points at some of the arrays.
        def strip(o: int, n: int, name: str) -> None:
            dur = o + 4 * n
            rect = (dur + 2 * n + 3) & ~3
            self.u32s(o, n, f"{name}Sprites")
            self.u16s(dur, n, f"{name}Durations")
            self.rects(rect, n, f"{name}Rects")
            self.rects(rect + 8 * n, n, f"{name}Bases")

        strip(u(0x188), 21, "cursor")
        strip(u(0x18C), 84, "item")
        strip(u(0x194), 26, "menu")
        if not count or min(o for o in self.blocks) > HEADER_SIZE:
            strip(HEADER_SIZE, 21, "unusedCursor")

        n = u(0x14)
        self.u32s(u(0x18), n, "layerSprites")
        self.u16s(u(0x1C), n, "layerDepths")

        events = u(0x184)
        for i in range(u(0x180)):
            self.commands(u(events + 72 * i + 68), f"event{i}Commands")

        self.table(0x150, 8, "VnmRect", "walkAreas", lambda o, i: self.rect(o))
        self.table(0x158, 12, "VnmExit", "exits", lambda o, i: f"{{ {self.rect(o)}, {u(o + 8)} }}")
        self.table(0x160, 28, "VnmRegion", "regions", lambda o, i: f"{{ {self.string(o, 20)}, {self.rect(o + 20)} }}")
        self.table(0x168, 20, "VnmAnim", "anims", lambda o, i: "{ %d, %s }" % (
            u(o), ", ".join(self.ref(u(o + 4 * k)) for k in range(1, 5))) if u(o) else "{ 0 }")
        self.table(0x170, 88, "VnmObject", "objects", lambda o, i: "{ %s, %d, { %s } }" % (
            self.string(o, 20), u(o + 20), ", ".join(map(str, self.unpack("16I", o + 24)))))
        self.table(0x178, 44, "VnmPlacement", "placements", lambda o, i: "{ %s, %d, %d, %d, %d }" % (
            self.conds(o, "    "), *self.unpack("IIhh", o + 32)))
        self.table(0x180, 72, "VnmEvent", "events", lambda o, i: "{ /* %d */\n        %s,\n        %s,\n        %d, %s\n    }" % (
            i, self.conds(o, "        "), self.conds(o + 32, "        ", EFFECT), u(o + 64), self.ref(u(o + 68))))
        n = u(0x198)
        self.u32s(u(0x19C), n, "sounds")
        self.table(0x1A0, 36, "VnmLoop", "loops", lambda o, i: f"{{ {self.conds(o, '    ')}, {u(o + 32)} }}")

        # Whatever is left: alignment, or command lists no event uses.
        end, spare = HEADER_SIZE, 0
        for o in sorted(self.blocks) + [len(self.d)]:
            if o < end:
                raise ValueError(f"overlap at {o:#x} (previous block ends at {end:#x})")
            start = (end + 3) & ~3
            if any(self.d[end:min(start, o)]):
                raise ValueError(f"data in the padding at {end:#x}")
            while start < o:
                start = self.commands(start, f"unusedCommands{spare}")
                spare += 1
            if start != o:
                raise ValueError(f"unknown data before {o:#x}")
            end = o + self.blocks[o][0] if o in self.blocks else o

    # -- output -------------------------------------------------------------
    def header(self) -> str:
        u = self.u32
        bg = ""
        for i in range(4):
            o = 0x20 + 76 * i
            x, y, *target = self.unpack("hh8b", o)
            r = [self.rect(o + 12 + 8 * k) for k in range(8)]
            while len(r) > 1 and r[-1] == "{ 0, 0, 0, 0 }":
                r.pop()
            bg += (f"        {{ {x}, {y}, {{ {', '.join(map(str, target))} }}, {{\n"
                   + "".join(f"            {q},\n" for q in r) + "        } },\n")
        pair = lambda o, t: f"{u(o)}, {self.ref(u(o + 4), t)}"  # noqa: E731
        tables = ("VnmRect", "VnmExit", "VnmRegion", "VnmAnim", "VnmObject", "VnmPlacement", "VnmEvent")
        player = self.unpack("i", 0x1A8)[0]
        return ("VnmModule module = {\n"
                f"    VNM_MAGIC, VNM_VERSION, {u(8):#x},\n    {u(0xC)}, {u(0x10)},\n"
                f"    {u(0x14)}, {self.ref(u(0x18))}, {self.ref(u(0x1C))},\n    {{\n{bg}    }},\n"
                + "".join(f"    {pair(0x150 + 8 * i, t)},\n" for i, t in enumerate(tables))
                + f"    {self.ref(u(0x188))}, {self.ref(u(0x18C))}, {self.ref(u(0x190))}, {self.ref(u(0x194))},\n"
                + f"    {pair(0x198, 'u32')},\n    {pair(0x1A0, 'VnmLoop')},\n    {player},\n}};\n")

    def c_header(self, path: str, name: str) -> str:
        guard = f"{name.upper()}_H"
        out = f"#ifndef {guard}\n#define {guard}\n\n/* {path} */\n#include \"vnm.h\"\n\n"
        out += "".join(f"extern {self.blocks[o][1]} {self.blocks[o][2]};\n" for o in sorted(self.blocks))
        return out + f"\n#endif /* {guard} */\n"

    def c_source(self, path: str, name: str) -> str:
        self.parse()
        order = sorted(self.blocks)
        if self.u32(0) != 0x1A4D4E56 or self.u32(4) != 0x80000000 or self.u32(8) != len(self.d):
            raise ValueError("not a VNM module")
        out = f"/* {path} */\n#include \"overlays/{name}.h\"\n"
        out += "\n" + self.header()
        for o in order:
            _, ctype, decl, body = self.blocks[o]
            out += f"\n{ctype} {decl} = {{\n{body}}};\n"
        return out


YAML = """name: {name}
sha1: {sha1}
options:
  generate_asm_macros_files: False  # the headers belong to main.yaml
  basename: {base}
  target_path: {path}
  elf_path: build/{base}/{base}.elf
  base_path: ../..
  platform: psx
  compiler: PSYQ

  asm_path: asm/{base}
  src_path: src
  build_path: build/{base}
  asset_path: assets/{base}

  ld_script_path: linker/{base}.ld
  ld_dependencies: False
  ld_align_segment_vram_end: False
  ld_align_section_vram_end: False
  undefined_funcs_auto_path: linker/undefined_funcs_auto.{base}.txt
  undefined_syms_auto_path: linker/undefined_syms_auto.{base}.txt

  find_file_boundaries: False
  o_as_suffix: True
  section_order: [".data"]
  subalign: 4

# A VNM scene module: data only. It contains no code and no PsyQ library
# objects. Its pointers are file offsets, hence vram 0.
segments:
  - name: {base}
    type: code
    start: 0x0
    vram: 0x0
    subsegments:
      - [0x0, .data, overlays/{base}]
  - [{size:#x}]
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("modules", nargs="*", help="scene numbers, e.g. 01 (default: all)")
    ap.add_argument("--force", action="store_true", help="overwrite existing sources")
    args = ap.parse_args()
    for f in sorted((ROOT / "ROOM").glob("*/GAME*.BIN")):
        if args.modules and f.parent.name not in args.modules:
            continue
        base, rel, data = f.stem.lower(), f.relative_to(ROOT), f.read_bytes()
        src = ROOT / "src/overlays" / f"{base}.c"
        cfg = ROOT / "config/overlays"
        sha1 = hashlib.sha1(data).hexdigest()
        (cfg / f"{base}.yaml").write_text(YAML.format(name=f.name, base=base, path=rel, sha1=sha1, size=len(data)))
        (cfg / f"{base}.sha1").write_text(f"{sha1}  {rel}\n")
        if src.exists() and not args.force:
            print(f"{base}: kept {src.relative_to(ROOT)}")
            continue
        module = Module(data)
        src.write_text(module.c_source(str(rel), base))
        hdr = ROOT / "include/overlays" / f"{base}.h"
        hdr.parent.mkdir(exist_ok=True)
        hdr.write_text(module.c_header(str(rel), base))
        print(f"{base}: wrote {src.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
