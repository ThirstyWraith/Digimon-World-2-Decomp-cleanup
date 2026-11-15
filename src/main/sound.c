#include "common.h"
#include "main/mem.h"
#include "main/game.h"
#include "main/sound.h"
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

/* Small data this file defines (.sdata, .sbss). Retail reaches it with %gp_rel here. */
int Snd_CurrentId = -1;
/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
int Snd_SavedId;

/* Sound-bank arrays: VB file, VH file, then the SEQ/SEP entries, 0-ended. Each entry
 * is (resource file id << 16) | sub-entry index. */
u_int Snd_BankComm00[] = { 0x00E50000, 0x00E60000, 0x00E60001, 0x00E60002, 0x00E60003, 0x00E60004, 0x00000000 };
u_int Snd_BankMap001[] = { 0x07BE0000, 0x07BF0000, 0x07BF0001, 0x00000000 };
u_int Snd_BankMap002[] = { 0x07C00000, 0x07C10000, 0x07C10001, 0x00000000 };
u_int Snd_BankMap003[] = { 0x07C20000, 0x07C30000, 0x07C30001, 0x00000000 };
u_int Snd_BankMap004[] = { 0x07C40000, 0x07C50000, 0x07C50001, 0x00000000 };
u_int Snd_BankMap005[] = { 0x07C60000, 0x07C70000, 0x07C70001, 0x00000000 };
u_int Snd_BankMap006[] = { 0x07C80000, 0x07C90000, 0x07C90001, 0x00000000 };
u_int Snd_BankMap007[] = { 0x07CA0000, 0x07CB0000, 0x07CB0001, 0x00000000 };
u_int Snd_BankMap008[] = { 0x07CC0000, 0x07CD0000, 0x07CD0001, 0x00000000 };
u_int Snd_BankMap009[] = { 0x07CE0000, 0x07CF0000, 0x07CF0001, 0x00000000 };
u_int Snd_BankMap010[] = { 0x07D00000, 0x07D10000, 0x07D10001, 0x00000000 };
u_int Snd_BankMap011[] = { 0x07D20000, 0x07D30000, 0x07D30001, 0x00000000 };
u_int Snd_BankMap012[] = { 0x0D180000, 0x0D190000, 0x0D190001, 0x00000000 };
u_int Snd_BankSave00[] = { 0x0E330000, 0x0E350000, 0x0E350001, 0x00000000 };
u_int Snd_BankShop00[] = { 0x0D1C0000, 0x0D1D0000, 0x0D1D0001, 0x00000000 };
u_int Snd_BankBoss00[] = { 0x00E30000, 0x00E40000, 0x00E40001, 0x00000000 };
u_int Snd_BankBoss01[] = { 0x02670000, 0x02680000, 0x02680001, 0x00000000 };
u_int Snd_BankBoss02[] = { 0x02DD0000, 0x02DE0000, 0x02DE0001, 0x00000000 };
u_int Snd_BankBoss03[] = { 0x02DF0000, 0x02E00000, 0x02E00001, 0x00000000 };
u_int Snd_BankBoss04[] = { 0x02E90000, 0x02EA0000, 0x02EA0001, 0x00000000 };
u_int Snd_BankBoss05[] = { 0x02EB0000, 0x02EC0000, 0x02EC0001, 0x00000000 };
u_int Snd_BankBoss06[] = { 0x02ED0000, 0x02EE0000, 0x02EE0001, 0x00000000 };
u_int Snd_BankBoss07[] = { 0x02EF0000, 0x02F00000, 0x02F00001, 0x00000000 };
u_int Snd_BankVs2P00[] = { 0x0D4A0000, 0x0D4B0000, 0x0D4B0001, 0x00000000 };
u_int Snd_BankSeD00[] = { 0x07BD0000, 0x07BC0000, 0x07BC0001, 0x00000000 };
u_int *Snd_BankDescs[] = {
    0,
    Snd_BankComm00, Snd_BankMap001, Snd_BankMap002,
    Snd_BankMap003, Snd_BankMap004, Snd_BankMap005,
    Snd_BankMap006, Snd_BankMap007, Snd_BankMap008,
    Snd_BankMap009, Snd_BankMap010, Snd_BankMap011,
    Snd_BankMap012, Snd_BankSave00, Snd_BankShop00,
    Snd_BankBoss00, Snd_BankBoss01, Snd_BankBoss02,
    Snd_BankBoss03, Snd_BankBoss04, Snd_BankBoss05,
    Snd_BankBoss06, Snd_BankBoss07, Snd_BankVs2P00,
    Snd_BankSeD00,
};
int Snd_SlotBufSizes[3] = { 0x114D0, 0x13FE4, 0xBF44 };

void Snd_ServiceSlotLoads(void) {
    int i;
    SndSlot *e;
    u_int n;
    u_int k;
    int *src;
    int *dst;
    int p;
    int j;

    for (i = 0; i < 3; i++) {
        e = &Snd_Slots[i];
        switch (e->loadState) {
        case 0:
            break;
        case 1:
            if (e->contentId == 0) {
                e->loadState = 0;
                break;
            }
            e->vbFileId = Snd_BankDescs[e->contentId][0] >> 16;
            e->vhFileId = Snd_BankDescs[e->contentId][1] >> 16;
            Cd_QueueFile(e->vhFileId);
            e->loadState++;
            break;
        case 2:
            if (Cd_GetFileState(e->vhFileId) == 3) {
                src = (int *)Cd_GetFileSync(e->vhFileId);
                n = Snd_SlotBufSizes[i];
                dst = e->headerBuf;
                if ((u_int)src + n > 0x801FFFFF) {
                    n = 0x801FFFFC - (u_int)src;
                }
                n >>= 2;
                for (k = 0; k < n; k++) {
                    *dst++ = *src++;
                }
                e->loadState++;
            }
            break;
        case 3:
            Cd_QueueFile(e->vbFileId);
            e->loadState++;
            break;
        case 4:
            e->vabId = SsVabOpenHead(Mem_GetOffsetEntry(Snd_BankDescs[e->contentId][1], e->headerBuf), i);
            e->loadState++;
            break;
        case 5:
            if (Cd_GetFileState(e->vbFileId) == 3) {
                Cd_LockFile(e->vbFileId);
                e->vabId = SsVabTransBody((int)Cd_GetFileEntry(Snd_BankDescs[e->contentId][0]), e->vabId);
                e->loadState++;
            }
            break;
        case 6:
            e->sepCount = 0;
            e->loadState++;
        case 7:
            j = e->sepCount;
            p = Snd_BankDescs[e->contentId][j + 2];
            if (p != 0) {
                e->sepIds[j] = SsSepOpen(Mem_GetOffsetEntry(p, e->headerBuf), e->vabId, 0x10);
                e->sepCount++;
            } else {
                e->loadState++;
            }
            break;
        default:
            if (SsVabTransCompleted(0)) {
                Cd_UnlockFile(e->vbFileId);
                e->loadState = 0;
            }
            break;
        }
    }
}

int Snd_AnySlotLoading(void) {
    int found = 0;
    int i = 0;
    SndSlot *p = Snd_Slots;
    for (; i < 3; i++, p++) {
        if (p->loadState != 0) found = 1;
        if (found) break;
    }
    return found;
}

void Snd_StopAll(void) {
    SndSlot *p;
    int i;
    int j;
    int k;

    for (i = 0; i < 3; i++) {
        p = &Snd_Slots[i];
        if (p->vabId != -1) {
            for (j = 0; j < p->sepCount; j++) {
                for (k = 0; k < 0x10; k++) {
                    SsSepStop(p->sepIds[j], k);
                }
            }
        }
    }
    SsUtAllKeyOff(0);
    Snd_CurrentId = -1;
}

void Snd_StopById(int id) {
    int i;
    int j;
    int k;

    if (id != -1) {
        i = id >> 8;
        j = (id >> 4) & 0xF;
        k = id & 0xF;
        if (Snd_Slots[i].loadState == 0) {
            SsSepStop(Snd_Slots[i].sepIds[j], k);
        }
        if (Snd_CurrentId == id) {
            Snd_CurrentId = -1;
        }
    }
}

void Snd_UnloadSlot(int idx) {
    int i;
    int k;

    if (Snd_Slots[idx].vabId == -1) {
        return;
    }
    for (i = 0; i < Snd_Slots[idx].sepCount; i++) {
        for (k = 0; k < 0x10; k++) {
            SsSepStop(Snd_Slots[idx].sepIds[i], k);
        }
        SsSepClose(Snd_Slots[idx].sepIds[i]);
    }
    SsVabClose(Snd_Slots[idx].vabId);
    Snd_Slots[idx].loadState = 0;
    Snd_Slots[idx].contentId = -1;
    Snd_Slots[idx].sepCount = 0;
    Snd_Slots[idx].vabId = -1;
}

void Snd_SetSlotContent(int idx, int v) {
    if (Snd_Slots[idx].contentId != v) {
        Snd_UnloadSlot(idx);
        Snd_Slots[idx].loadState = 1;
        Snd_Slots[idx].contentId = v;
        if (Snd_CurrentId != -1 && idx == ((Snd_CurrentId & 0xF00) >> 8)) {
            Snd_StopById(Snd_CurrentId);
        }
    }
}

void Snd_PlayById(int id, int set) {
    int k;
    int i;
    int j;
    if (Snd_CurrentId != id) {
        if (set != 0 && Snd_CurrentId != -1) {
            Snd_StopById(Snd_CurrentId);
        }
        i = id >> 8;
        j = (id >> 4) & 0xF;
        k = id & 0xF;
        SsSepStop(Snd_Slots[i].sepIds[j], k);
        SsSepSetVol(Snd_Slots[i].sepIds[j], k, 0x7F, 0x7F);
        SsSepPlay(Snd_Slots[i].sepIds[j], k, 1, 1);
        if (set != 0) {
            Snd_CurrentId = id;
        }
    }
} /* libsnd sequence table: SS_SEQ_TABSIZ * 6 seqs * 16 */

extern void SsSetTableSize(void *, short, short);
extern void SsSetTickMode(int);
extern void SsStart2();
extern void SsSetMVol(short, short);
extern void SsSetSerialAttr(signed char, signed char, signed char);
extern void SsSetSerialVol(signed char, short, short);
extern short SsUtSetReverbType(short);
extern void SsUtSetReverbDepth(short, short);
extern void SsUtReverbOn();
extern void Snd_SetSlotContent(int, int);
extern void Cd_ServiceQueue();

void Snd_Init(void) {
    u_char *v0;
    int i;
    SndSlot *e;

    SsSetTableSize(Snd_SeqAttrTable, 6, 0x10);
    SsSetTickMode(0x1000);
    SsStart2();
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    SsUtSetReverbType(3);
    SsUtSetReverbDepth(0, 0);
    SsUtReverbOn();

    v0 = Mem_Alloc(Snd_SlotBufSizes[0] + Snd_SlotBufSizes[1] + Snd_SlotBufSizes[2], 4);
    e = Snd_Slots;
    e[0].headerBuf = (int *)v0;
    v0 += Snd_SlotBufSizes[0];
    e[1].headerBuf = (int *)v0;
    v0 += Snd_SlotBufSizes[1];
    e[2].headerBuf = (int *)v0;
    for (i = 0; i < 3; i++) {
        e[i].loadState = 0;
        e[i].contentId = -1;
        e[i].sepCount = 0;
        e[i].vabId = -1;
    }

    Snd_SetSlotContent(0, 1);
    do {
        Snd_ServiceSlotLoads();
        Cd_ServiceQueue();
    } while (Snd_Slots[0].loadState != 0);

    Snd_SetSlotContent(1, 0xE);
    do {
        Snd_ServiceSlotLoads();
        Cd_ServiceQueue();
    } while (Snd_Slots[1].loadState != 0);
}

void Snd_SaveCurrentId(void) {
    Snd_SavedId = Snd_CurrentId;
}

void Snd_RestoreSavedId(void) {
    Snd_PlayById(Snd_SavedId, 1);
}
