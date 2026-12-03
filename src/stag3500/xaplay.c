#include "common.h"
#include "stag3500/stag3500.h"
#include "stag3500/xaplay.h"
#include "main/cd.h"

/* Task callbacks this unit defines further down (the descriptors come first). */
void Stg35_XaPlayInit(Actor *arg0, int argument);
void Stg35_XaPlayTask(Actor *arg0);
void Stg35_XaPlayDestroy(Actor *arg0);

int Stg35_XaTrackStart[] = { 0, 0x546, 0xB22, 0x10FE, 0x1770, 0x1F0E };
int Stg35_XaTrackLength[] = { 0x2EE, 0x3A2, 0x456, 0x50A, 0x5BE, 0x672 };
TaskDesc Stg35_XaPlayDesc = {
    Stg35_XaPlayInit, Stg35_XaPlayTask, Stg35_XaPlayDestroy, 0, 0x14, 0,
};

void Stg35_XaPlayInit(Actor *arg0, int argument) {
    Stg35Vec3 * arg1 = (Stg35Vec3 *)argument;
    ((Stg35VecWork *)arg0->work)->field_0 = *arg1;
}

void Stg35_XaPlayTask(Actor *arg0) {
    Stg35CdWork *w = (Stg35CdWork *)arg0->work;
    CdlFILTER filter;
    u_char mode[8];
    u_char loc[8];
    u_char res[8];
    u_char res2[8];
    int r;

    switch (arg0->stateLevel0) {
    case 0:
    default:
        switch (arg0->stateLevel1) {
        case 0:
        default:
            w->start = Cd_GetFileLba(w->fileId) + Stg35_XaTrackStart[w->track - 1];
            w->end = w->start + Stg35_XaTrackLength[w->track - 1];
            filter.file = 1;
            filter.chan = w->channel;
            CdControl(CdlSetfilter, &filter, NULL);
            mode[0] = CdlModeSpeed | CdlModeRT | CdlModeSF;
            CdControlB(CdlSetmode, mode, 0);
            CdIntToPos(w->start, loc);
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
            CdIntToPos(w->start, res);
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
                    if (CdLastCom() == CdlGetlocP && CdPosToInt(&res2[5]) >= w->end) {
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

void Stg35_XaPlayDestroy(Actor *arg0) {
    CdControlF(CdlPause, 0);
    Task_DefaultDestroy(arg0);
}
