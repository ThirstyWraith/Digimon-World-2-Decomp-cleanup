#ifndef MAIN_PORTRAIT_H
#define MAIN_PORTRAIT_H

#include "main/game.h"

/* Work allocated by Text_PortraitDesc (0x18 bytes). */
typedef struct {
    int imageFile;
    int flipped;
    int step;
    int hideMask;
    int delay;
    int palette;
} TextPortraitWork;

/* Functions src/main/portrait.c defines. */
void Text_PortraitInit(Actor *arg0, int argument);
void Text_PortraitTask(Actor *a0);
void Text_PortraitDraw(Actor *a0);
void Text_PortraitSetImage(Actor *arg0, int arg1);

#endif /* MAIN_PORTRAIT_H */
