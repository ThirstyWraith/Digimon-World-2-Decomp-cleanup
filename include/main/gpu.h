#ifndef MAIN_GPU_H
#define MAIN_GPU_H

#include "main/156C.h"

/* SDK upload accepts pixel/CLUT storage; the transfer consumes raw words. */
int LoadImage(const RECT *rect, const void *pixels);

/* Functions src/main/gpu.c defines. */
void Gpu_ClearScreens(void);
void Gpu_SetBgClearColor(int a0, int a1, int a2);
void Gpu_DisableBgClear(void);
void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);

#endif /* MAIN_GPU_H */
