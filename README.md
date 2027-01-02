# Beavis and Butt-Head in Virtual Stupidity

A matching decompilation of the PlayStation version of _Beavis and Butt-Head in Virtual Stupidity_, from the Japanese release of December 1997 (SLPS-01219). It builds the game's executable and all of its overlays byte-for-byte from C.

## Progress

[![Code](docs/badges/all_code.svg)](https://fmil95.github.io/bbvirtual-decomp/) [![Functions](docs/badges/all_functions.svg)](https://fmil95.github.io/bbvirtual-decomp/) [![Data](docs/badges/all_data.svg)](https://fmil95.github.io/bbvirtual-decomp/)

| File | Purpose | Status |
| --- | --- | --- |
| **SLPS_012.19** | Engine and game code | ![code](docs/badges/main_code.svg) ![functions](docs/badges/main_functions.svg) ![data](docs/badges/main_data.svg) |
| `src/main.c` | Startup, loading scenes and the main loop | ![code](docs/badges/file_main_code.svg) ![functions](docs/badges/file_main_functions.svg) |
| `src/scene.c` | Scene engine: objects, path finding, scripts | ![code](docs/badges/file_scene_code.svg) ![functions](docs/badges/file_scene_functions.svg) |
| `src/screen.c` | Display, fades and menus | ![code](docs/badges/file_screen_code.svg) ![functions](docs/badges/file_screen_functions.svg) |
| `src/pad.c` | Controller and cursor | ![code](docs/badges/file_pad_code.svg) ![functions](docs/badges/file_pad_functions.svg) |
| `src/pst.c` | Sprite modules | ![code](docs/badges/file_pst_code.svg) ![functions](docs/badges/file_pst_functions.svg) |
| `src/sound.c` | Sound effects | ![code](docs/badges/file_sound_code.svg) ![functions](docs/badges/file_sound_functions.svg) |
| `src/xa.c` | Movies and streamed audio | ![code](docs/badges/file_xa_code.svg) ![functions](docs/badges/file_xa_functions.svg) |
| `src/memcard.c` | Title menus and the memory card | ![code](docs/badges/file_memcard_code.svg) ![functions](docs/badges/file_memcard_functions.svg) |
| `src/files.c` | File names and timing | ![code](docs/badges/file_files_code.svg) ![functions](docs/badges/file_files_functions.svg) |
| `src/minigame_a.c` | Minigame: tennis | ![code](docs/badges/file_minigame_a_code.svg) ![functions](docs/badges/file_minigame_a_functions.svg) |
| `src/minigame_b.c` | Minigame: spitting | ![code](docs/badges/file_minigame_b_code.svg) ![functions](docs/badges/file_minigame_b_functions.svg) |
| `src/minigame_c.c` | Minigame: air guitar | ![code](docs/badges/file_minigame_c_code.svg) ![functions](docs/badges/file_minigame_c_functions.svg) |
| `src/minigame_d.c` | Minigame: insects | ![code](docs/badges/file_minigame_d_code.svg) ![functions](docs/badges/file_minigame_d_functions.svg) |
| `src/random.c` | Random numbers | ![code](docs/badges/file_random_code.svg) ![functions](docs/badges/file_random_functions.svg) |

<details>
<summary>The 28 overlays</summary>

| Overlay | Purpose | Status |
| --- | --- | --- |
| GAME0001.BIN | Scene 1 | ![data](docs/badges/game0001_data.svg) |
| GAME0002.BIN | Scene 2 | ![data](docs/badges/game0002_data.svg) |
| GAME0003.BIN | Scene 3 | ![data](docs/badges/game0003_data.svg) |
| GAME0004.BIN | Scene 4 | ![data](docs/badges/game0004_data.svg) |
| GAME0005.BIN | Scene 5 | ![data](docs/badges/game0005_data.svg) |
| GAME0006.BIN | Scene 6 | ![data](docs/badges/game0006_data.svg) |
| GAME0007.BIN | Scene 7 | ![data](docs/badges/game0007_data.svg) |
| GAME0008.BIN | Scene 8 | ![data](docs/badges/game0008_data.svg) |
| GAME0009.BIN | Scene 9 | ![data](docs/badges/game0009_data.svg) |
| GAME0010.BIN | Scene 10 | ![data](docs/badges/game0010_data.svg) |
| GAME0011.BIN | Scene 11 | ![data](docs/badges/game0011_data.svg) |
| GAME0012.BIN | Scene 12 | ![data](docs/badges/game0012_data.svg) |
| GAME0013.BIN | Scene 13 | ![data](docs/badges/game0013_data.svg) |
| GAME0014.BIN | Scene 14 | ![data](docs/badges/game0014_data.svg) |
| GAME0015.BIN | Scene 15 | ![data](docs/badges/game0015_data.svg) |
| GAME0016.BIN | Scene 16 | ![data](docs/badges/game0016_data.svg) |
| GAME0017.BIN | Scene 17 | ![data](docs/badges/game0017_data.svg) |
| GAME0018.BIN | Scene 18 | ![data](docs/badges/game0018_data.svg) |
| GAME0019.BIN | Scene 19 | ![data](docs/badges/game0019_data.svg) |
| GAME0020.BIN | Scene 20 | ![data](docs/badges/game0020_data.svg) |
| GAME0021.BIN | Scene 21 | ![data](docs/badges/game0021_data.svg) |
| GAME0022.BIN | Scene 22 | ![data](docs/badges/game0022_data.svg) |
| GAME0023.BIN | Scene 23 | ![data](docs/badges/game0023_data.svg) |
| GAME0024.BIN | Scene 24 | ![data](docs/badges/game0024_data.svg) |
| GAME0025.BIN | Scene 25 | ![data](docs/badges/game0025_data.svg) |
| GAME0026.BIN | Scene 26 | ![data](docs/badges/game0026_data.svg) |
| GAME0044.BIN | Title screen | ![data](docs/badges/game0044_data.svg) |
| GAME0045.BIN | Scene 45 | ![data](docs/badges/game0045_data.svg) |

</details>

The PsyQ libraries linked into the executable aren't counted. They are split into their own objects (`psyq/` in [config/main.yaml](config/main.yaml)) and stay in assembly.

The full chart, with the history, is at [fmil95.github.io/bbvirtual-decomp](https://fmil95.github.io/bbvirtual-decomp/). `ninja site` updates it and the badges in `docs/` from a matching build; commit and push them to publish.

### About the overlays

The `GAME00nn.BIN` files hold no machine code and no libraries. They are "VNM" modules: the backgrounds, objects, animations and event scripts of a scene, which the engine in `src/scene.c` runs. They are rebuilt here from structured C data, described in [include/vnm.h](include/vnm.h).

## Setup

You need Linux (or WSL) and your own copy of the game. On Debian or Ubuntu:

```bash
sudo apt install binutils-mipsel-linux-gnu cpp-mipsel-linux-gnu ninja-build python3-venv
```

```bash
git clone --recursive https://github.com/fmil95/bbvirtual-decomp.git
```

Copy these files from the disc to the root of the repository:

```
SLPS_012.19
ROOM/nn/GAME00nn.BIN
```

Then run, from that folder:

```bash
tools/setup.sh
```

```bash
.venv/bin/python configure.py
```

```bash
ninja
```

The build ends with `MATCH: all 29 executables match the originals byte-for-byte.`

## Tools

| Tool | Use |
| --- | --- |
| [splat](https://github.com/ethteck/splat) | splits the executable and the overlays (`configure.py`, `config/`) |
| [maspsx](https://github.com/mkst/maspsx) | assembles like ASPSX 2.56, through `tools/aspsx.py` |
| [ninja](https://ninja-build.org/) | builds and compares with the originals |
| [asm-differ](https://github.com/simonlindholm/asm-differ) | `.venv/bin/python tools/asm-differ/diff.py <function>` |
| [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) | `.venv/bin/python tools/permuter.py <function> --run -j4` |
| [m2c](https://github.com/matt-kempster/m2c) | `.venv/bin/python tools/decompile.py <function>` |
| `tools/match.py` | checks the functions of a source file without a full build |
| `tools/format.sh` | formats the C code (Allman braces, [.clang-format](.clang-format)); `--check` only checks |
| `tools/progress.py` | progress table; `--files` and `--todo` for details |

The compiler is GCC 2.7.2 with `-O2 -G8`, and the libraries are PsyQ 4.0. What was learned about matching its output is in [docs/DECOMPILING.md](docs/DECOMPILING.md).
