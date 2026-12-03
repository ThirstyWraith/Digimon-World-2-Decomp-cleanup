#include "common.h"
#include "main/cd.h"
#include "stag2000/stag2000.h"
#include "stag2000/xastream.h"

/* Task callbacks the descriptors below need (defined further down). */
void Stg20_XaStreamInit(Actor *a, int argument);
void Stg20_XaStreamUpdate(Actor *a);
void Stg20_XaStreamDestroy(Actor *a);

TaskDesc Stg20_XaStreamDesc = {
    Stg20_XaStreamInit, Stg20_XaStreamUpdate, Stg20_XaStreamDestroy, 0, 0x14, 0,
};

void Stg20_XaStreamInit(Actor *a, int argument) {
    Stg20Vec3 * v = (Stg20Vec3 *)argument;
    *(Stg20Vec3 *)a->work = *v;
}

void Stg20_XaStreamUpdate(Actor *a) {
    Stg20XaWork *w = (Stg20XaWork *)a->work;
    CdlFILTER filter;
    u_char mode[8];
    CdlLOC pos;
    u_char res[8];
    u_char res2[8];

    switch (a->stateLevel0) {
    case 0:
    default:
        switch (a->stateLevel1) {
        case 0:
        default:
            w->start = Cd_GetFileLba(w->fileId);
            w->end = w->start + w->len;
            filter.file = 1;
            filter.chan = w->channel;
            CdControl(CdlSetfilter, &filter, 0);
            mode[0] = CdlModeSpeed | CdlModeRT | CdlModeSF;
            CdControlB(CdlSetmode, mode, 0);
            CdIntToPos(w->start, &pos);
            CdControlF(CdlSeekL, &pos);
            Task_NextState1(a);
            break;
        case 1:
            switch (CdSync(1, res)) {
            case 5:
                Task_SetState0(a, 0);
                break;
            case 2:
                Task_NextState0(a);
                break;
            }
            break;
        }
        break;
    case 1:
        break;
    case 2:
        switch (a->stateLevel1) {
        case 0:
        default:
            CdIntToPos(w->start, res);
            if (CdControl(CdlReadS, res, 0) == 1) {
                Task_NextState1(a);
            }
            break;
        case 1:
            if ((a->frameCount & 0x1F) == 0) {
                switch (CdSync(1, res2)) {
                case 5:
                    Task_SetState0(a, 3);
                    break;
                case 2:
                    if (CdLastCom() == CdlGetlocP && CdPosToInt(&res2[5]) >= w->end) {
                        Task_SetState0(a, 3);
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

void Stg20_XaStreamDestroy(Actor *a) {
    CdControlF(CdlPause, 0);
    Task_DefaultDestroy(a);
}
