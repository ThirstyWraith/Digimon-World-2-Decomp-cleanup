#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/submenu.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"
#include "main/gamemode.h"
#include "main/topmenu.h"

/* Task callbacks the descriptor below names (defined further down). */
void Menu_SubMenuInit(Actor *arg0, int argument);
void Menu_SubMenuTask(Actor *a);
void Menu_SubMenuDraw(Actor *actor);

TaskDesc Menu_SubMenuDesc = {
    Menu_SubMenuInit, Menu_SubMenuTask, Task_DefaultDestroy, Menu_SubMenuDraw, 0x44, 4,
};

void Menu_SubMenuInit(Actor *arg0, int argument) {
    short arg1 = (short)argument;
    MenuSubMenuWork *w = arg0->work;

    w->menuId = arg1;
    if (arg1 == 3) {
        Menu_Ctx->pickResult = 0;
    }
    w->optionsHidden = 0;
}

void Menu_SubMenuTask(Actor *a) {
    MenuSubMenuWork *w = (MenuSubMenuWork *)a->work;
    Actor **p = a->children;
    S16Pair *tbl;
    int idx;

    switch (a->stateLevel0) {
    default:
    case 0:
        w->grid = ((MenuGridLayout *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x7)))[w->menuId - 1];
        Mem_FillWordsNeg1(w->texts, 0xA);
        Task_NextState0(a);
        break;
    case 1:
        tbl = Cd_GetFileEntrySubPtr(0x513000A, w->menuId - 1);
        switch (a->stateLevel1) {
        default:
        case 0:
            if (Math_RampToOne(a, &w->ramp) == 0) {
                Text_PrintIdList(w->texts, Cd_GetFileEntrySubPtr(0x5130008, w->menuId - 1), 2);
                switch (w->menuId) {
                case 5:
                case 6:
                    Task_SetState1(a, 2);
                    break;
                default:
                    Task_NextState1(a);
                    break;
                }
            }
            break;
        case 1:
            if (Menu_MoveGridCursorP1(w->cursor, w->grid.gridSize) == 0) {
            if (Pad_State[0].cross > 0) {
                idx = Menu_GridIndexColMajor(w->cursor, w->grid.gridSize);
                if (tbl[idx].values[0] == -1) {
                    break;
                }
                w->selection = idx;
                Snd_PlayById(0xA, 0);
                switch (w->menuId) {
                case 7:
                case 8:
                    Menu_Ctx->subMenuCursor = w->cursor[0];
                    Task_NextState1(a);
                    break;
                case 4:
                    Task_SetState1(a, 3);
                    break;
                default:
                    Task_NextState1(a);
                    break;
                }
            } else if (Pad_State[0].triangle > 0) {
                Snd_PlayById(0xB, 0);
                Task_SetState0(a, 2);
            }
            } else {
                Snd_PlayById(0xC, 0);
            }
            break;
        case 2:
            switch (a->stateLevel2) {
            default:
            case 0:
                Task_Create(tbl[w->selection].values[0], p, tbl[w->selection].values[1]);
                Task_NextState2(a);
                break;
            case 1:
                if (w->menuId == 3) {
                    switch (Menu_Ctx->pickResult) {
                    case 1:
                        Text_CloseArray(&w->texts[1], 9);
                        w->optionsHidden = 1;
                        break;
                    case 2:
                        Text_CloseArray(w->texts, 0xA);
                        Text_PrintIdList(w->texts, Cd_GetFileEntrySubPtr(0x5130008, w->menuId - 1), 0);
                        w->optionsHidden = 0;
                        break;
                    }
                    Menu_Ctx->pickResult = 0;
                }
                if (*p == 0) {
                    switch (w->menuId) {
                    default:
                        Task_SetState1(a, 1);
                        break;
                    case 5:
                    case 6:
                        Task_SetState0(a, 2);
                        break;
                    }
                }
                break;
            }
            break;
        case 3: {
            Actor **q = a->children;
            switch (a->stateLevel2) {
            default:
            case 0:
                Text_CloseArray(w->texts, 0xA);
                Task_NextState2(a);
                break;
            case 1:
                if (Math_RampToZero(a, &w->ramp) == 0) {
                    Task_NextState2(a);
                }
                break;
            case 2:
                Task_Create(tbl[w->selection].values[0], q, tbl[w->selection].values[1]);
                Task_NextState2(a);
                break;
            case 3:
                if (*q == 0) {
                    Task_SetState1(a, 0);
                }
                break;
            }
            break;
        }
        }
        break;
    case 2:
        switch (a->stateLevel1) {
        default:
        case 0:
            Text_CloseArray(w->texts, 0xA);
            Task_NextState1(a);
            break;
        case 1:
            if (Math_RampToZero(a, &w->ramp) == 0) {
                Task_SetState0(a, 3);
            }
            break;
        }
        break;
    }
}

extern void Gfx_SetPartsPalette(GfxPart *, int, int);
extern void Gfx_HidePartsByMask(GfxPart *, int);

void Menu_SubMenuDraw(Actor *actor) {
    MenuSubMenuWork *w = actor->work;
    int *p;
    int i;
    void *obj;

    if (w->ramp == 0) {
        return;
    }
    p = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x9));
    for (i = 0; p[i] != 0; i++) {
        obj = Cd_GetFileEntry(p[i]);
        if (w->grid.gridSize[0] != 0 && w->optionsHidden == 0) {
            Menu_SetPartsGridPos(obj, 2, w->cursor, &w->grid);
            Gfx_SetPartsPalette(obj, 2, (actor->elapsed >> 2) & 3);
            Gfx_HidePartsByMask(obj, 0);
        } else {
            Gfx_HidePartsByMask(obj, 2);
        }
        Gfx_SetPartsScale(obj, 0x1000, w->ramp);
        Gfx_DrawParts(obj);
    }
}
