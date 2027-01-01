#!/usr/bin/env python3
"""Try many variants of one function at the same time.

    .venv/bin/python tools/try_variants.py src/x.c func [-b] < variants.py

Runs the Python on stdin with `b`, the text of the function, and `v`, an empty
dict to fill with variants (name -> new text, which can also hold helpers and
whole new functions before it):

    v["swap"] = b.replace("i++; p++;", "p++; i++;")

Prints how far each one is from matching. Writes the first that matches to the
source file or, with -b, the closest one if none does. -a aligns the code before
counting, and ignores where branches go: the better measure while the size is
wrong. -r ignores registers as well.
"""

from __future__ import annotations

import difflib
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import match

ROOT = Path(__file__).resolve().parent.parent


def aligned(src: Path, func: str, registers: bool) -> str:
    obj, err = match.compile_file(src)
    if obj is None:
        return next((x for x in err.splitlines() if re.search("error|undeclared", x)), "does not compile")
    start, end = obj.functions()[func]
    base = match.address(func)
    mine = [match.dis(w, base + 4 * i) for i, (w, _) in enumerate(obj.resolve(start, end, base))]
    size = match.original_size(func, base)
    orig = [match.dis(match.orig(a), a) for a in range(base, base + size, 4)]

    def simple(text: str) -> str:
        text = re.sub(r"(func_[0-9A-F]{8}|\. [+-] .*)$", "", text) if text[0] in "bj" and not text.startswith("jal") else text
        return text if registers else re.sub(r"\$(?!sp|gp|zero)\w+", "$", text)

    mine, orig = [simple(x) for x in mine], [simple(x) for x in orig]
    same = sum(b.size for b in difflib.SequenceMatcher(None, mine, orig, autojunk=False).get_matching_blocks())
    return f"DIFF {'':20}  {max(len(mine), len(orig)) - same} of {len(orig)} instructions differ when aligned, size {4 * (len(mine) - len(orig)):+}"


def main() -> None:
    src, func = sys.argv[1:3]
    text = open(src).read()
    m = re.search(r"^[a-z][^\n;{}#/]*\b" + func + r"\([^;{]*\)\s*\{\n.*?^\}\n", text, re.S | re.M)
    if not m:
        sys.exit(f"{func}: no C in {src}")
    env = {"b": m.group(0), "v": {}, "re": re}
    exec(sys.stdin.read(), env)
    variants = {"(now)": env["b"], **env["v"]}

    def run(name: str) -> tuple[str, str]:
        tmp = ROOT / f"src/_try_{abs(hash(name))}.c"
        tmp.write_text(text[:m.start()] + variants[name] + text[m.end():])
        try:
            if "-a" in sys.argv or "-r" in sys.argv:
                return name, aligned(tmp, func, "-r" not in sys.argv)
            r = subprocess.run([sys.executable, str(ROOT / "tools/match.py"), str(tmp), func], capture_output=True, text=True)
        finally:
            os.remove(tmp)
        lines = [x for x in (r.stdout + r.stderr).splitlines() if re.match(r"OK|DIFF|.*(error|undeclared)", x)]
        return name, lines[0] if lines else "does not compile"

    best = None
    for name, line in ThreadPoolExecutor(6).map(run, variants):
        n = re.search(r"(\d+) of", line)
        count = 0 if line.startswith("OK") else int(n.group(1)) if n else 99999
        print(f"{name:8} {'OK' if not count else line[line.index('  ', 20):].strip() if n else line[-100:]}")
        if best is None or count < best[0]:
            best = (count, name)
    if best[1] != "(now)" and (best[0] == 0 or "-b" in sys.argv):
        open(src, "w").write(text[:m.start()] + variants[best[1]] + text[m.end():])
        print("applied", best[1])


if __name__ == "__main__":
    main()
