#include "common.h"
#include "file_ids.h"
#include "stag3000/stag3000.h"
#include "stag3000/fighterhud.h"


int Stg30_FighterHudFadeDelay[] = { 5, 11, 17, 5, 11, 17 };
TextPos Stg30_FighterHudNamePos[] = { { 17, 215 }, { 116, 215 }, { 215, 215 }, { 17, 16 }, { 116, 16 }, { 215, 16 } };
u_char Stg30_OrderLabelMsgs[] = { 0xA, 0xB, 0xC, 0xD, 6 };
Halves Stg30_OrderLabelPos[] = { { 0x12, 0xAB }, { 0x75, 0xAB }, { 0xD8, 0xAB } };
int Stg30_FighterHudParts[] = {
    CD_ENTRY(CD_FILE_FIGHT000, 0x23),
    CD_ENTRY(CD_FILE_FIGHT000, 0x24),
    CD_ENTRY(CD_FILE_FIGHT000, 0x25),
    CD_ENTRY(CD_FILE_FIGHT000, 0x20),
    CD_ENTRY(CD_FILE_FIGHT000, 0x21),
    CD_ENTRY(CD_FILE_FIGHT000, 0x22),
};
int Stg30_StatusIconGroups[] = { 4, 8, 0x10, 0x40000, 0x80000, 0x100000 };
int Stg30_StatusIconFlags[] = { 1, 2, 4, 8, 0x10000, 0x8000 };
TextPos Stg30_StatusIconPos[] = { { -99, 85 }, { 0, 85 }, { 99, 85 }, { -99, -90 }, { 0, -90 }, { 99, -90 } };
TaskDesc Stg30_FighterHudDesc = {
    Stg30_FighterHudInit, Stg30_FighterHudUpdate, Stg30_FighterHudDestroy,
    Stg30_FighterHudDraw, 0x14, 0,
};

void Stg30_FighterHudInit(Actor *a0, int argument) {
    Actor **args = (Actor **)argument;
    ((Stg30FighterHudWork *)a0->work)->ref = args[0];
    a0->param = args[0]->param;
}

void Stg30_FighterHudUpdate(Actor *a0) {
    Stg30FighterHudWork *w = (Stg30FighterHudWork *)a0->work;
    TextOpenArgs args;
    int v;

    switch (a0->stateLevel0) {
    case 0:
        w->labelSlide = 12;
        Mem_FillWordsNeg1(w->text, 2);
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            if (a0->frameCount > Stg30_FighterHudFadeDelay[a0->param] && w->openScale != 0x1000) {
                w->openScale += 0x100;
            }
            if (w->openScale == 0x1000) {
                Task_NextState1(a0);
            }
            break;
        case 1:
            args.text = (int)Stg30_Battle.digis[a0->param].name;
            args.bigFont = 0;
            args.color = 0;
            args.pos.x = Stg30_FighterHudNamePos[a0->param].x;
            args.pos.y = Stg30_FighterHudNamePos[a0->param].y;
            args.charDelay = 8;
            args.charAdvance = 0;
            args.lineAdvance = 0;
            Text_Open(&w->text[0], &args);
            Task_NextState1(a0);
            break;
        case 2:
            v = Stg30_Battle.turns[a0->param].turnType;
            if (v != 0) {
                if (w->labelSlide != 0) {
                    w->labelSlide -= 4;
                } else {
                    Text_OpenById(&w->text[1], Stg30_OrderLabelMsgs[v - 1], 0, Stg30_OrderLabelPos[a0->param]);
                }
            } else if (w->labelSlide != 12) {
                w->labelSlide += 4;
                Text_Close(&w->text[1]);
            }
            break;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            switch (a0->stateLevel2) {
            case 0:
            default:
                Text_CloseArray(w->text, 2);
                Task_NextState2(a0);
                break;
            case 1:
                break;
            }
            break;
        case 1:
            Task_SetState01(a0, 1, 1);
            break;
        }
        break;
    }
}

void Stg30_FighterHudDestroy(Actor *a0) {
    Text_CloseArray(((Stg30FighterHudWork *)a0->work)->text, 2);
    Task_DefaultDestroy(a0);
}

void Stg30_SetGaugeParts(GfxPart *p, int unit, int num, int den) {
    int lv[4];
    int masks[4];
    int n;
    int i;

    if (num != 0) {
        n = num * 40 / den;
        if (n == 0) {
            n = 1;
        }
    } else {
        n = 0;
    }
    masks[0] = unit;
    masks[1] = unit * 2;
    masks[2] = unit * 4;
    masks[3] = unit * 8;
    if (n < 10) {
        lv[0] = 10 - n;
        lv[1] = 10;
        lv[2] = 10;
        lv[3] = 10;
    } else if (n < 20) {
        lv[0] = 0;
        lv[1] = 20 - n;
        lv[2] = 10;
        lv[3] = 10;
    } else if (n < 30) {
        lv[0] = 0;
        lv[1] = 0;
        lv[2] = 30 - n;
        lv[3] = 10;
    } else {
        lv[0] = 0;
        lv[1] = 0;
        lv[2] = 0;
        lv[3] = 40 - n;
    }
    for (; p->fileId != 0; p++) {
        for (i = 0; i < 4; i++) {
            if (p->groupMask == masks[i]) {
                p->palette = lv[3 - i];
            }
        }
    }
}

void Stg30_FighterHudDraw(Actor *a0) {
    Stg30FighterHudWork *w = (Stg30FighterHudWork *)a0->work;
    GfxPart *p;
    GfxPart *q;
    DigiRosterEntry *d;
    int off;
    int j;
    int m;
    int k;
    int t;

    if (a0->stateLevel0 != 2) {
        p = (GfxPart *)Cd_GetFileEntry(Stg30_FighterHudParts[a0->param]);
        off = 0;
        for (q = p; q->fileId != 0; q++) {
            j = 0;
            m = q->groupMask;
            for (; j < 6; j++) {
                if (m & Stg30_StatusIconGroups[j]) {
                    if (Stg30_Battle.statusFlags[a0->param] & Stg30_StatusIconFlags[j]) {
                        q->x = Stg30_StatusIconPos[a0->param].x + off;
                        off += 10;
                        q->y = Stg30_StatusIconPos[a0->param].y;
                        q->visible = 1;
                    } else {
                        q->visible = 0;
                    }
                }
            }
        }
        for (q = p; q->fileId != 0; q++) {
            t = w->openScale;
            if (t != 0x1000) {
                q->unscaled = 0;
                q->scaleY = w->openScale;
            } else {
                q->unscaled = 1;
                q->scaleY = t;
            }
            if (q->groupMask & 1) {
                if (w->labelSlide == 12) {
                    q->visible = 0;
                } else {
                    q->visible = 1;
                    q->y = w->labelSlide + 0x55;
                }
            }
        }
        k = a0->param;
        if (k < 3) {
            DigiRosterEntry *s = &Stg30_Battle.digis[k];

            Gfx_SetPartsNumber(p, 0x20, 3, s->maxHp);
            Gfx_SetPartsNumber(p, 0x40, 3, s->hp);
            Gfx_SetPartsNumber(p, 0x80, 3, s->maxMp);
            Gfx_SetPartsNumber(p, 0x100, 3, s->mp);
            Gfx_SetPartsNumber(p, 0x200, 2, s->level);
        }
        d = &Stg30_Battle.digis[a0->param];
        if (a0->param < 3) {
            Stg30_SetGaugeParts(p, 0x400, d->hp, d->maxHp);
            Stg30_SetGaugeParts(p, 0x4000, d->mp, d->maxMp);
        } else {
            Stg30_SetGaugeParts(p, 0x20, d->hp, d->maxHp);
        }
        Gfx_DrawParts(p);
    }
}
