#ifndef MAIN_PARTS_H
#define MAIN_PARTS_H

#include "main/game.h"

/* Functions src/main/parts.c defines. */
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern void Gfx_DrawPartSprites(GfxPartSprite *, GfxPartOTag *);
extern void Gfx_DrawPartQuadsRot(void *, void *, int, int);
void Gfx_DrawPartSprites(GfxPartSprite *s, GfxPartOTag *ot);
void Gfx_DrawPartQuadsRot(void *arg0, void *arg1, int arg2, int arg3);
void Gfx_HidePartsByMask(GfxPart *p, int mask);
void Gfx_SetPartsScale(GfxPart *p, int a1, int a2);
void Gfx_SetPartsNumber(GfxPart *p, int mask, int n, int val);
void Gfx_DrawPartsEx(void *arg0, int arg1);
void Gfx_DrawParts(void *parts);
void Gfx_DrawPartsNoResScale(void *parts);

#endif /* MAIN_PARTS_H */
