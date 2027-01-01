#!/usr/bin/env python3
"""First-pass decompilation of functions with m2c.

    .venv/bin/python tools/decompile.py func_80017C18 [func_... | scene.c]

Uses the headers of the source file the function is in as context. A `<file>.c`
argument decompiles every INCLUDE_ASM left in it. The output is a starting
point: fix it until tools/asm-differ/diff.py reports a match.
"""

from __future__ import annotations

import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NONMATCHING = ROOT / "asm/main/nonmatchings"
CPP = ["mipsel-linux-gnu-cpp", "-P", "-undef", "-Iinclude", "-Isrc", "-DM2CTX", "-D__GNUC__=2", "-D_LANGUAGE_C"]


def context(src: Path) -> str:
    """The preprocessed source, up to its first function."""
    text = src.read_text()
    cut = re.search(r"^(INCLUDE_ASM|\w[\w \*]*\([^;]*?\)\s*\{)", text, re.M)
    return subprocess.run(CPP, input=text[:cut.start()] if cut else text, capture_output=True, text=True,
                          cwd=ROOT, check=True).stdout


def m2c(func: str, src: Path | None = None, extra: list[str] = []) -> str:
    asm = next(NONMATCHING.rglob(f"{func}.s"), None)
    if asm is None:
        sys.exit(f"{func}: no .s under asm/main/nonmatchings (already C, or run configure.py)")
    src = src or ROOT / "src" / f"{asm.parent.name}.c"
    with tempfile.NamedTemporaryFile("w", suffix=".ctx.c") as ctx:
        ctx.write(context(src))
        ctx.flush()
        rodata = [str(p) for p in (ROOT / "asm/main/data").glob(f"{src.stem}.rodata.s")]
        r = subprocess.run([sys.executable, str(ROOT / "tools/m2c/m2c.py"), "-t", "mipsel-gcc-c",
                            "--pointer-style", "left", "--context", ctx.name, *extra, str(asm), *rodata],
                           capture_output=True, text=True, cwd=ROOT)
    return r.stdout + r.stderr


def main() -> None:
    names = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not names:
        sys.exit(__doc__)
    funcs = []
    for n in names:
        funcs += re.findall(r'INCLUDE_ASM\("[^"]+", (\w+)\)', (ROOT / "src" / n).read_text()) if n.endswith(".c") else [n]
    extra = [a for a in sys.argv[1:] if a.startswith("--")]
    with ThreadPoolExecutor(8) as pool:
        for out in pool.map(lambda f: m2c(f, extra=extra), funcs):
            print(out)


if __name__ == "__main__":
    main()
