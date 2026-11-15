#ifndef STAG4000_OBJ_H
#define STAG4000_OBJ_H

/* Functions src/stag4000/obj.c defines. */
void Stg40_SetLights(Blk16 *l, int r, int g, int b);
void Stg40_ObjStartFlash(Actor *a0, u_char a1);
void Stg40_SetModelTint(Actor *a0, u_char on, u_char r, u_char g, u_char b);
int Stg40_ObjAnimDone(Actor *a0);
int Stg40_ObjStepMove(Stg40Ent48 *e);
void Stg40_ObjInit(Actor *a0, int argument);
void Stg40_ObjUpdate(Actor *a0);
void Stg40_ObjDraw(Actor *a0);

#endif /* STAG4000_OBJ_H */
