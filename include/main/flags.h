#ifndef MAIN_FLAGS_H
#define MAIN_FLAGS_H

#include "main/game.h"

/* Functions src/main/flags.c defines. */
extern int Mem_TestBit(u_char *, int);
extern int Stg20_TestSpecialFlag(int);
int Mem_TestBit(u_char *arg0, int arg1);
int Flag_Test(int arg0);
int Flag_TestConds(Ent22038 *p);
void Mem_WriteBit(u_char *arg0, int arg1, int arg2);
void Digi_AddNew(int arg0);
void Flag_Set(int id, int val);
void Flag_ApplySets(FlagSetPair *p);
int Math_CycleRange(int v, int div, int lo, int hi);
int Math_PingPongRange(int v, int div, int lo, int hi);

#endif /* MAIN_FLAGS_H */
