#include "common.h"
#include "stag3000/stag3000.h"
#include "stag3000/itemeffect.h"

int Stg30_CalcCannonDamage(int idx, int id, int zCannonLvl) {
    int cannonMultiplier = (zCannonLvl + 1) * 20;
    int pow = Tech_GetPower(id);
    int techElement = Tech_GetElement(id);
    int def = Stg30_Battle.digis[idx].defense;
    int targetElement = Digi_GetElement(Stg30_Battle.digis[idx].digiId);
    int finalDmg;

    // Target is guarding: defense * 1.5
    if (Stg30_Battle.turns[idx].turnType == TURN_GUARD) {
        def = FIXED_MUL_7(def, 1.5);
    }
    switch (Stg30_CompareElement(techElement, targetElement)) {
    case ADVANTAGE:
        pow = FIXED_MUL_7(pow, 1.2);
        break;
    case DISADVANTAGE:
        pow = FIXED_MUL_7(pow, 0.8);
        break;
    }
    if (techElement == Stg30_GetFloorElement()) {
        pow = FIXED_MUL_7(pow, 1.2);
    }
    if (targetElement != ELEMENT_NONE && targetElement == Stg30_GetFloorElement()) {
        def = FIXED_MUL_7(def, 1.2);
    }
    finalDmg = cannonMultiplier * pow / (def * 2);
    // Constant +10 as poison damage
    if (Stg30_Battle.statusFlags[idx] & STATUS_POISONED) {
        finalDmg += 10;
    }
    return finalDmg;
}

int Stg30_ApplyItemEffect(int target, int tech, short *p3, short *p4) {
    DigiRosterEntry *d = &Stg30_Battle.digis[target];
    u_int *st = &Stg30_Battle.statusFlags[target];
    int type = Digi_GetType(d->digiId);
    int dmg;

    switch (tech) {
    case CANNON_ITEM_HP_DISK_1:
    case CANNON_ITEM_MP_DISK_1:
    case CANNON_ITEM_HP_DRIVER_1:
    case CANNON_ITEM_MP_DRIVER_1:
        dmg = 40;
        break;
    case CANNON_ITEM_HP_DISK_2:
    case CANNON_ITEM_MP_DISK_2:
    case CANNON_ITEM_HP_DRIVER_2:
    case CANNON_ITEM_MP_DRIVER_2:
        dmg = 80;
        break;
    case CANNON_ITEM_HP_DISK_3:
    case CANNON_ITEM_MP_DISK_3:
    case CANNON_ITEM_HP_DRIVER_3:
    case CANNON_ITEM_MP_DRIVER_3:
        dmg = 160;
        break;
    case CANNON_ITEM_DATA_HPROM:
        if (type == DIGIMON_TYPE_DATA) {
            dmg = d->maxHp - d->hp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_DATA_MPROM:
        if (type == DIGIMON_TYPE_DATA) {
            dmg = d->maxMp - d->mp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VAC_HPROM:
        if (type == DIGIMON_TYPE_VACCINE) {
            dmg = d->maxHp - d->hp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VAC_MPROM:
        if (type == DIGIMON_TYPE_VACCINE) {
            dmg = d->maxMp - d->mp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VIR_HPROM:
        if (type == DIGIMON_TYPE_VIRUS) {
            dmg = d->maxHp - d->hp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VIR_MPROM:
        if (type == DIGIMON_TYPE_VIRUS) {
            dmg = d->maxMp - d->mp;
        } else {
            dmg = 0;
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_FIRE_BLAST:
    case CANNON_ITEM_WATER_ARROW:
    case CANNON_ITEM_FLASH_BOLT:
    case CANNON_ITEM_IRON_FIST:
    case CANNON_ITEM_DARK_FEAR:
    case CANNON_ITEM_INFERNO:
    case CANNON_ITEM_BLIZZARD:
    case CANNON_ITEM_HURRICANE:
    case CANNON_ITEM_RUST_STORM:
    case CANNON_ITEM_BLACK_HOLE:
        dmg = Stg30_CalcCannonDamage(target, tech, Save_GameState.slotItems[9] - 0x60);
        break;
    default:
        dmg = 0;
        break;
    }
    switch (tech) {
    case CANNON_ITEM_HP_DISK_1:
    case CANNON_ITEM_HP_DISK_2:
    case CANNON_ITEM_HP_DISK_3:
    case CANNON_ITEM_HP_DRIVER_1:
    case CANNON_ITEM_HP_DRIVER_2:
    case CANNON_ITEM_HP_DRIVER_3:
    case CANNON_ITEM_DATA_HPROM:
    case CANNON_ITEM_VAC_HPROM:
    case CANNON_ITEM_VIR_HPROM:
        d->hp += dmg;
        if (d->maxHp < d->hp) {
            d->hp = d->maxHp;
        }
        break;
    case CANNON_ITEM_MP_DISK_1:
    case CANNON_ITEM_MP_DISK_2:
    case CANNON_ITEM_MP_DISK_3:
    case CANNON_ITEM_MP_DRIVER_1:
    case CANNON_ITEM_MP_DRIVER_2:
    case CANNON_ITEM_MP_DRIVER_3:
    case CANNON_ITEM_DATA_MPROM:
    case CANNON_ITEM_VAC_MPROM:
    case CANNON_ITEM_VIR_MPROM:
        d->mp += dmg;
        if (d->maxMp < d->mp) {
            d->mp = d->maxMp;
        }
        break;
    case CANNON_ITEM_ANTI_DOTE:
        *p3 = 4;
        *p4 = 2;
        *st &= ~STATUS_POISONED;
        break;
    case CANNON_ITEM_ANTI_FREEZE:
        *p3 = 4;
        *p4 = 4;
        *st &= ~STATUS_PARALYZED;
        break;
    case CANNON_ITEM_ANTI_MIXUP:
        *p3 = 4;
        *p4 = 6;
        *st &= ~STATUS_CONFUSED;
        break;
    case CANNON_ITEM_POWER_DISK:
    case CANNON_ITEM_EX_DRIVER:
        *p3 = 4;
        *p4 = 0x10F;
        *st = 0;
        break;
    case CANNON_ITEM_MAX_DRIVER:
        *p3 = 4;
        *p4 = 0x204;
        d->hp = d->maxHp;
        d->mp = d->maxMp;
        break;
    case CANNON_ITEM_DATA_RVROM:
        if (type == DIGIMON_TYPE_DATA) {
            d->hp = d->maxHp;
            *p4 = 0x18;
        } else {
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VAC_RVROM:
        if (type == DIGIMON_TYPE_VACCINE) {
            d->hp = d->maxHp;
            *p4 = 0x18;
        } else {
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_VIR_RVROM:
        if (type == DIGIMON_TYPE_VIRUS) {
            d->hp = d->maxHp;
            *p4 = 0x18;
        } else {
            *p3 = 4;
        }
        break;
    case CANNON_ITEM_DATA_STEEL:
        if (type == DIGIMON_TYPE_DATA) {
            d->defense = d->defense * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x16;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_DATA_CANDY:
        if (type == DIGIMON_TYPE_DATA) {
            d->defense = d->defense * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 0xA;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_DATA_MACHO:
        if (type == DIGIMON_TYPE_DATA) {
            d->attack = d->attack * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x15;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_DATA_WEAK:
        if (type == DIGIMON_TYPE_DATA) {
            d->attack = d->attack * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 9;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VAC_STEEL:
        if (type == DIGIMON_TYPE_VACCINE) {
            d->defense = d->defense * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x16;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VAC_CANDY:
        if (type == DIGIMON_TYPE_VACCINE) {
            d->defense = d->defense * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 0xA;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VAC_MACHO:
        if (type == DIGIMON_TYPE_VACCINE) {
            d->attack = d->attack * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x15;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VAC_WEAK:
        if (type == DIGIMON_TYPE_VACCINE) {
            d->attack = d->attack * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 9;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VIR_STEEL:
        if (type == DIGIMON_TYPE_VIRUS) {
            d->defense = d->defense * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x16;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VIR_CANDY:
        if (type == DIGIMON_TYPE_VIRUS) {
            d->defense = d->defense * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 0xA;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VIR_MACHO:
        if (type == DIGIMON_TYPE_VIRUS) {
            d->attack = d->attack * 120 / 100;
            Stg30_Battle.buffed[target] = TRUE;
            *p4 = 0x15;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_VIR_WEAK:
        if (type == DIGIMON_TYPE_VIRUS) {
            d->attack = d->attack * 80 / 100;
            Stg30_Battle.debuffed[target] = TRUE;
            *p4 = 9;
        }
        *p3 = 4;
        break;
    case CANNON_ITEM_FIRE_BLAST:
    case CANNON_ITEM_WATER_ARROW:
    case CANNON_ITEM_FLASH_BOLT:
    case CANNON_ITEM_IRON_FIST:
    case CANNON_ITEM_DARK_FEAR:
    case CANNON_ITEM_INFERNO:
    case CANNON_ITEM_BLIZZARD:
    case CANNON_ITEM_HURRICANE:
    case CANNON_ITEM_RUST_STORM:
    case CANNON_ITEM_BLACK_HOLE:
        d->hp = (d->hp < dmg) ? 0 : d->hp - dmg;
        break;
    }
    return dmg;
}

void Stg30_BuildItemScript(void) {
    short tgt[8];
    int res[6];
    short kind[8];
    short z[8];
    Stg30Turn *act;
    short *out;
    int i;
    int n;
    int mode;
    int cnt;
    short tech;

    act = &Stg30_Battle.turns[6];
    tech = act->techId;
    mode = 1;
    out = Stg30_BattleScript;
    for (i = 0; i < Item_GetBagCapacity(); i++) {
        if (Save_GameState.bagItems[i] == Stg30_Battle.itemId) {
            Save_GameState.bagItems[i] = 0;
            Item_SortList();
            break;
        }
    }
    for (i = 0; i < 6; i++) {
        res[i] = 0;
        tgt[i] = -1;
        kind[i] = act->effectKind;
        z[i] = 0;
    }
    switch (act->target) {
    default:
        tgt[0] = act->target;
        n = 1;
        break;
    case 7:
        switch (kind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            i = 0;
            cnt = 0;
            for (; i < 3; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        case 3:
            i = 0;
            cnt = 0;
            for (; i < 3; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        }
        mode = 0;
        break;
    case 8:
        switch (kind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            cnt = 0;
            for (i = 3; i < 6; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        case 3:
            cnt = 0;
            for (i = 3; i < 6; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        }
        mode = 1;
        break;
    case 9:
        switch (kind[0]) {
        case 0:
        case 1:
        case 2:
        default:
            cnt = 0;
            for (i = 0; i < 6; i++) {
                if (Stg30_Battle.digis[i].hp != 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        case 3:
            cnt = 0;
            for (i = 0; i < 6; i++) {
                if (Stg30_Battle.digis[i].digiId != 0 && Stg30_Battle.digis[i].hp == 0) {
                    tgt[cnt++] = i;
                }
            }
            n = cnt;
            break;
        }
        mode = 2;
        break;
    }
    for (i = 0; i < n; i++) {
        kind[i] = act->effectKind;
        res[i] = Stg30_ApplyItemEffect(tgt[i], tech, &kind[i], &z[i]);
    }
    *out++ = 2;
    *out++ = tgt[0] + 10;
    *out++ = 3;
    *out++ = tgt[0];
    *out++ = 9;
    *out++ = 6;
    *out++ = tech;
    *out++ = 0x15;
    *out++ = 0x16;
    *out++ = 0x11;
    *out++ = Stg30_Battle.itemColumn;
    *out++ = 0x12;
    *out++ = 0x17;
    *out++ = tech;
    *out++ = n;
    *out++ = 0;
    *out++ = 0x96;
    for (i = 0; i < n; i++) {
        *out++ = 2;
        *out++ = tgt[i] + 0x10;
        *out++ = 3;
        *out++ = tgt[i];
        *out++ = 0;
        *out++ = (i == 0) ? 0x1E : 0xC;
        *out++ = 0x10;
        *out++ = res[i];
        *out++ = (kind[i] < 3) ? act->effectKind + 1 : 8;
        *out++ = z[i];
        switch (kind[i]) {
        case 0:
            if (Stg30_Battle.digis[tgt[i]].hp != 0) {
                *out++ = (Stg30_Battle.turns[tgt[i]].turnType != TURN_GUARD) ? 11 : 10;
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
        *out++ = tgt[i];
        *out++ = tech;
        if (n == 1) {
            if (kind[i] == 0) {
                *out++ = n;
                *out++ = tgt[i];
                *out++ = 0;
                *out++ = 0x1E;
            } else if (kind[i] >= 0) {
                if (kind[i] < 5) {
                    *out++ = 0;
                    *out++ = 0x78;
                }
            }
        } else {
            *out++ = 0;
            *out++ = 0x3C;
        }
    }
    if (n != 1) {
        *out++ = 2;
        *out++ = mode + 0x16;
        *out++ = mode + 4;
        *out++ = 0;
        *out++ = 0xB4;
    }
    *out = 0x18;
    for (i = 0; i < 6; i++) {
        Stg30_Battle.lastTargets[i] = tgt[i];
    }
}
