#include "common.h"
#include "file_ids.h"
#include "stag2000/stag2000.h"
#include "stag2000/labcaption.h"

/* Task callbacks the descriptors below need (defined further down). */
void Stg20_LabCaptionUpdate(Actor *a);
void Stg20_LabCaptionDraw(Actor *task);

Halves Stg20_LabCaptionPos[3] = { { 0x1E, 0x18 }, { 0x13, 0x18 }, { 0x24, 0x30 } };
TaskDesc Stg20_LabCaptionDesc = {
    0, Stg20_LabCaptionUpdate, Task_DefaultDestroy, Stg20_LabCaptionDraw, 8, 0,
};

void Stg20_LabCaptionUpdate(Actor *a) {
    int *w = (int *)a->work;

    switch (a->stateLevel0) {
    case 0:
        Mem_FillWordsNeg1(w, 2);
        if (Stg20_MenuState.pickStep == 0) {
            Text_OpenById(w, 0x102, 0, Stg20_LabCaptionPos[0]);
        } else {
            Text_OpenById(w, 0x103, 0, Stg20_LabCaptionPos[1]);
            Text_OpenById(&w[1], 0x104, 0, Stg20_LabCaptionPos[2]);
        }
        Task_NextState0(a);
        break;
    case 1:
        break;
    case 2:
        Text_CloseArray(w, 2);
        Task_NextState0(a);
        break;
    }
}

void Stg20_LabCaptionDraw(Actor *task) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_JOGGLE00, 0x1));
    GfxPart *q;

    for (q = p; q->fileId != 0; q++) {
        if (q->groupMask & 6) {
            switch (Stg20_MenuState.pickStep) {
            case 0:
            default:
                q->visible = 0;
                break;
            case 1:
                q->visible = ((u_int)q->groupMask >> 1) & 1;
                break;
            case 2:
                q->visible = ((u_int)q->groupMask >> 2) & 1;
                break;
            }
        }
    }
    Gfx_DrawParts(p);
}
