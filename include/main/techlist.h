#ifndef MAIN_TECHLIST_H
#define MAIN_TECHLIST_H

#include "main/game.h"

/* Functions src/main/techlist.c defines. */
void Menu_TechListBuildTabs();
void Menu_TechListOpenNames(MenuTechListWork *w, int arg1);
void Menu_TechListInit(Actor *arg0, int argument);
void Menu_TechListTask(Actor *a0);
void Menu_TechListDraw(Actor *actor);

#endif /* MAIN_TECHLIST_H */
