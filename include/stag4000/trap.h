#ifndef STAG4000_TRAP_H
#define STAG4000_TRAP_H

/* Functions src/stag4000/trap.c defines. */
int Stg40_GetTrapDisarmRank(int i);
int Stg40_RollTrapDisarm(int i);
int Stg40_RollTrapEffect(void);
void Stg40_ShowTrapEffectMsg(int a0, int a1);
void Stg40_ApplyTrapEffect(int a0, int a1);
int Stg40_GetPartState(void);
int Stg40_PickRandomPart(void);

#endif /* STAG4000_TRAP_H */
