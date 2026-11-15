#ifndef MAIN_ITEMEFFECT_H
#define MAIN_ITEMEFFECT_H

#include "main/game.h"

/* Functions src/main/itemeffect.c defines. */
void Bug_CompactMemBugs(void);
void *Item_GetEffectRec(int id);
int Item_GetUseKind(int arg0);
int Item_UseOnBeetle(int a0, int a1, int a2, int a3);
int Item_ApplyToDigi(int a0, int a1, int a2, int a3);
int Item_UseStatBoost(int a0, int a1, int a2, int a3);
int Item_UseRecoverAll(int a0, int a1);
int Item_Use(int a0, int a1, int a2, int a3);

#endif /* MAIN_ITEMEFFECT_H */
