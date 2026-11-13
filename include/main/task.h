#ifndef MAIN_TASK_H
#define MAIN_TASK_H

#include "main/156C.h"

/* Task allocation, execution and state transitions. */
void Task_Create(u32 id, Actor **slot, s32 arg);
Actor *Task_Run(Actor *task);
void Task_RunChildren(Actor *task);
Actor *Task_TryRun(Actor *task);
void Task_Destroy(Actor **slot);
void func_80011140(Actor *arg0);
void func_80011160(void);
void func_80011168(void);
void Task_DefaultDestroy(Actor *arg0);
void Task_ClearList(void);
Actor *Task_Alloc(void);
void Task_Free(Actor *arg0);
Actor *Task_AllocWithBuffers(s32 a0, s32 a1);
Actor *Task_FindNext(void);
Actor *Task_FindFirst(s32 arg0, s32 arg1, s32 arg2);
void Task_NextState0(Actor *arg0);
void Task_NextState1(Actor *arg0);
void Task_NextState2(Actor *arg0);
void Task_NextState3(Actor *arg0);
void Task_NextState4(Actor *arg0);
void Task_SetState0(Actor *arg0, u32 arg1);
void Task_SetState1(Actor *arg0, u32 arg1);
void Task_SetState01(Actor *arg0, u32 arg1, u32 arg2);
void Task_SetState2(Actor *arg0, u32 arg1);
void Task_SetState3(Actor *arg0, u32 arg1);
void Task_SetState4(Actor *arg0, u32 arg1);

#endif /* MAIN_TASK_H */
