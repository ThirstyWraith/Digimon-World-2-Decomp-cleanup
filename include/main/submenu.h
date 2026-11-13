#ifndef MAIN_SUBMENU_H
#define MAIN_SUBMENU_H

#include "main/game.h"

/* Functions src/main/submenu.c defines. */
extern void Gfx_SetPartsPalette(GfxPart *, s32, s32);
void Menu_SubMenuInit(Actor *arg0, s32 argument);
void Menu_SubMenuTask(Actor *a);
void Menu_SubMenuDraw(Actor *actor);

#endif /* MAIN_SUBMENU_H */
