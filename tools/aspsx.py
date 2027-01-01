#!/usr/bin/env python3
"""maspsx with two fixes; takes the same arguments.

For `lbu $2,0($4)` followed by `lbu $2,table($2)`, maspsx adds a nop between
the two when `table` is small data defined in the same file, since it takes the
second one for a $gp access. An access with an index register can't use $gp:
it goes through $at, whose lui already fills the load delay.

ASPSX assembles `b label` (gcc's 64-bit shifts) as `bgez $0,label`, not `beq`.
"""

import io
import re
import runpy
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "maspsx"))

import maspsx  # noqa: E402

uses_gp = maspsx.MaspsxProcessor._uses_gp


def _uses_gp(self, line: str) -> bool:
    return "(" not in maspsx.strip_comments(line) and uses_gp(self, line)


maspsx.MaspsxProcessor._uses_gp = _uses_gp

if __name__ == "__main__":
    sys.stdin = io.StringIO(re.sub(r"^(\s*)b(\s+)(?=\S)", r"\1bgez\2$0,", sys.stdin.read(), flags=re.M))
    runpy.run_path(str(Path(maspsx.__file__).parent.parent / "maspsx.py"), run_name="__main__")
