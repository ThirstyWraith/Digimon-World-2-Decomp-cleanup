#include "common.h"
#include "file_ids.h"
#include "stag3000/stag3000.h"
#include "stag3000/fightmsg.h"


s32 Stg30_FightMsgParts[] = {
    CD_ENTRY(CD_FILE_FIGHT000, 0x2),
    CD_ENTRY(CD_FILE_FIGHT000, 0x3),
    CD_ENTRY(CD_FILE_FIGHT000, 0x4),
    CD_ENTRY(CD_FILE_FIGHT000, 0x5),
    CD_ENTRY(CD_FILE_FIGHT000, 0x6),
    CD_ENTRY(CD_FILE_FIGHT000, 0x7),
};
TaskDesc Stg30_FightMsgDesc = {
    Stg30_FightMsgInit, Stg30_FightMsgUpdate, Task_DefaultDestroy, Stg30_FightMsgDraw,
    8, 0,
};

void Stg30_FightMsgInit(Actor *a0, s32 argument) {
    s32 *args = (s32 *)argument;
    a0->param = args[0];
    a0->kind = args[1] ? 2 : 4;
}

void Stg30_FightMsgUpdate(Actor *a0) {
    Stg30FightMsgWork *w = (Stg30FightMsgWork *)a0->work;
    s32 snd;

    switch (a0->stateLevel0) {
    case 0:
        switch (a0->param) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        default:
            snd = 0x25;
            break;
        case 5:
            if (a0->kind == 2) {
                snd = 0x26;
            } else {
                snd = 0x1C;
            }
            break;
        }
        Snd_PlayById(snd, 0);
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            if (w->palette != 7) {
                w->palette++;
            }
            w->scale += 0x200;
            if (w->scale >= 0x1000) {
                w->scale = 0x1000;
                w->palette = 7;
                Task_NextState1(a0);
            }
            break;
        case 1:
            switch (a0->stateLevel2) {
            case 0:
            default:
                a0->elapsed = 0;
                Task_NextState2(a0);
                break;
            case 1:
                if (a0->elapsed >= 0x3C) {
                    Task_NextState0(a0);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        if (w->palette != 0) {
            w->palette--;
        } else {
            Task_SetState0(a0, 3);
        }
        break;
    }
}

void Stg30_FightMsgDraw(Actor *a0) {
    Stg30FightMsgWork *w = (Stg30FightMsgWork *)a0->work;
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(Stg30_FightMsgParts[a0->param]);
    GfxPart *q;
    s32 vis;

    for (q = p; q->fileId != 0; q++) {
        vis = q->groupMask == a0->kind;
        q->unscaled = 0;
        q->visible = vis;
        q->scaleX = w->scale;
        q->palette = w->palette;
    }
    Gfx_DrawParts(p);
}
