# Resource identity, entry groups and disc-layout constraints

This audit preceded the named resource IDs now described in [FILE_IDS.md](FILE_IDS.md).
The important
distinction is between a file ID, an entry inside a file and a sector offset
inside a streamed region.

## What the loader actually indexes

`Cd_GetFileLba(id)` and `Cd_GetFileSectors(id)` index parallel arrays. The cached
loader allocates `sectors << 11` bytes and reads that many sectors starting at the
file's LBA. It does not find the next file by incrementing the ID.

`Cd_GetFileEntry(reference)` splits the reference into an upper 16-bit file ID
and a lower 16-bit offset-table index. It loads the file, reads that table entry
and adds the file's base address. Thus `0x1FD00C3 + n` selects consecutive entries
inside SYS_MESS; it does not select files 0x1FD, 0x1FE, etc.

Sources: [cd.c](../src/main/cd.c), [cdread.c](../src/main/cdread.c).

## Groups found in code and extracted data

| Area | Actual grouping | Constraint |
|---|---|---|
| Digimon models/animations | MODELDT0/1/2 contain an explicit model file ID and 11 explicit animation file IDs per record | Animation-bank **positions** have fixed meanings; the referenced files need not have consecutive IDs or LBAs |
| Skill FX | WAZADATA contains explicit cast/hit model and animation IDs, plus a packed popup reference | No file-ID adjacency required for those references |
| Skill popups | WAZADATA -> WAZANM00 entry -> GfxPart -> PGWZ metadata entry; texture upload uses PGWZ entry 0 | Preserve/rebuild internal offset tables and record terminators; individual PGWZ files can have arbitrary IDs |
| Messages/name-entry grids | Arithmetic on lower entry indices of SYS_MESS | Entry ranges must retain their order/meaning unless callers are changed |
| Town/map backgrounds | Maps selected from entries inside file 0x309; background tasks build `(fileId << 16) + entry` | This is an internal-entry group, not successive disc files |
| Dungeon floors | Configuration entry 0xE20000A stores explicit dungeon and floor-texture IDs; floor texture uses entries 0 and 1 | Preserve configuration references and each texture container's entry contract |
| Overlays | `Ovl_FileIds[]` explicitly maps seven overlay slots to files | Overlay-slot order is meaningful; file IDs/LBAs are independent |
| Sound banks | Explicit VB/VH file references and packed sequence entries in `Snd_BankDescs` | Bank/sequence order is meaningful; VB and VH need not be neighboring file IDs |
| Movies | Explicit movie-ID table; playback derives an end-frame value from sector count | Preserve authored stream format and the frame/sector convention |
| Battle XA | Explicit file ID/channel, then fixed sector offsets selected by resolved target count | Physical stream windows/interleaving matter; updating just the base LBA is insufficient for arbitrary internal changes |

Sources: [digidata.c](../src/main/digidata.c),
[skill.c](../src/main/skill.c), [actionload.c](../src/stag3000/actionload.c),
[parts.c](../src/main/parts.c), [texslot.c](../src/main/texslot.c),
[nameentry.c](../src/main/nameentry.c), [stag2000.c](../src/stag2000/stag2000.c),
[staticbg.c](../src/stag2000/staticbg.c), [stag4000.c](../src/stag4000/stag4000.c),
[floor.c](../src/stag4000/floor.c), [gamemode.c](../src/main/gamemode.c),
[sound.c](../src/main/sound.c), [stag1000.c](../src/stag1000/stag1000.c).

The three runtime MODELDT tables contain 202, 154 and 55 records respectively
(including objects/special models; these are not 411 normal Digimon). Their
nonzero model/animation IDs resolve against the retail file map. `Digi_GetAnimFile`
indexes each record's animation array; `castAnim + 5` is a bank index, not an
addition to the model's file ID.

Another misleading candidate is `model = level + 0x25A` in dungeon hazard
spawning. That value becomes an entity's **Digimon/object ID**. The model file is
then looked up through Digi_GetModelFile. It is not a range beginning at the
WAZADATA file ID, despite sharing the number 0x25B.

This audit found no confirmed requirement for consecutive *disc file IDs* in
these examined loading paths. It does not establish that all unparsed event
bytecode and binary tables are free of such dependencies. Do not infer a range
constraint solely from neighboring filenames or neighboring numeric literals.

## Specific result for adding skill-popup graphics

The 256 WAZADATA definitions have 207 nonzero popup references and 49 zero
references (IDs 253..301). The 207 references cover all 207 WAZANM00 entries.
Each of those entries references one of 69 PGWZ files. Each PGWZ is referenced
through metadata entry 1, 2 or 3; entry 0 supplies its TIM texture.

The filenames already do not follow file-ID order:

| Filename | File ID |
|---|---:|
| PGWZ0000.BIN | 0x02F8 |
| PGWZ0001.BIN | 0x041F |
| PGWZ0002.BIN | 0x0426 |
| PGWZ0003.BIN | 0x0424 |
| PGWZ0006.BIN | 0x0427 |

For example, Flower Cannon (skill ID 18 decimal) uses WAZANM00 entry 0x2F,
which references `0x04270003`: PGWZ0006, metadata entry 3. There is no calculation
of its graphics file ID from the skill ID.

A resource-level extension can therefore append a new PGWZ file ID, add an
appropriately formed WAZANM00 entry (or point the skill at another compatible
parts container), and set the new skill's explicit `partsEntry`. Existing file
IDs need not shift. WAZADATA has no zero-ID terminator inside its current file
payload; its lookup scans for one, so future authoring should provide an explicit
terminator rather than depending on sector padding for an unsuccessful lookup.
Changing the number of entries in a container requires
rebuilding its offsets while preserving existing entry indices. This does not
by itself implement the remaining gameplay/UI work needed for a new technique.

## XA: preserve physical structure until fully mapped

All 28 files in AAA/2.XAP (JOG plus SHOT0000..0026) were checked at raw Mode-2
subheader level. Active audio sectors follow the eight-way channel phase (0..7). Larger files
also contain non-audio padding; those sectors need not carry the corresponding
channel number. The duplicated subheaders agree. The existing contiguous XAP
run occupies retail LBAs [61915,140523). WAZADATA explicitly selects among all 27 SHOT
files. Channel sharing is data-driven, not derived from skill ID order.

Battle playback computes:

    start = LBA[shotFile] + trackStart[targetCount - 1]
    end   = start + trackLength[targetCount - 1]

The starts are `{0,1350,2850,4350,6000,7950}` and lengths
`{750,930,1110,1140,1320,1650}` sectors. They are not recomputed from file size.
The six-target envelope ends 9600 sectors after the named file's base.

A static check using normal target-mode capacities identifies ten definitions
whose possible selected window exceeds their named SHOT file's extent:
7, 33, 58, 74, 80, 104, 132, 210, 220 and 221 (decimal IDs). For example, skill
33's three-target path selects [2850,3960) relative to SHOT0000, although that
file has only 1352 sectors. This is a source/data finding, not a runtime
confirmation of intended audio or of every reachable battle path.

Consequently, do not assume even each named XAP file is an independent layout
unit. Until the windows and runtime behavior are resolved, preserve the existing
JOG/SHOT physical run and its relative sector positions as an opaque group;
relocating the whole run uniformly preserves those positions. Do not insert
files, resize members or repartition channels inside that run based only on a
file-ID manifest. Movies have their own playback path and need separate checks.

Sources: [xaplay.c](../src/stag3000/xaplay.c),
[battlescript.c](../src/stag3000/battlescript.c),
[skilleffect.c](../src/stag3000/skilleffect.c),
[itemeffect.c](../src/stag3000/itemeffect.c). The model viewer and STAG3500 have
related XA implementations; the above window audit is centered on STAG3000.

## Sector-table ownership (corrected)

The complete retail sector-count table starts at EXE offset 0x37900 / address
0x80047100 and contains 3675 halfwords: 7350 bytes, ending at 0x395B6, followed
by two padding bytes. Every count agrees with its extracted file's sector size.
Previously, `assets/main/cd_file_sectors.bin` contained only 2064 bytes (1032 entries).
The remaining counts and padding were in `asm/USA/main/data/38110.data.s`.

The configuration/comment calling that assembly a separate PsyQ trig object is
misleading. Reconstructing its halfwords plus the asset prefix reproduces the
whole count table and padding exactly. The apparent trig labels inside it are
biased address bases: all effective sin_1/rcos lookup addresses over angles
0..4095 fall in 0x80049110..0x80049910, in the actual sine table elsewhere.

The extraction configuration now owns all 7350 bytes as one blob. The obsolete
38110 object is removed, and 395F0.data.s defines those biased bases relative
to the actual sine table. All eight retail image hashes still match.
The disc builder reserves tables for the manifest's full entry count before
linking, then rebuilds with the computed LBAs and sector counts. Cd_FileCount
comes from the same manifest. Appended entries therefore have real storage;
they do not overwrite following data.

## What file growth still requires

Ordinary cached files can move/grow when their LBA and sector counts are updated;
the cache allocation is sized from the sector count. This is not a universal
resource-growth guarantee:

- Internal pointer/offset tables must be rebuilt if payload positions change.
- TIM/parts dimensions must still fit the renderer's VRAM conventions.
- Sound uses fixed slot buffers; growth is not handled solely by CD tables.
- Overlays must still fit the overlay area and stay below the heap.
- Streaming lengths/track offsets may need reauthoring, particularly XA above.
- Packed references have 16-bit IDs/indices, but several model/FX fields are
  signed halfwords: their usable positive file IDs are limited to 0x7FFF.
- Sector counts are unsigned halfwords. Generated tables must reject overflow.

## Remaining constraints

Do not implement unrestricted insertion/renumbering or a filename-derived range
scheme. Maintain stable named file IDs,
explicit binary-reference locations, internal-entry contracts and protected
physical stream groups. Add a consecutive-ID constraint only when an actual
consumer proves one is required. C defines alone cannot rewrite embedded IDs.

The original audit artifacts lived in the desktop checkout's ignored `.cache/`
and are not included in a clone. This document records its source/data findings;
it does not decode every event script or provide an automatic resource remapper.
The manifest and rebuild validation now provide repeatable mapping/layout checks.
