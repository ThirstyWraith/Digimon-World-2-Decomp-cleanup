#include "common.h"
#include "main/tech.h"
#include "stag3000/stag3000.h"
#include "stag3000/techeffect.h"

int Stg30_CureStatusMasks[] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x800, 0x400, 0x100, 0x200, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000,
};
short Stg30_CureStatusLabels[] = { 2, 4, 6, 0xD, 0, 0, 5, 0x1C, 5, 3, 0x1E, 0x20, 7, 9, 0xB, 0x19, 0, 0 };
int Stg30_RepeatTechCount = 0;

void Stg30_RetargetAction(void) {
    int idx = Stg30_TurnOrderGet(0);
    Stg30Turn *e = &Stg30_Battle.turns[idx];
    int fl = func_8001F044(e->techId);
    int lo;
    int n;
    int i;
    int t;
    int cnt;
    int max;
    int best;
    int list[6];
    int k;

    if ((fl & 2) && e->turnType != TURN_COUNTER_ATTACK) {
        lo = 0;
        n = 3;
        switch (e->target) {
        case 3:
        case 4:
        case 5:
        case 8:
            lo = 3;
            break;
        case 9:
            n = 6;
            break;
        }
        for (i = 0; i < 100; i++) {
            t = Rand_Next() % n + lo;
            if (Stg30_Battle.digis[t].hp != 0) {
                break;
            }
        }
        if (i == 100) {
            t = idx;
        }
        e->target = t;
    }
    if ((fl & 4) && e->turnType == TURN_COUNTER_ATTACK) {
        e->target = idx < 3 ? 8 : 7;
    }
    if (fl & 8) {
        best = idx;
        cnt = 0;
        for (k = 0; k < 6; k++) {
            if (Stg30_Battle.digis[k].digiId != 0 && Stg30_Battle.digis[k].hp == 0) {
                list[cnt++] = k;
            }
        }
        max = 0;
        for (k = 0; k < cnt; k++) {
            if (max < Stg30_Battle.digis[list[k]].mp) {
                max = Stg30_Battle.digis[list[k]].mp;
                best = list[k];
            }
        }
        e->target = best;
    }
}

int Stg30_CompareElement(int a, int b) {
    if (a == ELEMENT_NONE) {
        return NEUTRAL;
    }
    if (b == ELEMENT_NONE) {
        return NEUTRAL;
    }
    if (a == ELEMENT_WATER && b == ELEMENT_FIRE) {
        return ADVANTAGE;
    }
    if (a == ELEMENT_FIRE && b == ELEMENT_NATURE) {
        return ADVANTAGE;
    }
    if (a == ELEMENT_NATURE && b == ELEMENT_MACHINE) {
        return ADVANTAGE;
    }
    if (a == ELEMENT_MACHINE && b == ELEMENT_DARKNESS) {
        return ADVANTAGE;
    }
    if (a == ELEMENT_DARKNESS && b == ELEMENT_WATER) {
        return ADVANTAGE;
    }
    if (a == ELEMENT_WATER && b == ELEMENT_NATURE) {
        return DISADVANTAGE;
    }
    if (a == ELEMENT_FIRE && b == ELEMENT_MACHINE) {
        return DISADVANTAGE;
    }
    if (a == ELEMENT_NATURE && b == ELEMENT_DARKNESS) {
        return DISADVANTAGE;
    }
    if (a == ELEMENT_MACHINE && b == ELEMENT_WATER) {
        return DISADVANTAGE;
    }
    if (a == ELEMENT_DARKNESS && b == ELEMENT_FIRE) {
        return DISADVANTAGE;
    }
    return NEUTRAL;
}

int Stg30_GetFloorElement(void) {
    if (Dung_State.floorElement == 0) {
        return ELEMENT_NONE;
    }
    return Dung_State.floorElement - 2;
}

int Stg30_ApplyTechStatus(int attacker, int target, int tech, short *p4, short *p5) {
    int revived;
    int flags;
    u_int already;
    int cure;
    int i;
    int old;
    int mask;
    int hit;

    revived = 0;
    flags = Tech_GetStatusFlags(tech);
    already = Stg30_Battle.statusFlags[target] & 1;
    if (flags & ONE_THIRD_POISON) {
        if ((Rand_Next() % 3) == 0) {
            Stg30_Battle.statusFlags[target] |= STATUS_POISONED;
        }
    }
    if (flags & TWO_THIRDS_POISON) {
        if (Rand_Next() % 3) {
            Stg30_Battle.statusFlags[target] |= STATUS_POISONED;
        }
    }
    if (flags & POISON_IF_COUNTERING) {
        if (Stg30_Battle.turns[attacker].turnType == TURN_COUNTER_ATTACK) {
            Stg30_Battle.statusFlags[target] |= STATUS_POISONED;
        }
    }
    if (!already) {
        if (Stg30_Battle.statusFlags[target] & STATUS_POISONED) {
            *p5 = 1;
        }
    }
    already = Stg30_Battle.statusFlags[target] >> 1;
    already &= 1;
    if (flags & ONE_THIRD_PARALYZE) {
        if ((Rand_Next() % 3) == 0) {
            Stg30_Battle.statusFlags[target] |= STATUS_PARALYZED;
        }
    }
    if (flags & TWO_THIRDS_PARALYZE) {
        if (Rand_Next() % 3) {
            Stg30_Battle.statusFlags[target] |= STATUS_PARALYZED;
        }
    }
    if (flags & PARALYZE_IF_COUNTERING) {
        if (Stg30_Battle.turns[attacker].turnType == TURN_COUNTER_ATTACK) {
            Stg30_Battle.statusFlags[target] |= STATUS_PARALYZED;
        }
    }
    if (flags & PARALYZE_IF_INTERRUPTING) {
        if (Stg30_Battle.turns[attacker].turnType == TURN_INTERRUPT) {
            Stg30_Battle.statusFlags[target] |= STATUS_PARALYZED;
        }
    }
    if (!already) {
        if (Stg30_Battle.statusFlags[target] & STATUS_PARALYZED) {
            *p5 = 3;
        }
    }
    if (Stg30_Battle.isBossFight == FALSE || target < 3) {
        already = Stg30_Battle.statusFlags[target] >> 2;
        already &= 1;
        
        if (flags & ONE_THIRD_CONFUSE) {
            if ((Rand_Next() % 3) == 0) {
                Stg30_Battle.statusFlags[target] |= STATUS_CONFUSED;
            }
        }
        if (flags & TWO_THIRDS_CONFUSE) {
            if (Rand_Next() % 3) {
                Stg30_Battle.statusFlags[target] |= STATUS_CONFUSED;
            }
        }
        if (flags & CONFUSE_IF_COUNTERING) {
            if (Stg30_Battle.turns[attacker].turnType == TURN_COUNTER_ATTACK) {
                Stg30_Battle.statusFlags[target] |= STATUS_CONFUSED;
            }
        }
        if (!already) {
            if (Stg30_Battle.statusFlags[target] & STATUS_CONFUSED) {
                *p5 = 5;
            }
        }
    }
    if (flags & ZOMBIE_ON_DEAD_TARGET) {
        if (Stg30_Battle.digis[target].hp == 0) {
            Stg30_Battle.statusFlags[target] |= STATUS_ZOMBIE;
            Stg30_Battle.digis[target].hp = 1;
            Stg30_Battle.preventFlags[target] |= (INVINCIBLE_THIS_TURN | CANT_RECOVER_HP);
            *p4 = 3;
            *p5 = 0x119;
        }
    }
    if (flags & APPLY_DEMOTIVATION) {
        Stg30_Battle.statusFlags[target] |= STATUS_DEMOTIVATED;
        *p5 = 0xC;
    }
    if (flags & APPLY_UNKNOWN_EFFECT) {
        Stg30_Battle.statusFlags[target] |= STATUS_UNKNOWN;
    }
    if (flags & MAKE_TARGET_POISONOUS) {
        Stg30_Battle.statusFlags[target] |= STATUS_POISON_ATTACKER;
        *p5 = 0x10B;
    }
    if (flags & APPLY_POISONING_POWER) {
        Stg30_Battle.statusFlags[target] |= STATUS_POISONING_POWER;
        *p5 = 0x1B;
    }
    if (flags & MAKE_TARGET_TECH_FIRE) {
        Stg30_Battle.statusFlags[target] |= STATUS_ALL_TECH_FIRE;
        *p5 = 0x103;
    }
    if (flags & MAKE_TARGET_TECH_WATER) {
        Stg30_Battle.statusFlags[target] |= STATUS_ALL_TECH_WATER;
        *p5 = 0x101;
    }
    if (flags & APPLY_PARALYZING_POWER) {
        Stg30_Battle.statusFlags[target] |= STATUS_PARALYZING_POWER;
        *p5 = 0x1D;
    }
    if (flags & APPLY_CONFUSING_POWER) {
        Stg30_Battle.statusFlags[target] |= STATUS_CONFUSING_POWER;
        *p5 = 0x1F;
    }
    if (flags & MAKE_TARGET_TECH_NATURE) {
        Stg30_Battle.statusFlags[target] |= STATUS_ALL_TECH_NATURE;
        *p5 = 0x105;
    }
    if (flags & MAKE_TARGET_TECH_MACHINE) {
        Stg30_Battle.statusFlags[target] |= STATUS_ALL_TECH_MACHINE;
        *p5 = 0x107;
    }
    if (flags & MAKE_TARGET_TECH_DARKNESS) {
        Stg30_Battle.statusFlags[target] |= STATUS_ALL_TECH_DARKNESS;
        *p5 = 0x109;
    }
    if (flags & APPLY_UNTARGETABLE) {
        Stg30_Battle.statusFlags[target] |= STATUS_UNTARGETABLE;
        *p5 = 0x10C;
    }
    if (!(Stg30_Battle.preventFlags[target] & CANT_RECOVER_STATUS)) {
        flags = Tech_GetCureFlags(tech);
        if (flags & REVIVE_AND_FULL_HEAL) {
            revived = 1;
            Stg30_Battle.digis[target].hp = Stg30_Battle.digis[target].maxHp;
            *p4 = 3;
            *p5 = 0x18;
        }
        for (cure = 1, i = 0; i < 17; cure <<= 1, i++) {
            old = Stg30_Battle.statusFlags[target];
            mask = Stg30_CureStatusMasks[i];
            hit = old & mask;
            if (flags & cure) {
                Stg30_Battle.statusFlags[target] = old & ~mask;
                if (hit) {
                    *p5 = Stg30_CureStatusLabels[i];
                }
            }
        }
    }
    return revived;
}

void Stg30_StatDebuff(short *max, short *b, short *c) {
    short half = *max / 2;

    *c = FIXED_MUL_7(*c, 0.7);
    if (*c < half) {
        *c = half;
    }
    *b = FIXED_MUL_7(*b, 0.7);
    if (*b < half) {
        *b = half;
    }
}

void Stg30_StatBuff(short *max, short *b, short *c) {
    short lim;
    short t;

    t = *c + *c / 2;
    lim = *max * 2;
    *c = t;
    if (*c > lim) {
        *c = lim;
    }
    *b += *b / 2;
    if (*b > lim) {
        *b = lim;
    }
}

int Stg30_ApplyTechDamage(int attacker, int target, int tech, short *p4, short *p5) {
    DigiRosterEntry *a = &Stg30_Battle.digis[attacker];
    DigiRosterEntry *t = &Stg30_Battle.digis[target];
    int type[2];
    int revived;
    int flags1;
    int flags2;
    int buff;
    int prevent;
    int dmg;
    int idx;
    int atk;
    int power;
    int aAtk;
    int def;
    int el;
    int tEl;
    int st;
    int hit;
    int hp;
    int gain;
    int drain;
    int steal;

    flags1 = func_8001F0E4(tech);
    flags2 = func_8001F10C(tech);
    buff = Tech_GetBuffFlags(tech);
    prevent = func_8001F158(tech);
    type[0] = Digi_GetType(a->digiId);
    dmg = 0;
    revived = 0;
    type[1] = Digi_GetType(t->digiId);
    if (prevent & APPLY_CANT_RECOVER_HP) {
        Stg30_Battle.preventFlags[target] |= CANT_RECOVER_HP;
        *p5 = 0xF;
    }
    if (prevent & APPLY_CANT_RECOVER_STATUS) {
        Stg30_Battle.preventFlags[target] |= CANT_RECOVER_STATUS;
        *p5 = 0x11;
    }
    if (prevent & PREVENT_COUNTERS_INTERRUPTS) {
        idx = Stg30_TurnOrderFind(target);
        if (idx != -1) {
            switch (Stg30_Battle.turns[target].turnType) {
            case TURN_COUNTER_ATTACK:
            case TURN_INTERRUPT:
                Stg30_TurnOrderRemove(idx);
                *p5 = 0x118;
                break;
            }
        }
    }
    if (prevent & APPLY_INVINCIBILITY) {
        Stg30_Battle.preventFlags[target] |= INVINCIBLE_THIS_TURN;
        *p5 = 0x19;
    }
    if (flags2 & TRANSFER_STATUS_EFFECTS) {
        Stg30_Battle.statusFlags[target] |= Stg30_Battle.statusFlags[attacker];
    }
    if (buff & ATTACK_DEBUFF) {
        Stg30_StatDebuff(&Stg30_Battle.attackBase[target], &t->attack, &Stg30_Battle.attackCur[target]);
        *p5 = 9;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    if (buff & ATTACK_BUFF) {
        Stg30_StatBuff(&Stg30_Battle.attackBase[target], &t->attack, &Stg30_Battle.attackCur[target]);
        *p5 = 0x15;
        Stg30_Battle.buffed[target] = TRUE;
    }
    if (buff & DEFENSE_DEBUFF) {
        Stg30_StatDebuff(&Stg30_Battle.defenseBase[target], &t->defense, &Stg30_Battle.defenseCur[target]);
        *p5 = 0xA;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    if (buff & DEFENSE_BUFF) {
        Stg30_StatBuff(&Stg30_Battle.defenseBase[target], &t->defense, &Stg30_Battle.defenseCur[target]);
        *p5 = 0x16;
        Stg30_Battle.buffed[target] = TRUE;
    }
    if (buff & SPEED_DEBUFF) {
        Stg30_StatDebuff(&Stg30_Battle.speedBase[target], &t->speed, &Stg30_Battle.speedCur[target]);
        *p5 = 0xB;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    if (buff & SPEED_BUFF) {
        Stg30_StatBuff(&Stg30_Battle.speedBase[target], &t->speed, &Stg30_Battle.speedCur[target]);
        *p5 = 0x17;
        Stg30_Battle.buffed[target] = TRUE;
    }
    if ((buff & REMOVE_DEBUFFS) && Stg30_Battle.debuffed[target] != 0) {
        t->attack = Stg30_Battle.attackBase[target];
        t->defense = Stg30_Battle.defenseBase[target];
        t->speed = Stg30_Battle.speedBase[target];
        Stg30_Battle.debuffed[target] = FALSE;
    }
    if ((buff & REMOVE_BUFFS) && Stg30_Battle.buffed[target] != 0) {
        t->attack = Stg30_Battle.attackBase[target];
        t->defense = Stg30_Battle.defenseBase[target];
        t->speed = Stg30_Battle.speedBase[target];
        Stg30_Battle.debuffed[target] = FALSE;
    }
    if ((buff & VACCINE_DEBUFF) && type[1] == DIGIMON_TYPE_VACCINE) {
        Stg30_StatDebuff(&Stg30_Battle.attackBase[target], &t->attack, &Stg30_Battle.attackCur[target]);
        Stg30_StatDebuff(&Stg30_Battle.defenseBase[target], &t->defense, &Stg30_Battle.defenseCur[target]);
        *p5 = 0x14;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    if ((buff & VIRUS_DEBUFF) && type[1] == DIGIMON_TYPE_VIRUS) {
        Stg30_StatDebuff(&Stg30_Battle.attackBase[target], &t->attack, &Stg30_Battle.attackCur[target]);
        Stg30_StatDebuff(&Stg30_Battle.defenseBase[target], &t->defense, &Stg30_Battle.defenseCur[target]);
        *p5 = 0x14;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    if ((buff & DATA_DEBUFF) && type[1] == DIGIMON_TYPE_DATA) {
        Stg30_StatDebuff(&Stg30_Battle.attackBase[target], &t->attack, &Stg30_Battle.attackCur[target]);
        Stg30_StatDebuff(&Stg30_Battle.defenseBase[target], &t->defense, &Stg30_Battle.defenseCur[target]);
        *p5 = 0x14;
        Stg30_Battle.debuffed[target] = TRUE;
    }
    do {
        if (Stg30_Battle.turns[attacker].turnType == TURN_COUNTER_ATTACK &&
            (flags1 & DMG_150_PERCENT_RETURNED)) {

            hit = Stg30_Battle.turns[attacker].hpDelta;
            dmg = hit / 2 + hit;
            t->hp = (dmg < t->hp) ? t->hp - dmg : 0;
            break;
        }
        if (flags2 & DEAL_HALF_HP_DMG) {
            dmg = t->hp / 2;
            t->hp -= dmg;
            if (t->hp == 0) {
                t->hp = 1;
            }
            break;
        }
        if ((flags2 & FULL_HEAL) && t->hp != 0) {
            dmg = t->maxHp - t->hp;
            t->hp = t->maxHp;
            break;
        }
        if (flags2 & KILL_IF_UNDER_60) {
            if (t->hp < 60) {
                dmg = t->hp;
                t->hp = 0;
            } else {
                dmg = 0;
            }
            break;
        }
        revived = Stg30_ApplyTechStatus(attacker, target, tech, p4, p5);
        atk = Tech_GetPower(tech);
        if (atk == 0 || (Stg30_Battle.preventFlags[target] & INVINCIBLE_THIS_TURN)) {
            break;
        }
        if (atk < 0) {
            if (Stg30_Battle.statusFlags[attacker] & STATUS_ZOMBIE) {
                dmg = 0;
                revived = 1;
                break;
            }
            dmg = 0;
            if (!(Stg30_Battle.preventFlags[target] & CANT_RECOVER_HP)) {
                t->hp -= atk;
                if (t->maxHp < t->hp) {
                    t->hp = t->maxHp;
                }
                dmg = atk;
            }
            break;
        }
        if (flags1 & PWR_BUILDUP_PER_USE) {
            if (Stg30_Battle.powerBuff[attacker] < 70) {
                Stg30_Battle.powerBuff[attacker] += 5;
            } else {
                Stg30_Battle.powerBuff[attacker] = 70;
            }
            atk += Stg30_Battle.powerBuff[attacker];
        } else {
            Stg30_Battle.powerBuff[attacker] = 0;
        }
        if ((flags1 & DMG_150_PERC_IF_COUNTER) && Stg30_Battle.turns[attacker].turnType == TURN_COUNTER_ATTACK) {
            atk += atk / 2;
        }
        if ((flags1 & DMG_150_PERC_IF_SELF_POISONED) && (Stg30_Battle.statusFlags[attacker] & STATUS_POISONED)) {
            atk += atk / 2;
        }
        if ((flags1 & DMG_150_PERC_IF_TARGET_INTERRUPTS) && Stg30_Battle.turns[target].turnType == TURN_INTERRUPT) {
            atk += atk / 2;
        }
        if ((flags1 & DMG_150_PERC_IF_TARGET_COUNTERS) && Stg30_Battle.turns[target].turnType == TURN_COUNTER_ATTACK) {
            atk += atk / 2;
        }
        // In practice only if interrupt isn't performed
        if ((flags1 & DMG_150_PERC_IF_TARGET_COUNTERS_INTERRUPTS) && (Stg30_Battle.turns[target].turnType == TURN_COUNTER_ATTACK ||
            Stg30_Battle.turns[target].turnType == TURN_INTERRUPT)) {
            atk += atk / 2;
        }
        if ((flags1 & 0x400) && Stg30_Battle.interruptSlot != -1 && Stg30_Battle.turns[attacker].hpDelta > 0) {
            atk += atk / 2;
        }
        power = atk;
        aAtk = a->attack;
        el = Tech_GetElement(tech);
        def = t->defense;
        tEl = Digi_GetElement(t->digiId);
        st = Stg30_Battle.statusFlags[attacker];
        if (st & STATUS_ALL_TECH_WATER) {
            el = ELEMENT_WATER;
        }
        if (st & STATUS_ALL_TECH_FIRE) {
            el = ELEMENT_FIRE;
        }
        if (st & STATUS_ALL_TECH_NATURE) {
            el = ELEMENT_NATURE;
        }
        if (st & STATUS_ALL_TECH_MACHINE) {
            el = ELEMENT_MACHINE;
        }
        if (st & STATUS_ALL_TECH_DARKNESS) {
            el = ELEMENT_DARKNESS;
        }
        if (Stg30_Battle.turns[target].turnType == TURN_GUARD) {
            def = def * 150 / 100;
        }
        switch (Stg30_CompareTypes(type[0], type[1])) {
        case ADVANTAGE:
            aAtk = aAtk * 120 / 100;
            break;
        case DISADVANTAGE:
            aAtk = aAtk * 80 / 100;
            break;
        }
        switch (Stg30_CompareElement(el, tEl)) {
        case ADVANTAGE:
            power = power * 120 / 100;
            break;
        case DISADVANTAGE:
            power = power * 80 / 100;
            break;
        }
        if (el != ELEMENT_NONE && el == Stg30_GetFloorElement()) {
            power = power * 120 / 100;
        }
        if (tEl != ELEMENT_NONE && tEl == Stg30_GetFloorElement()) {
            def = def * 120 / 100;
        }
        dmg = aAtk * power / (def * 2);
        if (Stg30_Battle.statusFlags[target] & STATUS_POISONED) {
            dmg += 10;
        }
        if (dmg < t->hp) {
            t->hp -= dmg;
        } else {
            t->hp = 0;
        }
        if (flags1 & ABSORB_HP_FROM_DMG) {
            a->hp = (a->hp + dmg > a->maxHp) ? a->maxHp : a->hp + dmg;
            *p5 = 0x13;
        }
        if (attacker != target) {
            if (Stg30_Battle.statusFlags[target] & STATUS_POISON_ATTACKER) {
                Stg30_Battle.statusFlags[attacker] |= STATUS_POISONED;
            }
            if (Stg30_Battle.statusFlags[attacker] & STATUS_POISONING_POWER) {
                Stg30_Battle.statusFlags[target] |= STATUS_POISONED;
                *p5 = 1;
            }
            if (Stg30_Battle.statusFlags[attacker] & STATUS_PARALYZING_POWER) {
                Stg30_Battle.statusFlags[target] |= STATUS_PARALYZED;
                *p5 = 3;
            }
            if ((Stg30_Battle.isBossFight == 0 || target < 3) && (Stg30_Battle.statusFlags[attacker] & STATUS_CONFUSING_POWER)) {
                Stg30_Battle.statusFlags[target] |= STATUS_CONFUSED;
                *p5 = 5;
            }
        }
    } while (0);
    if ((flags1 & HEAL_TARGET_IF_DISADVANTAGE) && Stg30_CompareTypes(type[0], type[1]) == DISADVANTAGE) {
        hp = t->hp + dmg;
        if (t->maxHp < hp) {
            hp = t->maxHp;
        }
        t->hp = hp;
        *p4 = 1;
    }
    if (flags1 & STEAL_UP_TO_100MP) {
        steal = 100;
        if (t->mp < 100) {
            steal = t->mp;
        }
        t->mp -= steal;
        a->mp = (a->mp + steal > a->maxMp) ? a->maxMp : a->mp + steal;
        *p5 = 0x201;
    }
    if (flags1 & ABSORB_TARGET_TECH_MP) {
        gain = Tech_GetMpCost(Stg30_Battle.turns[target].techId);
        a->mp = (a->mp + gain > a->maxMp) ? a->maxMp : a->mp + gain;
        *p5 = 0x201;
    }
    if (flags2 & RANDOM_REDUCE_MP_4_7) {
        drain = Rand_Next() % 4 + 4;
        t->mp = (t->mp < drain) ? 0 : t->mp - drain;
        *p5 = 0x120;
    }
    if (flags2 & RANDOM_REDUCE_MP_13_20) {
        drain = Rand_Next() % 8 + 13;
        t->mp = (t->mp < drain) ? 0 : t->mp - drain;
        *p5 = 0x120;
    }
    if (flags2 & KILL_ON_THIRD_HIT) {
        if (++Stg30_Battle.killBuildup[target] >= 3) {
            t->hp = 0;
            dmg = 999;
        }
    }
    if (dmg == 0 && revived == 0) {
        *p4 = 4;
    }
    return dmg;
}

int Stg30_TechHitCheck(int idx, short *tgt, int n, int id) {
    int attackerSpeed;
    int min;
    int i;
    int v;
    int chance;
    int t;
    attackerSpeed = Stg30_Battle.digis[idx].speed;
    min = 0x270F;
    if ((Stg30_Battle.isBossFight != 0) && (idx < 3)) {
        if (id == TECH_MP_DESTROYER) {
            return 0;
        }
        if (id == TECH_OCEAN_LOVE) {
            return 0;
        }
        if (id == TECH_CONCERT_CRUSH) {
            return 0;
        }
        if (id == TECH_PRETTY_ATTACK) {
            return 0;
        }
        if (id == TECH_GIGA_SCISSOR_CLAW) {
            return 0;
        }
    }
    if ((n == 1) && (Stg30_Battle.statusFlags[tgt[0]] & STATUS_UNTARGETABLE)) {
        return 0;
    }
    if (func_8001F0E4(id) & COUNTER_FAIL_UNTRIGGERED) {
        return Stg30_Battle.turns[idx].turnType == TURN_COUNTER_ATTACK;
    }
    if (Stg30_Battle.preventFlags[idx] & 0x10) {
        return (Rand_Next() % 4) == 0;
    }
    if (Stg30_Battle.statusFlags[idx] & STATUS_PARALYZED) {
        if (Rand_Next() % 2) {
            return 0;
        }
    }
    if ((n == 1) && (Stg30_Battle.turns[tgt[0]].turnType == TURN_COUNTER_ATTACK)) {
        if (func_8001F020(Stg30_Battle.turns[tgt[0]].techId) & 0x10) {
            if (Rand_Next() % 2) {
                return 0;
            }
        }
    }
    for (i = 0; i < n; i++) {
        v = tgt[i];
        t = Stg30_Battle.digis[v].speed;
        v = t;
        if (v >= min) {
            v = min;
        }
        min = v;
    }

    t = func_8001F0E4(id);
    if (t & FAST_PRIORITY_MOVE) {
        attackerSpeed *= 10;
    }
    chance = min << 7;
    chance = chance / (attackerSpeed * 20);
    return (Rand_Next() % 128) >= chance;
}

void Stg30_BuildTechScript(int idx) {
    short kind = 1;
    Stg30Turn *rec = &Stg30_Battle.turns[idx];
    short targets[6];
    int results[6];
    short hitKind[6];
    short msg[6];
    short *out = Stg30_BattleScript;
    short id;
    int num;
    int i;
    int n;
    int attr;
    int flags;
    int cost;
    short *mp;

    id = rec->techId;
    Stg30_Battle.actionTaken = 1;
    attr = func_8001F020(id);
    if (attr & 1) {
        Stg30_Battle.turns[idx].noCounter = 1;
    }
    if (attr & 2) {
        Stg30_Battle.turns[idx].noInterrupt = 1;
    }
    if (attr & 0x40) {
        Stg30_Battle.digis[idx].defense /= 2;
    }
    for (i = 0; i < 6; i++) {
        results[i] = 0;
        targets[i] = -1;
        hitKind[i] = rec->effectKind;
        msg[i] = 0;
    }
    num = 0;
    switch (rec->target) {
    default:
        if (func_8001F044(id) & 8) {
            if (idx != rec->target) {
                targets[0] = rec->target;
                num = 1;
            }
        } else if (Tech_GetCureFlags(id) & REVIVE_AND_FULL_HEAL) {
            num = 1;
            targets[0] = rec->target;
        } else if (Stg30_Battle.digis[rec->target].hp != 0) {
            targets[0] = rec->target;
            num = 1;
        }
        break;
    case 7:
        switch (hitKind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            for (i = 0, n = 0; i < 3; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        case 3:
            for (i = 0, n = 0; i < 3; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        }
        kind = 0;
        break;
    case 8:
        switch (hitKind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            n = 0;
            for (i = 3; i < 6; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        case 3:
            n = 0;
            for (i = 3; i < 6; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        }
        kind = 1;
        break;
    case 9:
        switch (hitKind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            n = 0;
            for (i = 0; i < 6; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        case 3:
            n = 0;
            for (i = 0; i < 6; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    targets[n++] = i;
                }
            }
            num = n;
            break;
        }
        kind = 2;
        break;
    }
    if (num == 0 || (rec->effectKind == 0 && Stg30_TechHitCheck(idx, targets, num, id) == 0)) {
        Stg30_Battle.actionTaken = 0;
    }
    if (Stg30_Battle.actionTaken != 0) {
        if (rec->turnType == TURN_INTERRUPT) {
            flags = func_8001F180(id);
            if (flags & 1) {
                if (Stg30_Battle.isBossFight == 0 || idx >= 3) {
                    if (Rand_Next() % 8) {
                        Stg30_TurnOrderRemove(1);
                    }
                }
            }
            if (flags & 4) {
                int slot = Stg30_TurnOrderGet(1);

                if (slot != -1) {
                    Stg30_Battle.digis[slot].attack = FIXED_MUL_7(Stg30_Battle.digis[slot].attack, 0.3);
                    msg[0] = 0x111;
                }
            }
            if (flags & 8) {
                int slot = Stg30_TurnOrderGet(1);

                if (slot != -1) {
                    Stg30_Battle.digis[slot].attack = FIXED_MUL_7(Stg30_Battle.digis[slot].attack, 0.6);
                    msg[0] = 0x111;
                }
            }
            if (flags & 0x10) {
                int slot = Stg30_TurnOrderGet(1);

                if (slot != -1) {
                    Stg30_Battle.preventFlags[slot] = 0x10;
                }
            }
            if (flags & 0x40) {
                int slot = Stg30_TurnOrderGet(1);

                if (slot != -1) {
                    Stg30_TurnOrderRemove(1);
                    Stg30_TurnOrderInsert(Stg30_TurnOrderFreeIndex(), slot);
                }
            }
        }
        if (id == TECH_FANTASMIC_BOMB || id == TECH_FANTASMIC_RAY) {
            Stg30_Battle.statusMsg = 0x11E;
        } else if (id == TECH_BLIND_ATTACK) {
            Stg30_Battle.statusMsg = 0x202;
        }
        for (i = 0; i < num; i++) {
            results[i] = Stg30_ApplyTechDamage(idx, targets[i], id, &hitKind[i], &msg[i]);
        }
        *out++ = 2;
        *out++ = idx + 0xA;
        *out++ = 3;
        *out++ = idx;
        *out++ = 0x15;
        *out++ = 0xE;
        *out++ = Stg30_Battle.turns[idx].turnType - 1;
        *out++ = 1;
        if (Stg30_Battle.turns[idx].noInterrupt == 0 && Stg30_Battle.interruptSlot == -1 && rec->turnType != TURN_COUNTER_ATTACK) {
            if (idx >= 3) {
                if (Stg30_Battle.turns[0].turnType == TURN_INTERRUPT || Stg30_Battle.turns[1].turnType == TURN_INTERRUPT ||
                    Stg30_Battle.turns[2].turnType == TURN_INTERRUPT) {
                    *out++ = 0;
                    *out++ = 0x3C;
                    *out++ = 0x13;
                }
            } else if (Stg30_Battle.turns[3].turnType == TURN_INTERRUPT || Stg30_Battle.turns[4].turnType == TURN_INTERRUPT ||
                       Stg30_Battle.turns[5].turnType == TURN_INTERRUPT) {
                *out++ = 0;
                *out++ = 0x3C;
                *out++ = 0x14;
            }
        }
        *out++ = 0x16;
        *out++ = 0xF;
        *out++ = id;
        *out++ = 0x17;
        *out++ = id;
        *out++ = num;
        *out++ = 9;
        *out++ = idx;
        *out++ = id;
        *out++ = 0;
        *out++ = 0x96;
        *out++ = 7;
        *out++ = idx;
        for (i = 0; i < num; i++) {
            *out++ = 2;
            *out++ = targets[i] + 0x10;
            *out++ = 3;
            *out++ = targets[i];
            *out++ = 0;
            *out++ = (i == 0) ? 0x1E : 0xC;
            *out++ = 0x10;
            *out++ = results[i];
            *out++ = (hitKind[i] < 3) ? hitKind[i] + 1 : 8;
            *out++ = msg[i];
            switch (hitKind[i]) {
            case 0:
                if (Stg30_Battle.digis[targets[i]].hp != 0) {
                    *out++ = (Stg30_Battle.turns[targets[i]].turnType != TURN_GUARD) ? 0xB : 0xA;
                } else {
                    *out++ = 0xC;
                }
                break;
            case 3:
                *out++ = 8;
                break;
            case 1:
            case 2:
            case 4:
                *out++ = 0xD;
                break;
            }
            *out++ = targets[i];
            *out++ = id;
            if (num == 1) {
                if (hitKind[i] == 0) {
                    *out++ = num;
                    *out++ = targets[i];
                    *out++ = 0;
                    *out++ = 0x1E;
                } else if (hitKind[i] >= 0) {
                    if (hitKind[i] < 5) {
                        *out++ = 0;
                        *out++ = 0x78;
                    }
                }
            } else {
                *out++ = 0;
                *out++ = 0x3C;
            }
        }
        if (num != 1) {
            *out++ = 2;
            *out++ = kind + 0x16;
            *out++ = kind + 4;
            *out++ = 0;
            *out++ = 0xB4;
        }
    } else {
        *out++ = 2;
        *out++ = idx + 0xA;
        *out++ = 3;
        *out++ = idx;
        *out++ = 0xE;
        *out++ = 0;
        *out++ = 0;
        *out++ = 0;
        *out++ = 0xB4;
    }
    *out = 0x18;
    if (Stg30_Battle.actionTaken == 0) {
        return;
    }
    for (i = 0; i < 6; i++) {
        int tgt = targets[i];

        Stg30_Battle.lastTargets[i] = tgt;
        if (tgt != -1) {
            Stg30_Battle.turns[tgt].hpDelta = results[i];
        }
    }
    cost = Tech_GetMpCost(id);
    if (rec->turnType == TURN_COUNTER_ATTACK && (func_8001F0E4(id) & COUNTER_MP_PAYBACK)) {
        mp = &Stg30_Battle.digis[targets[0]].mp;
    } else {
        mp = &Stg30_Battle.digis[idx].mp;
    }
    *mp -= cost;
    if (*mp < 0) {
        *mp = 0;
    }
    do {
        if (id == TECH_SHADOW_SCYTHE || id == TECH_SHADOW_SCYTHE_0MP) {
            if (Stg30_Battle.digis[targets[0]].hp == 0) {
                Stg30_Battle.turns[idx].techId = TECH_SHADOW_SCYTHE_0MP;
                if (idx < 3) {
                    Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 1, idx);
                } else {
                    Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 7, idx);
                }
                if (Stg30_Battle.turns[idx].target != idx) {
                    Stg30_TurnOrderInsert(1, idx);
                }
                break;
            }
        }
        if (id == TECH_GIGA_CANNON && Tech_GetMpCost(TECH_GIGA_CANNON) <= Stg30_Battle.digis[idx].mp) {
            if (idx < 3) {
                Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 1, idx);
            } else {
                Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 7, idx);
            }
            if (Stg30_Battle.turns[idx].target != idx) {
                Stg30_TurnOrderInsert(1, idx);
            }
            break;
        }
        if (id == TECH_CHAOS_CANNON) {
            if (Stg30_RepeatTechCount == 0) {
                Stg30_RepeatTechCount = Rand_Next() % 3 + 1;
            }
            if (--Stg30_RepeatTechCount != 0) {
                if (Tech_GetMpCost(TECH_CHAOS_CANNON) <= Stg30_Battle.digis[idx].mp) {
                    if (idx < 3) {
                        Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 1, idx);
                    } else {
                        Stg30_Battle.turns[idx].target = Stg30_PickTarget(0x4D, 7, idx);
                    }
                    if (Stg30_Battle.turns[idx].target != idx) {
                        Stg30_TurnOrderInsert(1, idx);
                    }
                } else {
                    Stg30_RepeatTechCount = 0;
                }
            }
        }
    } while (0);
}
