# Working notes

State on 2027-01-01. Remove this file once README.md covers it.

## Status
- `ninja` builds `SLPS_012.19` byte-for-byte. 322 of 358 game functions and 89,884 of 107,268 code bytes are C.
- The 28 `GAME00nn.BIN` files hold no MIPS code and no PsyQ objects. They are "VNM" data modules (scene tables and
  event scripts) interpreted by `src/scene.c`, and are rebuilt from C data in `src/overlays/`.
- Done: main, files, random, pad, screen, sound, xa, memcard, scene, minigame_b to d, pst (except
  `func_80019EFC`, under `NON_MATCHING`, 5 instructions off: the index `addu`/`sll`/`addu` must come before
  `sll v1,6`/`or`).
- Still `INCLUDE_ASM`: minigame_a (35 functions, 17 KB).

## Left to do
1. `src/minigame_a.c`, then `func_80019EFC`.
2. Try asm-differ (`diff.py --no-pager <func>`); it has never been run here. The permuter works.
3. README.md: setup, layout, progress badges like soul-re's, and the note about the overlays.
4. CI and GitHub Pages for the progress site. The game files need a private source.
5. Check `ninja report site` after the latest config changes.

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

## Compiler behaviour (GCC 2.7.2, ASPSX 2.56, -O2 -G8)
- `$gp` access only for variables defined in the same file; `extern` gives lui/lo. `sym+offset` uses `$gp` only if the
  symbol is `static`.
- .bss: statics of each file in link order (0x800604C8 to 0x8006053C), then the non-static variables. It is aligned to 8.
- .rodata: strings and constants in definition order, then jump tables. Literals of up to 8 bytes go to .sdata.
- When a file's strings and variables move to C, change its yaml subsegments to `.rodata`, `.sdata` and `.sbss`.
  Minigame A still uses the asm versions, so define their variables only together with that change.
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
