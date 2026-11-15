#ifndef MAIN_TEXSLOT_H
#define MAIN_TEXSLOT_H

#include "main/game.h"

/* Functions src/main/texslot.c defines. */
GfxTexSlot *Gfx_GetTexSlot(int arg0);
void Gfx_InitTexSlots(void);
int Gfx_GetTimPixelMode(u_int fileId);
void Gfx_LoadTexSlotImage(GfxTexSlot *a0);
GfxTexSlot *Gfx_FindOrLoadTexSlot(int id);
void Gfx_SetTexSlotCount(int arg0);
GfxTexSlot *Gfx_ReserveTexSlot(void);
void Gfx_ReleaseTexSlot(GfxTexSlot *arg0);

#endif /* MAIN_TEXSLOT_H */
