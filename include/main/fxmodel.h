#ifndef MAIN_FXMODEL_H
#define MAIN_FXMODEL_H

#include "main/156C.h"

/* Init arguments and work are the same 0x1C-byte record. */
typedef struct {
    s32 modelFile;
    s32 animFile;
    Vec3 pos;
    s32 facing;
    s32 duration;
} FxModelWork;

/* Functions src/main/fxmodel.c defines. */
void Fx_ModelInit(Actor *arg0, s32 argument);
void Fx_ModelTask(Actor *arg0);
void Fx_ModelDraw(Actor *arg0);

#endif /* MAIN_FXMODEL_H */
