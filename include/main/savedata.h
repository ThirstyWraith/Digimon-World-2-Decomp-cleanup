#ifndef MAIN_SAVEDATA_H
#define MAIN_SAVEDATA_H

#include "main/game.h"

/* Functions src/main/savedata.c defines. */
void Save_ResetGameState(void);
void Beetle_SetPart(int i, int v, int flag);
int Beetle_GetPart(int i);
void Beetle_SetPartBroken(int i, int v);
int Beetle_GetDigiCapacity(void);
int Item_FindFreeBagSlot(void);
void Item_CompactBag(void);
void Item_SortList(void);
int Item_AddToBag(int id);
void Item_RemoveFromBag(int i);
int Item_GetBagCapacity(void);
int Digi_CountByState(int mode);
int Digi_ListByState(int mode, DigiRosterEntry **list);
void Digi_CompactRoster(void);
void Digi_SortRoster(void);

#endif /* MAIN_SAVEDATA_H */
