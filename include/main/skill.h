#ifndef MAIN_SKILL_H
#define MAIN_SKILL_H

#include "main/game.h"

/* Functions src/main/skill.c defines. */
EntED40 *Skill_FindById(int id);
int Skill_GetNameText(int arg0);
int Skill_GetDescText(int arg0);
int Skill_GetCastAnim(int id);
int Skill_GetType(int id);
int Skill_GetPartsEntry(int id);
int Skill_GetMpCost(int id);
void Skill_GetFxSet(int id, int n, short *a, short *b);
int Skill_GetTarget(int id);
int Skill_GetPower(int id);
int Skill_GetSpecialty(int id);
SkillShotXa *Skill_GetShotXa(int id);
int func_8001F020(int id);
int func_8001F044(int id);
int Skill_GetStatusFlags(int id);
int Skill_GetCureFlags(int id);
int Skill_GetRank(int id);
int func_8001F0E4(int id);
int func_8001F10C(int id);
int Skill_GetBuffFlags(int id);
int func_8001F158(int id);
int func_8001F180(int id);

#endif /* MAIN_SKILL_H */
