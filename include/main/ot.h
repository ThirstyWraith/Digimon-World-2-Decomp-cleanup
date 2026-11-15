#ifndef MAIN_OT_H
#define MAIN_OT_H

#include "main/game.h"

/* Functions src/main/ot.c defines. */
void Gpu_SetLayerOtPtrs(void);
void Gpu_SetOtLayout(int arg0);
void Gpu_ClearOt(int arg0);
int Gpu_DrawOt(int arg0);
void Gpu_SkipEmptyOtEntries(int arg0);

#endif /* MAIN_OT_H */
