#!/usr/bin/env python3
"""put.py src < functions: put each function read from stdin in the place of its
INCLUDE_ASM or previous definition, then check them with match.py"""
import re
import subprocess
import sys

src = sys.argv[1]
text = open(src).read()
names = []
for m in re.finditer(r"^(?:/\*(?:(?!\*/).)*\*/\n)?[a-z][^\n;{}#/]*\b(func_[0-9A-F]{8})\([^;{]*\)\s*\{\n.*?^\}\n", sys.stdin.read(), re.S | re.M):
    name, body = m.group(1), m.group(0)
    names.append(name)
    old = re.search(r'^INCLUDE_ASM\("[^"]+", ' + name + r"\);\n", text, re.M) or re.search(
        r"^(?:/\*(?:(?!\*/).)*\*/\n)?[a-z][^\n;{}#/]*\b" + name + r"\([^;{]*\)\s*\{\n.*?^\}\n", text, re.S | re.M)
    if not old:
        sys.exit(f"{name}: not in {src}")
    text = text[:old.start()] + body + text[old.end():]
open(src, "w").write(text)
subprocess.run([sys.executable, "tools/match.py", src, *names, *sys.argv[2:]])
