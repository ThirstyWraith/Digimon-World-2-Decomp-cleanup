#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/skill.h"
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

/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
SkillShotXa Skill_Xa;

EntED40 *Skill_FindById(int id) {
    EntED40 *p = (EntED40 *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_WAZADATA, 0x0));

    do {
        if (p->u0.id == id) {
            return p;
        }
    } while ((p++)->u0.id != 0);
    return 0;
}

int Skill_GetNameText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_WAZADATA);
    EntED40 *p = Skill_FindById(arg0);
    if (p != 0) {
        return p->nameOffset + base;
    }
    return 0;
}

int Skill_GetDescText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_WAZADATA);
    return Skill_FindById(arg0)->descOffset + base;
}

int Skill_GetCastAnim(int id) {
    return Skill_FindById(id)->u0.h0.field_2 & 3;
}

int Skill_GetType(int id) {
    return (Skill_FindById(id)->u0.field_0 >> 18) & 3;
}

int Skill_GetPartsEntry(int id) {
    return Skill_FindById(id)->partsEntry;
}

int Skill_GetMpCost(int id) {
    return Skill_FindById(id)->mpCost;
}

void Skill_GetFxSet(int id, int n, short *a, short *b) {
    EntED40 *p = Skill_FindById(id);
    int i;

    n *= 2;
    for (i = 0; i < 3; i++) {
        a[i] = p->fxFiles[n][i];
        b[i] = p->fxFiles[n + 1][i];
    }
}

int Skill_GetTarget(int id) {
    return (Skill_FindById(id)->u0.field_0 >> 20) & 0xF;
}

int Skill_GetPower(int id) {
    return Skill_FindById(id)->power;
}

int Skill_GetSpecialty(int id) {
    u_short v = Skill_FindById(id)->u0.b0.field_3 & 0xF;

    if (v == 6) {
        return Rand_Next() % 5;
    }
    return v;
}

SkillShotXa *Skill_GetShotXa(int id) {
    EntED40 *e = Skill_FindById(id);
    Skill_Xa.file = e->shotXaFile;
    Skill_Xa.channel = e->shotXaChannel;
    return &Skill_Xa;
}

/* Unnamed: WAZADATA byte 0x10 bit set (8/0x10/0x20/1/2 tested for different battle effects), no
 * single meaning. */
int func_8001F020(int id) {
    return Skill_FindById(id)->u10.field_10b;
}

/* Unnamed: WAZADATA field_20 low nibble, bit 8 retargets in battle target selection; other bits
 * unproven. */
int func_8001F044(int id) {
    return Skill_FindById(id)->field_20 & 0xF;
}

int Skill_GetStatusFlags(int id) {
    return Skill_FindById(id)->statusFlags & 0x3FFFFFF;
}

int Skill_GetCureFlags(int id) {
    return Skill_FindById(id)->field_1C & 0x3FFFF;
}

int Skill_GetRank(int id) {
    return Skill_FindById(id)->u0.field_0 >> 28;
}

/* Unnamed: WAZADATA (field_10>>8)&0x7FFF mixed effect flag set (bits 4, 0x2000 tested), no
 * single meaning. */
int func_8001F0E4(int id) {
    return (Skill_FindById(id)->u10.field_10 >> 8) & 0x7FFF;
}

/* Unnamed: WAZADATA field_14 &0x3FF effect flags read once in battle damage calc, meaning
 * unproven. */
int func_8001F10C(int id) {
    return Skill_FindById(id)->field_14 & 0x3FF;
}

int Skill_GetBuffFlags(int id) {
    return (Skill_FindById(id)->field_14 >> 10) & 0x1FFF;
}

/* Unnamed: WAZADATA (field_1C>>18)&0x1F flags read once in battle damage calc, meaning unproven
 * (issue #4 calls it "prevent", unconfirmed). */
int func_8001F158(int id) {
    return (Skill_FindById(id)->field_1C >> 18) & 0x1F;
}

/* Unnamed: WAZADATA (field_1C>>23)&0xFF flags read once in battle turn code, meaning unproven. */
int func_8001F180(int id) {
    return (Skill_FindById(id)->field_1C >> 23) & 0xFF;
}
