#ifndef STAG2000_MSGWIN_H
#define STAG2000_MSGWIN_H

/* Functions src/stag2000/msgwin.c defines. */
void Stg20_MsgWinInit(Actor *a, int v);
void Stg20_MsgWinUpdate(Actor *a);
void Stg20_MsgWinDestroy(Actor *a);
void Stg20_MsgWinDraw(Actor *a);
void Stg20_MsgWinClear(void);
void Stg20_MsgWinShowSkillDesc(int id);
void Stg20_MsgWinShowSysMsg(int id);
void Stg20_MsgWinShowDigiMsg(int text, int digi);
int Stg20_MsgWinGetChoice(void);

#endif /* STAG2000_MSGWIN_H */
