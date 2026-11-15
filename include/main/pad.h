#ifndef MAIN_PAD_H
#define MAIN_PAD_H

#include "main/game.h"

/* Functions src/main/pad.c defines. */
void Pad_Init(void);
void Pad_ResetButtons(PadButtons *arg0);
void Pad_UpdateButtons(PadButtons *p, u_char *buf);
void Pad_PollPort(PadBuf *a0, int i);
int Pad_GetButtonState(int arg0, int arg1, int arg2);
void Pad_Update(void);

#endif /* MAIN_PAD_H */
