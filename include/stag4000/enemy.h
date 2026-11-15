#ifndef STAG4000_ENEMY_H
#define STAG4000_ENEMY_H

/* Functions src/stag4000/enemy.c defines. */
int Stg40_AiPathFlee(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathToTarget(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathChase(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathChaseInRoom(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiTryStep(Stg40Ent48 *e, int mode);

#endif /* STAG4000_ENEMY_H */
