#ifndef MAIN_GPU_H
#define MAIN_GPU_H

#include "main/156C.h"

/* SDK upload accepts pixel/CLUT storage; the transfer consumes raw words. */
s32 LoadImage(const RECT *rect, const void *pixels);

/* Functions src/main/gpu.c defines. */
void Gpu_ClearScreens(void);
void Gpu_SetBgClearColor(s32 a0, s32 a1, s32 a2);
void Gpu_DisableBgClear(void);
void Gpu_InitDoubleBuffer(s32 w, s32 h, s32 mode, s32 inter);

#endif /* MAIN_GPU_H */
