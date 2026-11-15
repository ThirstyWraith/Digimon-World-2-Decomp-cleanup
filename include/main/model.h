#ifndef MAIN_MODEL_H
#define MAIN_MODEL_H

#include "main/game.h"

/* Functions src/main/model.c defines. */
ActorModel *Gfx_AttachModel(Actor *a0, int id);
void Gfx_CalcModelBoneMatrices(Actor *a0);
void Gfx_DrawTexModel(Actor *a0, int mode);
void Gfx_DrawWireModel(Actor *a0, int mode, CVECTOR *col);
void Actor_UpdateTransform(Actor *arg0);
int Actor_ProjectToScreen(Actor *a0);
void Actor_RefreshTransform(Actor *arg0);
void Actor_InitTransform(Actor *a0, int *a1, int a2);
void Actor_StepAxisMotion(AxisMotion *a0, int a1);
int Actor_ApplyAxisMotion(Actor *a0, int i);
int Actor_ApplyAxisMotionRev(Actor *a0, int i);
void Actor_SetAxisMotion(Actor *arg0, int arg1, AxisMotion *arg2);
void Actor_StopAxisMotion(Actor *arg0, int arg1);
void Gfx_CalcNormalColors(const GfxVectorBank *v, ActorModel *o);
void Gfx_AddTrisGT3(GfxModelTriGT3 *t, int n, ActorModel *s, int mode);
void Gfx_AddQuadsGT4(ModelQuadGT4 *t, int n, ActorModel *s, int mode);
int Gfx_ProjectModelVerts(const GfxVectorBank *v, ActorModel *o, int noCheck);
int Gfx_IsOriginOffscreen(void);
void Gfx_DrawWireTris(GfxModelTriGT3 *t, int n, ActorModel *o, CVECTOR *col);
void Gfx_DrawWireQuads(ModelQuadGT4 *q, int n, ActorModel *o, CVECTOR *col);

#endif /* MAIN_MODEL_H */
