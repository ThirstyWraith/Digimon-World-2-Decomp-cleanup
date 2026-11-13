#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/cdpreload.h"

/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
s32 Cd_PreloadCount;

void Cd_QueueStag4000Files(void) {
    s32 *p;
    s32 i;

    p = Cd_PreloadIds;
    Cd_QueueFile(CD_FILE_STAG4000);
    for (i = 0; i < Cd_PreloadCount; i++) {
        Cd_QueueFile(*p);
        p++;
    }
}

/* Unnamed: empty stub, no callers, no table ref. */
void func_800116A8(void) {
}
