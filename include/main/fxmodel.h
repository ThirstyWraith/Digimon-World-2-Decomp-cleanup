#ifndef MAIN_FXMODEL_H
#define MAIN_FXMODEL_H

#include "main/156C.h"

/* Init arguments and work are the same 0x1C-byte record. */
typedef struct {
    int modelFile;
    int animFile;
    Vec3 pos;
    int facing;
    int duration;
} FxModelWork;

/* Functions src/main/fxmodel.c defines. */
void Fx_ModelInit(Actor *arg0, int argument);
void Fx_ModelTask(Actor *arg0);
void Fx_ModelDraw(Actor *arg0);

#endif /* MAIN_FXMODEL_H */
