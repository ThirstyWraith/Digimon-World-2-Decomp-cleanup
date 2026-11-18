#include "common.h"
#include "stag3000/stag3000.h"
#include "stag3000/turn.h"

int Stg30_StatusWearOff4Masks[] = { STATUS_PARALYZED, STATUS_CONFUSED, STATUS_POISON_ATTACKER, 0 };
u_short Stg30_StatusWearOff4Labels[] = { 4, 6, 0x203, 0 };
int Stg30_StatusWearOff3Masks[] = {
    STATUS_DEMOTIVATED, STATUS_UNTARGETABLE, STATUS_POISONING_POWER, STATUS_PARALYZING_POWER,
    STATUS_CONFUSING_POWER, STATUS_ALL_TECH_WATER, STATUS_ALL_TECH_FIRE, STATUS_ALL_TECH_NATURE,
    STATUS_ALL_TECH_MACHINE, STATUS_ALL_TECH_DARKNESS, 0,
};
u_short Stg30_StatusWearOff3Labels[] = { 0xD, 0x10D, 0x1C, 0x1E, 0x20, 0x102, 0x104, 0x106, 0x108, 0x10A };

int Stg30_AiCanUseAction(int idx, int i, EnemyAi *p) {
    int v = p->actionKinds[i];

    switch (v) {
    case 1:
    case 2:
    case 3:
        if (Stg30_Battle.digis[idx].mp >= Tech_GetMpCost(Enemy_GetAiTech(p, i))) {
            return 1;
        }
    case 4:
        return 1;
    default:
        return 0;
    }
}

int Stg30_AiCheckCondition(int cond, int self) {
    int r;
    int i;
    int ret;

    r = Rand_Next();
    switch (cond) {
    case 0:
        return 1;
    case 1:
        return (r & 1) == 0;
    case 2:
        return (r % 4) == 0;
    case 3:
        return (r % 8) == 0;
    case 5:
        return Stg30_Battle.digis[3].hp != 0;
    case 4:
        return Stg30_Battle.digis[4].hp != 0;
    case 6:
        return Stg30_Battle.digis[5].hp != 0;
    case 7:
        ret = 1;
        for (i = 3; i < 6; i++) {
            if (i != self && Stg30_Battle.digis[i].hp != 0) {
                ret = 0;
            }
        }
        return ret;
    case 8:
        ret = 1;
        for (i = 3; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp != Stg30_Battle.digis[i].maxHp) {
                ret = 0;
            }
        }
        return ret;
    case 9:
        ret = 0;
        for (i = 3; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp < (short)(Stg30_Battle.digis[i].maxHp / 10)) {
                ret = 1;
            }
        }
        return ret;
    case 10:
        ret = 0;
        for (i = 3; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 &&
                (Stg30_Battle.statusFlags[i] & (STATUS_POISONED | STATUS_PARALYZED | STATUS_CONFUSED))) {

                ret = 1;
            }
        }
        return ret;
    case 11:
        ret = 0;
        for (i = 3; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.debuffed[i] != 0) {
                ret = 1;
            }
        }
        return ret;
    case 12:
        ret = 0;
        for (i = 3; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                ret = 1;
            }
        }
        return ret;
    case 13:
        ret = 0;
        for (i = 0; i < 6; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                ret = 1;
            }
        }
        return ret;
    case 14:
        ret = 0;
        for (i = 0; i < 3; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.buffed[i] != 0) {
                ret = 1;
            }
        }
        return ret;
    case 15:
        ret = 0;
        for (i = 0; i < 3; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Digi_GetType(Stg30_Battle.digis[i].digiId) == 0) {
                ret = 1;
            }
        }
        return ret;
    case 16:
        ret = 0;
        for (i = 0; i < 3; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Digi_GetType(Stg30_Battle.digis[i].digiId) == 1) {
                ret = 1;
            }
        }
        return ret;
    case 17:
        ret = 0;
        for (i = 0; i < 3; i++) {
            if (Stg30_Battle.digis[i].digiId != 0 && Digi_GetType(Stg30_Battle.digis[i].digiId) == 2) {
                ret = 1;
            }
        }
        return ret;
    }
    return 0;
}

int Stg30_PickTarget(int id, int kind, int def) {
    int i;
    int j;
    int min;
    int x;
    short v;

    switch (kind) {
    case 0:
        switch (Tech_GetTarget(id)) {
        case TARGET_MODE_ALL_ALLIES:
            return BATTLE_TARGET_ENEMY_TEAM;
            break;
        case TARGET_MODE_ALL_ENEMIES:
            return BATTLE_TARGET_PLAYER_TEAM;
            break;
        case TARGET_MODE_FIELD:
            return BATTLE_TARGET_BOTH_TEAMS;
            break;
        case TARGET_MODE_SELF:
        default:
            return def;
            break;
        }
    case 1:
        for (i = 0; i < 100; i++) {
            x = Rand_Next() % 3 + 3;
            if (Stg30_Battle.digis[x].hp != 0) {
                return x;
            }
        }
        return def;
    case 7:
        for (i = 0; i < 100; i++) {
            x = Rand_Next() % 3;
            if (Stg30_Battle.digis[x].hp != 0) {
                return x;
            }
        }
        return def;
    case 3:
        return 3;
    case 2:
        return 4;
    case 4:
        return 5;
    case 5:
        j = def;
        min = 9999;
        for (i = 3; i < 6; i++) {
            v = Stg30_Battle.digis[i].hp;
            if (v != 0 && v < min) {
                j = i;
                min = v;
            }
        }
        return j;
    case 8:
        j = 0;
        min = 9999;
        for (i = 0; i < 3; i++) {
            v = Stg30_Battle.digis[i].hp;
            if (v != 0 && v < min) {
                j = i;
                min = v;
            }
        }
        return j;
    case 6:
        for (i = 0; i < 100; i++) {
            x = Rand_Next() % 3 + 3;
            if (Stg30_Battle.digis[x].digiId != 0 && Stg30_Battle.digis[x].hp == 0) {
                return x;
            }
        }
        return x;
    }
    return def;
}

void Stg30_AiChooseEnemyTurns(void) {
    int col;

    for (col = 3; col < 6; col++) {
        DigiRosterEntry *d = &Stg30_Battle.digis[col];
        EnemyAi *p = &Stg30_Battle.enemyAi[col];
        Stg30Turn *out = &Stg30_Battle.turns[col];
        int i;

        if (d->hp != 0) {
            out->turnType = 0;
            out->target = 0;
            out->techId = 0;
            for (i = 0; i < 4; i++) {
                if (p->actionKinds[i] == 0) {
                    break;
                }
                if (Stg30_AiCanUseAction(col, i, p)) {
                    if (Stg30_AiCheckCondition(p->conditions[i], col)) {
                        int v;
                        if (p->actionKinds[i] == 4) {
                            out->turnType = TURN_GUARD;
                            break;
                        }
                        v = d->techs[p->actionKinds[i] - 1];
                        out->techId = v;
                        out->target = Stg30_PickTarget(v, p->targetModes[i], col);
                        out->turnType = Tech_GetType(out->techId) + 1;
                        out->effectKind = Stg30_GetTechEffectKind(out->techId);
                        break;
                    }
                }
            }
        }
    }
}

void Stg30_BuildTurnOrder(void) {
    int spd[6];
    int i;
    int n;
    int best;
    int bonus;
    int k;
    int slot;
    int slot2;
    int j;

    for (i = 0; i < 6; i++) {
        if (Stg30_Battle.digis[i].hp != 0 && Stg30_Battle.turns[i].turnType != 0) {
            bonus = 0;
            if (Stg30_Battle.turns[i].turnType == TURN_ATTACK && (func_8001F020(Stg30_Battle.turns[i].techId) & 8)) {
                bonus = Stg30_Battle.digis[i].speed;
            }
            spd[i] = Stg30_Battle.digis[i].speed + bonus + Rand_Next() % 11;
        } else {
            spd[i] = 0;
        }
    }
    Stg30_TurnOrderClear();
    for (i = 0; i < 6; ) {
        best = 0;
        n = 0;
        for (j = 0; j < 6; j++) {
            if (spd[j] != 0 && best < spd[j]) {
                best = spd[j];
                n = j;
            }
        }
        if (best == 0) {
            break;
        }
        i++;
        Stg30_TurnOrderInsert(Stg30_TurnOrderFreeIndex(), n);
        spd[n] = 0;
    }
    for (i = 0; i < 6; i++) {
        slot = Stg30_TurnOrderFind(i);
        k = Stg30_TurnOrderGet(slot);
        if (slot != -1) {
            switch (Stg30_Battle.turns[i].turnType) {
            case TURN_COUNTER_ATTACK:
                Stg30_TurnOrderRemove(slot);
                Stg30_TurnOrderInsert(Stg30_TurnOrderFreeIndex(), i);
                break;
            case TURN_INTERRUPT:
                Stg30_TurnOrderRemove(slot);
                break;
            case TURN_GUARD:
                Stg30_TurnOrderRemove(slot);
                Stg30_TurnOrderInsert(0, k);
                break;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.turns[i].techId != 0 &&
            (func_8001F020(Stg30_Battle.turns[i].techId) & 0x20)) {
            slot2 = Stg30_TurnOrderFind(i);
            if (slot2 != -1) {
                Stg30_TurnOrderRemove(slot2);
                Stg30_TurnOrderInsert(Stg30_TurnOrderFreeIndex(), i);
            }
        }
    }
    if (Stg30_Battle.turns[Stg30_TurnOrderGet(0)].turnType == TURN_COUNTER_ATTACK) {
        Stg30_Battle.turns[Stg30_TurnOrderGet(0)].turnType = TURN_ATTACK;
    }
}

int Stg30_CompareTypes(int a, int b) {
    if (a == b) {
        return NEUTRAL;
    }
    if (a == DIGIMON_TYPE_DATA && b == DIGIMON_TYPE_VACCINE) {
        return ADVANTAGE;
    }
    if (a == DIGIMON_TYPE_VACCINE && b == DIGIMON_TYPE_VIRUS) {
        return ADVANTAGE;
    }
    if (a == DIGIMON_TYPE_VIRUS && b == DIGIMON_TYPE_DATA) {
        return ADVANTAGE;
    }
    return DISADVANTAGE;
}

int Stg30_UpdateTurnStatus(int idx) {
    u_char buf[12];
    int i;
    int n;
    int tech;
    int t;

    Stg30_Battle.statusMsg = 0;
    for (i = 0; Stg30_StatusWearOff4Masks[i] != 0; i++) {
        if ((Stg30_Battle.statusFlags[idx] & Stg30_StatusWearOff4Masks[i]) && (Rand_Next() % 4) == 0) {
            Stg30_Battle.statusFlags[idx] -= Stg30_StatusWearOff4Masks[i];
            Stg30_Battle.statusMsg = Stg30_StatusWearOff4Labels[i];
        }
    }
    for (i = 0; Stg30_StatusWearOff3Masks[i] != 0; i++) {
        if ((Stg30_Battle.statusFlags[idx] & Stg30_StatusWearOff3Masks[i]) && (Rand_Next() % 3) == 0) {
            Stg30_Battle.statusFlags[idx] -= Stg30_StatusWearOff3Masks[i];
            Stg30_Battle.statusMsg = Stg30_StatusWearOff3Labels[i];
        }
    }
    if (Stg30_Battle.statusFlags[idx] & STATUS_CONFUSED) {
        n = 0;
        for (i = 0; i < 12; i++) {
            if (Stg30_Battle.digis[idx].techs[i] == 0) {
                break;
            }
            if (Tech_GetCastAnim(Stg30_Battle.digis[idx].techs[i]) == 0) {
                buf[n++] = Stg30_Battle.digis[idx].techs[i];
            }
        }
        if (n == 0) {
            Stg30_Battle.turns[idx].turnType = 0;
            Stg30_Battle.turns[idx].target = 0;
            Stg30_Battle.turns[idx].techId = 0;
            Stg30_Battle.turns[idx].effectKind = 0;
            return 0;
        }
        tech = buf[Rand_Next() % n];
        n = Tech_GetTarget(tech);
        do {
            switch (n) {
            case TARGET_MODE_SELF:
            default:
                t = idx;
                break;
            case TARGET_MODE_SINGLE_ALLY:
                if (IS_PLAYER_SLOT(idx)) {
                    t = Rand_Next() % 3;
                } else {
                    t = Rand_Next() % 3 + 3;
                }
                break;
            case TARGET_MODE_SINGLE_ENEMY:
                if (IS_PLAYER_SLOT(idx)) {
                    t = Rand_Next() % 3;
                } else {
                    t = Rand_Next() % 3 + 3;
                }
                break;
            case TARGET_MODE_ALL_ALLIES:
            case TARGET_MODE_ALL_ENEMIES:
                if (IS_PLAYER_SLOT(idx)) {
                    t = BATTLE_TARGET_PLAYER_TEAM;
                } else {
                    t = BATTLE_TARGET_ENEMY_TEAM;
                }
                break;
            case TARGET_MODE_FIELD:
                t = BATTLE_TARGET_BOTH_TEAMS;
                break;
            }
        } while ((n == TARGET_MODE_SINGLE_ALLY || n == TARGET_MODE_SINGLE_ENEMY) && Stg30_Battle.digis[t].hp == 0);
        Stg30_Battle.turns[idx].turnType = TURN_ATTACK;
        Stg30_Battle.turns[idx].techId = tech;
        Stg30_Battle.turns[idx].target = t;
        Stg30_Battle.turns[idx].effectKind = Stg30_GetTechEffectKind(tech);
    }
    return 1;
}
