#ifndef MAIN_SKILLLIST_H
#define MAIN_SKILLLIST_H

#include "main/game.h"

/* Functions src/main/skilllist.c defines. */
void Menu_SkillListBuildTabs();
void Menu_SkillListOpenNames(MenuSkillListWork *w, s32 arg1);
void Menu_SkillListInit(Actor *arg0, s32 argument);
void Menu_SkillListTask(Actor *a0);
void Menu_SkillListDraw(Actor *actor);

#endif /* MAIN_SKILLLIST_H */
