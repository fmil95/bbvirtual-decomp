# Decompiling

Everything matches, so this is for renaming and cleaning up without breaking that, and for other games built with the
same tools.

## Workflow
- `.venv/bin/python configure.py`, then `ninja`. Rerun configure after changing the yaml, the symbols, or adding or
  removing an `INCLUDE_ASM`.
- `.venv/bin/python tools/match.py src/x.c [func] [-q]` checks functions without a full build. Lines ending in `~` are
  unresolved relocations, not differences. Only `ninja` checks rodata, data and jump tables.
- `tools/decompile.py` gives an m2c draft; `tools/permuter.py func [--run -j4]` sets up the permuter.
- `tools/try_bodies.py src func [-v]` tries whole function bodies from stdin, separated by `====` lines.
  `tools/try_replace.py src func old new...` tries replacements of one snippet. Both restore the file.
- `tools/put.py src < functions.c` puts functions in the place of their `INCLUDE_ASM` (or older C) and checks them.
  `tools/try_variants.py src func < variants.py` tries many edits of one function in parallel: the quickest way to
  settle the last differences.
- A size in `config/symbol_addrs.main.txt` makes splat write `D_80088D20 + off`, and m2c then uses the field names.
- `tools/aspsx.py` wraps maspsx to fix a nop before `lbu $2,table($2)` when `table` is small data, and the branch in 64-bit shifts.

## Style
- Allman braces, 120 columns: run `tools/format.sh` before committing. Initializers keep `= {` on the same line.
- Leave the comma off the last entry of a packed table, or clang-format puts each entry on a line of its own.

## Headers
- Each `src/x.c` has an `include/x.h` with its types, defines, variables and prototypes, and each overlay has one in
  `include/overlays/`. `psyq.h`, `vnm.h` (overlay format), `minigame.h` (shared by the minigames) and `common.h` are shared.
- `static` variables, tables and inline functions stay in the .c file. In a header, every file that includes it would get
  its own copy, which moves .sbss.
- `tools/vnm.py --force` rewrites both the .c and the .h of the overlays.

## Compiler behaviour (GCC 2.7.2, ASPSX 2.56, -O2 -G8)
- `$gp` access only for variables defined in the same file; `extern` gives lui/lo. `sym+offset` uses `$gp` only if the
  symbol is `static`.
- .bss: statics of each file in link order (0x800604C8 to 0x8006053C), then the non-static variables. It is aligned to 8.
- .rodata: strings and constants in definition order, then jump tables. Literals of up to 8 bytes go to .sdata.
- When a file's strings and variables move to C, change its yaml subsegments to `.rodata`, `.sdata` and `.sbss`.
- `MAX(a, b)` folds to one MAX_EXPR. A register copy before the compare means a `static inline` helper instead
  (`atLeast` in pad.c).
- `a = b = c = v` stores the rightmost first. Duplicated if/else tails are merged, so try them instead of a ternary.
- One struct gives a shared base register where separate externs don't.
- `x[i][cond]` and `x[i]` followed by `if (cond) p++` give different registers.
- Loops over an array compare pointers in the asm (`p < base + 0x20`) when the source had `for (i = 0; i < 8; i++)` with
  `a[i].x`. A pointer loop in C gives `-1(p)`-style offsets instead.
- `while (n != 0) { ...; n--; p++; }` and the same with `p++; n--;` differ. Try both.
- The load in a group of stores moves up: `kind, target, sprite` in the asm is often `sprite = loaded; kind = ...;`.
- Variables are reused: one `i` for unrelated loops, and even for a distance. If only registers differ, try merging
  two variables, or splitting one.
- A value used twice, as in `switch (x.verb)`, often needs a local. So does an index read from memory (`item = x.item;
  a[item * 2]`).
- A rectangle test matches only as a macro that takes pointers (`IN_RECT`), not as an inline function.
- `s16 m = MAX(..); s32 start = m;` and a second `s16` copy explain a value that is sign-extended and then copied.
- `do { ... } while (0)` stops instructions from moving across it. The original probably had macros there.
- Repeating a short block in both `else` branches gives the same code as sharing it, but can change addressing.
- Statements that store to one struct are reordered by the scheduler. If stores are in the wrong order, or two blocks
  share too much or too little of their tail, try every order with `tools/try_variants.py`.
- `x += 10 + table[i]` and `x = x + 10 + table[i]` load their operands in a different order.
- A `switch` on a `u32` skips the `< 0` test, which changes the order of its compares.
- Variables of up to 8 bytes always go to .sdata. Smaller tables in .data are part of a larger array.
