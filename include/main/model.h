#ifndef MAIN_MODEL_H
#define MAIN_MODEL_H

#include "main/game.h"

/* Functions src/main/model.c defines. */
ActorModel *Gfx_AttachModel(Actor *a0, s32 id);
void Gfx_CalcModelBoneMatrices(Actor *a0);
void Gfx_DrawTexModel(Actor *a0, s32 mode);
void Gfx_DrawWireModel(Actor *a0, s32 mode, CVECTOR *col);
void Actor_UpdateTransform(Actor *arg0);
s32 Actor_ProjectToScreen(Actor *a0);
void Actor_RefreshTransform(Actor *arg0);
void Actor_InitTransform(Actor *a0, s32 *a1, s32 a2);
void Actor_StepAxisMotion(AxisMotion *a0, s32 a1);
s32 Actor_ApplyAxisMotion(Actor *a0, s32 i);
s32 Actor_ApplyAxisMotionRev(Actor *a0, s32 i);
void Actor_SetAxisMotion(Actor *arg0, s32 arg1, AxisMotion *arg2);
void Actor_StopAxisMotion(Actor *arg0, s32 arg1);
void Gfx_CalcNormalColors(const GfxVectorBank *v, ActorModel *o);
void Gfx_AddTrisGT3(GfxModelTriGT3 *t, s32 n, ActorModel *s, s32 mode);
void Gfx_AddQuadsGT4(ModelQuadGT4 *t, s32 n, ActorModel *s, s32 mode);
s32 Gfx_ProjectModelVerts(const GfxVectorBank *v, ActorModel *o, s32 noCheck);
s32 Gfx_IsOriginOffscreen(void);
void Gfx_DrawWireTris(GfxModelTriGT3 *t, s32 n, ActorModel *o, CVECTOR *col);
void Gfx_DrawWireQuads(ModelQuadGT4 *q, s32 n, ActorModel *o, CVECTOR *col);

#endif /* MAIN_MODEL_H */
