#include "common.h"
#include "main/mem.h"
#include "main/game.h"
#include "main/task.h"

/* Heap start: the fixed end of the overlay load area (memory map). */
MemBlock *Mem_HeapStart = (MemBlock *)0x80075000;

/* Defined further down. */

void Task_Create(u_int id, Actor **slot, int arg) {
    TaskDesc *d;
    Actor *o;

    if (*slot != 0) {
        Task_Destroy(slot);
    }
    d = Task_DescTable[id >> 8][id & 0xFF];
    o = Task_AllocWithBuffers(d->workSize, d->auxSize);
    o->id = id;
    o->frameCount = 0;
    if (arg != 0 && d->init != 0) {
        d->init(o, arg);
    }
    *slot = o;
}

/* Unreferenced forwarding wrapper retained for retail matching. */
void func_80011140(Actor *arg0) {
    Task_NextState0(arg0);
}

/* Unnamed: empty stub, no callers, no table ref. */
void func_80011160(void) {
}

/* Unnamed: empty stub, no callers, no table ref. */
void func_80011168(void) {
}

void Task_DefaultDestroy(Actor *arg0) {
    Task_Free(arg0);
}

void Task_ClearList(void) {
    short i;
    for (i = 0; i < 100; i++) {
        Task_List.entries[i] = 0;
    }
    Task_List.count = 0;
}

Actor *Task_Alloc(void) {
    Actor *s0 = Mem_Alloc(sizeof(Actor), 2);
    int i;
    Mem_Zero(s0, sizeof(Actor));
    for (i = 0; i < 100; i++) {
        if (Task_List.entries[i] == 0) {
            Task_List.entries[i] = s0;
            break;
        }
    }
    if (Task_List.count < i + 1) {
        Task_List.count = i + 1;
    }
    return s0;
}

void Task_Free(Actor *arg0) {
    ActorModel *sub;
    int i;
    Actor **p;
    int j;

    if (arg0->childCount != 0) {
        Actor **fp = arg0->children;
        i = 0;
        if (arg0->childCount > 0) {
            p = fp;
            do {
                Task_Destroy(p);
                p++;
            } while (++i < arg0->childCount);
            fp = arg0->children;
        }
        Mem_Free(fp);
    }

    if (arg0->work != 0) {
        Mem_Free(arg0->work);
    }
    if (arg0->transform != 0) {
        Mem_Free(arg0->transform);
    }

    sub = arg0->model;
    if (sub != 0) {
        if (sub->screenXY != 0) {
            Mem_Free(sub->screenXY);
        }
        if (sub->vertOtz != 0) {
            Mem_Free(sub->vertOtz);
        }
        i = sub->vertColors != 0;
        if (i) {
            Mem_Free(sub->vertColors);
        }
        if (sub->bones != 0) {
            Mem_Free(sub->bones);
        }
        Mem_Free(arg0->model);
    }

    for (j = 0; j < 100; j++) {
        if (Task_List.entries[j] == arg0) {
            Task_List.entries[j] = 0;
            break;
        }
    }

    Mem_Free(arg0);
}

Actor *Task_AllocWithBuffers(int a0, int a1) {
    Actor *s0 = Task_Alloc();
    if (a0 != 0) {
        void *x = Mem_Alloc(a0, 2);
        s0->work = x;
        Mem_Zero(x, a0);
    }
    if (a1 != 0) {
        Actor **y = Mem_Alloc(a1, 2);
        s0->children = y;
        Mem_Zero(y, a1);
        s0->childCount = a1 >> 2;
    }
    return s0;
}

Actor *Task_FindNext(void) {
    int i;
    Actor *e;

    i = Task_FindFilter.nextIndex;
    while (i < Task_List.count) {
        do {
            e = Task_List.entries[i];
            if (e != 0) {
                if (Task_FindFilter.key0 != -1) {
                    if (e->id != Task_FindFilter.key0) break;
                }
                if (Task_FindFilter.key1 != -1) {
                    if (e->kind != Task_FindFilter.key1) break;
                }
                if (Task_FindFilter.key2 != -1) {
                    if (e->param != Task_FindFilter.key2) break;
                }
                Task_FindFilter.nextIndex = i + 1;
                return Task_List.entries[i];
            }
        } while (0);
        i++;
    }
    return 0;
}

Actor *Task_FindFirst(int arg0, int arg1, int arg2) {
    Task_FindFilter.key0 = arg0;
    Task_FindFilter.key1 = arg1;
    Task_FindFilter.key2 = arg2;
    Task_FindFilter.nextIndex = 0;
    return Task_FindNext();
}

void Task_NextState0(Actor *arg0) {
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2 = 0;
    arg0->stateLevel1 = 0;
    arg0->stateLevel0++;
}

void Task_NextState1(Actor *arg0) {
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2 = 0;
    arg0->stateLevel1++;
}

void Task_NextState2(Actor *arg0) {
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2++;
}

void Task_NextState3(Actor *arg0) {
    arg0->stateLevel4 = 0;
    arg0->stateLevel3++;
}

void Task_NextState4(Actor *arg0) {
    arg0->stateLevel4++;
}

void Task_SetState0(Actor *arg0, u_int arg1) {
    arg0->stateLevel0 = arg1 & 0xFF;
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2 = 0;
    arg0->stateLevel1 = 0;
}

void Task_SetState1(Actor *arg0, u_int arg1) {
    arg0->stateLevel1 = arg1 & 0xFF;
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2 = 0;
}

void Task_SetState01(Actor *arg0, u_int arg1, u_int arg2) {
    arg0->stateLevel0 = arg1 & 0xFF;
    arg0->stateLevel1 = arg2 & 0xFF;
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
    arg0->stateLevel2 = 0;
}

void Task_SetState2(Actor *arg0, u_int arg1) {
    arg0->stateLevel2 = arg1 & 0xFF;
    arg0->stateLevel4 = 0;
    arg0->stateLevel3 = 0;
}

void Task_SetState3(Actor *arg0, u_int arg1) {
    arg0->stateLevel3 = arg1 & 0xFF;
    arg0->stateLevel4 = 0;
}

void Task_SetState4(Actor *arg0, u_int arg1) {
    arg0->stateLevel4 = arg1 & 0xFF;
}
