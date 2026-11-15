#ifndef STAG3000_RESULT_H
#define STAG3000_RESULT_H

/* Functions src/stag3000/result.c defines. */
void Stg30_ResultInit(Actor *a0, int argument);
u_char *Stg30_NumToDigits(u_char *out, int n);
void Stg30_LevelUpStats(DigiRosterEntry *e);
void Stg30_ResultUpdate(Actor *a0);
void Stg30_ResultDestroy(Actor *a0);
void Stg30_ResultDraw(Actor *a0);

#endif /* STAG3000_RESULT_H */
