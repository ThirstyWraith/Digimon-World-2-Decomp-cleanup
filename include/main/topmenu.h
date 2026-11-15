#ifndef MAIN_TOPMENU_H
#define MAIN_TOPMENU_H

#include "main/game.h"

/* Functions src/main/topmenu.c defines. */
void Text_OpenDesc(void *arg0, TextDesc *arg1);
void Text_OpenPacked(void *arg0, int arg1, u_int arg2, Halves arg3);
int Text_PrintIdList(int *a0, TextIdListEntry *a1, u_int a2);
void Text_PrintList(int *a0, Halves *a1, const void *const *a2, u_int a3);
int Text_WaitYesNo(int);
int Math_RampToOne(Actor *arg0, int *arg1);
int Math_RampToZero(Actor *arg0, int *arg1);
void Menu_SetPartsGridPos(void *arg0, int mask, const short *cursor, const MenuGridLayout *grid);
void Gfx_SetPartsPalette(GfxPart *p, int mask, int v);
void Menu_SetPartsPos(GfxPart *p, int mask, u_short *xy);
int Menu_BlinkOrHideParts(GfxPart *p, int mask, int n);
int Menu_MoveGridCursor(short *a0, short *a1, int a2);
int Menu_MoveGridCursorP1(short *arg0, short *arg1);
int Menu_ScrollToShow(int *arg0, int arg1, int arg2);
int Menu_GridIndexColMajor(short *arg0, short *arg1);
int Menu_GridIndexRowMajor(short *arg0, short *arg1);
void *Cd_GetFileEntrySubPtr(int arg0, int arg1);
void Text_FormatNumber(u_char *out, int val, int width);
void Menu_TopMenuInit(Actor *arg0, int argument);
void Menu_TopMenuTask(Actor *a0);
void Menu_TopMenuDraw(Actor *actor);

#endif /* MAIN_TOPMENU_H */
