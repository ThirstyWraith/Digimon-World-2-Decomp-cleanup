#include "common.h"
#include "main/cd.h"
#include "stag3000/stag3000.h"
#include "stag3000/xaplay.h"


int Stg30_XaTrackStart[] = { 0, 1350, 2850, 4350, 6000, 7950 };
int Stg30_XaTrackLength[] = { 750, 930, 1110, 1140, 1320, 1650 };
TaskDesc Stg30_XaPlayDesc = {
    Stg30_XaPlayInit, Stg30_XaPlayTask, Stg30_XaPlayDestroy, 0, 0x14, 0,
};

void Stg30_XaPlayInit(Actor *a0, int argument) {
    Stg30XaArgs *args = (Stg30XaArgs *)argument;
    ((Stg30CdWork *)a0->work)->args = *args;
}

void Stg30_XaPlayTask(Actor *a0) {
    Stg30CdWork *w = (Stg30CdWork *)a0->work;
    CdlFILTER filter;
    u_char mode[8];
    u_char loc[8];
    u_char res[8];
    u_char res2[8];
    int lba;

    switch (a0->stateLevel0) {
    case 0:
    default:
        switch (a0->stateLevel1) {
        case 0:
        default:
            lba = Cd_GetFileLba(w->args.file) + Stg30_XaTrackStart[w->args.track - 1];
            w->start = lba;
            w->end = lba + Stg30_XaTrackLength[w->args.track - 1];
            filter.file = 1;
            filter.chan = w->args.channel;
            CdControl(CdlSetfilter, &filter, 0);
            mode[0] = CdlModeSpeed | CdlModeRT | CdlModeSF;
            CdControlB(CdlSetmode, mode, 0);
            CdIntToPos(w->start, loc);
            CdControlF(CdlSeekL, loc);
            Task_NextState1(a0);
            break;
        case 1:
            switch (CdSync(1, res)) {
            case 5:
                Task_SetState0(a0, 0);
                break;
            case 2:
                Task_NextState0(a0);
                break;
            }
            break;
        }
        break;
    case 1:
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            CdIntToPos(w->start, res);
            if (CdControl(CdlReadS, res, 0) == 1) {
                Task_NextState1(a0);
            }
            break;
        case 1:
            if (a0->frameCount & 0x1F) {
                break;
            }
            switch (CdSync(1, res2)) {
            case 5:
                Task_SetState0(a0, 3);
                break;
            case 2:
                if (CdLastCom() == CdlGetlocP && CdPosToInt(&res2[5]) >= w->end) {
                    Task_SetState0(a0, 3);
                } else {
                    CdControlF(CdlGetlocP, 0);
                }
                break;
            }
            break;
        }
        break;
    }
}

void Stg30_XaPlayDestroy(Actor *a0) {
    CdControlF(CdlPause, 0);
    Task_DefaultDestroy(a0);
}
