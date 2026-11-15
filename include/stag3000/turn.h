#ifndef STAG3000_TURN_H
#define STAG3000_TURN_H

/* Functions src/stag3000/turn.c defines. */
int Stg30_AiCanUseAction(int idx, int i, EnemyAi *p);
int Stg30_AiCheckCondition(int cond, int self);
int Stg30_PickTarget(int id, int kind, int def);
void Stg30_AiChooseEnemyTurns(void);
void Stg30_BuildTurnOrder(void);
int Stg30_CompareTypes(int a, int b);
int Stg30_UpdateTurnStatus(int idx);

#endif /* STAG3000_TURN_H */
