#include "common.h"
#include "main/cd.h"
#include "stag0000/stag0000.h"
#include "stag0000/xaplay.h"

/* Task callbacks this unit defines further down (the descriptors come first). */
void Stg00_XaPlayInit(Actor *arg0, int argument);
void Stg00_XaPlayTask(Actor *arg0);
void Stg00_XaPlayDestroy(Actor *arg0);

int Stg00_XaTrackStart[] = { 0, 0x546, 0xB22, 0x10FE, 0x1770, 0x1F0E };
int Stg00_XaTrackLength[] = { 0x2EE, 0x3A2, 0x456, 0x474, 0x528, 0x672 };
TaskDesc Stg00_XaPlayDesc = {
    Stg00_XaPlayInit, Stg00_XaPlayTask, Stg00_XaPlayDestroy, 0, 0x14, 0,
};

void Stg00_XaPlayInit(Actor *arg0, int argument) {
    Stg00Vec3 * arg1 = (Stg00Vec3 *)argument;
    *(Stg00Vec3 *)arg0->work = *arg1;
}

void Stg00_XaPlayTask(Actor *arg0) {
    Stg00CdWork *w = (Stg00CdWork *)arg0->work;
    u_char param[8];
    u_char mode[8];
    u_char loc[8];
    u_char res[8];
    u_char res2[8];

    switch (arg0->stateLevel0) {
    case 0:
    default:
        switch (arg0->stateLevel1) {
        case 0:
        default:
            w->startSector = Cd_GetFileLba(w->fileId) + Stg00_XaTrackStart[w->track - 1];
            w->endSector = w->startSector + Stg00_XaTrackLength[w->track - 1];
            param[0] = 1;
            param[1] = w->xaChannel;
            CdControl(CdlSetfilter, param, 0);
            mode[0] = CdlModeSpeed | CdlModeRT | CdlModeSF;
            CdControlB(CdlSetmode, mode, 0);
            CdIntToPos(w->startSector, loc);
            CdControlF(CdlSeekL, loc);
            Task_NextState1(arg0);
            break;
        case 1:
            switch (CdSync(1, res)) {
            case 5:
                Task_SetState0(arg0, 0);
                break;
            case 2:
                Task_NextState0(arg0);
                break;
            }
            break;
        }
        break;
    case 1:
        break;
    case 2:
        switch (arg0->stateLevel1) {
        case 0:
        default:
            CdIntToPos(w->startSector, res);
            if (CdControl(CdlReadS, res, 0) == 1) {
                Task_NextState1(arg0);
            }
            break;
        case 1:
            if ((arg0->frameCount & 0x1F) == 0) {
                switch (CdSync(1, res2)) {
                case 5:
                    Task_SetState0(arg0, 3);
                    break;
                case 2:
                    if (CdLastCom() == CdlGetlocP && CdPosToInt(&res2[5]) >= w->endSector) {
                        Task_SetState0(arg0, 3);
                    } else {
                        CdControlF(CdlGetlocP, 0);
                    }
                    break;
                }
            }
            break;
        }
        break;
    }
}

void Stg00_XaPlayDestroy(Actor *arg0) {
    CdControlF(CdlPause, 0);
    Task_DefaultDestroy(arg0);
}
