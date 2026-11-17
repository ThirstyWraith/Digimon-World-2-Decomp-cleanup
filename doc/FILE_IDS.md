# Disc resources and named file IDs

`configs/USA/files.csv` is the file-ID manifest: explicit ID, stable C symbol,
and exact disc-relative filename. It contains all 3675 retail IDs, verified
against the retail executable and mkpsxiso layout. Physical LBAs are generated,
not stored in the manifest. `ENDING00.BIN` and `ENDING00.STR` have separate names.

`include/file_ids.h` is generated from the manifest and committed, so a fresh
checkout supports code browsing without a build. Make regenerates it when the
manifest or generator changes:

```c
Cd_QueueFile(CD_FILE_WAZADATA);
Cd_GetFileEntry(CD_ENTRY(CD_FILE_WAZADATA, 0));
Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xA1));
```

The upper halfword identifies a file; the lower halfword identifies an entry
inside it. `CD_ENTRY` neither masks nor validates dynamic arguments: callers
must provide a valid file ID and a 16-bit entry index. There is no runtime
filename lookup or added allocation. After editing the manifest, run
`python tools/file_ids.py` and commit both the manifest and generated header.
The root `compile_flags.txt` supplies portable clangd settings.

Direct literal CD calls throughout the C sources now use these names, along
with overlay IDs, ActionLoad's fixed resources and battle HUD/parts references.
This is not a global replacement of hexadecimal numbers: tech, task, sound
and animation-bank numbers have separate meanings. References in extracted
binary resources/scripts remain numeric and retain their original IDs.

## Grow an existing ordinary file

Keep an untouched extraction and its original dumpsxiso XML. Put modified
resources in a separate directory using their full disc-relative paths, e.g.:

```text
mod-files/AAA/4.AAA/SCREEN/PGWZ0006.BIN
```

From repo root, using the original compiler:

```sh
python tools/build_disc.py /path/to/retail.cue --files mod-files
```

Or reuse a complete retail extraction made with `dumpsxiso -pt`:

```sh
python tools/build_disc.py --tree /path/to/retail-tree \
    --xml /path/to/original.xml --files mod-files
```

Output: `build/disc/DW2.bin`, `DW2.cue`, `verification.json`, layout logs and
both compilation logs. `--output-dir` selects a different build directory.
Set `DW2_BINUTILS` as for the usual matching build. Python 3.9+ and mkpsxiso are
required; bundled mkpsxiso is the default. The XML must not force retail LBAs.

For modern GCC, add `--gcc /path/to/mipsel-none-elf-gcc`, or continue using
`tools/build_modern_disc.sh`. The default modern output remains
`build/modern-disc/DW2-modern.bin` / `.cue`. The same table/layout checks apply.

Embedded assets (boot/save TIMs, font and VLC data) are read automatically from
`asset-overrides/`, using the same relative paths as the generated `assets/` directory. See the README. Those inputs are linked into the
EXE/overlays; they are not independent `--files` entries.

## Add a file

Append a manifest row; do not insert a numeric ID or renumber existing ones:

```csv
0x0E5B,CD_FILE_MYPOPUP,AAA/4.AAA/SCREEN/MYPOPUP.BIN
```

Run `python tools/file_ids.py` to update the committed header.
Place that file under `mod-files/AAA/4.AAA/SCREEN/MYPOPUP.BIN` and run the same
command. The builder adds it at the end of its physical XML directory. Its
position on disc is independent of its file ID: existing files may move,
but their IDs remain unchanged. Existing XML file order and XA handling remain
intact. Use `--manifest /path/to/files.csv` to test a manifest separately.

C can now reference `CD_ENTRY(CD_FILE_MYPOPUP, entry)`. A reference stored in
WAZANM/WAZADATA/model data must be explicitly updated in that data; the generator
does not rewrite arbitrary binary fields. Appending a file also does not add a
new technique, teach it to a Digimon, or expand entry tables automatically.

## What the rebuild checks

1. Check all eight retail input hashes, all existing ID/path mappings and sector
   counts against a reconstruction of the original layout. Missing, duplicate
   or inconsistent mappings fail. Case-insensitive path collisions also fail.
2. Validate overrides and add appended ordinary files. Generate C names and
   reserve complete LBA/sector tables for the manifest's full count.
3. Compile in an isolated source copy, copy all eight outputs, and let mkpsxiso
   calculate new LBAs without fixed retail positions.
4. Generate both complete tables from that layout and compile again. No table
   is written over another linked object. The sector table is one contiguous
   asset; the obsolete split assembly is removed. Sine-table biased bases move
   with the real sine table rather than borrowing sector-table addresses.
5. Require an unchanged second-pass layout. Check the final linked table
   contents/count and overlay/heap boundaries. Build the BIN and require the
   final layout to agree again. Verify every file payload from the raw BIN,
   including XA/STR payloads. Remove incomplete final images on these failures.

The original extraction, root build objects and root assets are not overwritten.
ID zero keeps its retail sentinel behavior. The current positive file-ID limit
is 0x7FFF because some resource references use signed halfwords; sector counts
must fit u_short. Empty resources are rejected.

XA/STR overrides and new streaming files are intentionally rejected. Existing
raw payloads/interleaving remain unchanged. The entire JOG/SHOT run may move
uniformly, but its members cannot grow or change relative positions. See
[RESOURCE_ACCESS.md](RESOURCE_ACCESS.md) for cross-file XA windows and other
resource constraints. Ordinary file growth still needs valid internal offsets,
VRAM/heap limits and any fixed-buffer limits respected by its consumer.

## Validation on this checkout

- The normal build still matches all eight retail SHA-1s after the named-ID
  conversion and sector-table consolidation.
- A full baseline rebuild verified 3675 table entries and 3678 payloads; its
  rebuilt EXE still has the retail SHA-1.
- A structural fixture grew PGWZ0006 by 2048 bytes and added TESTPOP at ID 0xE5B
  physically inside SCREEN. All 3676 entries and 3679 payloads verified. XA
  shifted uniformly by one sector. These are test resources, not a mod release.
- Duplicate paths/names, traversal and discontinuous IDs were checked for
  rejection. Modified-resource gameplay and modern GCC were not run on this
  laptop; disc-layout verification is not a gameplay guarantee.
