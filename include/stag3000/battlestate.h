#ifndef STAG3000_BATTLESTATE_H
#define STAG3000_BATTLESTATE_H

/* Functions src/stag3000/battlestate.c defines. */
int Stg30_GetSkillEffectKind(int id);
int Stg30_TargetFirst(int team, int flag, int mode);
int Stg30_TargetPrev(int team, int cur, int flag, int mode);
int Stg30_TargetNext(int team, int cur, int flag, int mode);
void Stg30_TurnOrderClear(void);
void Stg30_TurnOrderInsert(int idx, int v);
void Stg30_TurnOrderRemove(int i);
int Stg30_TurnOrderFind(int v);
int Stg30_TurnOrderFreeIndex(void);
int Stg30_TurnOrderGet(int i);
void Stg30_SaveFighterStates(void);
void Stg30_RestoreFighterStates(void);

#endif /* STAG3000_BATTLESTATE_H */
