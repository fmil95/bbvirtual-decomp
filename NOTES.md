# Working notes

State on 2027-01-01. Remove this file once README.md covers it.

## Status
- `ninja` builds `SLPS_012.19` byte-for-byte. 152 of 358 game functions and 22,028 of 107,268 code bytes are C.
- The 28 `GAME00nn.BIN` files hold no MIPS code and no PsyQ objects. They are "VNM" data modules (scene tables and
  event scripts) interpreted by `src/scene.c`, and are rebuilt from C data in `src/overlays/`.
- Done: main, files (except `func_8001D608`), random, pad, screen, sound, xa, memcard, pst (except `func_80019EFC`,
  under `NON_MATCHING`, 5 instructions off: the index `addu`/`sll`/`addu` must come before `sll v1,6`/`or`).
- Still `INCLUDE_ASM`: scene (44 functions, 26 KB), minigame_a to d (58 KB).

## Left to do
1. `src/scene.c`, then the minigames, then `func_8001D608` and `func_80019EFC`.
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

## Compiler behaviour (GCC 2.7.2, ASPSX 2.56, -O2 -G8)
- `$gp` access only for variables defined in the same file; `extern` gives lui/lo. `sym+offset` uses `$gp` only if the
  symbol is `static`.
- .bss: statics of each file in link order (0x800604C8 to 0x8006053C), then the non-static variables. It is aligned to 8.
- .rodata: strings and constants in definition order, then jump tables. Literals of up to 8 bytes go to .sdata.
- When a file's strings and variables move to C, change its yaml subsegments to `.rodata`, `.sdata` and `.sbss`.
  Scene and the minigames still use the asm versions, so define their variables only together with that change.
- `MAX(a, b)` folds to one MAX_EXPR. A register copy before the compare means a `static inline` helper instead
  (`atLeast` in pad.c).
- `a = b = c = v` stores the rightmost first. Duplicated if/else tails are merged, so try them instead of a ternary.
- One struct gives a shared base register where separate externs don't.
- `x[i][cond]` and `x[i]` followed by `if (cond) p++` give different registers.

## scene.c state (`GameState` at D_80088D20; most fields are not in game.h yet)
D_800604C8 is the `VnmModule*`. Absolute addresses 0x8008xxxx:
8D44 engine state, 8D48 scene, 8D4C last scene, 8D50 next scene (0x1F at start), 8D54 cursor sprite, 8D58/5A cursor
position in the scene, 8D5C verb (4 = use item), 8D60 target kind (2 object, 3 region, 4 item, 5/6 edges/exits),
8D64 target index, 8D70 selected item, 8D78 background, 8D7C/7E scroll, 8D80 target scroll, 8D84/8C/88/90 speech,
8D94 event frame, 8D98 event, 8D9C command pointer, 8DA4 player actor, 8DA8 Beavis actor, 8DB0 count and automatic
events, 8DD4 loop flags, 8DDC actors[256], CDDC items[50], CE40 flags, D610 visited scenes, D644 time.
Actor (0x40 bytes): 0 u8 direction, turn, delay; 4 x and 8 y (16.16); C dx; 10 dy; 14 s16 target x, y; 18 steps;
1C VnmObject*; 20 animation index; 24 VnmAnim*; 28 frame; 2C timer.
