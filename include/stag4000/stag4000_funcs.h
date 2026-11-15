#ifndef STAG4000_STAG4000_H
#define STAG4000_STAG4000_H

/* Functions src/stag4000/stag4000.c defines. */
void Stg40_RootUpdate(Actor *arg0);
int Stg40_AddPreloadId(int val);
void Stg40_InitDisplay(void);
void Stg40_InitFloorHeader(void);
void Stg40_InitDungeonEntry(Stg40RootWork *work);
void Stg40_BuildFloorMap(void);
void Stg40_RootInit(Actor *task, int argument);
int Stg40_BeginTransition(Actor *arg0);
void Stg40_RootDraw(Actor *task);
void Stg40_RootDestroy(Actor *a0);
void Stg40_ClearPreloadList(void);
void func_80064930(Actor *a0, int a1);
void Stg40_SetupStage(Actor *a0);

#endif /* STAG4000_STAG4000_H */
