#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/digidata.h"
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

int Digi_GetDataFileId(int arg0) {
    if (arg0 < 0x12C) {
        return CD_FILE_MODELDT0;
    }
    if ((u_int)(arg0 - 0x190) < 0x65) {
        return CD_FILE_MODELDT2;
    }
    return CD_FILE_MODELDT1;
}

DigiData *Digi_FindDataById(int id) {
    DigiData *e = (DigiData *)Cd_GetFileEntry(Digi_GetDataFileId(id) << 16);
    int k;

    while (1) {
        k = (e->u4.packedId >> 1) & 0x7FFF;
        if (k == 0) {
            break;
        }
        if (k == id) {
            return e;
        }
        e++;
    }
    return 0;
}

int Digi_GetModelFile(int id) {
    return Digi_FindDataById(id)->u4.h4.modelFile;
}

int Digi_GetAnimFile(int arg0, int arg1) {
    return Digi_FindDataById(arg0)->animFiles[arg1];
}

u_char *Digi_GetDefaultName(int id) {
    int v;

    v = Digi_FindDataById(id)->nameOffset;
    v += Cd_GetFileOrNull(Digi_GetDataFileId(id));
    return (u_char *)v;
}

/* Unnamed: DigiData field_1E (MODELDTx), subtracted with +0x280 from fx Y, lineup sort key,
 * battle height bucket; values do not track model size (Monzaemon 857, Biyomon 1280), meaning
 * unproven. */
int func_8001E79C(int id) {
    return Digi_FindDataById(id)->field_1E;
}

/* Y offset of hit-fx slot 1 (the *_SpawnSkillHitFx of stag0000/3000/3500). */
int Digi_GetHitFxOffsetY(int id) {
    return Digi_FindDataById(id)->hitFxOffsetY;
}

void Digi_GetCastFxOffsets(int a0, void *a1) {
    u_char *base;
    DigiData *e;
    base = (u_char *)Cd_GetFileEntry((Digi_GetDataFileId(a0) << 16) | 1);
    e = Digi_FindDataById(a0);
    *(Row6 *)((u_char *)a1 + 0) = *(Row6 *)(base + e->castFxRow0 * 6);
    e = Digi_FindDataById(a0);
    *(Row6 *)((u_char *)a1 + 6) = *(Row6 *)(base + e->castFxRow1 * 6);
    e = Digi_FindDataById(a0);
    *(Row6 *)((u_char *)a1 + 12) = *(Row6 *)(base + e->castFxRow2 * 6);
}

/* Unnamed: DigiData packedId bit 0 (set on e.g. Overlord GAIA, C-Seadramon) picks sound 0x204 vs
 * 0x205 in the hit reaction; what the bit means is unproven. */
int func_8001E8D0(int id) {
    return Digi_FindDataById(id)->u4.packedId & 1;
}

u_short Digi_GetModelListId(int idx) {
    DigiData *p = (DigiData *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_MODELDAT, 0x0)) + idx;
    return (p->u4.packedId >> 1) & 0x7FFF;
}

int Digi_GetModelListCount(void) {
    DigiData *p = Cd_GetFileEntry(CD_ENTRY(CD_FILE_MODELDAT, 0x0));
    int i = 0;
    while ((p->u4.packedId >> 1) & 0x7FFF) {
        p++;
        i++;
    }
    return i;
}

int Digi_GetExpToNextLevel(int lv, int max, int cur) {
    int x;
    int exp;

    if (lv >= max) {
        return 99999999;
    }
    if (lv >= 62) {
        x = lv - 61;
        exp = 826540 + x * 65535;
    } else if (lv >= 31) {
        x = lv - 30;
        exp = x * x * x * 20 + x * x * 60 + x * 4580 + 31080;
    } else if (lv >= 21) {
        x = lv - 20;
        exp = x * x * x * 10 + x * x * 30 + x * 1220 + 5880;
    } else if (lv >= 11) {
        x = lv - 10;
        exp = x * x * x * 10 / 3 + x * x * 10 + x * 107 + 480;
    } else {
        x = lv;
        exp = x * x * x / 3 + x * x + x * 5;
    }
    if (exp < cur) {
        return 0;
    }
    return exp - cur;
}

int Digi_CalcMaxLevel(int x) {
    int h = x / 2;

    if (x < 6) {
        return x / 3 + 13;
    } else if (x < 18) {
        return h + 14;
    } else if (x < 28) {
        return h + 17;
    } else {
        int r = Rand_Next() % 3 + 2;
        return x + r;
    }
}
