#ifndef STAG3000_TECHMENU_H
#define STAG3000_TECHMENU_H

/* Functions src/stag3000/techmenu.c defines. */
void Stg30_TechMenuBuildLists(void);
void Stg30_OpenTechText(void *a0, int id, int color, TextPos pos, int name, int delay);
void Stg30_TechMenuUpdate(Actor *a0);
void Stg30_TechMenuDraw(Actor *a0);

#endif /* STAG3000_TECHMENU_H */
