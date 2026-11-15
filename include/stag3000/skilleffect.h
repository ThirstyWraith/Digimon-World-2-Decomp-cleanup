#ifndef STAG3000_SKILLEFFECT_H
#define STAG3000_SKILLEFFECT_H

/* Functions src/stag3000/skilleffect.c defines. */
void Stg30_RetargetAction(void);
int Stg30_CompareSpecialty(int a, int b);
int Stg30_GetFloorSpecialty(void);
int Stg30_ApplySkillStatus(int attacker, int target, int tech, short *p4, short *p5);
void Stg30_StatDebuff(short *max, short *b, short *c);
void Stg30_StatBuff(short *max, short *b, short *c);
int Stg30_SkillHitCheck(int idx, short *tgt, int n, int id);

#endif /* STAG3000_SKILLEFFECT_H */
