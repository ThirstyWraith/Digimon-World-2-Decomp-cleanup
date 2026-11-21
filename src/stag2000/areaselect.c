#include "common.h"
#include "file_ids.h"
#include "string.h"
#include "stag2000/stag2000.h"
#include "stag2000/areaselect.h"
#include "stag2000/mapbg.h"

/* Task callbacks the descriptors below need (defined further down). */
void Stg20_AreaSelectUpdate(Actor *a);
void Stg20_AreaSelectDraw(Actor *a);
/* New-game save blocks (Stg20_ApplyStartPreset). */
Stg20StartBlock Stg20_StartPreset0 = { {
    0x320, 0x320, 0x64, 0x64, 0xEA, 1, 0x2F, 0x35, 0x4A, 0, 0, 0x5A,
    0x5F, 0, 0, 0, 0, 0, 0, 0, 0x73, 0x75, 0x77, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0x78, 0x78, 0x7B,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0x203, 1, 0xFF,
    0, 0, 0x300, 0x102, 0xFF00, 0, 0, 0, 0, 0, 0,
} };
Stg20StartBlock Stg20_StartPreset1 = { {
    0xC80, 0xC80, 0xAF0, 0xAF0, 0xEB, 0x1E, 0x31, 0x43, 0x4D, 0, 0x55, 0x5A,
    0x5F, 0x60, 0x63, 0, 0, 0x6C, 0x6F, 0, 0x73, 0x75, 0x77, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0x78, 0x78, 0x78,
    0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x7B, 0x7B, 0x7B, 0x7B, 0x7B,
    0x7B, 0x7B, 0x7B, 0x7B, 0x7B, 0xA6, 0xA7, 0xC1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0xA2CB, 0xCDB9, 0xFFB9,
    0, 0, 0x2300, 0x2738, 0x32, 0xFF01, 0, 0, 0, 0, 0,
} };
/* "AKAGI", "NAOMI", "DINOGON" in the game's glyph codes (0x0A 'A', 0xFF end). */
u_char Stg20_PresetDigiNames[3][8] = {
    { 0x0A, 0x14, 0x0A, 0x10, 0x12, 0xFF },
    { 0x17, 0x0A, 0x18, 0x16, 0x12, 0xFF },
    { 0x0D, 0x12, 0x17, 0x18, 0x10, 0x18, 0x17, 0xFF },
};
Stg20Vec3 Stg20_MoveParams[] = { { 0, 0x7AE, 0x2666 }, { 0, 0x170A, 0x828F } };
Stg20Cell Stg20_DirCellDelta[4] = { { 0, 1 }, { -1, 0 }, { 0, -1 }, { 1, 0 } };
int Stg20_AreaIconHideMasks[] = { 0x1E0, 0x1D0, 0x1B0, 0x170, 0xF0 };
int Stg20_AreaScreenPartsIds[] = { 0x03D80002, 0x0DF50002, 0x0DF70002, 0x0CD90003, 0x05140003 };
TaskDesc Stg20_AreaSelectDesc = { 0, Stg20_AreaSelectUpdate, Task_DefaultDestroy, Stg20_AreaSelectDraw, 0x2DC, 0 };

/* Copy only the retail preset span; the rest of the save stays intact. */
static inline void Stg20_CopyStartPreset(GameState *save, const Stg20StartBlock *preset) {
    memcpy(&save->hp, preset, sizeof(*preset));
}

void Stg20_ApplyStartPreset(int arg0) {
    int i;
    int j;

    if (arg0 == 0) {
        Stg20_CopyStartPreset(&Save_GameState, &Stg20_StartPreset0);
        Save_GameState.elems[0].state = 0;
        Save_GameState.elems[1].state = 0;
        Save_GameState.elems[2].state = 0;
    } else {
        Stg20_CopyStartPreset(&Save_GameState, &Stg20_StartPreset1);
        Digi_InitFromTable(0x99, 0, &Save_GameState.elems[0]);
        Save_GameState.elems[0].state = 3;
        Digi_InitFromTable(0x99, 1, &Save_GameState.elems[1]);
        Save_GameState.elems[1].state = 4;
        Digi_InitFromTable(0x99, 2, &Save_GameState.elems[2]);
        Save_GameState.elems[2].state = 5;
        Digi_SortRoster();
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 8; j++) {
                Save_GameState.elems[i].name[j] = Stg20_PresetDigiNames[i][j];
            }
        }
    }
}

int Stg20_OwnsDigi(int id) {
    int i;

    for (i = 0; i < 0x24; i++) {
        if (Save_GameState.elems[i].state >= 2 && Save_GameState.elems[i].digiId == id) {
            return 1;
        }
    }
    return 0;
}

void Stg20_AddBits(int d) {
    GameState *g = &Save_GameState;

    g->bits += d;
    if (g->bits < 0) {
        g->bits = 0;
    }
    if (g->bits > 99999999) {
        g->bits = 99999999;
    }
}

void Stg20_RemoveOwnedDigi(int id) {
    int i;

    for (i = 0; i < 0x24; i++) {
        if (Save_GameState.elems[i].state >= 2 && Save_GameState.elems[i].digiId == id) {
            Save_GameState.elems[i].state = 0;
            break;
        }
    }
    Digi_SortRoster();
}

int Stg20_TestSpecialFlag(int id) {
    int i;
    int n;
    int free;
    int j;

    switch (id) {
    case 9000:
        n = Item_GetBagCapacity();
        for (j = 0; j < n; j++) {
            if (Save_GameState.bagItems[j] == 0) {
                return 1;
            }
        }
        return 0;
    case 9001:
        n = 0;
        free = 0;
        for (i = 0; i < 0x24; i++) {
            if (Save_GameState.elems[i].state == 0) {
                free = 1;
            }
            if (Save_GameState.elems[i].state >= 2) {
                n++;
            }
        }
        if (free == 0) {
            return 0;
        }
        return n < 12;
    case 9003:
        return Stg20_OwnsDigi(DG_SYAKOMON);
    case 9004:
        return Stg20_OwnsDigi(DG_IKKAKUMON);
    case 9005:
        return Stg20_OwnsDigi(DG_YANMAMON);
    case 9023:
        for (n = 0; n < 3; n++) {
            if (Save_GameState.elems[n].state == n + 3
                && Save_GameState.elems[n].hp != 0) {
                return 0;
            }
        }
        return 1;
    case 9009:
        return Save_GameState.slotItems[1] >= 0x10;
    case 9010:
        return Save_GameState.slotItems[1] >= 0x1F;
    case 9012:
        return Sys_State.prevGameMode == 0x32A;
    case 9034:
        return Sys_State.prevGameMode == 0x32B;
    case 9013:
        if (Sys_State.gameMode == 0x301 && Sys_State.modeArg == 3) {
            return 1;
        }
        if (Sys_State.gameMode == 0x321 && Sys_State.modeArg == 2) {
            return 1;
        }
        return 0;
    case 9014:
        if (Sys_State.gameMode == 0x301 && Sys_State.modeArg == 4) {
            return 1;
        }
        if (Sys_State.gameMode == 0x321 && Sys_State.modeArg == 3) {
            return 1;
        }
        return 0;
    case 9015:
        return Save_GameState.bits >= 500;
    case 9016:
        return Save_GameState.bits >= 1000;
    case 9017:
        return Save_GameState.bits >= 1500;
    case 9018:
        return Save_GameState.bits >= 2000;
    case 9019:
        return Save_GameState.bits >= 2500;
    case 9020:
        return Save_GameState.bits >= 3000;
    case 9021:
        return Save_GameState.bits >= 3500;
    case 9022:
        return Save_GameState.bits >= 4000;
    case 9024:
        return Save_GameState.rank < 2;
    case 9025:
        return Save_GameState.rank < 3;
    case 9026:
        return Save_GameState.rank < 4;
    case 9027:
        return Save_GameState.rank < 5;
    case 9028:
        return Save_GameState.rank < 6;
    case 9029:
        return Save_GameState.rank < 7;
    case 9030:
        return Save_GameState.rank < 8;
    case 9031:
        return Save_GameState.rank < 9;
    case 9032:
        return Save_GameState.rank < 10;
    case 9033:
        return Save_GameState.rank < 11;
    case 9035:
        if (Flag_Test(0x2C6) == 0) {
            return 0;
        }
        if (Flag_Test(0x2C7) == 0) {
            return 0;
        }
        return Flag_Test(0x2C8) != 0;
    }
    return 0;
}

void Stg20_SetSpecialFlag(int id, int on) {
    int i;
    int j;

    if (on == 0) {
        return;
    }
    switch (id) {
    case 0x238C:
        Save_GameState.slotItems[0] = 0xEB;
        break;
    case 0x23B5:
        Save_GameState.slotItems[0] = 0xEC;
        break;
    case 0x238D:
        Save_GameState.slotItems[17] = 0x76;
        break;
    case 0x238E:
        Stg20_ApplyStartPreset(0);
        break;
    case 0x238F:
        Stg20_ApplyStartPreset(1);
        break;
    case 0x2390:
        Stg20_AddBits(2000);
        break;
    case 0x2391:
        Stg20_AddBits(1000);
        break;
    case 0x2392:
        Stg20_RemoveOwnedDigi(DG_TOYAGUMON);
        Digi_AddNew(DG_FLORAMON);
        break;
    case 0x2393:
        Stg20_RemoveOwnedDigi(DG_CRABMON);
        Digi_AddNew(DG_DERAMON);
        break;
    case 0x2394:
        Stg20_RemoveOwnedDigi(DG_NUMEMON);
        Digi_AddNew(DG_GRYPHOMON);
        break;
    case 0x2395:
        Stg20_RemoveOwnedDigi(DG_GARURUMON);
        Digi_AddNew(DG_WIZARDMON);
        break;
    case 0x2396:
        Stg20_RemoveOwnedDigi(DG_NISEDRIMOGEMON);
        Digi_AddNew(DG_PRINCEMAMEMON);
        break;
    case 0x2397:
        Stg20_RemoveOwnedDigi(DG_DARKTYRANNOMON);
        Digi_AddNew(DG_METALGARURUMON);
        break;
    case 0x2398:
        Stg20_RemoveOwnedDigi(DG_ANGEWOMON);
        Digi_AddNew(DG_CRABMON);
        break;
    case 0x2399:
        Stg20_RemoveOwnedDigi(DG_METALSEADRAMON);
        Digi_AddNew(DG_KIWIMON);
        break;
    case 0x239A:
        Stg20_RemoveOwnedDigi(DG_SKULLGREYMON);
        Digi_AddNew(DG_STARMON);
        break;
    case 0x23AA:
        Stg20_AddBits(-500);
        break;
    case 0x23AB:
        Stg20_AddBits(-1000);
        break;
    case 0x23AC:
        Stg20_AddBits(-1500);
        break;
    case 0x23AD:
        Stg20_AddBits(-2000);
        break;
    case 0x23AE:
        Stg20_AddBits(-2500);
        break;
    case 0x23AF:
        Stg20_AddBits(-3000);
        break;
    case 0x23B0:
        Stg20_AddBits(-3500);
        break;
    case 0x23B1:
        Stg20_AddBits(-4000);
        break;
    case 0x239C:
        Save_GameState.rank = 1;
        break;
    case 0x239D:
        Save_GameState.rank = 2;
        break;
    case 0x239E:
        Save_GameState.rank = 3;
        break;
    case 0x239F:
        Save_GameState.rank = 4;
        break;
    case 0x23A0:
        Save_GameState.rank = 5;
        break;
    case 0x23A1:
        Save_GameState.rank = 6;
        break;
    case 0x23A2:
        Save_GameState.rank = 7;
        break;
    case 0x23A3:
        Save_GameState.rank = 8;
        break;
    case 0x23A4:
        Save_GameState.rank = 9;
        break;
    case 0x23A5:
        Save_GameState.rank = 10;
        break;
    case 0x23A6:
        Save_GameState.rankTitleSet = 0;
        break;
    case 0x23A7:
        Save_GameState.rankTitleSet = 1;
        break;
    case 0x23A8:
        Save_GameState.rankTitleSet = 2;
        break;
    case 0x23B3:
        for (j = 0; j < Item_GetBagCapacity(); j++) {
            if (Save_GameState.bagItems[j] == 0xC2) {
                Save_GameState.bagItems[j] = 0;
                Item_SortList();
                break;
            }
        }
        break;
    case 0x23B2:
    case 0x23B4:
        Save_GameState.mp = Save_GameState.maxMp;
        Save_GameState.hp = Save_GameState.maxHp;
        for (i = 0; i < 0x13; i++) {
            Save_GameState.slotStatus[i] = 0;
        }
        for (i = 0; i < 0x24; i++) {
            if (Save_GameState.elems[i].state != 0) {
                Save_GameState.elems[i].hp = Save_GameState.elems[i].maxHp;
                Save_GameState.elems[i].mp = Save_GameState.elems[i].maxMp;
            }
        }
        break;
    case 0x23B6:
        Flag_Set(0x25B, 0);
        Flag_Set(0x25C, 0);
        Flag_Set(0x25D, 0);
        Flag_Set(0x262, 1);
        Flag_Set(0x263, 1);
        Flag_Set(0x264, 1);
        break;
    case 0x23B7:
        Save_GameState.storageCounts[0xDA]++;
        break;
    case 0x23B8:
        Save_GameState.storageCounts[0xBF]++;
        break;
    case 0x23B9:
        Save_GameState.storageCounts[0xD6]++;
        break;
    case 0x23BA:
        Save_GameState.storageCounts[0xC0]++;
        break;
    case 0x23BB:
        Save_GameState.storageCounts[0xDF]++;
        break;
    case 0x23BC:
        Save_GameState.storageCounts[0xE0]++;
        break;
    case 0x23BD:
        Save_GameState.storageCounts[0xD3]++;
        break;
    case 0x23BE:
        Save_GameState.storageCounts[0xD8]++;
        break;
    case 0x23BF:
        Save_GameState.storageCounts[0x49]++;
        break;
    case 0x23C0:
        Save_GameState.storageCounts[0x4F]++;
        break;
    case 0x23C1:
        Save_GameState.storageCounts[0x2E]++;
        break;
    case 0x23C2:
        Save_GameState.storageCounts[0x34]++;
        break;
    }
}

void Stg20_OpenText(void *t, int text, int id, Stg20Cell *pos, int color) {
    TextOpenArgs args;

    if (id == 0) {
        args.text = text;
    } else {
        args.text = (int)Cd_GetFileEntry(id + 0x1FD0000);
    }
    args.bigFont = 0;
    args.color = color;
    memcpy(&args.pos, pos, sizeof(args.pos));
    args.charAdvance = 0;
    args.lineAdvance = 0xC;
    args.charDelay = 0;
    Text_Open(t, &args);
}

Stg20Cell *Stg20_GetActorCell(Actor *a) {
    ActorTransform *t = a->transform;

    Stg20_CellTmp.x = (t->pos.x + 0x4500) / 0x600;
    Stg20_CellTmp.y = 0x16 - (t->pos.z + 0x4500) / 0x600;
    return &Stg20_CellTmp;
}

int Stg20_IsOnCellCenter(Actor *a) {
    ActorTransform *t = a->transform;
    int m = 0xE6;
    int r;
    int v;

    do {
        v = (t->pos.x + 0x12C73) % 0x600;
        if (v > m) {
            break;
        }
        r = 1;
        v = (t->pos.z + 0x12C73) % 0x600;
        if (v > m) {
            break;
        }
        return r;
    } while (0);
    return 0;
}

void Stg20_SnapToCell(Actor *a, int doX, int doZ) {
    ActorTransform *t = a->transform;

    if (doX) {
        t->pos.x = (t->pos.x + 0x12F00) / 0x600 * 0x600 - 0x12C00;
    }
    if (doZ) {
        t->pos.z = (t->pos.z + 0x12F00) / 0x600 * 0x600 - 0x12C00;
    }
}

void Stg20_SetMoveParams(Actor *a, int i) {
    AxisMotion *v = &a->transform->axisMotion[2];

    if (v->speed == 0) {
        v->speed = Stg20_MoveParams[i].field_0;
    }
    v->accel = Stg20_MoveParams[i].field_4;
    v->maxSpeed = Stg20_MoveParams[i].field_8;
}

Stg20Cell *Stg20_GetCellInDir(Actor *a, int dir) {
    Stg20Cell *c = Stg20_GetActorCell(a);

    c->x += Stg20_DirCellDelta[dir].x;
    c->y += Stg20_DirCellDelta[dir].y;
    return c;
}

int Stg20_IsCellBlocked(Actor *a, int dir) {
    int mask;

    if (Stg20_MenuState.talkActive != 0) {
        return 0;
    }
    mask = 0xBF;
    if (a->kind == 0) {
        mask = 0x7F;
    }
    return Stg20_GetGridCell(Stg20_GetCellInDir(a, dir)) & mask;
}

void Stg20_AddOccupantMark(Actor *a, Stg20Marks *m, int dir, int timer) {
    Stg20Cell *c;
    int i;

    if (dir == -1) {
        c = Stg20_GetActorCell(a);
    } else {
        c = Stg20_GetCellInDir(a, dir);
    }
    for (i = 0; i < 5; i++) {
        if (m->cell[i].x == c->x && m->cell[i].y == c->y) {
            goto found;
        }
    }
    for (i = 0; i < 5; i++) {
        if (m->timer[i] == 0) {
            goto found;
        }
    }
    return;
found:
    m->cell[i] = *c;
    m->timer[i] = timer;
}

void Stg20_TickOccupantMarks(Actor *a, Stg20Marks *m) {
    int i;
    int flag = a->kind == 0;

    for (i = 0; i < 5; i++) {
        if (m->timer[i] != 0) {
            if (--m->timer[i] == 0) {
                Stg20_MarkGridOccupant(&m->cell[i], 0, flag);
            } else {
                Stg20_MarkGridOccupant(&m->cell[i], 1, flag);
            }
        }
    }
}

int Stg20_CellDistWeighted(Stg20Cell *c, int x, int y, int flag) {
    int dx = c->x - x;
    int dy;

    if (dx < 0) {
        dx = -dx;
    }
    dy = c->y - y;
    if (dy < 0) {
        dy = -dy;
    }
    if (flag) {
        dx *= 3;
    } else {
        dy *= 3;
    }
    return dx + dy;
}

int Stg20_AreaSelectFindDir(Actor *a, int dir) {
    Stg20NavWork *w = (Stg20NavWork *)a->work;
    Stg20Cell c;
    int best;
    int found;
    int i;
    int d;
    Stg20PickRec *r;

    c.x = w->recs[w->index].cell.x;
    c.y = w->recs[w->index].cell.y;
    best = 0x7D00;
    found = -1;
    for (i = 0; (r = &w->recs[i])->id != -1; i++) {
        if (i == w->index) {
            continue;
        }
        switch (dir) {
        case 0:
            if (c.y < r->cell.y) {
                d = Stg20_CellDistWeighted(&c, r->cell.x, r->cell.y, 1);
                if (d < best) {
                    best = d;
                    found = i;
                }
            }
            break;
        case 1:
            if (c.x > r->cell.x) {
                d = Stg20_CellDistWeighted(&c, r->cell.x, r->cell.y, 0);
                if (d < best) {
                    best = d;
                    found = i;
                }
            }
            break;
        case 2:
            if (c.y > r->cell.y) {
                d = Stg20_CellDistWeighted(&c, r->cell.x, r->cell.y, 1);
                if (d < best) {
                    best = d;
                    found = i;
                }
            }
            break;
        case 3:
            if (c.x < r->cell.x) {
                d = Stg20_CellDistWeighted(&c, r->cell.x, r->cell.y, 0);
                if (d < best) {
                    best = d;
                    found = i;
                }
            }
            break;
        }
    }
    return found;
}

const Halves Stg20_AreaNamePos = { 0xC6, 0x12 };
void Stg20_AreaSelectUpdate(Actor *a) {
    Stg20NavWork *w = (Stg20NavWork *)a->work;
    Stg20PickRec *r;
    int i;
    int n;
    int k;

    switch (a->stateLevel0) {
    case 0:
        if (Sys_State.prevGameMode == 0x602) {
            Sys_State.modeArg = Save_GameState.areaSelectArg;
        }
        Mem_FillWordsNeg1(&w->text, 1);
        w->index = 0;
        for (i = 0, n = 0; ; i++) {
            r = (Stg20PickRec *)Stg20_GetMapDest(i);
            if (i == Sys_State.modeArg) {
                w->index = n;
            }
            if (r->id == -1) {
                break;
            }
            if (r->id == 0 || Flag_Test(r->id) != 0) {
                w->recs[n] = *r;
                n++;
            }
        }
        w->recs[n].id = -1;
        w->redraw = 1;
        Save_GameState.areaSelectArg = Sys_State.modeArg;
        Task_NextState0(a);
        break;
    case 1:
        do {
            if (Pad_State[0].down > 0) {                k = Stg20_AreaSelectFindDir(a, 0);                if (k != -1) {                    Snd_PlayById(0x12, 0);                    w->index = k;                }                w->redraw = 1;            } else if (Pad_State[0].left > 0) {                k = Stg20_AreaSelectFindDir(a, 1);                if (k != -1) {                    Snd_PlayById(0x12, 0);                    w->index = k;                }                w->redraw = 1;            } else if (Pad_State[0].up > 0) {                k = Stg20_AreaSelectFindDir(a, 2);                if (k != -1) {                    Snd_PlayById(0x12, 0);                    w->index = k;                }                w->redraw = 1;            } else if (Pad_State[0].right > 0) {                k = Stg20_AreaSelectFindDir(a, 3);                if (k != -1) {                    Snd_PlayById(0x12, 0);                    w->index = k;                }                w->redraw = 1;            } else if (Pad_State[0].cross > 0) {                if (w->recs[w->index].mode != 0x301) {                    goto play;                }                if (w->recs[w->index].arg != 2 || Flag_Test(0x12) != 0) {                play:                    Snd_PlayById(0xE, 0);                    Task_NextState0(a);                }            }            if (w->redraw != 0) {                w->redraw = 0;                Text_Close(&w->text);                Text_OpenPacked(&w->text, w->recs[w->index].text, 0, Stg20_AreaNamePos);            }        } while (0);
        break;
    case 2:
        switch (a->stateLevel1) {
        case 0:
        default:
            Gfx_FadeOutToBlack(0xA);
            Task_NextState1(a);
        case 1:
            if (++a->stateLevel2 >= 0x19) {
                Sys_State.nextGameMode = w->recs[w->index].mode;
                Sys_State.modeArg = w->recs[w->index].arg;
                Text_CloseArray(&w->text, 1);
            }
            break;
        }
        break;
    }
}

void Stg20_AreaSelectDraw(Actor *a) {
    Stg20NavWork *w = (Stg20NavWork *)a->work;
    int i;
    GfxPart *p;
    GfxPart *q;

    for (i = 0; ; i++) {
        GfxPart *unused; /* block-scope decl: keeps GCC from copying the exit test (loop not inverted) */

        if (w->recs[i].fileId == 0) {
            break;
        }
        if (w->recs[i].flag != 0 && Flag_Test(w->recs[i].flag) != 0) {
            p = (GfxPart *)Cd_GetFileEntry(w->recs[i].altFileId);
        } else {
            p = (GfxPart *)Cd_GetFileEntry(w->recs[i].fileId);
        }
        for (q = p; q->fileId != 0; q++) {
            if (q->groupMask & (0xF - (1 << Math_CycleRange(a->elapsed, 6, 0, 3)))) {
                q->visible = 0;
            } else {
                q->visible = 1;
                q->x = w->recs[i].cell.x;
                q->y = w->recs[i].cell.y;
            }
        }
        Gfx_DrawParts(p);
    }
    p = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_MAPIC000, 0x0));
    for (q = p; q->fileId != 0; q++) {
        if (q->groupMask & 2) {
            q->palette = Math_CycleRange(a->elapsed, 4, 0, 7);
            q->x = w->recs[w->index].cell.x;
            q->y = w->recs[w->index].cell.y;
        }
    }
    Gfx_HidePartsByMask((GfxPart *)p, Stg20_AreaIconHideMasks[Sys_State.gameMode - 0x32A]);
    do {
        Gfx_DrawParts(p);
    } while (0);
    p = (GfxPart *)Cd_GetFileEntry(Stg20_AreaScreenPartsIds[Sys_State.gameMode - 0x32A]);
    for (q = p; q->fileId != 0; q++) {
        if (q->groupMask & 2) {
            q->palette = Math_CycleRange(a->elapsed, 4, 0, 0xF);
        }
    }
    Gfx_DrawParts(p);
}

void Stg20_AreaSelectShowName(Actor *a, int open) {
    Stg20PickWork *w = (Stg20PickWork *)a->work;

    if (open == 0) {
        Text_Close(&w->text);
    } else {
        Text_OpenPacked(&w->text, w->recs[w->index].text, 0, Stg20_AreaNamePos);
    }
}
