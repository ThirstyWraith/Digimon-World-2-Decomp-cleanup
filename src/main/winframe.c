#include "common.h"
#include "main/game.h"
#include "main/winframe.h"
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

/* Task callbacks the descriptor below names (defined further down). */
void Text_WinFrameInit(Actor *arg0, int arg1);
void Text_WinFrameTask(Actor *a0);
void Text_WinFrameDraw(Actor *arg0);
/* Window frame part resources (Cd_GetFileEntry ids). */
int Text_WinFrameParts[] = { 0x03120001, 0x03120003, 0x03120000, 0x03120004 };
TaskDesc Text_WinFrameDesc = {
    Text_WinFrameInit, Text_WinFrameTask, Task_DefaultDestroy, Text_WinFrameDraw, 2, 0,
};

void Text_WinFrameInit(Actor *arg0, int arg1) {
    arg0->param = arg1;
}

void Text_WinFrameTask(Actor *a0) {
    int v1 = a0->stateLevel0;
    u_short *a1 = (u_short *)a0->work;
    switch (v1) {
    case 1:
        if (a0->stateLevel1 == 0 || a0->stateLevel1 != v1) {
            u_short nv = *a1 + 0x555;
            *a1 = nv;
            if ((short)nv >= 0x1000) {
                *a1 = 0x1000;
                Task_NextState1(a0);
            }
        }
        break;
    case 0:
        Task_NextState0(a0);
        break;
    case 2: {
        short nv = *a1 - 0x555;
        *a1 = nv;
        if (nv <= 0) {
            *a1 = 0;
            Task_NextState0(a0);
        }
        break;
    }
    }
}

void Text_WinFrameDraw(Actor *arg0) {
    u_short *w = arg0->work;
    void *e = Cd_GetFileEntry(Text_WinFrameParts[arg0->param]);
    Gfx_SetPartsScale(e, 0x1000, *(short *)w);
    Gfx_DrawParts(e);
}
