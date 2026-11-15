#ifndef MAIN_GAMEDATA_H
#define MAIN_GAMEDATA_H

#include "main/game.h"

/* Functions src/main/gamedata.c defines. */
extern int Flag_TestConds();
extern void Flag_ApplySets();
extern void Mem_Zero(void *, int);
u_char Digi_GetEvolutionTarget(int id, int val);
EnemySet *Enemy_FindSetById(int id);
void Enemy_GetSetSummary(int id, EnemySetSummary *out);
void Digi_InitFromTable(int a0, int a1, DigiRosterEntry *e);
void Enemy_InitRosterEntry(int a0, int a1, DigiRosterEntry *e, EnemyAi *o);
ItemTableEntry *Item_FindById(int itemId);
int Item_GetNameText(int arg0);
int Item_GetDescText(int arg0);
int Item_GetCategory(int id);
int Item_GetLevel(int);
int Item_CheckId(int);
int func_8001E134(int itemId);
int func_8001E158(int itemId);
int Item_GetPrice(int);
u_char Item_GetBodyMask(int);
int Item_GetTableIndex(int id);
int Item_GetIdAtIndex(int a0);

#endif /* MAIN_GAMEDATA_H */
