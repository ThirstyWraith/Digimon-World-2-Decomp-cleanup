#ifndef MAIN_DIGIBASE_H
#define MAIN_DIGIBASE_H

#include "main/game.h"

/* Functions src/main/digibase.c defines. */
DigiBaseData *Digi_FindBaseData(int id);
int Digi_GetDnaGroup(int);
int Digi_GetType(int);
int Digi_GetRank(int);
int Digi_GetSpecialty(int);
u_char Digi_GetLearnedSkill(int);
int Digi_GetStatGrowth(int id, int k);

#endif /* MAIN_DIGIBASE_H */
