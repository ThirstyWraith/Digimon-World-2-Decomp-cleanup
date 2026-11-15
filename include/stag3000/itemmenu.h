#ifndef STAG3000_ITEMMENU_H
#define STAG3000_ITEMMENU_H

/* Functions src/stag3000/itemmenu.c defines. */
void Stg30_ItemMenuUpdate(Actor *a0);
void Stg30_ItemMenuBuildLists(Actor *a0);
void Stg30_OpenItemText(void *a0, int id, int color, TextPos pos, int name, int delay);
int Stg30_ItemToSkillId(int c);
void Stg30_ItemMenuInit(Actor *a0, int argument);
void Stg30_ItemMenuDraw(Actor *a0);

#endif /* STAG3000_ITEMMENU_H */
