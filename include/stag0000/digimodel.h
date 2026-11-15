#ifndef STAG0000_DIGIMODEL_H
#define STAG0000_DIGIMODEL_H

/* Functions src/stag0000/digimodel.c defines. */
void Stg00_DigiModelInit(Actor *arg0, int argument);
void Stg00_SpawnSkillCastFx(Actor *arg0, int arg1);
void Stg00_SpawnSkillHitFx(Actor *arg0);
void Stg00_HitReactUpdate(Actor *arg0, int arg1, int arg2);
void Stg00_ResetToHomePos(Actor *arg0);
void Stg00_DigiModelTask(Actor *arg0);
void Stg00_DigiModelDraw(Actor *arg0);

#endif /* STAG0000_DIGIMODEL_H */
