#include "common.h"
#include "stag4000/stag4000.h"
#include "stag4000/stag4000_funcs.h"
#include "stag4000/linkedmodel.h"
#include "stag4000/floor.h"
#include "stag4000/hud.h"
#include "stag4000/bitswin.h"
#include "stag4000/itemmenu.h"
#include "stag4000/enemyinfo.h"
#include "stag4000/msgwin.h"
#include "stag4000/obj.h"
#include "stag4000/player.h"
#include "stag4000/enemy.h"
#include "stag4000/entity.h"
#include "stag4000/spawn.h"
#include "stag4000/automap.h"
#include "stag4000/dungfile.h"
#include "stag4000/trap.h"
#include "stag4000/status.h"

u_char Stg40_HazardRevealChance[6][5] = {
    { 0,   0,   0,   0,  0 },
    { 80,  50,  0,   0,  0 },
    { 100, 80,  50,  0,  0 },
    { 100, 100, 80,  50, 0 },
    { 100, 100, 100, 80, 50 },
    { 100, 100, 100, 100, 80 },
};

u_char Stg40_BugNestRevealChance[4][3] = {
    { 0,   0,   0 },
    { 80,  50,  0 },
    { 100, 80,  50 },
    { 100, 100, 80 },
};

int Stg40_TickStatusEffects(Actor *a0) {
    DungStatus *st;
    u_char *stack;
    u_char *p;
    short *count;
    int sfx;
    int i;
    int slot;
    int n;
    int r;
    DigiRosterEntry *ent;

    sfx = 0;
    st = &Dung_StatePtr->status;
    stack = Stg40_RootState->statusCodes;
    count = &Stg40_RootState->statusCount;
    p = &stack[7];
    for (i = 7; i >= 0; i--) {
        *p-- = 0;
    }
    *count = 0;
    if (st->statusFlags & DUNG_STATUS_IMMOBILE) {
        if (++st->bindTurns >= 3 || (Stg40_RandPercent() < 50 && (st->statusFlags & DUNG_STATUS_UPDATE_IMMOBILE))) {
            st->statusFlags &= ~DUNG_STATUS_IMMOBILE;
            stack[(*count)++] = 0;
        }
        st->statusFlags |= DUNG_STATUS_UPDATE_IMMOBILE;
    }
    if (st->statusFlags & DUNG_STATUS_SCRAMBLED) {
        if (Stg40_RandPercent() < 10 && (st->statusFlags & DUNG_STATUS_UPDATE_SCRAMBLED)) {
            st->statusFlags &= ~DUNG_STATUS_SCRAMBLED;
            stack[(*count)++] = 1;
        }
        st->statusFlags |= DUNG_STATUS_UPDATE_SCRAMBLED;
    }
    if (Dung_StatePtr->status.bugLevels[0] != 0) {
        slot = Stg40_PickRandomPart();
        if ((Stg40_RandPercent() < 5 && (st->statusFlags & DUNG_STATUS_BUGGED_BIT)) || (Save_GameStatePtr->bits == 0 && slot == -1)) {
            stack[(*count)++] = 2;
            Dung_StatePtr->status.bugLevels[0] = 0;
        } else {
            if (Save_GameStatePtr->bits != 0) {
                int cost[4] = { 0, 20, 50, 100 };   // Little BITs Bug eating values per step
                int v = Save_GameStatePtr->bits -= cost[st->bugLevels[0]];
                if (v < 0) {
                    v = 0;
                }
                Save_GameStatePtr->bits = v;
                sfx = 4;
            } else {
                Beetle_SetPartBroken(slot, 1);
                stack[(*count)++] = 6;
                sfx = 3;
                Stg40_RootState->brokenPartText = Item_GetNameText(Save_GameStatePtr->slotItems[slot]);
            }
            Stg40_ObjStartFlash(a0, 2);
        }
        st->statusFlags |= DUNG_STATUS_BUGGED_BIT;
    }
    if (Dung_StatePtr->status.bugLevels[1] != 0) {
        if (Stg40_RandPercent() < 2 && (st->statusFlags & DUNG_STATUS_BUGGED_ENERGY)) {
            stack[(*count)++] = 3;
            Dung_StatePtr->status.bugLevels[1] = 0;
        } else {
            int cost[4] = { 0, 2, 4, 6 };
            short v = Save_GameStatePtr->mp - cost[st->bugLevels[1]];
            Save_GameStatePtr->mp = v;
            if (v < 0) {
                v = 0;
            }
            Save_GameStatePtr->mp = v;
            Stg40_ObjStartFlash(a0, 2);
            sfx = 2;
        }
        st->statusFlags |= DUNG_STATUS_BUGGED_ENERGY;
    }
    if (Dung_StatePtr->status.bugLevels[2] != 0) {  // Return Bug Digimon dumping routine
        int chance[4] = { 0, 50, 40, 30 };  // Per-level chances of Return Bug leaving each step
        n = Stg40_ListPartyDigi(1);
        if ((Stg40_RandPercent() < chance[st->bugLevels[2]] && (st->statusFlags & DUNG_STATUS_BUGGED_RETURN)) || n < 2 ||
            Digi_CountByState(1) >= 24) {
            stack[(*count)++] = 4;
            Dung_StatePtr->status.bugLevels[2] = 0;
        } else {
            n = Stg40_ListPartyDigi(0);
            r = Stg40_RandPercent() / (100 / n);
            if (r > n - 1) {
                r = n - 1;
            }
            ent = &Save_GameStatePtr->elems[Stg40_RootState->partyIdx[r]];
            ent->state = 1;
            *(Stg40DigiName *)Stg40_RootState->lostDigiName = *(Stg40DigiName *)ent->name;
            Digi_SortRoster();
            for (i = 0; i < 3; i++) {
                if (Save_GameStatePtr->elems[i].state < 2) {
                    break;
                }
                Save_GameStatePtr->elems[i].state = i + 3;
            }
            stack[(*count)++] = 7;
            Stg40_ObjStartFlash(a0, 2);
            sfx = 1;
        }
        st->statusFlags |= DUNG_STATUS_BUGGED_RETURN;
    }
    if (Dung_StatePtr->status.memBugCount != 0) {
        st->statusFlags |= DUNG_STATUS_BUGGED_MEMORY;
    }
    switch (sfx) {
    case 1:
        Snd_PlayById(3, 0);
        break;
    case 2:
        Snd_PlayById(7, 0);
        break;
    case 3:
        Snd_PlayById(6, 0);
        break;
    case 4:
        Snd_PlayById(8, 0);
        break;
    }
    return Stg40_RootState->statusCount;
}

void Stg40_RollObjectReveal(void) {
    Stg40Ent48 *e = Dung_StatePtr->ents;
    int a;
    int b;
    int i;
    int v;

    a = Stg40_GetPartLevel(13);
    a = MAX(a, 0);
    b = Stg40_GetPartLevel(14);
    b = MAX(b, 0);
    for (i = 0; i < Dung_StatePtr->entCount; e++, i++) {
        if (e->flags & 0x8000) {
            switch (e->kind) {
            case 6:
            case 8:
                v = Stg40_HazardRevealChance[a][e->params[1] - 1];
                if (Stg40_RandPercent() < v) {
                    e->flags |= 0x1000;
                }
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                v = Stg40_BugNestRevealChance[b][e->params[1] - 1];
                if (Stg40_RandPercent() < v) {
                    e->flags |= 0x1000;
                }
                break;
            }
        }
    }
}
