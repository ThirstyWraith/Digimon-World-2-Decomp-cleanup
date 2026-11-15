#ifndef STAG3500_TURN_H
#define STAG3500_TURN_H

/* Functions src/stag3500/turn.c defines. */
int Stg35_ApplySkillDamage(int arg0, int arg1, int arg2);
void Stg35_TurnOrderClear(void);
void Stg35_TurnOrderInsert(int arg0, int arg1);
void Stg35_TurnOrderRemove(int arg0);
int Stg35_TurnOrderFind(int arg0);
int Stg35_TurnOrderFreeIndex(void);
int Stg35_TurnOrderGet(int arg0);
void Stg35_BuildTurnOrder(void);
void Stg35_SetChosenAction(int arg0, int arg1);

#endif /* STAG3500_TURN_H */
