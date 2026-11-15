#ifndef STAG4000_CELLGRID_H
#define STAG4000_CELLGRID_H

/* Functions src/stag4000/cellgrid.c defines. */
void Stg40_AllocCellGrid(void);
void Stg40_FreeCellGrid(void);
u_short Stg40_ReadFloorBits(u_short *pal, u_int *bits, int x, int y);
u_short Stg40_GetCellFlags(int x, int y);
Stg40Cell *Stg40_GetCell(int x, int y);
void Stg40_FloodFillRoom(Stg40FillPt *buf, int p1, int x, int y, int fill);
int Stg40_FindUnlabeledRoom(void);
void Stg40_LabelFilledCells(void);
void Stg40_LabelRooms(void);
Stg40Cell *Stg40_GetCell2(int x, int y);
void Stg40_SetCellOccupied(int x, int y, int flag);
void Stg40_ClearCellOccupied(int x, int y);
void Stg40_ApplyTrapCells(void);

#endif /* STAG4000_CELLGRID_H */
