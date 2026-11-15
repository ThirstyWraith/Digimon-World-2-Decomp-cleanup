#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/gamedata.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"
#include "main/gamemode.h"
#include "main/topmenu.h"
#include "main/submenu.h"
#include "main/status.h"
#include "main/itemuse.h"
#include "main/itemmenu.h"
#include "main/digilist.h"
#include "main/digistatus.h"
#include "main/skilllist.h"
#include "main/spawnlist.h"
#include "main/winframe.h"
#include "main/sound.h"
#include "main/text.h"
#include "main/gpu.h"
#include "main/fade.h"
#include "main/ot.h"
#include "main/primbuf.h"
#include "main/texslot.h"
#include "main/parts.h"
#include "main/digibase.h"
#include "main/digidata.h"

u_char Digi_GetEvolutionTarget(int id, int val) {
    DigiBaseData *e = Digi_FindBaseData(id);
    int i;

    if (e->rangeValues[0] == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (e->rangeBounds[i + 1] == 0) {
            break;
        }
        if (val >= e->rangeBounds[i] && val < e->rangeBounds[i + 1]) {
            break;
        }
    }
    return e->rangeValues[i];
}

EnemySet *Enemy_FindSetById(int id) {
    EnemySet *p = (EnemySet *)Cd_GetFileOrNull(CD_FILE_ENEMYSET);

    while (1) {
        if (p->u0.h.id == 0) {
            break;
        }
        if (p->u0.h.id == id) {
            return p;
        }
        p++;
    }
    return 0;
}

void Enemy_GetSetSummary(int id, EnemySetSummary *out) {
    EnemySet *src = Enemy_FindSetById(id);
    EnemySet *p;
    int i;
    out->mapDigiId = src->u0.h.mapDigiId;
    out->aiType = (int)((u_int)src->u0.field_0 << 20) >> 28;
    out->paceType = (int)((u_int)src->u0.field_0 << 16) >> 28;
    out->likedGift = src->u4.likedGift;
    out->useDungeonBgm = (src->u4.field_4 >> 8) & 0xF;
    out->isBossFight = (src->u4.field_4 >> 12) & 0xF;
    p = src;
    out->pointsPerLevel = p->u4.h.pointsPerLevel;
    {
        for (i = 0; i < 3; i++) {
            out->digiIds[i] = p->rows[i].digiId;
            out->levels[i] = p->rows[i].level;
        }
    }
}

void Digi_InitFromTable(int a0, int a1, DigiRosterEntry *e) {
    EnemySet *r = Enemy_FindSetById(a0);
    u_char *name;
    int i;

    if ((Sys_State.gameMode & 0xFF00) == 0x500) {
        if (a1 == 0) {
            a1 = 1;
        } else if (a1 == 1) {
            a1 = 0;
        }
    }
    Mem_Zero(e, sizeof(DigiRosterEntry));
    e->state = 2;
    {
        e->digiId = r->rows[a1].digiId;
        e->hp = e->maxHp = r->rows[a1].hp;
        e->mp = e->maxMp = r->rows[a1].mp;
    }
    name = Digi_GetDefaultName(e->digiId);
    for (i = 0; i < 14; i++) {
        e->name[i] = name[i];
    }
    {
        e->level = r->rows[a1].level;
        e->attack = r->rows[a1].attack;
        e->defense = r->rows[a1].defense;
        e->speed = r->rows[a1].speed;
        e->skills[0] = r->rows[a1].attr0;
        e->skills[1] = r->rows[a1].attr1;
        e->skills[2] = r->rows[a1].attr2;
    }
    e->maxLevel = Digi_CalcMaxLevel(e->level);
    if (e->level == 1) {
        e->exp = 0;
    } else {
        e->exp = Digi_GetExpToNextLevel(e->level - 1, 100, 0);
    }
}

void Enemy_InitRosterEntry(int a0, int a1, DigiRosterEntry *e, EnemyAi *o) {
    EnemySet *t = Enemy_FindSetById(a0);
    u_char *name;
    int i;

    if ((Sys_State.gameMode & 0xFF00) == 0x500) {
        if (a1 == 0) {
            a1 = 1;
        } else if (a1 == 1) {
            a1 = 0;
        }
    }
    e->state = a1 + 3;
    e->digiId = t->rows[a1].digiId;
    e->hp = e->maxHp = t->rows[a1].hp;
    e->mp = e->maxMp = t->rows[a1].mp;
    if (e->digiId != 0) {
        name = Digi_GetDefaultName(e->digiId);
        for (i = 0; i < 14; i++) {
            e->name[i] = name[i];
        }
        e->level = t->rows[a1].level;
        e->exp = t->rows[a1].exp;
        e->attack = t->rows[a1].attack;
        e->defense = t->rows[a1].defense;
        e->speed = t->rows[a1].speed;
        e->skills[0] = t->rows[a1].attr0;
        e->skills[1] = t->rows[a1].attr1;
        e->skills[2] = t->rows[a1].attr2;
        for (i = 3; i < 12; i++) {
            e->skills[i] = 0;
        }
        o->skillIds[0] = t->rows[a1].attr0;
        o->skillIds[1] = t->rows[a1].attr1;
        o->skillIds[2] = t->rows[a1].attr2;
        o->actionKinds[0] = t->rows[a1].aiRules[0][1];
        o->actionKinds[1] = t->rows[a1].aiRules[1][1];
        o->actionKinds[2] = t->rows[a1].aiRules[2][1];
        o->actionKinds[3] = t->rows[a1].aiRules[3][1];
        o->bits = t->rows[a1].bits;
        o->targetModes[0] = t->rows[a1].aiRules[0][2];
        o->targetModes[1] = t->rows[a1].aiRules[1][2];
        o->targetModes[2] = t->rows[a1].aiRules[2][2];
        o->targetModes[3] = t->rows[a1].aiRules[3][2];
        o->conditions[0] = t->rows[a1].aiRules[0][0];
        o->conditions[1] = t->rows[a1].aiRules[1][0];
        o->conditions[2] = t->rows[a1].aiRules[2][0];
        o->conditions[3] = t->rows[a1].aiRules[3][0];
    }
}

ItemTableEntry *Item_FindById(int arg0) {
    short *p = (short *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_ITEMDATA, 0x0));
    while (*p != 0) {
        if (*p == arg0) {
            return (ItemTableEntry *)p;
        }
        p = (short *)((u_char *)p + 0x10);
    }
    return 0;
}

int Item_GetNameText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_ITEMDATA);
    return Item_FindById(arg0)->nameOffset + base;
}

int Item_GetDescText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_ITEMDATA);
    return Item_FindById(arg0)->descOffset + base;
}

int Item_GetCategory(int id) {
    return Item_FindById(id)->u0.b0.category;
}

int Item_GetLevel(int itemId) {
    return Item_FindById(itemId)->u0.b0.field_3 & 0xF;
}

int Item_CheckId(int itemId) {
    return Item_FindById(itemId) != 0 ? 0 : -1;
}

int func_8001E134(int itemId) {
    return Item_FindById(itemId)->u0.field_0 >> 30;
}

/* Unnamed: ITEMDATA word0 bits 28-29, values 0/2/3, no callers. */
int func_8001E158(int itemId) {
    return (Item_FindById(itemId)->u0.field_0 >> 28) & 3;
}

int Item_GetPrice(int itemId) {
    return Item_FindById(itemId)->u4.field_4 & 0xFFFFFF;
}

u_char Item_GetBodyMask(int itemId) {
    return Item_FindById(itemId)->u4.b4.bodyMask;
}

int Item_GetTableIndex(int id) {
    ItemTableEntry *p = (ItemTableEntry *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_ITEMDATA, 0x0));
    int i = 0;

    while (p->u0.id != 0) {
        if (p->u0.id == id) {
            return i;
        }
        p++;
        i++;
    }
    return 0;
}

int Item_GetIdAtIndex(int a0) {
    short *p = (short *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_ITEMDATA, 0x0));
    int i;
    int r;
    for (i = 0; i < a0; i++) {
        if (*p == 0) break;
        p = (short *)((u_char *)p + 0x10);
    }
    r = 0;
    if (i == a0) {
        r = *p;
    }
    return r;
}
