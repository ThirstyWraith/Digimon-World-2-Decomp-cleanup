#include "common.h"
#include "file_ids.h"
#include "stag3000/stag3000.h"
#include "stag3000/joinprompt.h"

Halves Stg30_JoinPromptTextPos[] = { { 0x24, 0xB2 }, { 0x23, 0xBF } };
u_char Stg30_MemoryCapacity[] = { 4, 5, 6, 7, 8, 0xC };
TaskDesc Stg30_JoinPromptDesc = {
    Stg30_JoinPromptInit, Stg30_JoinPromptUpdate, Task_DefaultDestroy, Stg30_JoinPromptDraw, 0x14, 4,
};

void Stg30_JoinPromptInit(Actor *a0, int argument) {
    int *args = (int *)argument;
    int idx = args[0];

    ((Stg30JoinPromptWork *)a0->work)->index = idx;
    a0->digiId = Stg30_Battle.digis[idx].digiId;
}

void Stg30_JoinCreateDigi(Actor *a0, int a1) {
    DigiRosterEntry *e = &Save_GameState.elems[35];

    Digi_InitFromTable(Sys_State.modeArg, ((Stg30JoinPromptWork *)a0->work)->index - 3, e);
    if (a1 != 0) {
        e->state = 1;
    }
}

void Stg30_JoinPromptUpdate(Actor *a0) {
    Stg30JoinPromptWork *w = (Stg30JoinPromptWork *)a0->work;
    GameState *g;
    Actor *t;
    Stg30Pair args;
    int i;
    int cnt;
    int n;
    int j;
    Actor **p;

    p = a0->children;

    switch (a0->stateLevel0) {
    case 0:
        Mem_FillWordsNeg1(w->text, 2);
        w->fighter = Task_FindFirst(0x509, -1, w->index);
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Stg30_SetCameraShot(w->index + 2);
            Stg30_FighterSetVisible(w->fighter, 1);
            a0->elapsed = 0;
            Task_NextState1(a0);
        case 1:
            switch (a0->stateLevel2) {
            case 0:
            default:
                if (a0->elapsed < 0x15) {
                    break;
                }
                for (t = Task_FindFirst(0x509, -1, -1); t != NULL; t = Task_FindNext()) {
                    if (t->param < 3) {
                        Stg30_FighterSetVisible((Actor *)t, 0);
                        Stg30_FighterQueueHomeReset((Actor *)t);
                    }
                }
                Task_NextState2(a0);
                break;
            case 1:
                if (a0->elapsed < 0x78) {
                    break;
                }
                Task_SetState0(w->fighter, 2);
                Task_SetState1(w->fighter, 0xB);
                Task_NextState1(a0);
                break;
            }
            break;
        case 2:
            switch (a0->stateLevel2) {
            case 0:
            default:
                w->windowVisible = 1;
                Text_OpenPacked(&w->text[0], (int)Digi_GetDefaultName(a0->digiId), 0, Stg30_JoinPromptTextPos[0]);
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x18D)), 0x81, Stg30_JoinPromptTextPos[1]);
                Flag_Set(0x10, 0);
                Task_NextState2(a0);
                break;
            case 1:
                if (!Flag_Test(0x10)) {
                    break;
                }
                if (Flag_Test(0x11)) {
                    Task_SetState1(a0, 8);
                    break;
                }
                Task_SetState1(a0, 3);
                break;
            }
            break;
        case 3:
            switch (a0->stateLevel2) {
            case 0:
            default:
                cnt = 0;
                for (j = 0; j < 0x24; j++) {
                    if (Save_GameState.elems[j].state >= 2) {
                        cnt++;
                    }
                }
                n = Stg30_MemoryCapacity[Save_GameState.slotItems[2] - 0x2F] - Dung_StatePtr->status.memBugCount;
                if (n > 0 && cnt < n) {
                    Task_SetState1(a0, 4);
                    break;
                }
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x18E)), 0x81, Stg30_JoinPromptTextPos[1]);
                Task_NextState2(a0);
                break;
            case 1:
                if (Pad_State[0].cross <= 0) {
                    break;
                }
                g = &Save_GameState;
                if (g->slotItems[15] == 0) {
                    Task_SetState1(a0, 6);
                    break;
                }
                if (g->slotStatus[15] != 0) {
                    Task_SetState1(a0, 7);
                    break;
                }
                cnt = 0;
                for (i = 0; i < 0x24; i++) {
                    if (g->elems[i].state == 1) {
                        cnt++;
                    }
                }
                if (cnt < 0x18) {
                    Task_SetState1(a0, 5);
                    break;
                }
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x190)), 0x81, Stg30_JoinPromptTextPos[1]);
                Task_NextState2(a0);
                break;
            case 2:
                if (Pad_State[0].cross > 0) {
                    Task_SetState1(a0, 8);
                }
                break;
            }
            break;
        case 4: {
            Actor **q = a0->children;

            switch (a0->stateLevel2) {
            case 0:
            default:
                w->windowVisible = 0;
                Text_Close(&w->text[0]);
                Text_Close(&w->text[1]);
                Stg30_JoinCreateDigi(a0, 0);
                args.field_0 = 0;
                args.field_4 = 0x23;
                Task_Create(0x16, q, (int)&args);
                Task_NextState2(a0);
                break;
            case 1:
                if (*q != 0) {
                    break;
                }
                Digi_SortRoster();
                Task_NextState0(a0);
                break;
            }
            break;
        }
        case 5:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x18F)), 0x81, Stg30_JoinPromptTextPos[1]);
                Flag_Set(0x10, 0);
                Task_NextState2(a0);
                break;
            case 1:
                if (!Flag_Test(0x10)) {
                    break;
                }
                if (!Flag_Test(0x11)) {
                    Task_NextState2(a0);
                    break;
                }
                Task_SetState1(a0, 8);
                break;
            case 2:
                w->windowVisible = 0;
                Text_Close(&w->text[0]);
                Text_Close(&w->text[1]);
                Stg30_JoinCreateDigi(a0, 1);
                args.field_0 = 0;
                args.field_4 = 0x23;
                Task_Create(0x16, p, (int)&args);
                Task_NextState2(a0);
                break;
            case 3:
                if (*p != 0) {
                    break;
                }
                Digi_SortRoster();
                Task_NextState0(a0);
                break;
            }
            break;
        case 7:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x191)), 0x81, Stg30_JoinPromptTextPos[1]);
                Task_NextState2(a0);
                break;
            case 1:
                if (Pad_State[0].cross > 0) {
                    Task_SetState1(a0, 8);
                }
                break;
            }
            break;
        case 6:
        case 8:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Snd_PlayById(0x1C, 0);
                Text_OpenPacked(&w->text[1], (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x192)), 0x81, Stg30_JoinPromptTextPos[1]);
                Task_NextState2(a0);
            case 1:
                if (Pad_State[0].cross > 0) {
                    Task_NextState0(a0);
                }
                break;
            }
            break;
        }
        break;
    case 2:
        Text_CloseArray(w->text, 2);
        Task_NextState0(a0);
        break;
    }
}

void Stg30_JoinPromptDraw(Actor *a0) {
    if (((Stg30JoinPromptWork *)a0->work)->windowVisible != 0) {
        Gfx_DrawParts(Cd_GetFileEntry(CD_ENTRY(CD_FILE_FIGHT000, 0x17)));
    }
}
