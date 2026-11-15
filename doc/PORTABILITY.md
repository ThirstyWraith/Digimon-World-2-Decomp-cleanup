# Compiler portability audit

The repository-wide sweep covered all 165 C files with a MIPS-targeted Clang
front-end check and attempted static analysis. This is an audit of the existing
matching source, not a runnable modern build or proof of runtime safety.

## Matching fixes

- Removed all remaining `TaskInitFn` / `TaskFn` descriptor casts. Callbacks now
  accept the task system's actual parameters, including empty callbacks. Concrete
  initialization arguments are decoded locally; narrow scalar arguments retain
  their original conversion.
- `Cd_LockFile` and `Cd_UnlockFile` pass their file ID to `Cd_FindCachedFile`.
- The two item-header queries take an explicit item ID and pass it to
  `Item_FindById`; `Item_GetUseKind` forwards its ID. These previously relied on
  the argument register surviving an undeclared call.
- Shop selling accesses `Save_GameState.bagItems` directly instead of forming
  `&Save_GameState.slotItems[29]` outside the 19-element equipment array.
- Source definitions see their own exported prototypes. This resolves implicit
  return-type conflicts in task allocation, RNG, wire rendering and list drawing.
  Shared table-lookup declarations have complete parameter lists.
- Dungeon-entry initialization has a prototype accepting the existing work
  argument; the unused argument is retained to preserve the original call.

No vendored-tool changes, compiler-flag exceptions, new build dependencies or
production audit scripts were added.

## Findings still requiring decisions

### Next passes, in priority order

1. **Function contracts.** Resolve the dungeon entity update return values and
   remaining incompatible function cast. Reconcile declarations across main and
   overlays, including `Digi_GetDnaGroup`; remove implicit declarations and
   obsolete parameter lists using the actual definitions and callers as evidence.
2. **Pointer APIs and ownership.** Trace allocator, CD-cache and task interfaces
   through their callers. Replace integer-carried addresses with appropriate
   pointers, retaining integers for actual IDs and encoded values. Establish who
   owns and frees each allocation before changing lifetime behavior.
3. **Structs and array bounds.** Reconcile the remaining walker and menu views,
   GPU primitive accesses and resource views. Fix flattened subarray accesses
   such as the menu grid coordinates. Derive layouts from accesses, allocation
   sizes and retail assembly; do not add padding-only views or aliases to force
   a match.
4. **Failure paths.** Verify the findings below against callers and game data:
   cache/task exhaustion, absent tasks/spawn points, division by zero and fixed
   list capacities. Separate matching source corrections from behavioral fixes
   that require a deliberate policy and may change retail machine code.
5. **Modern runtime validation.** Establish a compiler-safe scratchpad-stack
   call boundary and measure stack use. Build, link and run with GCC 16.2, then
   exercise battle, field, menus and resource-pressure paths. Assembly generation
   and retail hash matches alone do not establish modern runtime safety.
6. **Headers and build process.** Give shared interfaces authoritative headers
   and remove duplicate declarations and unnecessary includes. Then introduce
   genuine incremental dependencies with Make or Ninja (choice still open),
   preserving matching flags and extraction/link behavior. Keep native Windows
   10/11 setup and a small dependency set as requirements.

Start the next implementation pass with items 1 and 2 and the struct corrections
they require. Keep changes small and verify the affected code with GCC 16.2 and
the original compiler; verify all eight retail hashes for matching cleanup and
regenerate Splat outputs when layout/configuration changes require it. Preserve
the vendored tools and the chosen Spyro section filter. Do not introduce
modern-compiler conditionals, warning suppression to hide findings, or mandatory
audit steps in the production build.

| Area | Finding |
|---|---|
| STAG3000 escape | Analyzer reports possible division by zero for living-party counts. Other arithmetic assumptions are listed in [STAG3000.md](STAG3000.md). |
| STAG3500 HUD | `Stg35_HudGetGaugeStatus` can dereference `e->work` after `Task_FindFirst` returns NULL. Whether that task can be absent at each caller needs verification. |
| Dungeon spawn points | `Stg40_PickRandomPoint` returns -1 if no matching point exists; `Stg40_PickSpawnPoints` indexes the start-point buffer without checking. Valid map-data guarantees need verification. |
| Parts digit formatting | `Gfx_SetPartsNumber` can read beyond the digits it initialized when the number of selected parts exceeds `n`; `n` also needs a proven 1..8 range. |
| Dungeon entity dispatch | Five update functions declare non-void results without returning them; their dispatcher forwards those results and casts a void gate callback to a returning function. The result contract needs correction. |
| Shared interfaces | Pointer/integer address conventions, incompatible pointer views, undeclared functions and old SDK/library declarations still prevent a clean modern front-end pass. |
| Resource/task capacity | Cache slots, task slots and fixed-size resource lists still need explicit exhaustion behavior. |

These are source/analyzer findings, not claims that every path occurs in retail
play. Adding a missing-data default, returning an invented value, or silently
skipping an operation would need a deliberate behavior policy.

## Coverage and reproduction

At the end of the Clang-based pass, 31 of 165 files were rejected. Static analysis
completed for 134; diagnostics in rejected translation units are incomplete. Warnings were not
suppressed to claim a clean result. Legacy SDK declarations and signed text
buffers account for many repeated diagnostics.

Representative commands (run per C file from the repository root):

```sh
clang --target=mipsel-none-elf -std=gnu89 -funsigned-char \
  -DM2CTX -D_LANGUAGE_C -DVER_USA -Iinclude \
  -Wall -Wextra -Wcast-function-type -fsyntax-only src/main/cd.c

clang --target=mipsel-none-elf -std=gnu89 -funsigned-char \
  -DM2CTX -D_LANGUAGE_C -DVER_USA -Iinclude \
  --analyze -Xanalyzer -analyzer-output=text src/stag3500/hud.c
```

`M2CTX` omits assembly/blob inclusion. These checks do not validate native
assembly, scratchpad-stack usage, linking or execution with a modern compiler.
Raw sweep results live in ignored `.cache/repo-audit/`. No checker is a build step.

Validation: 120 affected source files passed individual complete-image
comparisons. The combined build and all eight Splat-regenerated images pass
the retail hashes, with unchanged linker layouts. Logs:
`.cache/repo-cleanup-build.log`, `.cache/repo-cleanup-regeneration.log`.

The later layout pass removes contradictory Digimon-list views and fixes the
floor template capacity (27 declared versus 66 required). See
[STRUCT_LAYOUT.md](STRUCT_LAYOUT.md). All changes use the original compile path;
no modern-compiler conditionals were introduced.

The texture/automap pass removes integer-carried texture-slot pointers and
separate padded views of shared records (see [STRUCT_LAYOUT.md](STRUCT_LAYOUT.md)).
The subsequent pass reconciles `Actor_InitTransform`, `RotMatrixYXZ` and
`GsSetRefView2` across overlays. The GCC 16.2 pass below also reconciles `Digi_GetType` and
`Flag_GetEntryPosList`. The subsequent pointer-contract pass reconciles
`Digi_GetDnaGroup`; other interfaces remain incomplete.

## Follow-up compiler pass

- GTE macros that load from C memory now declare a `memory` clobber. `volatile`
  assembly alone did not describe their pointed-to reads to the optimizer.
- `Cd_GetFilePos` explicitly forwards its output buffer to `CdIntToPos`; it no
  longer relies on the incoming argument register surviving an implicit call.
  CD control parameters consistently use byte pointers, and `CdIntToPos` has a
  consistent pointer result declaration.
- Automap room masks use unsigned shifts, including bit 31. Walker facing shifts
  use unsigned arithmetic before masking. Item-menu halfword sign extension uses
  an unsigned left shift before the signed right shift. These retain retail code
  while removing signed-left-shift UB.
- `Actor_RefreshTransform` accepts an `Actor *`. `Actor_InitTransform` accepts the
  full facing word consistently and stores the low halfword; two callers retain
  their existing unsigned-halfword conversion explicitly.
- Shared camera, matrix, colour, controller and sound records replace duplicate
  views. See [STRUCT_LAYOUT.md](STRUCT_LAYOUT.md).

All 165 translation units pass individual complete-image comparisons. The
combined build and all eight Splat-regenerated images pass their retail hashes.
Logs: `.cache/compiler-pass-build.log`, `.cache/compiler-pass-regeneration.log`.
The new front-end/static-analysis results are in `.cache/compiler-pass-audit/`;
31 files were blocked by C errors in that Clang run; those counts do not describe
the subsequent GCC run below.
The parts-digit warning did not recur in this run, but its range assumptions have
not been proved and remain listed above.

Build cleanup preserves every per-file compiler/assembler flag selection. The
build now fails for missing overlay linker scripts, failed symbol extraction,
and missing/truncated/out-of-range padding patches instead of silently accepting
incomplete results. Scratch failure tests check that rejected patches leave the
output image unchanged. The build still recompiles everything; neither Make nor
Ninja has been introduced.

## GCC 16.2 pass

Checked with the installed `mipsel-none-elf-gcc (GCC) 16.2.0` at
`~/.local/opt/ps1-gcc-16.2/bin/`. All 165 files generate assembly before and after
this pass. This differs from the Clang rejection count above: compiler acceptance
and diagnostic policies differ. No runnable modern build is claimed.

The scan uses `-S -O2 -std=gnu89 -march=r3000 -mabi=32 -msoft-float
-mno-abicalls -fno-pic -G0 -ffreestanding -funsigned-char`, with `M2CTX`, the USA
include paths, `-Wall -Wextra -Warray-bounds=2 -Wstrict-aliasing=2
-Wcast-function-type -Wshift-overflow=2`. `M2CTX` omits SDK assembly/blob inclusion;
GTE and task-stack inline assembly remains present. Strict aliasing is enabled.

| GCC diagnostic occurrences | Before | After |
|---|---:|---:|
| Function-pointer casts | 10 | 1 |
| Strict aliasing | 121 | 94 |
| Array bounds | 2 | 0 |
| Pointer/integer conversions | 41 | 33 |

These are warning occurrences, not counts of proven bugs or safe files.
The remaining function cast and five missing returns belong to the unresolved
dungeon entity dispatcher described above.

Matching fixes:

- `Digi_GetType`, `Beetle_GetDigiCapacity` and `Stg40_ListPartyDigi` expose
  consistent integer results. Their underlying narrow data loads remain intact.
  Callers no longer cast these functions to incompatible pointer types.
- `MemCardInit` declares its existing startup argument; `CdControl` is called
  directly with its pointer parameters. Menu cursor APIs accept `short *` instead
  of addresses carried as integers or a casted function call.
- Text descriptors and cursor copies use shared types and `memcpy` where needed.
- The lab-skill coordinate table is one 14-entry array. The old access to entries
  8–11 of a four-entry array actually reached the following text-position table.
  The corrected declaration names the entire table and preserves those bytes.

Raw commands, GCC diagnostics and generated assembly are in ignored
`.cache/gcc162-before/` and `.cache/gcc162-after/`. Original-compiler validation:
`.cache/gcc162-pass-matching.log`, `.cache/gcc162-pass-build.log`, and
`.cache/gcc162-pass-regeneration.log`. All 165 individual image comparisons and
all eight final retail hashes pass, including after Splat regeneration.

## Allocator and CD pointer contracts

- `Mem_TryAlloc` and `Mem_Alloc` return `void *`. Their callers include `mem.h`
  directly; unrelated menu/overlay headers and local declarations no longer
  redeclare them. `mem.h` includes the shared types without all game globals.
- Task allocation retains pointers for its private data and child-slot buffer.
  Dungeon flood-fill and hazard scratch buffers use their actual element types.
- CD cache data, the advancing transport destination and its retry buffer are
  pointers. `Cd_ReadFileAsync` accepts a buffer pointer and `Cd_GetFileSync`
  returns one. Ownership, cache eviction and retry behavior are unchanged.
- `Cd_GetFileEntry` returns an untyped resource pointer; the misleading `EntA0`
  view is removed. Model-list callers use `DigiData`, parts callers use `GfxPart`,
  and the TIM mode query reads its flags word. See [STRUCT_LAYOUT.md](STRUCT_LAYOUT.md).
- Allocator rounding adds in unsigned arithmetic before shifting. Heap address
  differences use unsigned arithmetic rather than signed subtraction.
- `Digi_GetDnaGroup` consistently returns `int`, retaining its byte load.

The migration is deliberately incomplete: `Cd_GetFileOrNull` and several text
helpers still carry integer addresses. Task handles are migrated in the later
task-API pass below. `Cd_GetFileOrNull`
explicitly converts the pointer returned by `Cd_GetFileSync` at that remaining
32-bit API boundary. Allocation-size validation and exhaustion behavior are
still unresolved; these type corrections do not make arbitrary requests safe.

A scratch experiment converted the dungeon fixture dispatcher and its five
non-returning handlers to `void`. Its sole caller ignores the result, but the
change removes retail return-value instructions and changes STAG4000's output.
It was not applied. Do not preserve the hash with invented return values or
volatile dummy reads; this needs a decision about nonmatching behavioral fixes.

GCC 16.2 generates assembly for all 165 files. Compared with the preceding pass,
incompatible-pointer warnings fall from 31 to 20, pointer/integer conversions
from 33 to 30, and implicit declarations from 100 to 98. Strict-aliasing warnings
remain at 94. These are diagnostic counts, not a runtime-safety verdict.

Validation artifacts in ignored `.cache/`: `pointer-contract-matching.log`,
`pointer-contract-build.log`, `pointer-contract-regeneration.log`,
`pointer-contract-layout.log`, and `gcc162-pointer-contract/`. All 165 individual
image comparisons and eight final retail hashes pass, including regenerated
Splat linkers. No modern executable was linked or run.

## Experimental modern disc build

`tools/build_modern_disc.sh` now provides an isolated GCC 16.2 `-Os` build and
disc rebuild (usage in README.md). The EXE and all seven overlays compile and
link; the finished BIN passes LBA/sector-table and executable-byte checks.
This is not a gameplay validation. It uses `-fno-strict-aliasing`, `-fwrapv` and
the existing `NON_MATCHING` regular-stack path while the hazards above remain.
The matching build still passes all eight retail hashes. Continue the cleanup
agenda above; successful linking does not settle the remaining contracts or UB.

## Movie interrupt polling and callback contracts

The modern intro-movie slowdown exposed a missing `volatile` on
`StrDecEnv.isdone`, which the MDEC output interrupt updates. GCC 16.2 `-Os`
loaded it once before `Stg10_StrSync`'s wait loop; subsequent iterations only
polled the timeout counter. That forced the 0x800000-iteration timeout even
when decoding had completed. The field is now volatile and the wait loop
reloads it each iteration. An initial completion snapshot preserves the
original compiler's instruction scheduling and retail bytes. The timeout,
movie data and emulator speed settings are unchanged.

Movie/MDEC callbacks now explicitly take no arguments. The ring-buffer API
accepts its actual pointer, and the VLC-table builder accepts an untyped output
buffer before writing bytes. CD ready/sync callbacks declare both arguments
passed by the SDK assembly (event value and result-buffer pointer); callback
registration and saved callbacks use function-pointer types instead of integers.
The event remains an `int`, matching the existing handlers and the SDK assembly's
zero-extended byte in the argument register.

Validation: all 165 individual retail-image comparisons and all eight final
retail hashes pass. GCC 16.2 compiles all 165 files. The rebuilt modern disc
passes all 3675 LBA/sector-count checks and all eight image checks. Its assembly reloads the completion
flag inside the loop. Artifacts are in `.cache/async-contract-*.log` and
`.cache/gcc162-async-contract/`. The user subsequently confirmed smooth movie
playback in DuckStation. This fixes the observed movie regression; it does not establish that all modern-build
runtime hazards have been removed.


## Interrupt state and status-menu bounds

- `Sys_FlipPending` is volatile at its declaration and definition. Main requests
  the flip and the VBlank handler clears it; the wait loop no longer needs a
  cast to a volatile pointer. Duplicate declarations were removed.
- `VSyncCallback` now declares the callback parameter and previous-callback
  return type. `Sys_Main` passes the handler directly. SDK assembly routes it
  through the callback table, without integer conversion.
- The status menu owns one 26-element text-handle array. Its former seven-entry
  label array was indexed through element 15 into three adjacent artificial
  structs. Initialization and cleanup also walked all 26 handles through a
  pointer to the enclosing struct. All these operations now address the actual
  array; offsets, task allocation and retail instructions are unchanged.
- Main menu callers include the existing headers that own the functions they
  call, eliminating 32 implicit-declaration diagnostics. The task runner includes
  its task API; its subsequent pointer migration is described below.

Interrupt audit findings still open:

- CD ready/sync interrupts mutate `Cd_ReadState`; in particular `state` is
  polled by foreground code. Qualifying it volatile changes original-compiler
  output. Current GCC 16.2 `-Os` emits an external `Cd_PollRead` call in the
  waiting loop, but that is not a general guarantee under inlining or LTO.
- Controller receive buffers are written by SDK interrupt code. A candidate
  using `const volatile` read views changed the original compiler's byte-load
  combination and instruction scheduling (19 image bytes); it was not applied.
  Foreground reads currently cross SDK calls each frame. The unresolved access
  contract should be addressed before enabling LTO or claiming general safety.
- XA tasks poll SDK CD status functions; they do not have an interrupt-written
  C completion flag of their own. Sound slot load-state transitions occur in
  the service routine called by the waiting loop. These are not reasons to
  qualify every task or sound struct volatile.

All 165 individual retail-image comparisons and eight final retail hashes
pass. The modern disc passes all 3675 LBA/sector-count checks and eight image
checks. GCC 16.2 compiles all 165 files; implicit declarations fall from 98 to 66
and incompatible-pointer
warnings from 19 to 17. These remain diagnostic counts, not safety guarantees.
Validation artifacts: `.cache/interrupt-state-matching.log`,
`.cache/interrupt-state-build.log`, `.cache/interrupt-state-gcc.log`, and
`.cache/interrupt-state-disc.log`.

## Menu array and grid interface pass

Corrected contiguous handle arrays in the skill list, submenu, Digimon-status,
top, item and item-use menus. Text helpers no longer walk adjacent scalar fields
or padding through an undersized array. See [STRUCT_LAYOUT.md](STRUCT_LAYOUT.md#menu-handle-arrays-and-grid-layouts).

The grid-position helper and all ten callers now use signed-halfword cursor
coordinates and `MenuGridLayout` directly. This removes cursor pointer casts,
indexing across layout subarrays, a layout write over padding, and three unions
that provided alternative views of the same layout. STAG3500 text cleanup
passes its actual handle field.

All eight final retail hashes pass. GCC 16.2 compiles all 165 files;
incompatible-pointer warnings fall from 17 to 3 and strict-aliasing warnings
from 94 to 84. The rebuilt modern disc passes all 3675 LBA/sector-count checks
and eight image checks. Menu gameplay has not been retested in this pass.

Validation artifacts: `.cache/menu-arrays-matching.log`,
`.cache/menu-arrays-build.log`, `.cache/menu-arrays-gcc.log`, and
`.cache/menu-arrays-disc.log`. Remaining text argument arrays and integer-carried
resource/task pointers still require work; this pass does not fix those contracts.

## Graphics buffer and pointer pass

SDK assembly establishes the required sizes: `ApplyMatrixSV` reads eight input
bytes and writes six output bytes; `RotTransPers` reads eight input bytes. The
C declarations supplied four output bytes and six input bytes respectively.
Those buffers now use the existing eight-byte vector type, with matching SDK
prototypes. Original stack layout/instructions remain unchanged; this corrects
what C and a modern compiler can assume about the objects.

The item cursor uses its actual pair type, removing three struct-punning reads.
Duplicate vector/screen types and two repeated GTE includes were removed. Two
signed shifts in dungeon world-coordinate conversion now shift unsigned bit
patterns and convert back before signed division, preserving MIPS arithmetic
without shifting negative signed operands.

The earlier `memcpy` experiment for the parts-rotation cache did not match and
was not applied. The shared rotation representation below now replaces its
cast-based access while preserving the original instructions.

All 165 individual image comparisons and eight final retail hashes pass. The
modern disc passes all 3675 LBA/sector-count checks and eight image checks.
GCC 16.2 compiles all 165 files; incompatible-pointer diagnostics fall from three
to one and strict-aliasing
warnings from 84 to 81. Artifacts: `.cache/graphics-types-matching.log`,
`.cache/graphics-types-build.log`, `.cache/graphics-types-gcc.log`, and
`.cache/graphics-types-disc.log`. These diagnostics are not proof of safety;
rendering has not been retested in-game during this pass.


## Rotation-cache representation

`GfxPart` and `GfxPartRotCache` now own the same `GfxPartRotation` type. It is
an explicit union of the four-halfword rotation value (XYZ plus resource padding)
and its first packed XY word. Comparison reads the union's XY member; copying
uses an ordinary assignment of the rotation value. `RotMatrixYXZ` receives the
actual halfword array. The artificial `Agg1D6B4` type and both incompatible
pointer casts are removed; no attributes, compiler exceptions or assembly were
added. Resource size (0x28), rotation offset (0x20) and cache layout are unchanged.

STAG3000's item-menu rotation writer uses this type. The debug window task now
uses `GfxPart` directly instead of its duplicate partial `Stg00Part` view.
GCC 16.2 compiles all 165 files with strict-aliasing diagnostics enabled:
incompatible-pointer warnings are now zero, and strict-aliasing warnings fall
from 81 to 78. The remaining 78 belong to other accesses.

All eight retail hashes and all 165 individual image comparisons pass. Target
layout assertions also pass. The rebuilt modern disc passes all 3675
LBA/sector-count checks and eight image checks.

Validation artifacts: `.cache/rotation-cache-matching.log`,
`.cache/rotation-cache-build.log`, `.cache/rotation-cache-gcc.log` and
`.cache/rotation-cache-disc.log`. Rendering still needs runtime coverage.

## Text lists and sound-bank arrays

Menu text arguments now use actual pointer arrays, including a seven-element
Digimon-status list replacing adjacent scalar fields. `Text_PrintList` accepts
those pointers directly; it retains one explicit conversion at the older
integer-address text API. The sound-bank pointer table now refers to the actual
word arrays, eliminating the unrelated struct casts and one-element tail-array
indexing. A remaining partial sprite view is replaced by `GfxPart`.

A data audit found all 25 bank lists terminate and contain at most four sequences
versus ten available slots. VB/VH file IDs resolve in the extracted retail disc.
This validates those lists, not arbitrary or corrupted bank/slot indices.

New finding: `Snd_ServiceSlotLoads` copies the slot buffer capacity from the
loaded VH resource, clamping only against the end of physical RAM. It does not
clamp against the source allocation. For example Map001's VH is 24,520 bytes
(24,576 allocated), whereas slot 1 requests an 81,892-byte copy. Loading that
bank into that slot can read beyond the cached file. The type cleanup preserves
this existing behavior; fixing the length requires a separate behavior-changing
patch. Source/data evidence: `.cache/text-sound-bank-audit.json` and `sound.c`'s
load-state 2. Do not treat the physical-RAM clamp as an object-bound check.

All 165 individual image comparisons and eight final retail hashes pass. The
modern disc passes all 3675 LBA/sector-count checks and eight image checks.
GCC 16.2 compiles all 165 files; incompatible-pointer warnings remain zero and
strict-aliasing warnings fall from 78 to 52. Artifacts:
`.cache/text-sound-matching.log`, `.cache/text-sound-build.log`,
`.cache/text-sound-gcc.log` and `.cache/text-sound-disc.log`. Menu/sound behavior
has not been retested in-game during this pass.

## Task-list pointers and ordering-table bounds

The global task list stores `Actor *` entries directly. Ordering-table buffers
store unsigned GPU link words, and drawing/scanning uses their actual arrays.
The scan's preceding-address comparison no longer forms a pointer before the
array. `ClearOTagR`/`DrawOTag` declarations name the link-word pointer type.
Matrix translation copying uses `memcpy` instead of a `Vec3 *` cast over an
array. These changes preserve layouts and original instructions.

`Cd_GetFileEntrySubPtr` returns a pointer and uses unsigned address addition.
Its consumers no longer cast integer results to pointers. The declaration lives
in `topmenu.h`, alongside its existing implementation.

The subsequent task-API pass below migrates creation/destruction and stored
slots together. Model file offset/pointer tables and variable-length tails
remain open. Task exhaustion and corrupt
GPU-link handling have not changed. The sound over-read remains confirmed by
the source allocation/copy lengths; it is not resolved by a pointer-type change.

All 165 individual image comparisons and eight final retail hashes pass. The
modern disc passes all 3675 LBA/sector-count checks and eight image checks.
GCC 16.2 compiles all 165 files; strict-aliasing diagnostics fall from 52 to 48,
with zero incompatible-pointer
warnings. Artifacts: `.cache/task-ot-matching.log`, `.cache/task-ot-build.log`,
`.cache/task-ot-gcc.log` and `.cache/task-ot-disc.log`. No new runtime validation
was performed in this pass.


## Task API and child ownership

Task creation/destruction takes `Actor **`; execution returns `Actor *`. Stored
slots, local arrays, the main-loop handle and named battle/dungeon child slots
use those types throughout all overlays. The initialization argument remains
`int` because its existing contract mixes scalar arguments and encoded addresses.

`Actor.children` is one `void *` allocation pointer, like `Actor.work`, replacing
its integer/pointer union. Generic execution/freeing views it as `Actor **`;
tasks can give the slots names through child structs. Reserved child slots are
pointer fields, not byte padding. Text-box slot lookup retains its original
index/offset, now through the correctly typed generic allocation. No allocation,
freeing, cancellation or destructor behavior changed.

`main/task.h` owns the task declarations and depends only on the shared types.
The duplicate local and stage-wide prototypes, integer-store casts and redundant
actor casts were removed. Target layout assertions preserve Actor's 0x40 size,
children at +0x34, and the text/battle/dungeon child layouts.

All 165 individual image comparisons and eight final retail hashes pass. The
modern disc passes all 3675 LBA/sector-count checks and eight image checks.
GCC 16.2 compiles all 165 files; strict-aliasing diagnostics fall from 48 to 38
and pointer/integer conversions
from 30 to 25. Incompatible-pointer diagnostics remain zero. Artifacts:
`.cache/task-api-matching.log`, `.cache/task-api-build.log`,
`.cache/task-api-gcc.log`, `.cache/task-api-disc.log` and
`.cache/task-api-layout/`. Runtime task/cancellation paths still need modern-build
play testing. Task exhaustion, allocation failure and child-buffer ownership
when childCount is zero remain unresolved.

## Model resource headers and polygon records

The model loader now describes the actual on-disc headers, rather than indexing
one-element arrays beyond their declared bounds. `GfxModelFile` is a 12-byte
header followed by the relocation tables. `GfxVectorBank` is a six-byte
count/reserved header followed by six-byte vertices or normals. The projection
and lighting helpers accept that header type and walk the payload with a byte
cursor for the existing unaligned GTE loads. Offset relocation uses unsigned
32-bit address addition instead of signed pointer/address addition.

All four polygon sections use `GfxModelSection`, a four-byte count header.
Textured and wireframe drawing use the same actual 20-byte quad and 16-byte
triangle records; the separate padded wireframe views and generic word-array
records are removed. The previous triangle-tail indexing in `Gfx_AttachModel`
was accessing the following section's count. It is now an explicit header
lookup, and `ActorModel.field_28` is named `maxOpaqueTris`.

A host audit of all 394 distinct model files referenced by the 406-entry retail
MODELDAT table, including all 202 normal Digimon models, verifies:

- All vertex/normal bank counts are positive and their payloads fit the files.
- All four polygon sections fit, and all vertex/colour indices fit their banks.
- Bone depths are 0 through 7, within the scratchpad traversal's supported range.

This validates those extracted retail inputs; it does not add malformed-resource
handling or prove that every other resource supplied by a mod will be valid.
The binary loader still intentionally uses the PS1's 32-bit pointers and
in-place relocation. Allocation failures and changing an attached model to a
larger one remain separate concerns.

All 165 individual retail-image comparisons pass. GCC 16.2 compiles all 165
files; strict-aliasing diagnostics fall from 38 to 35, with zero
incompatible-pointer warnings. Layout assertions cover the model state, headers
and polygon records. Artifacts: `.cache/model-resource-audit.json`,
`.cache/model-banks-matching.log`, `.cache/model-banks-gcc.log` and
`.cache/model-banks-layout/`. All eight final retail hashes pass
(`.cache/model-banks-build.log`). The modern disc passes all 3675 LBA and
sector-count checks plus all eight image checks (`.cache/model-banks-disc.log`).
No new in-game validation was performed during this pass.

## Text/parts handle separation and image uploads

Corrected the STAG3500 text setters to operate on text handles and text fields,
removing parts-handle casts and the artificial parts colour/slide union. Removed
the shop state's overlapping `Stg20MenuSub` view. Debug font rectangles and tile
sprites now use their actual shared types (details in STRUCT_LAYOUT.md).

`main/gpu.h` owns the `LoadImage(const RECT *, const void *)` declaration.
The assembly wrapper checks/copies the rectangle and queues the pixel address;
it does not require callers to reinterpret their pixel/CLUT arrays as C `u_int`
objects. Its callers now pass pointers directly, preserving the existing DMA
addresses, buffer layouts and lifetimes. Old conflicting/unprototyped overlay
declarations are removed; the header depends on shared types rather than game.h.

All 165 individual retail-image comparisons pass. GCC 16.2 compiles all 165
files with zero incompatible-pointer warnings. Strict-aliasing warnings fall
from 35 to 23 and implicit declarations from 66 to 62. Scratch verification:
`.cache/ui-handles-matching.log`, `.cache/ui-handles-gcc.log` and
`.cache/ui-handles-layout/`.

The dungeon entity return-contract issue remains open: replacing the unused
returns/cast with void callbacks changes the retail binary. Direct typed accesses
to the direction records also change code generation. Neither trial was applied;
no volatile fields, extra dummy accesses or compiler conditionals were added to
force matching. The existing shop do/while(0) initializer was likewise retained
because removing it changes the old compiler's output.

The final full build passes all eight retail hashes (`.cache/ui-handles-build.log`).
The GCC 16.2 disc rebuild passes all 3675 LBA/sector-count checks and all eight
packed-image checks (`.cache/ui-handles-disc.log`). No new in-game validation was
performed during this pass.

## Text position copies and remaining menu interfaces

Replaced the text renderer's coordinate type-pun with a real position member and
struct assignment. Text style/delay truncation now uses value conversions; the
old halfword dereference of an `int` delay is removed. The debug model viewer
uses a real two-cursor array instead of an overlapping struct/word/byte view,
and the font uses the shared GPU link type (see STRUCT_LAYOUT.md).

`Math_RampToOne/Zero` now declare their unused first argument as `Actor *`,
matching every caller; removed the compensating integer casts in menu code.
The parameter is preserved for the existing ABI. Added the existing texture-slot
and walker headers at two callers that lacked declarations for pointer results.
Two unreferenced four-byte retail data fragments use explicit byte initializers
rather than string initializers that intentionally omitted the terminator.

All 165 individual retail-image comparisons pass. GCC 16.2 compiles all 165
files: strict-aliasing warnings fall from 23 to 20, pointer/integer conversion
warnings from 25 to 6, and implicit declarations from 62 to 60. Artifacts:
`.cache/text-position-matching.log`, `.cache/text-position-gcc.log` and
`.cache/text-position-layout/`.

Text-slot exhaustion and partially initialized `TextOpenArgs` remain unresolved:
several callers leave substitution arguments unset, but `Text_Open` copies all
four. The type cleanup does not initialize those fields or change exhaustion
behavior. These require a separate matching/behavior investigation.

The full build passes all eight retail hashes (`.cache/text-position-build.log`).
The modern disc passes all 3675 LBA/sector-count checks and all eight image checks
(`.cache/text-position-disc.log`). No new gameplay testing was performed.

## Direction indexing and shop positions

Removed the remaining direction-table struct casts by declaring the interleaved
halfwords actually indexed by the code. The duplicated endpoint pairs and all
indices are unchanged. Shop positions now use the text API's packed position
type directly, removing four unrelated-struct casts.

All 165 individual retail-image comparisons pass. GCC 16.2 compiles all 165
files; strict-aliasing warnings fall from 20 to 1. The remaining diagnostic is
the model viewer's position pointer passed to `Actor_InitTransform`; a clean
audit still requires examining that API and its array/struct callers together.
Warning counts do not establish absence of undefined behavior. Scratch results:
`.cache/resource-names-matching.log`, `.cache/resource-names-gcc.log` and
`.cache/resource-names-layout/`.

[FILE_IDS.md](FILE_IDS.md) proposes one explicit ID/name/path manifest, generated
C constants and a packed-entry helper. It uses the current verified retail-table
mapping and keeps LBAs specific to each disc layout. This is a design proposal;
no resource-ID generator or C migration has been added in this pass.

The full build passes all eight retail hashes (`.cache/resource-names-build.log`).
The modern disc passes all 3675 LBA/sector-count checks and all eight image checks
(`.cache/resource-names-disc.log`). No new gameplay testing was performed.

## Integer types

Game code uses `int`, `short`, `char` and the unsigned aliases `u_int`,
`u_short`, `u_char`. Signed byte data uses `signed char` because the build uses
`-funsigned-char`. STAG4000's shadow/grid screen-center temporaries and one
palette expression use `long` to preserve GCC 2.8.1 code generation; both
`int` and `long` are 32-bit on the PS1 target.
