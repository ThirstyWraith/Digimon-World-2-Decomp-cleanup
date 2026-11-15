#ifndef STAG4000_FLOOR_H
#define STAG4000_FLOOR_H

/* Functions src/stag4000/floor.c defines. */
void Stg40_ScrollFollow(Stg40Loc *loc);
void Stg40_ScrollTo(int a0, int a1, int a2);
void Stg40_ScrollToFollow(Stg40Loc *loc, int a1);
int Stg40_IsScrollDone(void);
void Stg40_ScrollStep(Actor *a0);
void Stg40_ScrollUpdate(Actor *a0);
int Stg40_Max4(int a, int b, int c, int d);
int Stg40_Min4(int a, int b, int c, int d);
void Stg40_FillTileCache(Stg40FloorWork *arg0);
void Stg40_MapPosToWorld(int x, int z, int y, GfxQuadVert *out);
int Stg40_DrawTileWalls(Stg40FloorWork *w, int pkt, int x, int y);
int Stg40_DrawTileTop(Stg40FloorWork *w, int pkt, int x, int y);
void Stg40_DrawFloorTiles(Stg40FloorWork *w);
void Stg40_FloorInit(Actor *a0, int argument);
void Stg40_FloorUpdate(Actor *a0);
void Stg40_FloorDraw(Actor *a0);

#endif /* STAG4000_FLOOR_H */
