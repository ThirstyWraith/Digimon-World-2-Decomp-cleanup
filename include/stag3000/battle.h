#ifndef STAG3000_BATTLE_H
#define STAG3000_BATTLE_H

/* Functions src/stag3000/battle.c defines. */
void Stg30_BattleWonUpdate(Actor *a0);
void Stg30_SetDigiAction(Actor *a0, int a1, int a2);
void Stg30_ShowPartyFighters(Actor *a0);
void Stg30_ShowAllFighters(Actor *a0);
void Stg30_ResetAllFightersHome(Actor *a0);
int Stg30_HasTechOrNew(DigiRosterEntry *a0, short *a1, u_char id);
int Stg30_EvoLvlCanLearnTech(int a0, u_char a1);
void Stg30_BattleLostUpdate(Actor *a0);
void Stg30_ResetPartyStats(void);
void Stg30_BattleUpdate(Actor *a0);
void Stg30_BattleDestroy(Actor *a0);

#endif /* STAG3000_BATTLE_H */
