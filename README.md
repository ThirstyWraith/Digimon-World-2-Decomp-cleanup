This repository is a fork of https://github.com/Wyrelade/Digimon-World-2-Decomp/ with many cleanup edits.
The intent is to make the code less hacky, more plausible and readable, for the purposes
of documentation and facilitation of modding.
A lot of cleanup is pending.
The README is very verbose and should be changed.

# Digimon World 2 decompilation

Matching source for the USA release, `SLUS_011.93`, and its seven `STAG*.PRO` overlays.
The normal build verifies all eight files against their retail SHA-1 hashes.
Game code is C; PsyQ libraries, startup code and retail BSS storage use assembly.
See the [brief glossary](doc/GLOSSARY.md) for terminology used in this decomp.

## Build

Extract your own USA disc with `dumpsxiso -pt` into `dumps/disc/`. It must contain
`SLUS_011.93` and `AAA/3.PRO/STAG0000.PRO`, `STAG1000.PRO`, and
`STAG1100.PRO` for the remaining embedded assets.
The `-pt` option is needed because a normal ISO directory walk misses `AAA`.
Disc files, extracted assets and build output are gitignored.
Make extracts the required binary blobs from those eight retail files; an
initial splat/disassembly run is not required.

The matching toolchain is GCC 2.8.1 PSX `cc1`, maspsx, MIPS GNU binutils and a C
preprocessor. GNU Make 4.3+ tracks dependencies; Python 3.9+ runs individual build
steps without third-party Python packages. Make recipes do not require Bash.
Bundled Windows compiler/binutils have native paths and do not require WSL.
Linux needs a working `cpp`, MIPS binutils and a runtime capable of executing the bundled
32-bit compiler. This cleanup has been verified on Linux; Windows has not been retested.
On Windows, GNU Make may be named `mingw32-make`; use that executable name
instead and set `MAKE=mingw32-make` in the environment for the Python utilities.

Set these environment variables when the default paths do not fit your installation:

| Variable | Value |
|---|---|
| `DW2_BINUTILS` | Directory containing `mips-linux-gnu-as`, `ld`, `objcopy` and `objdump` |
| `DW2_CPP` | C preprocessor executable |
| `DW2_CC1` | PSX `cc1` executable, or a wrapper that runs it |

Then run from the repo root:

```sh
make -j4
```

Output is in `build/USA/out/`. Successful verification prints
`Retail hashes: all eight match.` This builds executables, not a bootable disc image.

Useful commands:

- `make objects -j4`: rebuild objects without linking.
- `make build/USA/src/stag3000/actionload.c.o`: rebuild a specific object.
- `make VERIFY=0`: build intentional modifications without retail hash checks.
- `make MODERN_GCC=/path/to/mipsel-none-elf-gcc -j4`: experimental modern build.
- `make clean`: remove `build/USA/` (keeps disc images, assets and objdiff references).
- `make help`: list commands. Set `PYTHON=python3` if your Python has that name.

Unchanged builds do not compile or link. C header and assembly include/incbin
dependencies are tracked, including assembly pulled in through `INCLUDE_ASM`.
Compiler selection changes invalidate the objects. The executable and overlays
link together because they reference one another. Generated headers and extracted
blobs are checked first and only rewritten if their contents changed.

The Makefile contains compiler flags, per-file exceptions, preprocessing,
compilation, assembly, linking and objcopy commands. One link produces
`build/USA/game.elf`, containing main and all seven overlays. GNU ld's `OVERLAY`
gives the overlays separate file images at the same runtime address;
`NOCROSSREFS` rejects direct references between overlay members. `objcopy`
extracts the executable and each overlay from this ELF. There are no bootstrap
links or generated symbol-export lists. `tools/build_data.py` only processes
extracted bytes, image headers/padding and checksums. It never runs
a compiler, assembler or linker. The old `tools/build_dw2.py` is removed.

Override tool paths in an untracked `local.mk` or on the Make command line,
e.g. `DW2_BINUTILS ?= /path/to/binutils`. Use `?=` so the container's environment
can override host-specific defaults. Compiler intermediates (`.i`, `.s`,
`.expanded.s`, `.filtered.s`) remain beside each object for inspection.

## Embedded asset replacements

Use `assets/` only as generated output. To replace an embedded asset, put its
source in the default `asset-overrides/` folder with the paths below and build with:

```sh
make -j4 VERIFY=0
```

In Docker: `./docker_run.sh make -j4 VERIFY=0`
(or `docker_run.bat` on Windows). The override folder must be inside the mounted
checkout, or otherwise accessible to the build environment.

| Path inside the override folder | Required format |
|---|---|
| `main/boot.tim` | 320x480, 16-bit TIM |
| `stag1100/card_icon1.tim`, `card_icon2.tim`, `card_icon3.tim` | Each 16x16, 4-bit TIM with one 16-color palette |
| `stag0000/font_glyphs.bin` | 512-byte glyph data |
| `stag1000/vlc_table_packed.bin` | 3600-byte packed VLC data |

The folder structure is included in Git using empty `.gitkeep` files; replacement
assets are ignored. `main/` holds assets embedded in `SLUS_011.93`; the `stagXXXX/`
folders hold overlay assets.

An override wins even when older than the generated file. Missing replacements
fall back to hash-verified vanilla inputs. Adding/removing a replacement is
noticed on the next build; removing one restores vanilla. An invalid replacement
fails instead of falling back. Only fallback sources actually used are required.
TIM headers/dimensions are checked; font/VLC checks cover size, not semantics.
Save icons share the first frame's palette, so author all three with that palette.

TIMs may have zero padding after their declared blocks. The build strips it;
nonzero trailing data is rejected. EXE padding is then calculated from the final
linked file size: `(-size) % 2048` zero bytes, and its header records the padded
load size. Original boot padding is never reused. Padding in the EXE is not
part of the TIM, and changes when code/data size changes.

Disc builds automatically use the same `asset-overrides/` folder. This works
alongside ordinary disc-file `--files` replacements. An absent override folder
means vanilla assets are used. LBA and sector-count tables come from the disc builder and cannot
be supplied as embedded asset overrides.

## Docker build (Linux or Windows)

Install Docker with Compose. On Windows, use Docker Desktop in **Linux containers**
mode on an x86-64 PC. Its Linux backend may use WSL2 or Hyper-V; you do not need
to install the build tools in a WSL shell. Docker Desktop must support your
Windows release: see [Docker's Windows requirements](https://docs.docker.com/desktop/setup/install/windows-install/).

Build the image once on Linux/macOS, then open a container shell:

```sh
./docker_build.sh
./docker_run.sh
```

Or in Windows PowerShell / Command Prompt:

```bat
.\docker_build.bat
.\docker_run.bat
```

`docker_build` builds the image using cached layers. Re-run it when the
Dockerfile or image dependencies change. `docker_run` starts a shell using that
image; it does not force an image rebuild. Inside the shell, run `make -j4` to
compile and verify all eight retail hashes, or `make clean` to remove compiled
outputs. Type `exit` to leave the container.

The launchers locate the checkout relative to the script, so they also work
when invoked from another directory. Prepare `dumps/disc/` as described above
first. Output stays in your checkout's `build/USA/out/`, and later runs rebuild
only changed inputs.

The image contains the bundled GCC 2.8.1 matching compiler, Debian's MIPS
binutils/GCC, Python and the pinned splat dependencies. The virtual environment
and executable tools live inside the image, separate from any host `.venv`.
Source, retail files and build outputs are bind-mounted, not baked into the
image; `.dockerignore` limits the image build to toolchain inputs.

Arguments run a command instead of opening the shell. On Windows, use
`docker_run.bat` instead of `docker_run.sh`:

```sh
./docker_run.sh make -j4
./docker_run.sh make compare
./docker_run.sh make objects -j4
./docker_run.sh make objdiff
```

The launchers are thin wrappers for `docker compose build builder` and
`docker compose run --rm builder`; direct Compose commands remain available.
Build options can be passed through, e.g. `./docker_build.sh --no-cache`.

The image also installs `dumpsxiso` and `mkpsxiso`. To extract an original disc
placed under `dumps/` (keep its BIN and CUE together):

```sh
docker compose run --rm builder dumpsxiso -pt -x dumps/disc -s dumps/disc.xml dumps/game.cue
```

The shell run launcher uses your UID/GID to preserve host file ownership. The
batch run launcher defaults to 1000. Set `DW2_UID` / `DW2_GID` to override either
behavior.

Experimental modern compilation is also available with
`docker compose run --rm builder make -j4 MODERN_GCC=/usr/bin/mipsel-linux-gnu-gcc`.
This is Debian's compiler, **not GCC 16.2**; check its version before comparing
compiler results. Splat commands such as `make split UNIT=stag3000` are optional
and run only when explicitly requested. `objdiff-cli` and optional decompilation
utilities are not installed in the image.

## objdiff

Before editing a matching checkout, create a reference:

```sh
make expected
```

This runs a retail-verified build, saves reference objects under `expected/USA/src/`
and creates `objdiff.json`. It refuses to overwrite an existing reference. After editing,
open `objdiff.json` in objdiff; it can rebuild the current object with Make.
The saved reference stays fixed. `make objdiff` regenerates only the config.
To select Docker when generating from the host, run `python tools/objdiff/gen_objdiff_json.py --docker`.
`make compare` explicitly checks all eight retail hashes. `make report` requires
the optional `objdiff-cli` (override its path with `OBJDIFF=...`). These references
are compiled snapshots from a hash-verified build, not independent retail
disassembly objects. Creating retail-derived objdiff targets remains separate work.

## Source layout

- `src/`, `include/`: game C, types and declarations.
- `asm/USA/`: SDK assembly and committed disassembly.
- `configs/USA/`, `linkers/USA/`: extraction definitions, symbols and linker scripts.
- `doc/STATE_MAP.md`: game state and memory map.

Retail BSS/SBSS storage lives in `asm/USA/*/retail_bss.s` and
`asm/USA/main/retail_sbss.s`. Ordinary globals use `extern` declarations in C.
Small C SBSS definitions remain only for matching GP-relative instructions; their
emitted storage is discarded by Spyro 1's unchanged
[`remove_sections.py`](https://github.com/TheMobyCollective/spyro-1/blob/0d228ab704a1e24e65e5180adab062197d123d81/tools/remove_sections.py).
Adjust assembly reservations when changing global sizes. There is no size-check step.
The main SDK rodata is kept in `asm/USA/main/psyq_rodata.s`.

For extraction or disassembly regeneration, install `requirements.txt` and run splat
with the corresponding config, for example:

```sh
python -m pip install -r requirements.txt
make split UNIT=main
make split UNIT=stag3000
```

Splitting is optional, not part of an ordinary build. Rebuild and verify afterward.
The configs preserve hand-maintained BSS and SDK rodata. Generated linker layouts
go to `build/USA/splat/`; the build uses maintained scripts in `linkers/USA/`,
which splitting no longer overwrites. Compare generated layouts when refining
file boundaries rather than replacing the maintained scripts blindly.
Optional decompilation tools under `tools/m2c`, `tools/decomp-permuter` and `tools/asm-differ`
are not used by the build; their Python dependencies are in `requirements-tools.txt`.
`tools/rename.py` and `tools/rename_field.py` remain available for symbol and field renames.

## Modding limits

For an experimental GCC 16.2 disc build on Linux from a retail BIN/CUE:

```sh
./tools/build_modern_disc.sh "/path/to/Digimon World 2 (USA).cue"
```

This uses `~/.local/opt/ps1-gcc-16.2/bin/mipsel-none-elf-gcc`; override with
`--gcc /path/to/mipsel-none-elf-gcc` (with matching binutils beside it).
`dumpsxiso` must be on PATH or supplied with `--dumpsxiso`. The bundled mkpsxiso
is used by default. Python 3.9+ is required; no additional Python packages are
needed by the disc builder.

Output: `build/modern-disc/DW2-modern.bin` and `.cue`. Compilation logs and the
file-by-file LBA/sector-count verification report are in the same directory.
The build uses an isolated source copy and extraction; matching objects and
`dumps/disc` are untouched. Each run replaces the previous modern-disc output.

Modern C uses `-Os`, MIPS I/soft float, `-G0`, `-fwrapv` and
`-fno-strict-aliasing` while portability work is incomplete. The existing
`NON_MATCHING` path keeps callbacks on the regular stack. Assembly-owned BSS
remains in use. The script checks overlay/heap overlap, computes the layout,
and rebuilds with generated LBA and sector-count tables in both ELF and EXE.
It verifies every packed file payload and preserves the raw XA run's internal
layout. The staged EXE has its load size padded to whole sectors. Disc validation does not
establish gameplay correctness with the modern compiler.

For the original compiler, use `python tools/build_disc.py /path/to/retail.cue`.
Named IDs, grown resources, appended files and reuse of an extracted tree are
documented in [doc/FILE_IDS.md](doc/FILE_IDS.md).

The overlays share a load address. The executable and overlays link their cross-references
by symbol.
The heap starts at `0x80075000` (`Mem_HeapStart`), leaving `0xF5C` bytes beyond the largest
retail overlay. Growing the image requires checking that boundary.

## Credits and license

Project code is CC0. Third-party tools retain their own licenses.
The original workflow/toolchain was derived from the Parasite Eve 2 decomp;
DW2 format documentation is by RmBeastbow, with battle research by ThirstyWraith.
