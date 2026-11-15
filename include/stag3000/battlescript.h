#ifndef STAG3000_BATTLESCRIPT_H
#define STAG3000_BATTLESCRIPT_H

/* Functions src/stag3000/battlescript.c defines. */
void Stg30_BuildGuardScript(int idx);
int Stg30_PrepareAction(int idx);
void Stg30_BattleScriptTask(Actor *a0);

#endif /* STAG3000_BATTLESCRIPT_H */
