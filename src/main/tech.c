#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/tech.h"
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
#include "main/techlist.h"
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
TechShotXa Tech_Xa;

TechData *Tech_FindById(int id) {
    TechData *p = (TechData *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_WAZADATA, 0x0));

    do {
        if (p->id == id) {
            return p;
        }
    } while ((p++)->id != 0);
    return 0;
}

int Tech_GetNameText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_WAZADATA);
    TechData *p = Tech_FindById(arg0);
    if (p != 0) {
        return p->nameOffset + base;
    }
    return 0;
}

int Tech_GetDescText(int arg0) {
    int base = Cd_GetFileOrNull(CD_FILE_WAZADATA);
    return Tech_FindById(arg0)->descOffset + base;
}

int Tech_GetCastAnim(int id) {
    return Tech_FindById(id)->castAnim;
}

int Tech_GetType(int id) {
    return Tech_FindById(id)->type;
}

int Tech_GetPartsEntry(int id) {
    return Tech_FindById(id)->partsEntry;
}

int Tech_GetMpCost(int id) {
    return Tech_FindById(id)->mpCost;
}

void Tech_GetFxSet(int id, int n, short *a, short *b) {
    TechData *p = Tech_FindById(id);
    int i;

    n *= 2;
    for (i = 0; i < 3; i++) {
        a[i] = p->fxFiles[n][i];
        b[i] = p->fxFiles[n + 1][i];
    }
}

int Tech_GetTarget(int id) {
    return Tech_FindById(id)->targetMode;
}

int Tech_GetPower(int id) {
    return Tech_FindById(id)->power;
}

int Tech_GetElement(int id) {
    u_short v = Tech_FindById(id)->element;

    if (v == ELEMENT_RANDOM) {
        return Rand_Next() % 5;
    }
    return v;
}

TechShotXa *Tech_GetShotXa(int id) {
    TechData *e = Tech_FindById(id);
    Tech_Xa.file = e->shotXaFile;
    Tech_Xa.channel = e->shotXaChannel;
    return &Tech_Xa;
}

/* Unnamed: WAZADATA byte 0x10 bit set (8/0x10/0x20/1/2 tested for different battle effects), no
 * single meaning. */
int func_8001F020(int id) {
    return Tech_FindById(id)->field_10 & 0xFF;
}

/* Unnamed: WAZADATA field_20 low nibble, bit 8 retargets in battle target selection; other bits
 * unproven. */
int func_8001F044(int id) {
    return Tech_FindById(id)->field_20 & 0xF;
}

int Tech_GetStatusFlags(int id) {
    return Tech_FindById(id)->statusFlags & 0x3FFFFFF;
}

int Tech_GetCureFlags(int id) {
    return Tech_FindById(id)->field_1C & 0x3FFFF;
}

int Tech_GetEvoLvl(int id) {
    return Tech_FindById(id)->evoLvl;
}

/* Unnamed: WAZADATA (field_10>>8)&0x7FFF mixed effect flag set (bits 4, 0x2000 tested), no
 * single meaning. */
int func_8001F0E4(int id) {
    return (Tech_FindById(id)->field_10 >> 8) & 0x7FFF;
}

/* Unnamed: WAZADATA field_14 &0x3FF effect flags read once in battle damage calc, meaning
 * unproven. */
int func_8001F10C(int id) {
    return Tech_FindById(id)->field_14 & 0x3FF;
}

int Tech_GetBuffFlags(int id) {
    return (Tech_FindById(id)->field_14 >> 10) & 0x1FFF;
}

/* Unnamed: WAZADATA (field_1C>>18)&0x1F flags read once in battle damage calc, meaning unproven
 * (issue #4 calls it "prevent", unconfirmed). */
int func_8001F158(int id) {
    return (Tech_FindById(id)->field_1C >> 18) & 0x1F;
}

/* Unnamed: WAZADATA (field_1C>>23)&0xFF flags read once in battle turn code, meaning unproven. */
int func_8001F180(int id) {
    return (Tech_FindById(id)->field_1C >> 23) & 0xFF;
}
