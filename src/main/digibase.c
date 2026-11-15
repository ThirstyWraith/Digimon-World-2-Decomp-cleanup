#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/digibase.h"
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

DigiBaseData *Digi_FindBaseData(int id) {
    DigiBaseData *p = (DigiBaseData *)Cd_GetFileOrNull(CD_FILE_DIGIMNDT);
    short v;

loop:
    v = p->id;
    if (v == 0) {
        goto fail;
    }
    if (v == id) {
        return p;
    }
    p++;
    goto loop;
fail:
    return 0;
}

/* DIGIMNDT byte +3 (0..8): the parent's index into Stg20_DnaResultTbl (Stg20_GetDnaResult). */
int Digi_GetDnaGroup(int digiId) {
    return Digi_FindBaseData(digiId)->dnaGroup;
}

int Digi_GetType(int digiId) {
    return Digi_FindBaseData(digiId)->u4.attrsLo & 0xF;
}

int Digi_GetRank(int digiId) {
    return (Digi_FindBaseData(digiId)->u4.field_4h >> 4) & 0xF;
}

int Digi_GetSpecialty(int digiId) {
    return (Digi_FindBaseData(digiId)->u4.field_4h >> 8) & 0xF;
}

u_char Digi_GetLearnedSkill(int digiId) {
    return Digi_FindBaseData(digiId)->learnedSkill;
}

int Digi_GetStatGrowth(int id, int k) {
    switch (k) {
    default:
    case 0:
        return Digi_FindBaseData(id)->u4.field_4h >> 12;
    case 1:
        return Digi_FindBaseData(id)->u6.growthLo & 0xF;
    case 2:
        return (Digi_FindBaseData(id)->u6.field_6h >> 4) & 0xF;
    case 3:
        return (Digi_FindBaseData(id)->u6.field_6h >> 8) & 0xF;
    case 4:
        return Digi_FindBaseData(id)->u6.field_6h >> 12;
    }
}
