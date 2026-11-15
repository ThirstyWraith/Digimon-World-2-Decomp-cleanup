#include "common.h"
#include "file_ids.h"
#include "main/mem.h"
#include "string.h"
#include "main/game.h"
#include "main/topmenu.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/text.h"
#include "main/flags.h"
#include "main/fade.h"

/* Declarations the original file made before this code. */

/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
int Menu_TopMenuResult;
MenuCtx *Menu_Ctx;

/* Task callbacks the descriptors below name (defined further down). */
void Menu_TopMenuInit(Actor *arg0, int argument);
void Menu_TopMenuTask(Actor *a0);
void Menu_TopMenuDraw(Actor *actor);

TaskDesc Menu_TopMenuDesc = {
    Menu_TopMenuInit, Menu_TopMenuTask, Task_DefaultDestroy, Menu_TopMenuDraw, 0x38, 4,
};

void Text_OpenDesc(void *arg0, TextDesc *arg1) {
    TextOpenArgs local;
    local.text = arg1->text;
    local.bigFont = arg1->packedStyle >> 7;
    local.color = arg1->color;
    local.pos.x = arg1->pos.lo;
    local.pos.y = arg1->pos.hi;
    local.charAdvance = 0;
    local.lineAdvance = 0;
    local.charDelay = arg1->packedStyle & 0x7F;
    local.strArg0 = arg1->strArg0;
    local.strArg1 = arg1->strArg1;
    Text_Open(arg0, &local);
}

void Text_OpenPacked(void *arg0, int arg1, u_int arg2, Halves arg3) {
    TextOpenArgs local;
    local.bigFont = (arg2 >> 7) & 1;
    local.text = arg1;
    local.color = (arg2 >> 2) & 0xF;
    local.pos.x = arg3.lo;
    local.pos.y = arg3.hi;
    local.charAdvance = 0;
    local.lineAdvance = 0;
    local.charDelay = arg2 & 3;
    Text_Open(arg0, &local);
}

int Text_PrintIdList(int *a0, TextIdListEntry *a1, u_int a2) {
    int n = 0;

    while (a1->key != 0) {
        n++;
        Text_OpenPacked(a0, (int)Cd_GetFileEntry((a1->key & 0xFFF) | 0x1FD0000),
                      a2 | ((a1->key & 0xF000) >> 10), a1->h);
        a1++;
        a0++;
    }
    return n;
}

void Text_PrintList(int *a0, Halves *a1, const void *const *a2, u_int a3) {
    while (*a2 != 0) {
        Text_OpenPacked(a0, (int)*a2, a3, *a1);
        a2++;
        a1++;
        a0++;
    }
}

int Text_WaitYesNo(int box) {
    int result = Text_IsFinished(box);
    if (result != 0) {
        result = Flag_Test(0x11) == 0 ? 1 : -1;
    }
    return result;
}

int Math_RampToOne(Actor *arg0, int *arg1) {
    int v = *arg1 + 0x333;
    *arg1 = v;
    if (v >= 0x1000) {
        *arg1 = 0x1000;
        return 0;
    }
    return 1;
}

int Math_RampToZero(Actor *arg0, int *arg1) {
    int v = *arg1 - 0x333;
    *arg1 = v;
    if (v <= 0) {
        *arg1 = 0;
        return 0;
    }
    return 1;
}

void Menu_SetPartsGridPos(void *arg0, int mask, const short *cursor, const MenuGridLayout *grid) {
    GfxPart *p = arg0;
    GfxPart *q = p;
    int x = grid->origin[0] + cursor[0] * grid->cellStep[0];
    int y = grid->origin[1] + cursor[1] * grid->cellStep[1];

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->x = x;
            q->y = y;
        }
        p++;
        q++;
    }
}

void Gfx_SetPartsPalette(GfxPart *p, int mask, int v) {
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->palette = v;
        }
        p++;
        q++;
    }
}

void Menu_SetPartsPos(GfxPart *p, int mask, u_short *xy) {
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->x = xy[0];
            q->y = xy[1];
        }
        p++;
        q++;
    }
}

int Menu_BlinkOrHideParts(GfxPart *p, int mask, int n) {
    GfxPart *q;
    int r = 0;

    if (n <= 0) {
        r = mask;
    } else {
        q = p;
        while (p->fileId != 0) {
            if (q->groupMask & mask) {
                q->palette = (Menu_Ctx->elapsed >> 2) & 3;
            }
            p++;
            q++;
        }
    }
    return r;
}

int Menu_MoveGridCursor(short *a0, short *a1, int a2) {
    short *p0 = a0;
    short *p1 = a1;
    S16Pair saved;
    int changed;

    changed = 0;
    memcpy(saved.values, p0, sizeof(saved));

    if (Pad_State[a2].repeat & 0x8000) {
        if (p0[0] > 0) {
            p0[0] = p0[0] - 1;
            goto tail;
        }
    }
    if (Pad_State[a2].repeat & 0x2000) {
        if (p0[0] < p1[0] - 1) {
            p0[0] = p0[0] + 1;
            goto tail;
        }
    }
    if (Pad_State[a2].repeat & 0x1000) {
        if (p0[1] > 0) {
            p0[1] = p0[1] - 1;
            goto tail;
        }
    }
    if (Pad_State[a2].repeat & 0x4000) {
        if (p0[1] < p1[1] - 1) {
            p0[1] = p0[1] + 1;
        }
    }

tail:
    if (saved.values[0] != p0[0] || saved.values[1] != p0[1]) {
        changed = -1;
    }
    return changed;
}

int Menu_MoveGridCursorP1(short *arg0, short *arg1) {
    return Menu_MoveGridCursor(arg0, arg1, 0);
}

int Menu_ScrollToShow(int *arg0, int arg1, int arg2) {
    int old = *arg0;

    if (arg2 - 1 < arg1 - old) {
        *arg0 = arg1 - (arg2 - 1);
    } else if (arg1 < old) {
        *arg0 = arg1;
    }
    return *arg0 - old;
}

int Menu_GridIndexColMajor(short *arg0, short *arg1) {
    return arg1[1] * arg0[0] + arg0[1];
}

int Menu_GridIndexRowMajor(short *arg0, short *arg1) {
    return arg1[0] * arg0[1] + arg0[0];
}

void *Cd_GetFileEntrySubPtr(int arg0, int arg1) {
    int *p = (int *)Cd_GetFileEntry(arg0);
    int r = Cd_GetFileOrNull(arg0 >> 16);
    return (void *)((u_int)p[arg1] + (u_int)r);
}

void Text_FormatNumber(u_char *out, int val, int width) {
    u_char buf[8];
    int sign = 0;
    int done = 0;
    int i;

    if (width < 0) {
        width = -width;
        sign = 1;
    }
    if (val > 99999999) {
        val = 99999999;
    }
    for (i = 0; i < width; i++) {
        u_char *p = &buf[i];
        if (!done) {
            *p = val % 10;
        } else {
            *p = 0xFD;
        }
        val = val / 10;
        done = (val == 0);
    }
    for (i = width - 1; i >= 0; i--) {
        if (sign && buf[i] == 0xFD) {
            continue;
        }
        *out++ = buf[i];
    }
    *out = 0xFF;
}

void Menu_TopMenuInit(Actor *arg0, int argument) {
    short arg1 = (short)argument;
    ((MenuTopWork *)arg0->work)->mode = arg1;
}

void Menu_TopMenuTask(Actor *a0) {
    MenuTopWork *w = (MenuTopWork *)a0->work;
    Actor **slot = a0->children;
    S16Pair *tbl;
    int v;
    int k;
    int snd;

    switch (a0->stateLevel0) {
    case 0:
    default:
        Menu_Ctx = Mem_Alloc(sizeof(MenuCtx), 2);
        Menu_Ctx->topMenuResult = 0;
        Menu_TopMenuResult = 0;
        w->grid = *(MenuGridLayout *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x5));
        Menu_Ctx->flags = 0;
        v = Sys_State.gameMode;
        if (v / 256 != 2) {
            switch (v) {
            default:
                Menu_Ctx->flags = 2;
                break;
            case 0x32D ... 0x32E:
                Menu_Ctx->flags = 6;
                break;
            case 0x32A ... 0x32C:
                Menu_Ctx->flags = 4;
                break;
            }
        } else {
            Menu_Ctx->flags = 1;
            if (Flag_Test(0x67) == 0) {
                Menu_Ctx->flags |= 8;
            }
        }
        if (Digi_CountByState(0) == 0x24) {
            Menu_Ctx->flags = (Menu_Ctx->flags | 0x10) & ~2;
        }
        Menu_Ctx->elapsed = 0;
        Mem_FillWordsNeg1(w->texts, 8);
        Task_NextState0(a0);
        Gfx_FadeInFromBlack(0x20);
        break;
    case 1:
        tbl = (S16Pair *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x6));
        switch (a0->stateLevel1) {
        case 0:
        default:
            if (Math_RampToOne(a0, &w->ramp) != 0) {
                break;
            }
            Text_PrintIdList(w->texts, (TextIdListEntry *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x3)), 2);
            Text_Close((Menu_Ctx->flags & 1) ? &w->texts[5] : &w->texts[6]);
            Text_SetColor(w->texts[1], (Menu_Ctx->flags >> 4) & 1);
            Text_SetColor(w->texts[2], (Menu_Ctx->flags >> 4) & 1);
            Text_SetColor(w->texts[3], (Menu_Ctx->flags >> 4) & 1);
            Text_SetColor(w->texts[4], !(Menu_Ctx->flags & 2));
            Text_SetColor(w->texts[5], !(Menu_Ctx->flags & 4));
            Text_SetColor(w->texts[6], !(Menu_Ctx->flags & 8));
            Task_NextState1(a0);
            break;
        case 1:
            if (Menu_MoveGridCursorP1(w->cursor, w->grid.gridSize) != 0) {
                snd = 0xC;
            } else if (Pad_State[0].cross > 0) {
                k = Menu_GridIndexColMajor(w->cursor, w->grid.gridSize);
                if (k == 5 && (Menu_Ctx->flags & 1)) {
                    k = 6;
                }
                if ((u_int)(k - 1) < 3 && (Menu_Ctx->flags & 0x10)) {
                    snd = 0x10;
                } else if (k == 4 && !(Menu_Ctx->flags & 2)) {
                    snd = 0x10;
                } else if (k == 5 && !(Menu_Ctx->flags & 4)) {
                    snd = 0x10;
                } else if (k == 6 && !(Menu_Ctx->flags & 8)) {
                    snd = 0x10;
                } else if (k == 5) {
                    Menu_Ctx->topMenuResult = 1;
                    Task_SetState0(a0, 2);
                    snd = 0xA;
                } else {
                    w->selection = k;
                    Task_NextState1(a0);
                    snd = 0xA;
                }
            } else {
                if (Pad_State[0].triangle > 0) {
                    Snd_PlayById(0xB, 0);
                    Task_SetState0(a0, 2);
                }
                break;
            }
            Snd_PlayById(snd, 0);
            break;
        case 2:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Text_CloseArray(w->texts, 8);
                Task_NextState2(a0);
                break;
            case 1:
                if (Math_RampToZero(a0, &w->ramp) == 0) {
                    Task_NextState1(a0);
                }
                break;
            }
            break;
        case 3:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Task_Create(tbl[w->selection].values[0], slot, tbl[w->selection].values[1]);
                Task_NextState2(a0);
                break;
            case 1:
                if (*slot == 0) {
                    if (Menu_Ctx->topMenuResult != 0) {
                        Task_SetState0(a0, 2);
                    } else {
                        Task_SetState1(a0, 0);
                    }
                }
                break;
            }
            break;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Text_CloseArray(w->texts, 8);
            Menu_TopMenuResult = Menu_Ctx->topMenuResult;
            Task_NextState1(a0);
            Gfx_FadeOutToBlack(0x20);
            break;
        case 1:
            if (Math_RampToZero(a0, &w->ramp) == 0) {
                Task_SetState0(a0, 3);
                Mem_Free((void *)Menu_Ctx);
            }
            break;
        }
        break;
    }
    if (Menu_Ctx != NULL) {
        Menu_Ctx->elapsed = a0->elapsed;
    }
}

void Menu_TopMenuDraw(Actor *actor) {
    MenuTopWork *w = (MenuTopWork *)actor->work;
    int *p;
    int *list;
    void *obj;
    int i;
    GfxPart *base;
    GfxPart *q;
    GfxPart *r;

    if (w->ramp != 0) {
        p = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x4));
        if (*p != 0) {
            i = 0;
            list = p;
            do {
                obj = Cd_GetFileEntry(*list);
                switch (i) {
                case 0:
                default:
                    Menu_SetPartsGridPos(obj, 2, w->cursor, &w->grid);
                    Gfx_SetPartsPalette(obj, 2, (actor->elapsed >> 2) & 3);
                    break;
                case 1:
                    Gfx_SetPartsNumber(obj, 2, 8, Save_GameStatePtr->bits);
                    break;
                }
                Gfx_SetPartsScale(obj, 0x1000, w->ramp);
                list++;
                Gfx_DrawParts(obj);
                i++;
            } while (*list != 0);
        }
    }
    base = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_STATUS00, 0xC));
    for (q = base; q->fileId != 0; q++) {
        switch (q->groupMask) {
        case 2:
            q->palette = Math_CycleRange(actor->elapsed, 0xA, 0, 7);
            break;
        case 8:
            q->x -= 2;
            if (q->x == -0x168) {
                q->x = 0;
            }
            break;
        case 0x10:
            q->x += 1;
            if (q->x == 0xD8) {
                q->x = 0;
            }
            break;
        case 0x20:
            q->x -= 2;
            if (q->x == -0x1C0) {
                q->x = 0;
            }
            break;
        }
    }
    Gfx_DrawParts(base);
}
