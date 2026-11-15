#include "common.h"
#include "file_ids.h"
#include "string.h"
#include "main/game.h"
#include "main/gamemode.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"

/* Small data this file defines (.sdata). Retail reaches it with %gp_rel here. */
int Ovl_CurrentId = -1;

/* Task callbacks the descriptors below name (defined further down). */
void Sys_GameModeTask(Actor *a0);
void Sys_GameModeDestroy(Actor *arg0);
/* CD file id of each overlay (Ovl_Load), indexed by overlay id. */
int Ovl_FileIds[] = {
    CD_FILE_STAG0000,
    CD_FILE_STAG4000,
    CD_FILE_STAG2000,
    CD_FILE_STAG1000,
    CD_FILE_STAG3000,
    CD_FILE_STAG1100,
    CD_FILE_STAG3500,
};
TaskDesc Sys_GameModeDesc = { 0, Sys_GameModeTask, Sys_GameModeDestroy, 0, 0, 4 };

/* Ovl_FileIds[id] (Cd file ids, matched by LBA + sector count):
 * 0 STAG0000, 1 STAG4000, 2 STAG2000, 3 STAG1000, 4 STAG3000, 5 STAG1100, 6 STAG3500.
 * Sys_GameModeTask loads id (gameMode >> 8) - 1. */
void Ovl_Load(int id) {
    int *ids;
    int *p;
    u_char *src;
    u_char *dst;

    if (Ovl_CurrentId != id) {
        ids = Ovl_FileIds;
        p = &ids[id];
        Ovl_CurrentId = id;
        src = (u_char *)Cd_GetFileSync(*p);
        dst = Ovl_LoadAddr;
        memcpy(dst, src, Cd_GetFileSectors(*p) << 11);
    }
}

int Ovl_GetCurrentId(void) {
    return Ovl_CurrentId;
}

extern void Ovl_Load(int);
extern int Snd_AnySlotLoading(void);

void Sys_GameModeTask(Actor *a0) {
    int st = a0->stateLevel0;
    Actor **t = a0->children;
    switch (st) {
    case 0:
    default:
        Ovl_Load((Sys_State.gameMode >> 8) - 1);
        Task_Create(Sys_State.gameMode & 0xFF00, t, 0);
        Task_NextState0(a0);
        break;
    case 1:
        if (Sys_State.nextGameMode != 0) {
            Task_SetState0(a0, 2);
        }
        break;
    case 2:
        if (Snd_AnySlotLoading() == 0) {
            Task_SetState0(a0, 3);
        }
        break;
    }
}

void Sys_GameModeDestroy(Actor *arg0) {
    Task_Free(arg0);
}
