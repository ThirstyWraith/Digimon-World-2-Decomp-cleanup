#ifndef STAG4000_AUTOMAP_H
#define STAG4000_AUTOMAP_H

/* Functions src/stag4000/automap.c defines. */
void Stg40_RevealRoom(Stg40AutomapWork *w, int x, int y);
void Stg40_AutomapSetCell(int idx, int row, int val);
void Stg40_AutomapMoveMarker(int x, int y, int ox, int oy, int dir);
void Stg40_AutomapRedraw(Stg40AutomapWork *a0);
void Stg40_ClearVisitedBits(void);
void Stg40_SyncVisitedBits(int arg0);
void Stg40_ResetVisitedCells(void);
void Stg40_AutomapRevealAll(void);
void Stg40_AutomapLoadClut(Stg40AutomapWork *a0);
void Stg40_AutomapFlush(Stg40AutomapWork *a0);
void Stg40_AutomapCycleClut(Stg40AutomapWork *a0);
void Stg40_AutomapInitTex(Stg40AutomapWork *w);
void Stg40_AutomapReleaseTex(Stg40AutomapWork *a0);
short Stg40_AutomapInitDims(Stg40AutomapWork *a0);
void Stg40_RevealCell(Stg40AutomapWork *a0, int x, int y);
void Stg40_AutomapRevealAround(Stg40AutomapWork *w);
void Stg40_AutomapDrawModes(Stg40AutomapWork *w);
void Stg40_AutomapInit(Actor *task, int argument);
void Stg40_AutomapUpdate(Actor *a0);
void Stg40_AutomapDestroy(Actor *a0);
void Stg40_AutomapDraw(Actor *a0);

#endif /* STAG4000_AUTOMAP_H */
