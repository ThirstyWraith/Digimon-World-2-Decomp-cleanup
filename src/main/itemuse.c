#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/itemuse.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"
#include "main/gamemode.h"
#include "main/topmenu.h"
#include "main/submenu.h"
#include "main/gamedata.h"
#include "main/12550.h"
#include "main/savedata.h"
#include "main/text.h"
#include "main/fade.h"

/* Declarations the original file made before this code. */
extern void Gfx_SetPartsPalette(GfxPart *, int, int);
extern void Gfx_HidePartsByMask(GfxPart *, int);

Halves Menu_ItemUseMsgPos = { 0x10, 0xBA };
/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
u_char *Menu_PartGridSlots;
u_char *Menu_PartGridLabels;

/* Task callbacks the descriptor below names (defined further down). */
void Menu_SetItemUseMode(Actor *a, int argument);
void Menu_ItemUseTask(Actor *a0);
void Menu_ItemUseDraw(Actor *actor);

TaskDesc Menu_ItemUseDesc = {
    Menu_SetItemUseMode, Menu_ItemUseTask, Task_DefaultDestroy, Menu_ItemUseDraw, 0xA0, 4,
};

void Menu_UseItemDirect(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    TextDesc st;

    if (Item_Use(Menu_Ctx->itemId, Menu_Ctx->bagSlot, 0, 0) != 0) {
        st.pos = Menu_ItemUseMsgPos;
        st.color = 0;
        st.packedStyle = 0x81;
        st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xFD));
        st.strArg0 = Item_GetNameText(Menu_Ctx->itemId);
        Text_OpenDesc(&w->texts[20], &st);
        Snd_PlayById(0x1D, 0);
    } else {
        Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xA0)), 0x81, Menu_ItemUseMsgPos);
    }
}

void Menu_UseBugZapItem(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    Halves *pos;
    ItemEffect *rec;
    int n;
    int m;
    int r;
    TextDesc st;

    rec = (ItemEffect *)Item_GetEffectRec(Menu_Ctx->itemId);
    pos = &Menu_ItemUseMsgPos;
    n = rec->effectType - 0xC;
    m = Dung_StatePtr->status.bugLevels[n];
    st.pos = *pos;
    st.color = 0;
    st.packedStyle = 0x81;
    switch (rec->effectType) {
    case 0xC:
    case 0xD:
    case 0xE:
        r = Item_Use(Menu_Ctx->itemId, Menu_Ctx->bagSlot, 0, 0);
        if (r == 0) {
            Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xA0)), 0x81, *pos);
            goto end;
        }
        if (r == 1) {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB3));
            r = 0x1FD00EC;
            st.strArg0 = (int)Cd_GetFileEntry(n * 3 + (m + r));
        } else {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB4));
            st.strArg0 = Item_GetNameText(Menu_Ctx->itemId);
        }
        Text_OpenDesc(&w->texts[20], &st);
        break;
    case 0xF:
    default:
        r = Item_Use(Menu_Ctx->itemId, Menu_Ctx->bagSlot, 0, 0);
        if (r == 0) {
            Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xA0)), 0x81, Menu_ItemUseMsgPos);
            goto end;
        }
        if (r == 2) {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB4));
            st.strArg0 = Item_GetNameText(Menu_Ctx->itemId);
        } else if (Dung_StatePtr->status.memBugCount != 0) {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB5));
            st.strArg0 = 0;
        } else {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB3));
            r = 0x1FD00EC;
            st.strArg0 = (int)Cd_GetFileEntry(n * 3 + (Bug_LastZappedLevel + r));
        }
        Text_OpenDesc(&w->texts[20], &st);
        break;
    case 0x10:
        r = Item_Use(Menu_Ctx->itemId, Menu_Ctx->bagSlot, 0, 0);
        if (r == 0) {
            Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xA0)), 0x81, *pos);
            goto end;
        }
        if (r == 2) {
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB4));
            st.strArg0 = Item_GetNameText(Menu_Ctx->itemId);
        } else {
            st.strArg0 = 0;
            if (Dung_StatePtr->status.bugLevels[0] + Dung_StatePtr->status.bugLevels[1] + Dung_StatePtr->status.bugLevels[2] + Dung_StatePtr->status.memBugCount != 0) {
                st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB7));
            } else {
                st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xB6));
            }
        }
        Text_OpenDesc(&w->texts[20], &st);
        break;
    }
end:
    Menu_OpenBugTexts(a0, 0);
}

void Menu_OpenItemNameTexts(Actor *a0, int a1) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    int i;
    int id;
    int k;
    int img;
    Halves h;

    for (i = 0; i < 20; i++) {
        img = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x98));
        id = Menu_PartGridSlots[i];
        k = 0;
        if (id != 0xFF && Save_GameStatePtr->slotItems[id] != 0) {
            img = Item_GetNameText(Save_GameStatePtr->slotItems[id]);
            if (Save_GameStatePtr->slotStatus[id] != 0) {
                k = 3;
            }
        }
        h.lo = (i / w->grid.gridSize[1]) * 98 + 0x88;
        h.hi = (i % w->grid.gridSize[1]) * 12 + 0x32;
        Text_OpenPacked(&w->texts[i], img, a1, h);
        Text_SetColor(w->texts[i], k);
    }
}

void Menu_OpenBugTexts(Actor *a0, int a1) {
    HudSlots153F4 *w = (HudSlots153F4 *)a0->work;
    Halves *h;
    int i;
    int id;
    int v;

    h = (Halves *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x16));
    for (i = 0; i < 4; i++) {
        if (i == 3) {
            v = Bug_GetMaxMemBugLevel();
        } else {
            v = Dung_StatePtr->status.bugLevels[i];
        }
        if (v != 0) {
            id = 0x1FD00EC;
            id = i * 3 + (v + id);
            Text_OpenPacked(&w->slot[i], (int)Cd_GetFileEntry(id), a1, h[i]);
        } else {
            Text_Close(&w->slot[i]);
        }
    }
}

void Menu_ShowPartSlotInfo(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    int i;
    int id;
    Halves h;

    i = Menu_GridIndexColMajor(w->cursor, w->grid.gridSize);
    Text_Close(&w->texts[20]);
    Text_Close(&w->texts[21]);
    Text_Close(&w->texts[22]);
    id = Menu_PartGridSlots[i];
    if (id != 0xFF) {
        h.lo = 0xF;
        h.hi = 0x32;
        Text_OpenPacked(&w->texts[22], (int)Cd_GetFileEntry(Menu_PartGridLabels[i] | 0x1FD0000), 0, h);
        if (Save_GameStatePtr->slotItems[id] != 0) {
            Text_OpenPacked(&w->texts[20], Item_GetDescText(Save_GameStatePtr->slotItems[id]), 0x80, Menu_ItemUseMsgPos);
            if (Save_GameStatePtr->slotStatus[id] != 0) {
                h.lo = 0x10;
                h.hi = 0xCA;
                Text_OpenPacked(&w->texts[21], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x97)), 0x80, h);
            }
        }
    }
}

void Menu_OpenUseItemTexts(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    Halves h;

    Text_Close(&w->texts[22]);
    Text_Close(&w->texts[23]);
    h.lo = 0xF;
    h.hi = 0x32;
    Text_OpenPacked(&w->texts[22], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x9B)), 0, h);
    h.lo = 0xF;
    h.hi = 0x47;
    Text_OpenPacked(&w->texts[23], Item_GetNameText(Menu_Ctx->itemId), 0, h);
    if (w->useMode == 3) {
        Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xFB)), 0x80, Menu_ItemUseMsgPos);
    }
}

void Menu_UseItemOnTarget(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    int id;
    TextDesc st;

    if (Pad_State[0].cross > 0) {
        id = Menu_PartGridSlots[Menu_GridIndexColMajor(w->cursor, w->grid.gridSize)];
        if (id != 0xFF && Item_Use(Menu_Ctx->itemId, Menu_Ctx->bagSlot, id, 0) != 0) {
            st.pos = Menu_ItemUseMsgPos;
            st.color = 0;
            st.packedStyle = 0x81;
            st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0xFC));
            st.strArg0 = Item_GetNameText(Save_GameStatePtr->slotItems[id]);
            Text_OpenDesc(&w->texts[20], &st);
            Menu_OpenItemNameTexts(a0, 0);
            Snd_PlayById(0x1D, 0);
            Task_SetState1(a0, 3);
        } else {
            Snd_PlayById(0x10, 0);
        }
    }
}

void Menu_SetItemUseMode(Actor *a, int argument) {
    short arg = (short)argument;
    MenuItemUseWork *w = a->work;
    int mode;
    int k;

    w->useMode = arg;
    mode = arg;
    if (mode == 2) {
        k = ((u_char *)Item_GetEffectRec(Menu_Ctx->itemId))[1];
        if (k == 11) {
            goto three;
        }
        if (k < 11) {
            goto def;
        }
        if (k < 17) {
            w->useMode = 4;
            return;
        }
    def:
        w->useMode = mode;
        return;
    three:
        w->useMode = 3;
    }
}

void Menu_ItemUseTask(Actor *a0) {
    MenuItemUseWork *w = (MenuItemUseWork *)a0->work;
    int r;
    int id;
    int next;

    Menu_PartGridSlots = (u_char *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x14));
    Menu_PartGridLabels = (u_char *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x15));
    switch (a0->stateLevel0) {
    case 0:
    default:
        w->grid = *(MenuGridLayout *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x10));
        Mem_FillWordsNeg1(w->texts, 0x22);
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            if (Math_RampToOne(a0, &w->ramp) != 0) {
                break;
            }
            Text_PrintIdList(&w->texts[28], (TextIdListEntry *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x11)), 2);
            Menu_OpenItemNameTexts(a0, 1);
            if (Menu_Ctx->flags & 1) {
                Menu_OpenBugTexts(a0, 1);
            }
            Task_NextState1(a0);
            break;
        case 1:
            switch (w->useMode) {
            case 1:
                Menu_ShowPartSlotInfo(a0);
                Task_NextState1(a0);
                break;
            case 2:
                Menu_OpenUseItemTexts(a0);
                Menu_UseItemDirect(a0);
                Task_SetState1(a0, 3);
                break;
            case 3:
                Menu_OpenUseItemTexts(a0);
                Task_NextState1(a0);
                break;
            case 4:
                Menu_OpenUseItemTexts(a0);
                Menu_UseBugZapItem(a0);
                Task_SetState1(a0, 3);
                break;
            case 5:
switch (Beetle_GetPart(0x10)) {
case -1:
id = 0x154;
 next = 3;
break;
case 0:
id = 0x153;
 next = 3;
break;
default:
id = 0x152;
 next = 4;
break;
}
                Text_OpenPacked(&w->texts[20], (int)Cd_GetFileEntry(id | 0x1FD0000), 0x82, Menu_ItemUseMsgPos);
                Task_SetState1(a0, next);
                break;
            }
            break;
        case 2:
            if (Menu_MoveGridCursorP1(w->cursor, w->grid.gridSize) == 0) {
                if (Pad_State[0].triangle > 0) {
                    Snd_PlayById(0xB, 0);
                    Task_SetState0(a0, 2);
                } else if (w->useMode == 3) {
                    Menu_UseItemOnTarget(a0);
                }
            } else {
                Snd_PlayById(0xD, 0);
                Task_SetState1(a0, 1);
            }
            break;
        case 3:
            switch (a0->stateLevel2) {
            case 0:
                if (Text_IsFinished(w->texts[20]) != 0) {
                    Task_NextState2(a0);
                }
                break;
            case 1:
                if (Pad_State[0].triangle > 0 || Pad_State[0].cross > 0 || a0->stateLevel4++ >= 0x1F) {
                    Task_SetState0(a0, 2);
                }
                break;
            }
            break;
        case 4:
            r = Text_WaitYesNo(w->texts[20]);
            switch (r) {
            case 1:
                Gfx_FadeOutToBlack(0x20);
                Menu_Ctx->topMenuResult = r;
                Task_SetState0(a0, 2);
                break;
            case -1:
                Task_SetState0(a0, 2);
                break;
            }
            break;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Text_CloseArray(w->texts, 0x22);
            Task_NextState1(a0);
            break;
        case 1:
            if (Math_RampToZero(a0, &w->ramp) == 0) {
                Task_SetState0(a0, 3);
            }
            break;
        }
        break;
    }
}

void Menu_ItemUseDraw(Actor *actor) {
    MenuItemUseWork *w = actor->work;
    int *p;
    void *obj;
    int i;
    int k;
    int mask;

    if (w->ramp) {
        p = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x12));
        for (i = 0; p[i] != 0; i++) {
            obj = Cd_GetFileEntry(p[i]);
            mask = 1 << i;
            if (((int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x13)))[w->useMode - 1] & mask) {
                switch (i) {
                case 0:
                    if (w->useMode == 1 || w->useMode == 3) {
                        Menu_SetPartsGridPos(obj, 2, w->cursor, &w->grid);
                        Gfx_SetPartsPalette(obj, 2, (actor->elapsed >> 2) & 3);
                        Gfx_HidePartsByMask(obj, 0);
                    } else {
                        Gfx_HidePartsByMask(obj, 2);
                    }
                    Gfx_SetPartsNumber(obj, 4, 4, Save_GameStatePtr->maxHp);
                    Gfx_SetPartsNumber(obj, 8, 4, Save_GameStatePtr->hp);
                    Gfx_SetPartsNumber(obj, 0x10, 4, Save_GameStatePtr->maxMp);
                    Gfx_SetPartsNumber(obj, 0x20, 4, Save_GameStatePtr->mp);
                    break;
                case 1:
                case 3:
                    k = 0;
                    if (w->useMode == 5) {
                        k = -1;
                    } else if (i == 3) {
                        k = 4;
                    }
                    Gfx_HidePartsByMask(obj, k);
                    break;
                default:
                    Gfx_HidePartsByMask(obj, 0);
                    break;
                }
                Gfx_SetPartsScale(obj, 0x1000, w->ramp);
                Gfx_DrawParts(obj);
            }
        }
    }
}
