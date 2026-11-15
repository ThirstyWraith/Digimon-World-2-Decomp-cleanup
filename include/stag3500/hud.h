#ifndef STAG3500_HUD_H
#define STAG3500_HUD_H

/* Functions src/stag3500/hud.c defines. */
void Stg35_HudUpdateSkillList(Actor *arg0);
void Stg35_HudUpdateGaugeColumn(Actor *arg0, int arg1);
void Stg35_HudUpdateGaugeBar(Actor *arg0, int arg1);
void Stg35_BattleHudDestroy(Actor *arg0);
void Stg35_BattleHudDraw(Actor *arg0);
void Stg35_HudStartGauge(int arg0, int *arg1);
int Stg35_HudGetGaugeStatus(void);
void Stg35_HudSyncHp(void);
int Stg35_HudGetGaugeLevel(void);
int Stg35_HudPeekGaugeLevel(int arg0);
void Stg35_BattleHudTask(Actor *arg0);

#endif /* STAG3500_HUD_H */
