# Global layout experiments

These are candidate groupings of adjacent globals, tested with the repository's
normal compiler flags and complete retail-image comparisons. Matching proves
compatibility with the binary, not that these were the original source types.
Adjacency and similar names alone do not establish a struct boundary.

## Accepted and implemented

| Object | Address | Layout | Size |
|---|---|---|---|
| `Gpu_Ot` (`GpuOtState`) | `0x80054CF8` | two buffers at +0; layout mode at +0x8060; four reserved bytes | `0x8068` |
| `Mem_Heap` (`MemHeap`) | `0x80050784` | size at +0; head pointer at +4 | `0x8` |
| `Skill_Xa` (`SkillShotXa`) | `0x80050778` | XA file at +0; channel at +4 | `0x8` |

The GPU change replaces the out-of-bounds `Gpu_OtBufs[2].entries[0]` access
with `Gpu_Ot.layoutMode`. The final four bytes remain unidentified.
`Skill_GetShotXa` returns a typed pointer to the pair; callers read its fields.

Heap and skill-XA structs retain C SBSS declarations for matching GP-relative
instructions. Their generated storage is filtered out; the sole storage definitions
remain in `asm/USA/main/retail_sbss.s`. Ordinary BSS remains assembly-owned.

## Rejected in the tested forms

| Candidate | Tested grouping | Result |
|---|---|---|
| Tasks | `Task_List` followed by `Task_FindFilter` at +0x1A0 | generated instructions differ, including iterator functions |
| Controller input | port buttons, receive buffers, then port state | `pad.c` instructions differ |
| Sound | sequence attributes followed by three sound slots | instructions differ |
| Top menu | result and context pointer | instructions differ |
| Part grid | slots and labels pointers | instructions differ |

These failures reject those source forms, not every possible declaration or the
possibility that the original program grouped the data. They remain separate.
Unknown bytes in the task-list span have not been established to be padding.

## Removed field aliases

`Pad_Cross` and `Sys_GameMode` were additional symbols inside existing objects,
not additional storage. Both aliases are removed from C, assembly, and symbol maps.

- `Stg20_BeetlePartsUpdate` samples `Pad_State[0].cross` into a local before
  storing the selected slot item. That preserves retail instruction scheduling.
- `Stg20_StageMain` reads `Sys_State.gameMode` directly. The scene-resource
  checks use an `if` / `else if` chain and a small inline queue helper. The compiler
  merges the shared queue code while reproducing the retail instructions.

Direct textual alias replacement alone did not match. These ordinary C changes
match without compiler-flag changes or edits to vendored tools.

## Verification

Run `make` with the configured original cc1 and binutils.
The executable and all seven overlays must pass their existing retail SHA-1 checks.
The individual candidate trials also compared complete linked images, rather than
just function sizes. Scratch trial sources and results are under the ignored
`.cache/struct-experiments/` directory; they are not build dependencies.

Combined verification passed: the main executable and all seven overlays match
their retail hashes, both with the current scripts and after regenerating all
eight Splat configurations. Logs: `.cache/struct-combined-build.log` and
`.cache/struct-regeneration.log`. No vendored-tool changes were needed.

## Further type and build cleanup

Removed all `DATA_LABEL` users and the macro itself. Battle code accesses
`Stg30_Battle` directly; `Stg30CombatCD8`, `Stg30SlotBlk`, and `Stg30Name5C`
are deleted. Card TIM headers and image bodies now have disjoint storage.
The scroll-view descriptor has one union declaration for descriptor/word access,
including the existing retail bug that reads beyond its six words.

Canonical layouts replace these duplicate types:

- `CdLruEntry` -> `CdCacheEntry`.
- `TextOpenSrc`, `Stg30TextArgs` -> `TextOpenArgs`, with a shared `TextPos`.
- `MemFreeBlock` -> `MemBlock`.
- `CoordMatrix` -> the full matrix type `Mat1F668`.
- `ActorAllocView`, `TaskFreeView`, `TaskChildrenView`, `TaskEntry`,
  `TaskRunObj`, `Stg00ActorTimer`, `Stg20BlinkTask`, `Stg30TaskHead` -> `Actor`.
- `ActorModelFreeView` -> `ActorModel`; `TaskRunDesc` -> `TaskDesc`.
- `Stg30Work73358W` -> `Stg30InterruptSelectWork` with word-sized palette fields.

`Actor.frameCount` is a word, as used by allocation and task execution. The lab
menu explicitly shifts its unsigned value. The task cleanup was compared in all
23 affected source files, each against its complete linked retail image.

The normal build no longer accepts compiler flag overrides, unit-selection,
custom build-directory or shift-test switches. Missing disc resources are errors,
including with `--skip-verify`; there is no zero-fill fallback. Unused
`INCLUDE_RODATA` and alternate assembly-macro selection are removed.

Final combined validation: all eight retail hashes pass after the type cleanup
and again after regenerating every Splat configuration. See
`.cache/canonical-types-build.log` and `.cache/canonical-regeneration.log`.
All six removed build switches are rejected. A missing-asset probe fails without
creating any zero-filled replacement. Vendored maspsx remains unchanged.

## Task, transform, model and menu consolidation

The task allocation is 0x40 bytes. `Actor` previously extended to 0x158 with unused
fields describing display environments and other objects. Those fields and
`ActorSub5C` are removed. The header now ends at its model pointer at 0x3C.
Its word at +4 is named `kind`, since both walkers and battle messages use it.
The unused byte interpretation of the child-pointer slot is also removed.

| Shared type | Size | Allocation evidence |
|---|---|---|
| `Actor` | 0x40 | `Task_Alloc` |
| `ActorTransform` | 0x90 | `Actor_InitTransform`; STAG4000 also copies the whole allocation |
| `ActorModel` | 0x7C | `Gfx_AttachModel` |
| `Stg00ModelWork` | 0x30 | `Stg00_DigiModelDesc.workSize` |
| `Stg00SelWork` | 0x94 | `Stg00_DungSelDesc.workSize` |
| `MenuDigiStatusWork` | 0x150 | `Menu_DigiStatusDesc.workSize` |

The original compiler was used to verify these sizes and key offsets in a scratch
probe. This adds no size-check step or dependency to the build.

Removed transform substitutes: `ActorTransformView`, `AllocC40`, `Obj209`,
`Buf38`, `Ctx38`, `ContC40`, `Nd19214`, `Stg00Xform`, `Stg20Rot`,
`Stg20PosView`, `Stg30Xform`, `Stg35Xform`, and `Stg40Xform`.
All callers now use `Actor.transform` and the complete `ActorTransform`.
The duplicate `Elem12`/`AxisMotion` declarations become one `AxisMotion` type.
Matrix library prototypes no longer misdescribe their matrix arguments as transforms.

The city shadow copies XYZ plus the next reserved word. It uses ordinary `memcpy`
for exactly that range. Copying just XYZ, or separately assigning the extra word,
was tested and did not reproduce the retail code. Whole-transform copies still
copy exactly 0x90 bytes. Unknown bytes stay padding, without invented meanings.

Removed model substitutes: `ModelProjView`, `Stg00ModelFade`, `Stg30ModelTint`,
and `Stg35ModelFade`. Their real fields now live in `ActorModel`: the colour at
+0x38, existing tpage flags, and correctly typed vertex colours.

Other consolidation:

- `Stg00ModelWorkX`, `Stg00SpawnWork`, and `Stg00ModelHomeView` become
  `Stg00ModelWork`, shared by initialization, FX spawning, update and draw.
- `Stg00SelWorkX` becomes `Stg00SelWork`, including the allocated selector tables.
- `Stg20ModelTask` and `Stg30Ref` become `Actor`.
- `DigiRosterBoostView`, `DigiRosterItemView`, `DigiRosterListView`,
  `MenuDigiStatusEntry`, and `Rec19214` become `DigiRosterEntry`.
  Parent IDs are consistently `parents[2]` at +0x47.
- `MenuDigiStatusInitWork` and `Wk19214` become `MenuDigiStatusWork`, shared by
  init, update and draw. Its actual coordinate object at +0xE8 is a
  `Coord1F668`, rather than a collection of overlapping scalar substitutes.
- 48 unused type declarations were removed, including obsolete address-specific
  and padded views. Their removal is not a claim that every unused SDK type was fake.

All 32 affected C files passed individual complete-image matching comparisons
before the final combined build. The combined build and regeneration logs are
`.cache/struct-layout-final-build.log` and `.cache/struct-layout-regeneration.log`.

Final validation passed: all eight retail hashes, again after full Splat
regeneration with unchanged linker layouts. No vendored tools or matching flags
were changed. An additional final main-image comparison also verified explicit
`obj->matrix` access in place of casting the transform address to a matrix.

## Task work and resource-layout cleanup

`Actor.work` is now `void *`: the task descriptor determines its concrete type.
The generic `ActorWork` layout is removed. Each callback uses its task's real
work type, rather than borrowing unrelated fields from another task.

- Portrait work is `TextPortraitWork` (0x18); shadow work is
  `GfxShadowWork` (8); model-effect input/work is `FxModelWork` (0x1C).
- Name entry uses `MenuNameEntryWork`; dungeon root uses `Stg40RootWork`.
- Skill-list init/update/draw share `MenuSkillListWork` (0x128), replacing
  `Actor194C8` and `Wk19BF4`. Grid layouts are actual `MenuGridLayout` records.
- Item selection, text and grid callbacks share `MenuItemWork`, replacing
  `MenuItemPickWork`, `MenuItemPickCell`, `GridMenu` and `GridCell`.
  The bag-slot conversion retains the original unsigned read.
- Top-menu update/draw share `MenuTopWork`; `MenuTopDrawWork` is gone.
  Top and submenus contain their actual grid records rather than casting
  a two-element dimensions array into a larger record or using a redundant union.
- Movie CD work stays opaque; window-frame work is a halfword; spawn-list
  work holds a file ID. These do not need padded wrapper structures.
- `Gpu_PrimBufs` is `GpuPacketBuffers`: two pointers and an integer size.
  The size no longer masquerades as a third pointer. The packet cursor is `ptr`.

ENEMYSET uses one complete `EnemySet` (0x64): an eight-byte header, three
`EnemySetDigiRow` records (0x1E each), and two trailing bytes. The extracted
retail file contains 192 nonzero-ID sets and a zero-ID terminator at byte 19200.
`Ent1DB18`, `DigiInitRow`, `Rec1DB18` and `Tbl1DDA8` are removed. Consumers
index the actual rows directly. No packing attribute is needed.

The new-game preset copy no longer uses `Stg20GameInit`. An inline helper
copies `sizeof(Stg20StartBlock)` bytes to `GameState.hp` using `memcpy`.
The rest of the save is preserved; ordinary C reproduces the retail code.

### Macro audit

Removed unused `INCLUDE_ASM_IN_FUNC`, `ASM_SOURCE`, `SKIP_ASM`, `VA_ARG`
and BIOS-table accessor macros. CRT assembly uses the ordinary `INCLUDE_ASM`.
The build no longer defines the unused function-wrapper switch or filters a
maspsx flag that it never uses. Vendored maspsx and Spyro's section filter are
unchanged.

Retained macros have concrete jobs: `INCLUDE_ASM`/`INCLUDE_BIN` insert native
code/assets; GTE macros emit coprocessor instructions; scratch-stack macros
switch the PS1 callback stack. M2CTX/PERMUTER only suppress assembly during
context generation. No new matching exceptions or build checks were introduced.

Remaining work includes the automap's overlapping image/grid views, texture-slot
views, other menu-specific partial types, address-based names, raw roster offsets,
and the large shared headers. Unknown padding is still unknown; matching alone
does not prove original struct boundaries.

Validation for this pass: all eight retail hashes pass in the combined build
(`.cache/maintainable-build.log`) and after regenerating all eight Splat
configurations (`.cache/maintainable-regeneration.log`). Regenerated linker
layouts are unchanged. The 29 generic-work/menu consumers also passed individual
complete-image comparisons; ENEMYSET and the preset copy were tested separately.

## STAG3000 follow-up

The battle cleanup removes the duplicate task-header and generic word/vector
work types, types popup/XA script arguments, and makes battle init callbacks
conform to the task ABI. Shared draw-pointer and texture-argument fixes also
match retail. See [STAG3000.md](STAG3000.md) for the code map, concrete changes
and unresolved modern-compiler risks. Validation logs are
`.cache/stag3000-cleanup-build.log` and
`.cache/stag3000-cleanup-regeneration.log`.

The subsequent UB pass consolidates `EnemyAi`, the FX argument/work record and
`GfxPart`; fixes explicit task-argument forwarding; reconciles six getter result
contracts; and makes enemy-summary bit extraction use unsigned left shifts.
All candidate comparisons are under `.cache/struct-experiments/ub-pass-*`. The AI fourth-rule behavior is documented
in [STAG3000.md](STAG3000.md); it is preserved without out-of-bounds indexing.

## Complete menu and dungeon work records

The Digimon-list task now uses one `MenuDigiListWork` (0x1A8) throughout
initialization, selection, transfer, text rendering and drawing. It contains 38
`MenuDigiListRow` entries, three selection indices at 0x1A0 and a separate parity
halfword at 0x1A6. Transfer records and row payloads are actual `DigiRosterEntry`s.
The one-element selection/row arrays, 16-element oversized selection view,
header-only roster substitute and separate build/draw/mode views are removed.
The old `pickedIndices[3]` access is now `parity`; it never named a fourth pick.

`S16Pair` replaces the address-named `Pair54`. Its two halfwords form an actual
`values[2]` array, retaining a four-byte aggregate for whole-record copies. This
avoids indexing from the address of one scalar member to reach its sibling.
Existing serialized formats and storage sizes are unchanged.

Dungeon consolidation:

- `Stg40ActWork` replaces `Stg40ObjQueueView`.
- `Stg40LinkedModelWork` replaces `Stg40ChildWork`; its parent and initialization
  argument are consistently `Actor *`.
- `ActorModel` replaces `Stg40ModelView` and `Stg40ModelFade`.
  Colours use `CVECTOR` rather than a second `Stg40Col` definition.
- HUD update/draw share `Stg40HudWork`; `Stg40HudDrawView` is removed.
- Floor rendering/scrolling share `Stg40FloorWork`; `Stg40FloorScrollView` is removed.

The floor packet declaration was too short: 27 records, while the static template
index tables reach 65. The complete array has 66 records at 0x143C, ending at
0x1E8C. Four unidentified bytes precede the scroll state at 0x1E90. The full work
size is 0x1EA4, exactly the existing task allocation. No allocation was enlarged.

City text creation uses `TextOpenArgs` instead of `Stg20TextArgs`. Its position
copy uses `memcpy` for four bytes, preserving retail without aliasing the two
coordinate structs. The bug-zap item menu uses `ItemEffect.effectType` rather
than reinterpreting item data through the deleted Digimon-shaped `Sub17D84`.
`Item_GetEffectRec` returns an opaque record pointer, since its payload is decoded
according to effect kind, rather than claiming every consumer reads word arrays.

All 25 affected source files pass individual complete-image comparisons. Scratch
MIPS layout assertions confirm the pair, row, menu-work and floor-work sizes and
key offsets; no assertion step was added to the build. Matching validation logs:
`.cache/layout-cleanup-build.log` and `.cache/layout-cleanup-regeneration.log`.

## Texture slots and automap storage

Texture loading, icon sheets, model animation, parts rendering, debug fonts and
backgrounds now share the existing 0x20-byte `GfxTexSlot`. The separate
`GfxImageInfo`, `GfxPartTexSlot`, `GfxModelTexSlot` and `Stg00TexSlot` views are
removed. Reserve/release APIs use `GfxTexSlot *` instead of transporting addresses
through integers or word-array pointers. GPU coordinate conversions explicitly
retain the low byte/halfword where retail does so.

The automap uses one `Stg40AutomapWork` for initialization, pixel updates, palette
animation, drawing and destruction. Its 32 palette halfwords precede 900 pixel
halfwords; upload rectangles are at 0x748/0x750, the texture-slot pointer at 0x758,
and the palette timer at 0x75C. Palette animation accesses palette entries 10–17,
including the beginning of the second CLUT row. The old image/CLUT/tile-grid
views are removed. The existing 0xB70 task allocation is retained; bytes
0x770–0xB6F remain unidentified rather than given invented fields.

Additional duplicate views removed:

- `Obj6A8C0` / `Sub6A8C0`: city walker APIs and text callers use `Actor` and its
  actual `ActorTransform`.
- `Part11854` / `Stg20Part`: portrait and city message drawing use `GfxPart`.
- `Stg20ModelTint`: model tint accesses `ActorModel.flatColor`.
- `Stg20DigiStats` / `Stg20StatusWork`: lab update/draw share `Stg20InfoWork`
  and the actual `DigiRosterEntry`.

All 15 affected source files pass individual complete-image comparisons.
Combined build and regenerated-linker verification logs are
`.cache/pointer-cleanup-build.log` and `.cache/pointer-cleanup-regeneration.log`.
These checks establish retail equivalence, not general modern-compiler safety.

## Shared SDK and controller records

Five overlay camera types now use the shared 0x20-byte `GsRVIEW2`. Model, bone and
SDK matrices share `Mat1F668`; `Blk20` is removed. The animation key's 18-byte
rotation is copied with `memcpy` into the matrix's actual array, avoiding a second
struct view. The complete key is 0x18 bytes; its old 0x20 size comment was wrong.

GPU packet colours and `Gfx_NeutralRgb` use `CVECTOR`, removing `Col1CE9C`,
`Col1A9C8` and casts from a two-halfword global. Controller polling/reset/update
share `PadButtons` (0x18), with the state flag named `initialized`; `Elm678` and
`PadRepeatView` are removed. Sound initialization uses the real `SndSlot`, with
byte-pointer arithmetic between its allocated header buffers, replacing `Ew54C48`.

The city message task uses one `Stg20MsgWinWork` (0x20). `Stg20Mode` and
`Stg20FlagWork` are replaced by a low-byte conversion and the existing walker
state type respectively. Fourteen redundant struct definitions are removed in
this pass. Scratch MIPS layout assertions check the shared layouts.

`Stg20MenuSub` remains: replacing it directly with `Stg20MenuState` changes the
retail instruction operands. The walker also still has multiple views: its
six-cell spawn copy overlaps the later path-index word at 0x18. Those need more
investigation before claiming a single plausible layout.

## Text descriptors and cursor arrays

`TextDescHalves` is merged into `TextDesc`, whose coordinate is a real `Halves`
member. Callers pass that descriptor directly. `Coord138C0`, `Copy138C0` and
`Stg11Pos` are removed: cursor APIs accept halfword arrays, and aggregate copies
use the existing `S16Pair`. This removes type-punning through unrelated structs.

`Stg20_LabSkillsPositions[14]` replaces the adjacent four-entry cursor and ten-entry
text tables. It contains four cursor anchors, four headings, four skill-row
anchors and two labels. The retail skill-row indexing from the first table now
stays within the declared array. Initial bytes, allocation size and all referenced
addresses remain unchanged; the symbol config names the combined table.

## CD resource pointers

`Cd_GetFileEntry` resolves an offset-table entry; it does not promise a particular
record type. It now returns `void *`. The removed `EntA0` padded view had been
used for model records, graphics parts and TIM headers despite their different
layouts. Callers now select the resource's real type.

The model-list queries use `DigiData` (0x28 stride, packed ID at +4).
Extracted `MODELDAT.BIN` (file ID 0x1F8) contains the same 202 initial records as
`MODELDT0.BIN`, confirming this layout rather than relying only on the two
accessed fields. The raw comparison is in ignored
`.cache/pointer-contract-model-tables.json`.

`CdCacheEntry.data` is `void *`; `CdReadState.dest` is an advancing `u_char *`, and
`CdReadState.buf` is the original `void *` used for retries. Their respective
0x10/0x20 sizes and field offsets remain unchanged on MIPS32. Scratch GCC 16.2
layout assertions and the retail image comparisons verify those layouts.

## Menu handle arrays and grid layouts

Bulk initialization/cleanup establishes contiguous text-handle arrays:

| Task data | Handles | Former incorrect split |
|---|---:|---|
| `MenuStatusWork` | 26 | seven labels, three artificial triples, list and bug handles |
| `MenuSkillListWork` | 21 | 18 entries plus description/MP/name fields |
| `MenuSubMenuWork` | 10 | padding and a byte buffer holding nine options |
| `MenuDigiStatusWork` | 27 | padding, name and a scalar followed by more padding |
| `MenuTopWork` | 8 | seven scalars plus padding |
| `MenuItemWork` | 21 | 16 cells, message/description, labels and padding |
| `MenuItemUseWork` | 34 | 20 items, message/name fields, labels and padding |

Callers now pass those arrays to text helpers; no pointer to the enclosing
struct is walked as an array. Individual handle roles are documented at the
array declaration. Allocation sizes and offsets are unchanged.

`Menu_SetPartsGridPos` takes `const short *` cursor coordinates and a
`const MenuGridLayout *`. It reads named origin/spacing fields instead of
indexing beyond `gridSize[2]`. Item-use and STAG1100 menus now embed the same
layout type directly, removing three layout unions and a cast over padding.
The declaration is owned by `main/topmenu.h`; all ten calls use it directly.

STAG3500 text open/close passes `&text->slot`, the actual handle field.

## Graphics vector widths

`ApplyMatrixSV` reads two words from its input and writes three halfwords to its
output. The parts renderer's output was declared as only two halfwords.
`RotTransPers` also reads two words, but the dungeon's vector was only three
halfwords. Both now use the existing eight-byte `GfxQuadVert` (PsyQ SVECTOR)
type. The SDK's ignored high halfword is padding; it need not be initialized.
`ApplyMatrixSV` now declares its actual output-pointer return value.

Removed `SVec1D104`, `GfxPartRotXY` and `Stg40Vec3`. The dungeon shadow's screen
coordinates are an actual `S16Pair`; its remaining eight bytes per entry are
still unidentified. Duplicate screen-coordinate types `SxyIso` and `SxyPmv`
are replaced by `GfxScreenXY` in the model renderer.

The item menu cursor is `S16Pair`, matching its value-copy use. Its callers pass
`cursor.values`; copying it no longer requires an incompatible struct cast.


## Shared parts rotation

`GfxPart.rotation` at +0x20 and `GfxPartRotCache.rotation` at +0 use the same
eight-byte `GfxPartRotation`. Its union exposes the rotation's halfword array
and packed first word without casting unrelated objects. The halfword value is
assigned directly and passed to `RotMatrixYXZ`; the resource's final halfword
remains padding. This replaces `Agg1D6B4` and the duplicate `Stg00Part` view.
No storage aliases, packing attributes or binary layout changes were introduced.

## Text pointer lists and variable-length sound banks

`Text_PrintList` consumes a NULL-terminated array of text pointers. Both menu
callers now store `const void *` arrays. Digimon status uses seven entries:
species/type/rank/specialty, up to two parents, then NULL. This replaces four
separate pointer fields followed by a parent array, previously traversed through
an `int *` cast. The status menu's eleven-word text list is also pointer-typed.
The helper converts at the remaining integer-address `Text_OpenPacked` boundary.

Sound banks remain their actual variable-length `u_int` arrays: VB at index 0,
VH at index 1, then zero-terminated sequence entries. Removed `SndBankDesc`,
whose one-element sequence tail did not describe these arrays, and all casts of
bank arrays to it. All 25 banks terminate correctly, reference existing VB/VH
file IDs and contain at most four sequence entries; the slot capacity is ten.

The STAG0000 popup now uses `GfxPart` directly; `Stg00PartScale` is removed.

## Task-list and ordering-table element types

`TaskList.entries` is an array of 100 `Actor *` values, matching creation,
lookup and removal. The count/padding and 0x1A0 layout are unchanged. The
task-API pass below also migrates stored slots; exhaustion remains unresolved.

`GpuOtBuf.entries` is an array of 0x100C unsigned link words. Draw/scan code
starts at that array's one-past pointer and steps within it, rather than casting
the next enclosing buffer to a different element type. The comparison against a
preceding GPU address uses integer address arithmetic, avoiding formation of a
before-array pointer at the first entry. Valid GPU links remain required.

`Actor_ProjectToScreen` copies its position into the matrix's actual translation
array with `memcpy`, replacing the unrelated `Vec3 *` view. The sub-entry getter
returns `void *`, with unsigned offset/address addition; caller casts and its
redundant STAG1100 declaration are removed.


## Pointer-based task slots

`Actor.children` at +0x34 is one generic allocation pointer. `Task_Create` and
`Task_Destroy` operate on `Actor **`; `Task_Run` and `Task_TryRun` return
`Actor *`. No slot is written through an integer pointer. Initialization arguments
still carry the original scalar-or-address `int` value.

Named battle/script/dungeon child fields and generic child arrays use Actor
pointers. Gaps in those slot layouts are reserved pointer slots. TextBoxKids's
first slot is named `fontTask`, matching the font loader's texture task. Original
allocation sizes and offsets are verified with MIPS-targeted assertions in
`.cache/task-api-layout/`, and every individual retail-image comparison passes.

## Model file and polygon headers

`ActorModel` remains 0x7C bytes. Its vertex and normal tables point to
`GfxVectorBank` headers (six bytes: count and two reserved halfwords), followed
by packed six-byte vectors. The common `GfxModelSection` header is four bytes;
its payload consists of 20-byte `ModelQuadGT4` or 16-byte `GfxModelTriGT3`
records. Both textured and wireframe renderers consume those same records.
Removed the separate padded wireframe types and fake one-element section tails.

`GfxModelFile` describes just the 12-byte prefix; three count-sized pointer
tables and the depth table follow it. The unknown first word is left unnamed.
`maxOpaqueTris` at ActorModel +0x28 is the largest fourth-section count, formerly
read through the end of the third section's fake triangle array. The four
sections are translucent quads, opaque quads, translucent triangles and opaque
triangles, as confirmed by the renderer's GPU command selection.

The retail-table audit covers 394 distinct model files including all 202 normal
Digimon, checks payload extents and vertex/colour indices, and finds no invalid
counts, indices or scratchpad bone depths. MIPS layout assertions are in
`.cache/model-banks-layout/` and audit results in `.cache/model-resource-audit.json`.

## Text handles, shop state and debug font

The STAG3500 string/colour setters now take `Stg35TextHandle *` and write
`Stg35TextObj.text`/`.color`. Their callers pass text handles directly. They
previously cast those handles to parts handles and accessed unrelated parts
fields at the same offsets. With that mistake removed, `Stg35PartsLayout`
contains two slide controllers directly; its colour/slide union was artificial.
The layouts remain 0x1C for a text object and 0x24 for a parts request.

Removed `Stg20MenuSub`, the padded view starting inside `Stg20_MenuState`.
The shop uses the actual `.sellMode` field and an ordinary pointer to `.result`.
The debug font's four rectangle fields are now one `RECT clutRect` at +0x8C0;
its unsigned coordinate encoding is preserved at CLUT construction. Tile sprites
use the existing `Sprt1CE9C` packet instead of a duplicate struct and cast.
MIPS-targeted layout checks are in `.cache/ui-handles-layout/`.

## Text positions and model-viewer cursors

`TextBox` now contains `TextPos pos` at +0x1C, replacing separate x/y fields
copied through an unrelated `S16Pair *`. The renderer copies the position
struct directly. Size remains 0x34. Narrow text-style/delay fields are assigned
with value conversions instead of byte/halfword pointer casts.

`Stg00DigiViewWork.cursors[2]` replaces the two selector fields. The selector
panel is initialized to zero and its navigation switches it only between zero
and one. Indexed operations therefore address these two cursors, not the panel
and page fields that follow them. Removed `Work65E24Slots`, the overlapping
four-word/byte view of the struct. The low-byte command argument is an explicit
`u_char` conversion of the selected cursor. Size remains 0x68.

The debug font's textured quad now uses `GfxPartOTag` directly; its separate
tag-word/byte union, duplicate ordering tag and unused sprite-tag type are gone.
MIPS layout assertions cover these changes in `.cache/text-position-layout/`.

## Direction deltas and packed shop positions

Dungeon direction offsets are now a flat `short[20]` table. Every consumer already
uses interleaved halfword indexing, including neighbors and the two wraparound
pairs. This represents those accesses directly and removes the repeated casts
from a struct array; the table is still exactly 40 bytes. Unlike the previously
tried field-based rewrite, this declaration preserves the retail instructions.
Normal octants 0..7 use pair octant+1; neighboring checks reach pairs 0..9.

The shop's six text positions use `Halves`, the packed position type passed to
`Text_OpenById`, instead of reinterpreting map-cell structs. The table remains
24 bytes. Layout checks are in `.cache/resource-names-layout/`.
