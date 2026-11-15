#include "common.h"
#include "main/game.h"
#include "main/spawnlist.h"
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
void Task_SpawnListInit(Actor *arg0, int argument);
void Task_SpawnListFromFile(Actor *a0);

TaskDesc Task_SpawnListDesc = {
    Task_SpawnListInit, Task_SpawnListFromFile, Task_DefaultDestroy, 0, 4, 0xA0,
};

void Task_SpawnListInit(Actor *arg0, int argument) {
    int * arg1 = (int *)argument;
    *(int *)arg0->work = *arg1;
}

void Task_SpawnListFromFile(Actor *a0) {
    TaskSpawnEntry *p;
    Actor **slot;
    int end = -1;
    Actor **s;

    if (a0->stateLevel0 != 0) {
        return;
    }
    s = a0->children;
    p = (TaskSpawnEntry *)Cd_GetFileOrNull(*(int *)a0->work);
    slot = s;
loop:
    if (p->taskId == end) {
        goto done;
    }
    Task_Create(p->taskId, slot, (int)&p->args);
    slot++;
    p = (TaskSpawnEntry *)((u_char *)p + p->size);
    goto loop;
done:
    Task_NextState0(a0);
}
