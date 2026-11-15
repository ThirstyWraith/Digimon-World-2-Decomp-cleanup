#ifndef MAIN_TECH_H
#define MAIN_TECH_H

#include "main/game.h"

/* Functions src/main/tech.c defines. */
TechData *Tech_FindById(int id);
int Tech_GetNameText(int arg0);
int Tech_GetDescText(int arg0);
int Tech_GetCastAnim(int id);
int Tech_GetType(int id);
int Tech_GetPartsEntry(int id);
int Tech_GetMpCost(int id);
void Tech_GetFxSet(int id, int n, short *a, short *b);
int Tech_GetTarget(int id);
int Tech_GetPower(int id);
int Tech_GetElement(int id);
TechShotXa *Tech_GetShotXa(int id);
int func_8001F020(int id);
int func_8001F044(int id);
int Tech_GetStatusFlags(int id);
int Tech_GetCureFlags(int id);
int Tech_GetEvoLvl(int id);
int func_8001F0E4(int id);
int func_8001F10C(int id);
int Tech_GetBuffFlags(int id);
int func_8001F158(int id);
int func_8001F180(int id);

#endif /* MAIN_TECH_H */
