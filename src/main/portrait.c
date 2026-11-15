#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/portrait.h"
#include "main/task.h"

/* Task callbacks the descriptors below name (defined further down). */
void Text_PortraitInit(Actor *arg0, int argument);
void Text_PortraitTask(Actor *a0);
void Text_PortraitDraw(Actor *a0);

/* Portrait quad mesh: 3x3 grid points (x scaled by the portrait width, y). */
S16Pair Text_PortraitQuadGrid[3][3] = {
    { { 0x2E, -90 }, { 0x51, -96 }, { 0x79, -103 } },
    { { 0x3A, -55 }, { 0x5C, -56 }, { 0x87, -57 } },
    { { 0x44, -26 }, { 0x65, -21 }, { 0x95, -13 } },
};
TaskDesc Text_PortraitDesc = {
    Text_PortraitInit, Text_PortraitTask, Task_DefaultDestroy, Text_PortraitDraw, 0x18, 0,
};

void Text_PortraitInit(Actor *arg0, int argument) {
    int * arg1 = (int *)argument;
    TextPortraitWork *w = arg0->work;
    w->imageFile = arg1[0];
    w->flipped = arg1[1];
}

void Text_PortraitTask(Actor *a0) {
    TextPortraitWork *w = (TextPortraitWork *)a0->work;
    int v;

    switch (a0->stateLevel0) {
    case 0:
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
            break;
        case 1:
            return;
        }
        if (w->delay == 0) {
            switch (w->step) {
            case 0:
                v = 0xE;
                goto set;
            case 1:
                v = 0xD;
                goto set;
            case 2:
                v = 0xB;
            set:
                w->hideMask = v;
                w->palette = 0;
                w->delay = 0;
                break;
            default:
                w->hideMask = 7;
                w->delay = 2;
                w->palette = w->step - 3;
                break;
            }
            w->step++;
            if (w->step == 0x12) {
                w->step = 0xF;
            }
        } else {
            w->delay--;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 1:
            w->hideMask = 0xD;
            w->palette = 0;
            a0->stateLevel1++;
            break;
        case 2:
            w->hideMask = 0xE;
            w->palette = 0;
            a0->stateLevel1++;
            break;
        case 0:
        default:
            w->hideMask = 0xB;
            w->palette = 0;
            a0->stateLevel1++;
            break;
        case 3:
            Task_SetState0(a0, 3);
            break;
        }
        break;
    }
}

void Text_PortraitDraw(Actor *a0) {
    TextPortraitWork *w = a0->work;
    GfxPart *e;
    GfxPart *q;
    GfxVramPos pos;
    GfxVramPos clut;
    GfxTexSlot tex;
    int s;
    int i;
    int j;
    u_char u;
    u_char v;

    Ft4_11854 *p;

    e = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TALK0000, 0x2));
    for (q = e; q->fileId != 0; q++) {
        if (q->groupMask & w->hideMask) {
            q->visible = 0;
        } else {
            q->visible = 1;
            q->palette = (u_short)w->palette;
            if (w->flipped != 0) {
                q->scaleX = -0x1000;
                q->unscaled = 0;
            } else {
                q->scaleX = 0x1000;
                q->unscaled = 1;
            }
        }
    }
    Gfx_DrawParts(e);
    Gfx_FindOrLoadImageSlot(w->imageFile, &tex, &pos, &clut);
    s = 1;
    if (w->flipped != 0) {
        s = -1;
    }

    p = (Ft4_11854 *)Sys_State.packet.ptr;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            p->c = Gfx_NeutralRgb;
            p->tag.len = 9;
            p->c.code = 0x2C;
            p->x0 = Text_PortraitQuadGrid[j][i].values[0] * s;
            p->x1 = Text_PortraitQuadGrid[j][i + 1].values[0] * s;
            p->x2 = Text_PortraitQuadGrid[j + 1][i].values[0] * s;
            p->x3 = Text_PortraitQuadGrid[j + 1][i + 1].values[0] * s;
            p->y0 = Text_PortraitQuadGrid[j][i].values[1];
            p->y1 = Text_PortraitQuadGrid[j][i + 1].values[1];
            p->y2 = Text_PortraitQuadGrid[j + 1][i].values[1];
            p->y3 = Text_PortraitQuadGrid[j + 1][i + 1].values[1];
            u = pos.x + (tex.uOffset + i * 20);
            p->u0 = p->u2 = u;
            p->u1 = p->u3 = u + 20;
            v = pos.y + j * 20;
            p->v0 = p->v1 = v;
            p->v2 = p->v3 = v + 20;
            p->tpage = tex.tpage;
            p->clut = ((tex.vramY + clut.y) << 6) | (((tex.vramX + clut.x) >> 4) & 0x3F);
            p->tag.addr = ((PTag11854 *)Sys_State.otLayers.s[0])->addr;
            ((PTag11854 *)Sys_State.otLayers.s[0])->addr = (u_int)p;
            p++;
        }
    }
    Sys_State.packet.addr = (int)p;
}

void Text_PortraitSetImage(Actor *arg0, int arg1) {
    ((TextPortraitWork *)arg0->work)->imageFile = arg1;
}
