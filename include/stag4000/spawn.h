#ifndef STAG4000_SPAWN_H
#define STAG4000_SPAWN_H

/* Functions src/stag4000/spawn.c defines. */
int Stg40_SpawnHazard();
int Stg40_AddEntity();
void Stg40_SpawnEnemyParties(void);
void Stg40_SpawnChests(void);
void Stg40_SpawnFixedHazards(void);
int Stg40_GetRegionCells(u_char (*tbl)[2], int v);
void Stg40_SpawnHazardAtRandom(u_char (*tbl)[2], int a1, int a2);
void Stg40_SpawnRandomHazards(void);
Stg40Ent48 *Stg40_FindEntAt(short x, short y);
void Stg40_RevealAllEnts(void);
int Stg40_IsEntAdjacent(Stg40Ent48 *a, Stg40Ent48 *b);
int Stg40_CheckEncounter(void);
int Stg40_DeltaToOctant(int dx, int dy);
void Stg40_ObjSetAnim();
void Stg40_ObjSetAnimIfNew(Actor *a0, int a1);
int Stg40_ObjWaitAnim(Actor *a0);
int Stg40_ObjWaitAnimOrSkip(Actor *a0);
void Stg40_LoadEventTiles(int a0);
int Stg40_CheckEventTile(void);
void Stg40_ObjQueueFiles(Stg40ActWork *a0, int a1, int a2);
void Stg40_SetBeetlePart(int i, int item, u_char status);
int Stg40_GetBeetlePart();
int Stg40_GetPartLevel(int slot);
void Stg40_SetPartBroken(int i, u_char status);
void Stg40_DamageBeetle(int n);
int Stg40_ListUsableItems(Stg40ItemReq *a);
int Stg40_ListPartyDigi(int mode);

#endif /* STAG4000_SPAWN_H */
