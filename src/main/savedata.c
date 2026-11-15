#include "common.h"
#include "main/game.h"
#include "main/savedata.h"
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

/* Small data this unit defines (.sdata). Retail reaches it with %gp_rel here. */
GameState *Save_GameStatePtr = (GameState *)&Save_GameState;

/* Digimon a Digi-Beetle can carry, by its part 2 item id - 0x2F (Beetle_GetDigiCapacity). */
u_char Beetle_PartDigiCapacity[] = { 4, 5, 6, 7, 8, 12 };

void Save_ResetGameState(void) {
    Mem_Zero(Save_GameStatePtr, sizeof(GameState));
    Save_GameStatePtr->automapMode = 1;
    Save_ClearEventFlags();
    Save_GameState.playerName[0] = 0x8F;
    Save_GameState.playerName[1] = 0x95;
    Save_GameState.playerName[2] = 0xB7;
    Save_GameState.playerName[3] = 0xFF;
    Save_GameState.bits = 0x1F4;
    Save_GameState.beetleName[0] = 0x9E;
    Save_GameState.beetleName[1] = 0xD5;
    Save_GameState.beetleName[2] = 0x96;
    Save_GameState.beetleName[3] = 0xFF;
    Save_GameState.playTime = 0;
}

void Beetle_SetPart(int i, int v, int flag) {
    GameState *p = Save_GameStatePtr;

    p->slotItems[i] = v;
    p->slotStatus[i] = (v != 0) ? flag : 1;
}

int Beetle_GetPart(int i) {
    GameState *p = Save_GameStatePtr;
    if (p->slotStatus[i] == 1) {
        return -1;
    }
    return p->slotItems[i];
}

void Beetle_SetPartBroken(int i, int v) {
    GameState *p = Save_GameStatePtr;

    p->slotStatus[i] = (p->slotItems[i] != 0) ? v : 0;
}

int Beetle_GetDigiCapacity(void) {
    u_char result = 0;
    int v = Beetle_GetPart(2) - 0x2F;
    if ((u_int)v < 6) {
        result = Beetle_PartDigiCapacity[v];
    }
    return result;
}

int Item_FindFreeBagSlot(void) {
    int r;
    int n;
    int i;

    r = -1;
    n = Item_GetBagCapacity();
    for (i = 0; i < n; i++) {
        if (Save_GameStatePtr->bagItems[i] == 0) {
            r = i;
            goto done;
        }
    }
done:
    return r;
}

void Item_CompactBag(void) {
    u_short *src;
    u_short *dst;
    int i;
    int v;

    src = Save_GameStatePtr->bagItems;
    dst = src;
    for (i = 0; i < 0x30; i++, src++) {
        v = *src;
        *src = 0;
        if (Item_CheckId(v & 0xFFFF) == 0) {
            *dst = v;
            if ((v & 0xFFFF) != 0) {
                dst++;
            }
        }
    }
}

void Item_SortList(void) {
    u_short *base = Save_GameStatePtr->bagItems;
    u_short *pi;
    int i;
    int j;
    int best;
    int bestv;
    int v;
    u_short t;

    Item_CompactBag();
    pi = base;
    for (i = 0; i < 0x2F; i++, pi++) {
        if (*pi == 0) {
            return;
        }
        best = i;
        bestv = Item_GetTableIndex(*pi);
        for (j = i + 1; j < 0x30; j++) {
            if (base[j] == 0) {
                break;
            }
            v = Item_GetTableIndex(base[j]);
            if (v < bestv) {
                best = j;
                bestv = v;
            }
        }
        if (best != i) {
            t = *pi;
            *pi = base[best];
            base[best] = t;
        }
    }
}

int Item_AddToBag(int id) {
    int i = Item_FindFreeBagSlot();
    if (i != -1) {
        Save_GameStatePtr->bagItems[i] = id;
    }
    return i;
}

void Item_RemoveFromBag(int i) {
    Save_GameStatePtr->bagItems[i] = 0;
    Item_CompactBag();
}

int Item_GetBagCapacity(void) {
    u_short v = Save_GameStatePtr->slotItems[4];
    int r = v - 0x49;
    int ret = 8;
    if ((u_int)(v - 0x4B) < 5) {
        ret = r * 8;
    }
    return ret;
}

int Digi_CountByState(int mode) {
    int n = 0;
    int i;
    DigiRosterEntry *e = Save_GameStatePtr->elems;

    for (i = 0; i < 0x24; i++, e++) {
        switch (mode) {
        default:
            if (e->state == mode) n++;
            break;
        case 2:
            if (e->state >= 2) n++;
            break;
        case 3:
            if (e->state >= 3) n++;
            break;
        case 4:
            if (e->state == 2) n++;
            break;
        }
    }
    return n;
}

int Digi_ListByState(int mode, DigiRosterEntry **list) {
    int n = 0;
    int i;
    DigiRosterEntry *e = Save_GameStatePtr->elems;

    for (i = 0; i < 0x24; i++, e++) {
        switch (mode) {
        default:
            if (e->state == mode) {
                list[n++] = e;
            }
            break;
        case 2:
            if (e->state >= 2) {
                list[n++] = e;
            }
            break;
        case 3:
            if (e->state >= 3) {
                list[e->state - 3] = e;
                n++;
            }
            break;
        case 4:
            if (e->state == 2) {
                list[n++] = e;
            }
            break;
        }
    }
    return n;
}

void Digi_CompactRoster(void) {
    DigiRosterEntry tmp;
    DigiRosterEntry *src;
    DigiRosterEntry *dst;
    int i;

    src = Save_GameStatePtr->elems;
    dst = src;
    for (i = 0; i < 0x24; i++, src++) {
        tmp = *src;
        src->state = 0;
        if (tmp.state != 0) {
            *dst = tmp;
            if (dst->state != 0) {
                dst++;
            }
        }
    }
}

void Digi_SortRoster(void) {
    DigiSortRank tbl = Digi_StateSortRank[0];
    DigiRosterEntry *base = Save_GameStatePtr->elems;
    DigiRosterEntry tmp;
    int i;
    int j;
    int best;
    int bestk;
    int k;

    Digi_CompactRoster();
    for (i = 0; i < 0x23; i++) {
        if (base[i].state == 0) {
            return;
        }
        best = i;
        bestk = base[i].digiId + (999 - base[i].level) * 1000 + tbl.sortRank[base[i].state] * 1000000;
        for (j = i + 1; j < 0x24; j++) {
            if (base[j].state == 0) {
                break;
            }
            k = base[j].digiId + (999 - base[j].level) * 1000 + tbl.sortRank[base[j].state] * 1000000;
            if (k < bestk) {
                best = j;
                bestk = k;
            }
        }
        if (best != i) {
            tmp = base[i];
            base[i] = base[best];
            base[best] = tmp;
        }
    }
}
