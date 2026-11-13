#ifndef MAIN_PORTRAIT_H
#define MAIN_PORTRAIT_H

#include "main/game.h"

/* Work allocated by Text_PortraitDesc (0x18 bytes). */
typedef struct {
    s32 imageFile;
    s32 flipped;
    s32 step;
    s32 hideMask;
    s32 delay;
    s32 palette;
} TextPortraitWork;

/* Functions src/main/portrait.c defines. */
void Text_PortraitInit(Actor *arg0, s32 argument);
void Text_PortraitTask(Actor *a0);
void Text_PortraitDraw(Actor *a0);
void Text_PortraitSetImage(Actor *arg0, s32 arg1);

#endif /* MAIN_PORTRAIT_H */
