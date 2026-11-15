#ifndef STAG3000_TECHEFFECT_H
#define STAG3000_TECHEFFECT_H

/* Functions src/stag3000/techeffect.c defines. */
void Stg30_RetargetAction(void);
int Stg30_CompareElement(int a, int b);
int Stg30_GetFloorElement(void);
int Stg30_ApplyTechStatus(int attacker, int target, int tech, short *p4, short *p5);
void Stg30_StatDebuff(short *max, short *b, short *c);
void Stg30_StatBuff(short *max, short *b, short *c);
int Stg30_TechHitCheck(int idx, short *tgt, int n, int id);

#endif /* STAG3000_TECHEFFECT_H */
