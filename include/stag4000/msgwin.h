#ifndef STAG4000_MSGWIN_H
#define STAG4000_MSGWIN_H

/* Functions src/stag4000/msgwin.c defines. */
u_char *Stg40_NumToDigits(int i, int v);
void Stg40_MsgWinOpen(int i, int file, int a2, int a3);
void Stg40_MsgWinClose(int i);
int Stg40_MsgWinIsFinished(int i);
int Stg40_MsgWinCloseIfDone(int i);
int Stg40_MsgWinGetChoice(int i);
void Stg40_MsgWinInit(Actor *task, int argument);
void Stg40_MsgWinUpdate(Actor *a0);
void Stg40_MsgWinDraw(Actor *task);

#endif /* STAG4000_MSGWIN_H */
