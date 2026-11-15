#ifndef STAG2000_WALKER_H
#define STAG2000_WALKER_H

/* Functions src/stag2000/walker.c defines. */
Actor *Stg20_FindWalkerByDigiId(int id);
void Stg20_WalkerWarpToCell(Actor *a, Stg20Pos2 *pos);
int Stg20_WalkerIsPathDone(Actor *a);
void Stg20_WalkerSetAnim(Actor *a, int anim);
void Stg20_WalkerInit(Actor *a, int argument);
void Stg20_WalkerGetInput(Actor *a);
int Stg20_InputToDir(Actor *a);
void Stg20_WalkerFaceDir(Actor *a, int i);
void Stg20_WalkerHalt(Actor *a);
void Stg20_WalkerUpdate(Actor *a);
void Stg20_WalkerDraw(Actor *a);

#endif /* STAG2000_WALKER_H */
