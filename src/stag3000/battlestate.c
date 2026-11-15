#include "common.h"
#include "stag3000/stag3000.h"
#include "stag3000/battlestate.h"

int Stg30_GetSkillEffectKind(int id) {
    int r = Skill_GetPower(id);

    if (r > 0) {
        return 0;
    }
    if (r < 0) {
        return 1;
    }
    if (Skill_GetCureFlags(id) & REVIVE_AND_FULL_HEAL) {
        return 3;
    }
    return 2;
}

int Stg30_TargetFirst(int team, int flag, int mode) {
    int i;
    int lo = team * 3;

    for (i = lo; i < lo + 3; i++) {
        if (Stg30_Battle.digis[i].digiId != 0 && (mode == 3 || Stg30_Battle.digis[i].hp != 0)) {
            if (flag == 0 || !(Stg30_Battle.statusFlags[i] & STATUS_UNTARGETABLE)) {
                return i;
            }
        }
    }
    return lo;
}

int Stg30_TargetPrev(int team, int cur, int flag, int mode) {
    int i;
    int lo = team * 3;

    for (i = cur - 1; i >= lo; i--) {
        if (Stg30_Battle.digis[i].digiId != 0 && (mode == 3 || Stg30_Battle.digis[i].hp != 0)) {
            if (flag == 0 || !(Stg30_Battle.statusFlags[i] & STATUS_UNTARGETABLE)) {
                return i;
            }
        }
    }
    return cur;
}

int Stg30_TargetNext(int team, int cur, int flag, int mode) {
    int i;

    for (i = cur + 1; i < team * 3 + 3; i++) {
        if (Stg30_Battle.digis[i].digiId != 0 && (mode == 3 || Stg30_Battle.digis[i].hp != 0)) {
            if (flag == 0 || !(Stg30_Battle.statusFlags[i] & STATUS_UNTARGETABLE)) {
                return i;
            }
        }
    }
    return cur;
}

void Stg30_TurnOrderClear(void) {
    int v = -1;
    int i;

    for (i = 11; i >= 0; i--) {
        Stg30_TurnOrder[i] = v;
    }
}

void Stg30_TurnOrderInsert(int idx, int v) {
    int i;

    for (i = 10; i >= idx; i--) {
        Stg30_TurnOrder[i + 1] = Stg30_TurnOrder[i];
    }
    Stg30_TurnOrder[idx] = v;
}

void Stg30_TurnOrderRemove(int i) {
    for (; i < 11; i++) {
        Stg30_TurnOrder[i] = Stg30_TurnOrder[i + 1];
    }
}

int Stg30_TurnOrderFind(int v) {
    int i;

    for (i = 0; i < 12; i++) {
        if (v == Stg30_TurnOrder[i]) {
            return i;
        }
    }
    return -1;
}

int Stg30_TurnOrderFreeIndex(void) {
    int i;

    for (i = 0; i < 12; i++) {
        if (Stg30_TurnOrder[i] == -1) {
            return i;
        }
    }
    return i - 1;
}

int Stg30_TurnOrderGet(int i) {
    return Stg30_TurnOrder[i];
}

void Stg30_SaveFighterStates(void) {
    int i;

    for (i = 0; i < 6; i++) {
        Stg30_FighterStateBackup.digis[i] = Stg30_Battle.digis[i];
        Stg30_FighterStateBackup.statusFlags[i] = Stg30_Battle.statusFlags[i];
        Stg30_FighterStateBackup.debuffed[i] = Stg30_Battle.debuffed[i];
        Stg30_FighterStateBackup.buffed[i] = Stg30_Battle.buffed[i];
        Stg30_FighterStateBackup.attackCur[i] = Stg30_Battle.attackCur[i];
        Stg30_FighterStateBackup.defenseCur[i] = Stg30_Battle.defenseCur[i];
        Stg30_FighterStateBackup.speedCur[i] = Stg30_Battle.speedCur[i];
    }
}

void Stg30_RestoreFighterStates(void) {
    int i;

    for (i = 0; i < 6; i++) {
        Stg30_Battle.digis[i] = Stg30_FighterStateBackup.digis[i];
        Stg30_Battle.statusFlags[i] = Stg30_FighterStateBackup.statusFlags[i];
        Stg30_Battle.debuffed[i] = Stg30_FighterStateBackup.debuffed[i];
        Stg30_Battle.buffed[i] = Stg30_FighterStateBackup.buffed[i];
        Stg30_Battle.attackCur[i] = Stg30_FighterStateBackup.attackCur[i];
        Stg30_Battle.defenseCur[i] = Stg30_FighterStateBackup.defenseCur[i];
        Stg30_Battle.speedCur[i] = Stg30_FighterStateBackup.speedCur[i];
    }
}
