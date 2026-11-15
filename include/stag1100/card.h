#ifndef STAG1100_CARD_H
#define STAG1100_CARD_H

/* Functions src/stag1100/card.c defines. */
void Stg11_CardInitHeader(void);
u_char *Stg11_CardGetDataBuf(void);
u_char *Stg11_CardGetTransferBuf(void);
void Stg11_CardSetTitle(const u_char *arg0);
void Stg11_CardStartOp(u_char arg0, int arg1);
int Stg11_CardGetResult(void);
void Stg11_CardSetFileName(const u_char *arg0, u_char arg1);
int Stg11_CardGetProgress(int arg0);
int Stg11_CardChecksum(Stg11SaveWork *arg0);
int Stg11_CardFileOp(Stg11SaveWork *arg0, int arg1, int arg2);
int Stg11_CardAsyncOp(Stg11SaveWork *arg0, int arg1, int arg2);
void Stg11_CardRunOp(Actor *arg0, int arg1);
void Stg11_CardTaskInit(Actor *task, int argument);
void Stg11_CardTaskUpdate(Actor *arg0);
void Stg11_CardTaskDestroy(Actor *arg0);
void Stg11_CardTaskDraw(Actor *task);

#endif /* STAG1100_CARD_H */
