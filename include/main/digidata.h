#ifndef MAIN_DIGIDATA_H
#define MAIN_DIGIDATA_H

#include "main/game.h"

/* Functions src/main/digidata.c defines. */
int Digi_GetDataFileId(int arg0);
DigiData *Digi_FindDataById(int id);
int Digi_GetModelFile(int id);
int Digi_GetAnimFile(int arg0, int arg1);
u_char *Digi_GetDefaultName(int id);
int func_8001E79C(int id);
int Digi_GetHitFxOffsetY(int id);
void Digi_GetCastFxOffsets(int a0, void *a1);
int func_8001E8D0(int id);
u_short Digi_GetModelListId(int idx);
int Digi_GetModelListCount(void);
int Digi_GetExpToNextLevel(int lv, int max, int cur);
int Digi_CalcMaxLevel(int x);

#endif /* MAIN_DIGIDATA_H */
