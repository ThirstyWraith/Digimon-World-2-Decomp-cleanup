#include "common.h"
#include "file_ids.h"
#include "stag3000/stag3000.h"
#include "stag3000/techmenu.h"


TextPos Stg30_TechListTextPos[] = { { 21, 59 }, { 50, 108 }, { 156, 59 }, { 185, 108 } };
Halves Stg30_TechColumnLabelPos[] = { { 0x15, 0x30 }, { 0x32, 0x61 }, { 0x9C, 0x30 }, { 0xB9, 0x61 } };
int Stg30_TechMenuArrowBlinkMasks[] = { 0xA, 0xA0, 0xA00, 0xA000 };
TextPos Stg30_TechMenuCursorPos[] = { { -147, -52 }, { -118, -3 }, { -11, -52 }, { 18, -3 } };
int Stg30_TechMenuColHideMasks[] = { 0xAC, 0xCA, 0xB2, 0x12A };
TaskDesc Stg30_TechMenuDesc = { 0, Stg30_TechMenuUpdate, Task_DefaultDestroy, Stg30_TechMenuDraw, 0x54, 0 };

void Stg30_TechMenuBuildLists(void) {
    int cnt[4];
    int a[3];
    int b[3];
    DigiRosterEntry *d;
    int i;
    int j;
    int id;
    int k;
    int cost;
    int flag;
    int m;

    d = &Stg30_Battle.digis[Stg30_Battle.inputSlot];
    for (i = 0; i < 4; i++) {
        cnt[i] = 0;
        Stg30_TechMenuLists[i].techIds[13] = 0;
        for (j = 0; j < 12; j++) {
            Stg30_TechMenuLists[i].techIds[j] = 0;
        }
    }
    for (i = 0; i < 12; i++) {
        j = d->techs[i];
        if (j != 0) {
            k = Tech_GetType(j);
            cost = Tech_GetMpCost(j);
            Stg30_TechMenuLists[k].techIds[cnt[k]] = j;
            Stg30_TechMenuLists[k].disabled[cnt[k]] = (d->mp < cost) * 2;
            cnt[k]++;
        }
    }
    for (i = 0; i < 4; i++) {
        Stg30_TechMenuLists[i].techIds[13] = cnt[i];
    }
    if (Stg30_Battle.statusFlags[Stg30_Battle.inputSlot] & STATUS_DEMOTIVATED) {
        b[1] = 0;
        b[0] = 0;
        a[1] = 0;
        a[0] = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < cnt[i]; j++) {
                id = Stg30_TechMenuLists[i].techIds[j];
                m = Tech_GetPower(id);
                cost = Tech_GetMpCost(id);
                if (a[0] < m) {
                    a[0] = m;
                    a[1] = i;
                    a[2] = j;
                }
                if (b[0] < cost) {
                    b[0] = cost;
                    b[1] = i;
                    b[2] = j;
                }
            }
        }
        if (a[0] != 0) {
            Stg30_TechMenuLists[a[1]].disabled[a[2]] = 2;
        }
        if (b[0] != 0) {
            Stg30_TechMenuLists[b[1]].disabled[b[2]] = 2;
        }
    }
    flag = 0;
    for (i = 3; i < 6; i++) {
        if (Stg30_Battle.digis[i].hp != 0 && !(Stg30_Battle.statusFlags[i] & STATUS_UNTARGETABLE)) {
            flag = 1;
            break;
        }
    }
    if (!flag) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < cnt[i]; j++) {
                if (Tech_GetTarget(Stg30_TechMenuLists[i].techIds[j]) == TARGET_MODE_SINGLE_ENEMY) {
                    Stg30_TechMenuLists[i].disabled[j] = 2;
                }
            }
        }
    }
}

void Stg30_OpenTechText(void *a0, int id, int color, TextPos pos, int name, int delay) {
    TextOpenArgs args;

    if (name == 0) {
        args.text = Tech_GetDescText(id);
    } else {
        args.text = Tech_GetNameText(id);
    }
    args.bigFont = 0;
    args.color = color;
    args.pos.x = pos.x;
    args.pos.y = pos.y;
    args.charAdvance = 0;
    args.lineAdvance = 0;
    args.charDelay = delay;
    Text_Open(a0, &args);
}

const TextPos Stg30_TechDescTextPos = { 0x45, 0x96 };
void Stg30_TechMenuRefreshText(Actor *a0) {
    Stg30TechMenuWork *w = (Stg30TechMenuWork *)a0->work;
    int i;
    int j;
    int item;

    for (i = 0; i < 4; i++) {
        Stg30TechList *rec = &Stg30_TechMenuLists[i];
        for (j = 0; j < 3; j++) {
            int off = j + Stg30_TechMenuScroll[i];
            if (rec->techIds[off] != 0) {
                int k = j + 6;
                int color;
                TextPos pos = Stg30_TechListTextPos[i];
                pos.y += j * 0xB;
                color = (Stg30_TechMenuColumn ^ i) != 0;
                Stg30_OpenTechText(&w->texts[i * 3 + k], rec->techIds[off], color + rec->disabled[off], pos, 1, 0);
            }
        }
    }
    item = Stg30_TechMenuLists[Stg30_TechMenuColumn].techIds[Stg30_TechMenuRow[Stg30_TechMenuColumn] + Stg30_TechMenuScroll[Stg30_TechMenuColumn]];
    if (item != 0) {
        if (w->shownTech != item) {
            w->shownTech = item;
            Stg30_OpenTechText(&w->texts[5], item, 0, Stg30_TechDescTextPos, 0, 3);
        }
        w->mpCost = Tech_GetMpCost(item);
    } else {
        w->shownTech = -1;
        Text_Close(&w->texts[5]);
        w->mpCost = 0;
    }
}

const Halves Stg30_TechMenuTitlePos = { 0x14, 0x96 };
void Stg30_TechMenuUpdate(Actor *a0) {
    Stg30TechMenuWork *w = (Stg30TechMenuWork *)a0->work;
    short *row;
    short *top;
    int cat;
    int c;
    int i;

    switch (a0->stateLevel0) {
    case 0:
        Mem_FillWordsNeg1(w->texts, 0x12);
        Stg30_TechMenuBuildLists();
        w->shownTech = -1;
        Stg30_TechMenuColumn = 0;
        w->openScale = 0;
        Stg30_TechMenuRow[0] = 0;
        Stg30_TechMenuRow[1] = 0;
        Stg30_TechMenuRow[2] = 0;
        Stg30_TechMenuRow[3] = 0;
        Stg30_TechMenuScroll[0] = 0;
        Stg30_TechMenuScroll[1] = 0;
        Stg30_TechMenuScroll[2] = 0;
        Stg30_TechMenuScroll[3] = 0;
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            w->openScale += 0x555;
            if (w->openScale >= 0x1000) {
                w->openScale = 0x1000;
                Task_NextState1(a0);
            }
            break;
        case 1:
            cat = Stg30_TechMenuColumn;
            row = &Stg30_TechMenuRow[cat];
            top = &Stg30_TechMenuScroll[cat];
            do {
                if (Pad_State[0].left > 0) {
                    if (cat == 0) break;
                    Stg30_TechMenuColumn--;
                    Snd_PlayById(0xD, 0);
                    break;
                }
                if (Pad_State[0].right > 0) {
                    if (cat == 3) break;
                    Stg30_TechMenuColumn++;
                    Snd_PlayById(0xD, 0);
                    break;
                }
                if (Pad_State[0].repeat & 0x1000) {
                    if (*row != 0) {
                        *row -= 1;
                        Snd_PlayById(0xD, 0);
                        break;
                    }
                    if (*top == 0) break;
                    *top -= 1;
                    Snd_PlayById(0xD, 0);
                    break;
                }
                if (Pad_State[0].repeat & 0x4000) {
                    if (*row != 2) {
                        *row += 1;
                        Snd_PlayById(0xD, 0);
                        break;
                    }
                    if (Stg30_TechMenuLists[cat].techIds[*row + *top + 1] == 0) break;
                    *top += 1;
                    Snd_PlayById(0xD, 0);
                    break;
                }
                if (Pad_State[0].cross > 0) {
                    if (Stg30_TechMenuLists[cat].techIds[*row + *top] != 0 && Stg30_TechMenuLists[cat].disabled[*row + *top] == 0) {
                        Stg30_Battle.cancelled = 0;
                        Stg30_Battle.turns[Stg30_Battle.inputSlot].turnType = cat + 1;
                        Stg30_Battle.turns[Stg30_Battle.inputSlot].techId = Stg30_TechMenuLists[cat].techIds[*row + *top];
                        Stg30_Battle.turns[Stg30_Battle.inputSlot].effectKind = Stg30_GetTechEffectKind(Stg30_TechMenuLists[cat].techIds[*row + *top]);
                        Snd_PlayById(0xE, 0);
                        Task_NextState0(a0);
                        break;
                    }
                    Snd_PlayById(0x10, 0);
                    break;
                }
                if (Pad_State[0].triangle > 0) {
                    Stg30_Battle.cancelled = 1;
                    Snd_PlayById(0xB, 0);
                    Task_NextState0(a0);
                }
            } while (0);
            Stg30_TechMenuRefreshText(a0);
            Text_OpenById(w, 0x179, 4, Stg30_TechMenuTitlePos);
            for (i = 0; i < 4; i++) {
                if (Stg30_TechMenuColumn == i) {
                    c = 4;
                } else {
                    c = 5;
                }
                Text_OpenById(&w->texts[i + 1], i + 10, c, Stg30_TechColumnLabelPos[i]);
            }
            break;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Text_CloseArray(w->texts, 0x12);
            Task_NextState1(a0);
        case 1:
            w->openScale -= 0x555;
            if (w->openScale <= 0) {
                w->openScale = 0;
                Task_NextState0(a0);
            }
            break;
        }
        break;
    }
}

void Stg30_TechMenuDraw(Actor *a0) {
    Stg30TechMenuWork *w = (Stg30TechMenuWork *)a0->work;
    GfxPart *p;
    GfxPart *q;
    int m;
    int bit;
    int i;
    int m2;
    GfxPart *p2;
    GfxPart *q2;

    while (1) {
        if (a0->elapsed < 0x18) break;
        a0->elapsed = a0->elapsed - 0x18;
    }
    if (w->openScale == 0x1000) {
        p = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_FIGHT000, 0x1A));
        m = 0;
        bit = 2;
        for (i = 0; i < 4; i++) {
            if (Stg30_TechMenuScroll[i] == 0) {
                m |= bit;
                bit <<= 1;
                m |= bit;
                bit <<= 1;
            } else if (Stg30_TechMenuColumn != i) {
                m |= bit;
                bit <<= 2;
            } else {
                bit <<= 1;
                m |= bit;
                bit <<= 1;
            }
            if (Stg30_TechMenuLists[i].techIds[0xD] < 4 || Stg30_TechMenuLists[i].techIds[0xD] == Stg30_TechMenuScroll[i] + 3) {
                m |= bit;
                bit <<= 1;
                m |= bit;
                bit <<= 1;
            } else if (Stg30_TechMenuColumn != i) {
                m |= bit;
                bit <<= 2;
            } else {
                bit <<= 1;
                m |= bit;
                bit <<= 1;
            }
        }
        Gfx_HidePartsByMask(p, m);
        m2 = ~m & Stg30_TechMenuArrowBlinkMasks[Stg30_TechMenuColumn];
        for (q = p; q->fileId != 0; q++) {
            if (q->groupMask & m2) {
                q->palette = Math_PingPongRange(a0->elapsed, 4, 0, 3);
            }
        }
        Gfx_DrawParts(p);
    }
    p2 = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_FIGHT000, 0x19));
    Gfx_SetPartsScale(p2, 0x1000, w->openScale);
    Gfx_SetPartsNumber(p2, 0x1000, 3, w->mpCost);
    for (q2 = p2; q2->fileId != 0; q2++) {
        if (q2->groupMask & 0x4000) {
            q2->x = Stg30_TechMenuCursorPos[Stg30_TechMenuColumn].x;
            q2->y = Stg30_TechMenuCursorPos[Stg30_TechMenuColumn].y + Stg30_TechMenuRow[Stg30_TechMenuColumn] * 11;
            q2->palette = Math_PingPongRange(a0->elapsed, 4, 0, 3);
        }
    }
    Gfx_HidePartsByMask(p2, Stg30_TechMenuColHideMasks[Stg30_TechMenuColumn]);
    Gfx_DrawParts(p2);
}
