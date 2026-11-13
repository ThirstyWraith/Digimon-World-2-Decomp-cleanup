# Brief glossary

Most descriptive C names in this decomp are names chosen during reverse
engineering, not recovered original developer names. A name describes our
current understanding; it does not establish that understanding as fact.

| Term | Meaning here |
|---|---|
| File ID | Numeric index into the game's LBA and sector-count tables. Independent of physical disc order. |
| Entry index | Index into an offset table inside one resource file. Different from a file ID. |
| Packed file/entry reference | One 32-bit number: upper 16 bits are the file ID; lower 16 bits are the entry index. |
| `CD_FILE_*` | Generated C constants naming file IDs. Added by this cleanup; no runtime filename lookup. |
| `CD_ENTRY(file, index)` | Macro constructing a packed reference: `(file << 16) \| index`, with unsigned casts. It does not load anything or check bounds. |
| Manifest | The ID/name/path list in `configs/USA/files.csv`, used to generate constants and rebuild disc tables. |
| LBA | Logical Block Address: a sector's numbered position on the disc. |
| Sector | One disc unit. Ordinary file data uses 2048 bytes per sector; a raw BIN stores 2352 bytes per sector. |
| Task | A running game-engine object, such as a menu, fighter, effect or loader. The engine calls its functions and retains its state between calls. This mechanism exists in retail; “task” is our name for it. It is not an OS thread. |
| `Actor` | Current C type name for a task instance. Despite the name, it need not be a character or have a model. |
| `TaskDesc` / descriptor | A task type's table of init/update/destroy/draw function pointers and buffer sizes. |
| Callback | A function called indirectly through a stored function pointer, e.g. a task's update function. |
| Work / `*Work` struct | A task's private persistent data, reached through `Actor.work`. “Work” is the decomp's naming convention, not a separate engine subsystem. |
| State machine | Code that records its current step, returns, and continues at that step on a later call. Common in tasks and loading. |
| Overlay / `STAG*.PRO` | A separately loaded code/data module. The STAG overlays share a RAM load area. STAG3000 contains battle code. |
| ActionLoad | Our name for the existing task that gathers and loads resources needed for a resolved battle action. |
| Animation bank | One of the animation resources selected through a Digimon's animation-ID array. The array index is not a file ID. |
| Heap | RAM managed by the game's dynamic allocator, `Mem_Alloc` / `Mem_Free`. |
| Allocation tag | A number attached to a heap allocation for grouping/accounting; not a file ID. |
| CD cache | Loaded resources retained in RAM, indexed by file ID. |
| BSS / SBSS | Storage for zero-initialized globals; SBSS is the small-data variant. This repo uses assembly-owned storage to preserve retail layout. |
| Matching build | A build whose executable/overlay bytes match the retail hashes, not merely one that compiles or runs. |

For example, `CD_ENTRY(CD_FILE_WAZADATA, 2)` produces `0x025B0002`.
Only passing that value to a function such as `Cd_GetFileEntry` performs access.
Both components must fit 16 bits, and the selected file/entry must exist.

`NAME_ENTRY_CHAR_TABLE` was a suggested name in conversation, not an existing
constant or established game term. The example meant entry 0xD4 in SYS_MESS,
used as the base for character-table selection in the name-entry screen.

Implementation references: [packed references](../src/main/cd.c),
[task creation/allocation](../src/main/task.c),
[task execution and descriptors](../src/main/156C.c),
[name-entry selection](../src/main/nameentry.c).
