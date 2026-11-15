#ifndef MAIN_ANIM_H
#define MAIN_ANIM_H

#include "main/game.h"

/* Functions src/main/anim.c defines. */
void Anim_SetModelAnim(Actor *a, int n);
void Anim_SetModelAnimFile(Actor *arg0, int arg1, int arg2);
int Anim_HasModelAnim(Actor *a0, int n);
void Anim_StepModelAnim(Actor *a);
void Gfx_ResetModelBones(Actor *a0);
void Gfx_AddFlatQuad3D(GfxQuadColor *col, GfxQuadVert *v, int flags, int idx);
void Gfx_InitLights(void);
int Gfx_AnimAllowsBlink(int arg0);
void Gfx_AnimateModelTex(Actor *a0);

#endif /* MAIN_ANIM_H */
