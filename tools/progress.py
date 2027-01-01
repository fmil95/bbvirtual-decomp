#!/usr/bin/env python3
"""Decompilation progress. Run `ninja` first.

    tools/progress.py                              # table
    tools/progress.py --files                      # with every source file
    tools/progress.py --todo                       # functions left, smallest first
    tools/progress.py --report build/progress.json # for tools/progress_site.py

* Code is the game code of SLPS_012.19. The PsyQ libraries (`psyq/` subsegments)
  are never counted. The overlays (GAME00nn.BIN) contain no code, only data.
* A function is decompiled when it is compiled from C. Functions still in
  assembly carry a `<name>.NON_MATCHING` symbol (from INCLUDE_ASM) in the map.
* Data is decompiled when its subsegment is compiled from C (`.data`, `.rodata`,
  ...) rather than assembled from splat's output. bss is not counted.
* A build that differs from the original is an error, not progress.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
CODE, DATA = ("c", "asm", "hasm"), ("data", "rodata", "sdata")


def measure(cfg_path: Path) -> dict:
    cfg = yaml.safe_load(cfg_path.read_text())
    base = cfg["options"]["basename"]
    built, mapf = ROOT / "build" / base / cfg["name"], ROOT / "build" / base / f"{base}.map"
    if not built.is_file() or hashlib.sha1(built.read_bytes()).hexdigest() != cfg["sha1"]:
        sys.exit(f"progress: {cfg['name']} is not built or does not match the original; run ninja")

    seg = next(s for s in cfg["segments"] if isinstance(s, dict) and s["type"] == "code")
    to_vram = seg["vram"] - seg["start"]
    subs = [(s["start"], s["type"], s.get("name", "")) if isinstance(s, dict) else (*s, "")[:3]
            for s in seg["subsegments"]]
    ends = [s[0] for s in subs[1:]] + [cfg["segments"][-1][0]]

    syms: dict[int, set[str]] = {}
    for a, name in re.findall(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_][\w.]*)\s*$", mapf.read_text(), re.M):
        syms.setdefault(int(a, 16), set()).add(name)

    r = {"id": base, "name": cfg["name"], "files": {}, "todo": [],
         "code": [0, 0], "functions": [0, 0], "data": [0, 0]}
    for (start, kind, name), end in zip(subs, ends):
        if name.startswith("psyq/"):
            continue
        if kind.lstrip(".") in DATA:
            r["data"][0] += end - start if kind.startswith(".") else 0
            r["data"][1] += end - start
        if kind not in CODE:
            continue
        funcs = []
        for a in sorted(x for x in syms if start + to_vram <= x < end + to_vram):
            names = [n for n in syms[a] if "." not in n and not n.startswith(("D_", "jtbl_", "__maspsx"))]
            if names:
                funcs.append((a, names[0], f"{names[0]}.NON_MATCHING" not in syms[a]))
        done = [0, 0, 0, 0]  # bytes done, bytes, functions done, functions
        for (a, fname, is_c), stop in zip(funcs, [f[0] for f in funcs[1:]] + [end + to_vram]):
            done[1] += stop - a
            done[3] += 1
            if is_c:
                done[0] += stop - a
                done[2] += 1
            else:
                r["todo"].append((stop - a, name, fname))
        r["files"][name] = done
        for i, k in enumerate(("code", "functions")):
            r[k][0] += done[2 * i]
            r[k][1] += done[2 * i + 1]
    return r


def pct(pair: list[int]) -> str:
    return f"{pair[0]:>7} / {pair[1]:<7} {100 * pair[0] / pair[1]:6.2f}%" if pair[1] else f"{'-':>25}"


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--files", action="store_true")
    ap.add_argument("--todo", action="store_true")
    ap.add_argument("--report", type=Path)
    args = ap.parse_args()

    results = [measure(p) for p in [ROOT / "config/main.yaml", *sorted((ROOT / "config/overlays").glob("*.yaml"))]]
    if args.todo:
        for size, file, name in sorted(t for r in results for t in r["todo"]):
            print(f"{size:6}  {file:<12} {name}")
        return
    total = {k: [sum(r[k][i] for r in results) for i in (0, 1)] for k in ("code", "functions", "data")}

    if args.report:
        def measures(r: dict) -> dict:
            return {f"{w}_{k}": r[k][i] for k in ("code", "functions", "data") for i, w in ((0, "matched"), (1, "total"))}
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps({
            "measures": measures(total),
            "categories": [{"id": r["id"], "name": r["name"], "measures": measures(r)} for r in results],
            "files": [{"id": f"file_{n}", "name": f"{n}.c",
                       "measures": {"matched_code": b, "total_code": bt, "matched_functions": f, "total_functions": ft}}
                      for n, (b, bt, f, ft) in results[0]["files"].items()],
        }, indent=1) + "\n")
        print(f"progress: wrote {args.report}")
        return

    print(f"{'':<14}{'code bytes':^26} {'functions':^26} {'data bytes':^26}")
    for r in results:
        print(f"{r['name']:<14}{pct(r['code'])} {pct(r['functions'])} {pct(r['data'])}")
        if args.files:
            for name, (b, bt, f, ft) in r["files"].items():
                print(f"  {name:<12}{pct([b, bt])} {pct([f, ft])}")
    print(f"{'total':<14}{pct(total['code'])} {pct(total['functions'])} {pct(total['data'])}")


if __name__ == "__main__":
    main()
