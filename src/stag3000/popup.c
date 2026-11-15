#include "common.h"
#include "file_ids.h"
#include "stag3000/stag3000.h"
#include "stag3000/popup.h"


int Stg30_PopupItemMasks[] = { 0xB, 0xD, 0xE, 0x7 };
int Stg30_PopupNumMasks[] = { 0x16, 0xD, 0xB };
int Stg30_PopupNumParts[] = {
    8, 0x10, 0x10,
};
TaskDesc Stg30_PopupDesc = {
    Stg30_PopupInit, Stg30_PopupUpdate, Task_DefaultDestroy, Stg30_PopupDraw, 0x14, 0,
};

void Stg30_PopupInit(Actor *a0, int argument) {
    Stg30PopupArgs *args = (Stg30PopupArgs *)argument;
    ((Stg30PopupWork *)a0->work)->args = *args;
}

void Stg30_PopupUpdate(Actor *a0) {
    Stg30PopupWork *w = (Stg30PopupWork *)a0->work;
    int t;

    switch (a0->stateLevel0) {
    case 0:
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            w->palette++;
            w->scale += 0x200;
            if (w->palette != 7) {
                break;
            }
            a0->elapsed = 0;
            w->scale = 0x1000;
            Task_NextState1(a0);
        case 1:
            t = w->args.kind;
            if (t != 7) {
                if (a0->elapsed < 0x28) {
                    break;
                }
            } else {
                w->palette = Math_CycleRange(a0->elapsed, 2, 8, 0xF);
                if (a0->elapsed < 0x90) {
                    break;
                }
                w->palette = t;
            }
            Task_NextState1(a0);
        case 2:
            if (--w->palette < 0) {
                Task_SetState0(a0, 3);
            }
            break;
        }
        break;
    case 2:
        break;
    }
}

void Stg30_PopupDraw(Actor *a0) {
    Stg30PopupWork *w = (Stg30PopupWork *)a0->work;
    GfxPart *p = NULL;
    GfxPart *q;
    int draw = 1;
    int id;

    switch (w->args.kind) {
    case 0:
    default:
        p = (GfxPart *)Cd_GetFileEntry(Skill_GetPartsEntry(w->args.value));
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        p = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_ITEMPL00, 0x0));
        Gfx_HidePartsByMask(p, Stg30_PopupItemMasks[w->args.kind - 4]);
        break;
    case 1:
    case 2:
    case 3:
        p = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_FIGHT000, 0x0));
        Gfx_SetPartsNumber(p, Stg30_PopupNumParts[w->args.kind - 1], 3, w->args.value);
        Gfx_HidePartsByMask(p, Stg30_PopupNumMasks[w->args.kind - 1]);
        break;
    case 8:
        draw = 0;
        break;
    }
    if (draw) {
        for (q = p; q->fileId != 0; q++) {
            if (w->scale != 0x1000) {
                q->unscaled = 0;
                q->scaleX = w->scale;
            } else {
                q->unscaled = 1;
            }
            q->palette = w->palette;
        }
        Gfx_DrawParts(p);
    }
    if (w->args.status != 0) {
        switch (w->args.status >> 8) {
        case 0:
        default:
            id = CD_ENTRY(CD_FILE_FIGHT000, 0x26);
            break;
        case 1:
            id = CD_ENTRY(CD_FILE_FIGHT000, 0x27);
            break;
        case 2:
            id = CD_ENTRY(CD_FILE_FIGHT000, 0x28);
            break;
        }
        p = (GfxPart *)Cd_GetFileEntry(id);
        Gfx_HidePartsByMask(p, ~(1U << ((u_char)w->args.status - 1)));
        for (q = p; q->fileId != 0; q++) {
            if (w->scale != 0x1000) {
                q->unscaled = 0;
                q->scaleX = w->scale;
            } else {
                q->unscaled = 1;
            }
            q->palette = w->palette;
        }
        Gfx_DrawParts(p);
    }
}
