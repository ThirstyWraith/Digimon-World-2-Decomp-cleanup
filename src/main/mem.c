#include "common.h"
#include "main/game.h"
#include "main/mem.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"
#include "main/gamemode.h"
#include "main/topmenu.h"
#include "main/submenu.h"
#include "main/status.h"
#include "main/itemuse.h"
#include "main/itemmenu.h"
#include "main/digilist.h"
#include "main/digistatus.h"
#include "main/skilllist.h"
#include "main/spawnlist.h"
#include "main/winframe.h"
#include "main/sound.h"
#include "main/text.h"
#include "main/gpu.h"
#include "main/fade.h"
#include "main/ot.h"
#include "main/primbuf.h"
#include "main/texslot.h"
#include "main/parts.h"
#include "main/digibase.h"
#include "main/gamedata.h"
#include "main/flagtable.h"
#include "main/digidata.h"
#include "main/shadow.h"
#include "main/skill.h"
#include "main/anim.h"
#include "main/model.h"
#include "main/12550.h"
#include "main/flags.h"
#include "main/savedata.h"

/* Small data. Retail reaches Mem_Heap fields with %gp_rel, so they are defined
 * here; Digi_StateSortRank is the first .sdata word of the old 13584 unit (12654 reads it with
 * %hi/%lo). */
DigiSortRank Digi_StateSortRank[1] = { { 0, 5, 4, 1, 2, 3 } };
/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
MemHeap Mem_Heap;

void Mem_Free(void *arg0) {
    MemBlock *n = (MemBlock *)((u8 *)arg0 - 0xC);
    MemBlock *m = n->prev;
    MemBlock *nx = n->next;
    n->tag = 0;
    if (nx->tag == 0) {
        n->next = nx->next;
        nx->next->prev = n;
    }
    if (m->tag == 0) {
        m->next = n->next;
        n->next->prev = m;
    }
}

void Mem_FreeTag(s32 tag) {
    MemBlock *b = Mem_Heap.head;

        while (b->tag != 1) {
            if (b->tag == tag) {
                Mem_Free((void *)(b + 1));
            }
            b = b->next;
        } 
}

void Mem_InitHeap(MemBlock *heap, s32 size) {
    MemBlock *end;

    Mem_Heap.size = size;
    Mem_Heap.head = heap;
    end = (MemBlock *)((u8 *)heap + size) - 1;
    heap->prev = NULL;
    heap->next = end;
    heap->tag = 0;
    end->prev = heap;
    end->next = NULL;
    end->tag = 1;
}

void *Mem_TryAlloc(s32 arg0, s32 tag) {
    u32 size = (((u32)arg0 + 3) >> 2) << 2;
    MemBlock *b = Mem_Heap.head;
    MemBlock *n;
    u32 avail;
    u32 lim = size + 0x14;

    while (b->tag != 1) {
        if (b->tag == 0) {
            avail = (u32)b->next - (u32)b - 0xC;
            if (avail >= size) {
                if (lim < avail) {
                    n = (MemBlock *)((u8 *)b + size + 0xC);
                    n->prev = b;
                    n->next = b->next;
                    n->tag = 0;
                    b->next->prev = n;
                    b->next = n;
                }
                b->tag = tag;
                return b + 1;
            }
        }
        b = b->next;
    }
    return 0;
}

void *Mem_Alloc(s32 arg0, s32 arg1) {
    void *r;
    while ((r = Mem_TryAlloc(arg0, arg1)) == 0) {
        Cd_EvictLruFile();
    }
    return r;
}

void Mem_Zero(void *a0, s32 a1) {
    s32 i;
    if (a1 & 3) {
        u8 *b = (u8 *)a0;
        for (i = 0; i < a1; i++) b[i] = 0;
    } else {
        s32 *w = (s32 *)a0;
        a1 >>= 2;
        for (i = 0; i < a1; i++) *w++ = 0;
    }
}

void Mem_SumSizesByTag(s32 *tbl) {
    MemBlock *b = Mem_Heap.head;

    while (b->tag != 1) {
        tbl[b->tag] += (u32)b->next - (u32)b;
        b = b->next;
    }
}

u32 Mem_GetLargestFree(void) {
    MemBlock *b = Mem_Heap.head;
    u32 best = 0;
    u32 sz;

    while (b->tag != 1) {
        if (b->tag == 0) {
            sz = (u32)b->next - (u32)b;
            if (best < sz) {
                best = sz;
            }
        }
        b = b->next;
    }
    return best;
}
