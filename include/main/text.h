#ifndef MAIN_TEXT_H
#define MAIN_TEXT_H

#include "main/game.h"

/* Functions src/main/text.c defines. */
void Text_PushReturn(int arg0);
int Text_PopReturn(void);
void Text_LoadFontsTask(Actor *a0);
void Text_UpdateAllBoxes(Actor *a0);
void Text_Close(int *slot);
void Text_Open(void *arg0, TextOpenArgs *arg1);
int Text_IsFinished(int id);
void Text_SetColor(int a0, int a1);
void Text_SetInputPad(int a0, int a1);
void Text_SetOtLayer(int a0, int a1);
void Text_OpenById(void *a0, int a1, int a2, Halves a3);
void Text_OpenMsgClearChoice(void *arg0, int arg1);
void Mem_FillWordsNeg1(int *arg0, int arg1);
void Text_CloseArray(int *arg0, int arg1);

#endif /* MAIN_TEXT_H */
