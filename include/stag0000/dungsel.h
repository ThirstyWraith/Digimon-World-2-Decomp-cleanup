#ifndef STAG0000_DUNGSEL_H
#define STAG0000_DUNGSEL_H

/* Functions src/stag0000/dungsel.c defines. */
void Stg00_RelocPtr(u_int *arg0, u_int arg1);
int Stg00_RelocDungFile(u_int *arg0);
void Stg00_LoadDungFile(Actor *arg0, Stg00SelWork *arg1, int arg2);
void Stg00_DungSelPickDungeon(Actor *arg0, Stg00SelWork *arg1);
void Stg00_DungSelPickFloor(Actor *arg0, Stg00SelWork *arg1_);
void Stg00_DungSelPickFlag(Actor *arg0, Stg00SelWork *arg1);
void Stg00_DungSelInit(Actor *task, int argument);
void Stg00_DungSelTask(Actor *arg0);
void Stg00_DungSelDraw(Actor *task);
void Stg00_DungSelDestroy(Actor *arg0);

#endif /* STAG0000_DUNGSEL_H */
