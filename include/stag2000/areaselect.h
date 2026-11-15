#ifndef STAG2000_AREASELECT_H
#define STAG2000_AREASELECT_H

/* Functions src/stag2000/areaselect.c defines. */
int Stg20_TestSpecialFlag(int id);
void Stg20_SetSpecialFlag(int id, int on);
int Stg20_IsOnCellCenter(Actor *a);
int Stg20_AreaSelectFindDir(Actor *a, int dir);
void Stg20_AreaSelectUpdate(Actor *a);
void Stg20_AreaSelectDraw(Actor *a);
void Stg20_ApplyStartPreset(int arg0);
int Stg20_OwnsDigi(int id);
void Stg20_AddBits(int d);
void Stg20_RemoveOwnedDigi(int id);
void Stg20_OpenText(void *t, int text, int id, Stg20Cell *pos, int color);
Stg20Cell *Stg20_GetActorCell(Actor *a);
void Stg20_SnapToCell(Actor *a, int doX, int doZ);
void Stg20_SetMoveParams(Actor *a, int i);
Stg20Cell *Stg20_GetCellInDir(Actor *a, int dir);
int Stg20_IsCellBlocked(Actor *a, int dir);
void Stg20_AddOccupantMark(Actor *a, Stg20Marks *m, int dir, int timer);
void Stg20_TickOccupantMarks(Actor *a, Stg20Marks *m);
int Stg20_CellDistWeighted(Stg20Cell *c, int x, int y, int flag);
void Stg20_AreaSelectShowName(Actor *a, int open);

#endif /* STAG2000_AREASELECT_H */
