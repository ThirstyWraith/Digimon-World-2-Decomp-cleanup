#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/nameentry.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"

/* Task callbacks the descriptors below name (defined further down). */
void Menu_NameEntryInit(Actor *a, int argument);
void Menu_NameEntryTask(Actor *a0);
void Menu_NameEntryDrawParts(Actor *a);

/* Name entry character grid: row stride and first column of each of the 3 pages. */
int Menu_NameEntryRowStride[] = { 6, 6, 3 };
int Menu_NameEntryPageCol[] = { 0, 5, 10 };
TaskDesc Menu_NameEntryDesc = {
    Menu_NameEntryInit, Menu_NameEntryTask, Task_DefaultDestroy, Menu_NameEntryDrawParts, 0x30, 0,
};

u_char Menu_NameEntryGetChar(Actor *a0) {
    MenuNameEntryWork *w;
    int base;
    int k;
    u_char *p;

    w = a0->work;
    base = 0x1FD00D4;
    base += w->charTableOfs;
    k = w->cursorX >= 10;
    if (w->cursorX >= 5) {
        k++;
    }
    p = (u_char *)Cd_GetFileEntry(base + k);
    return p[w->cursorY * Menu_NameEntryRowStride[k] + w->cursorX - Menu_NameEntryPageCol[k]];
}

void Menu_NameEntryInit(Actor *a, int argument) {
    MenuNameEntryArg * v = (MenuNameEntryArg *)argument;
    MenuNameEntryWork *w = a->work;

    *(MenuNameEntryArg *)w = *v;
    switch (w->mode) {
    case 0:
    default:
        w->maxLen = 0xD;
        break;
    case 1:
        w->maxLen = 5;
        break;
    case 2:
        w->maxLen = 7;
        break;
    }
}
extern u_char Menu_NameEntryGetChar(Actor *);
extern void Snd_SaveCurrentId(void);
extern void Snd_RestoreSavedId(void);

void Menu_NameEntryTask(Actor *a0) {
    MenuNameEntryWork *w = (MenuNameEntryWork *)a0->work;
    u_char *p;
    u_char *src;
    int i;
    int j;
    u_short k;
    TextOpenArgs arg;
    TextOpenArgs arg2;

    switch (w->mode) {
    default:
    case 0:
        p = Save_GameState.elems[w->rosterIndex].name;
        break;
    case 1:
        p = Save_GameState.playerName;
        break;
    case 2:
        p = Save_GameState.beetleName;
        break;
    }
    switch (a0->stateLevel0) {
    case 0:
        Mem_FillWordsNeg1(&w->gridText0, 5);
        {
            int j;
            for (j = 0; j < w->maxLen; j++) {
                p[j] = 0xFD;
            }
            p[j] = 0xFF;
        }
        switch (w->mode) {
        default:
        case 0:
            src = Digi_GetDefaultName(Save_GameState.elems[w->rosterIndex].digiId);
            for (i = 0; i < 14; i++) {
                if (src[i] == 0xFF) {
                    break;
                }
                p[i] = src[i];
            }
            break;
        case 1:
            p[0] = 0xA;
            p[1] = 0x2E;
            p[2] = 0x2C;
            p[3] = 0x35;
            p[4] = 0x24;
            break;
        case 2:
            p[0] = 0x10;
            p[1] = 0x38;
            p[2] = 0x31;
            p[3] = 0x31;
            p[4] = 0x28;
            p[5] = 0x35;
            break;
        }
        Snd_SaveCurrentId();
        Snd_PlayById(0x22, 1);
        w->charTableOfs = 6;
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Text_Close(&w->gridText0);
            Text_Close(&w->gridText1);
            Text_Close(&w->gridText2);
            Text_Close(&w->nameText);
            arg.text = (int)Cd_GetFileEntry(w->charTableOfs + 0x1FD00D4);
            arg.pos.x = 0x28;
            arg.pos.y = 0x42;
            arg.charAdvance = 0x13;
            arg.bigFont = 1;
            arg.color = 0;
            arg.lineAdvance = 0x12;
            arg.charDelay = 0;
            Text_Open(&w->gridText0, &arg);
            arg.text = (int)Cd_GetFileEntry(w->charTableOfs + 0x1FD00D5);
            arg.pos.x += 0x65;
            Text_Open(&w->gridText1, &arg);
            arg.text = (int)Cd_GetFileEntry(w->charTableOfs + 0x1FD00D6);
            arg.pos.x += 0x65;
            Text_Open(&w->gridText2, &arg);
            arg.pos.x = 0x26;
            arg.text = (int)p;
            arg.pos.y = 0x20;
            arg.charAdvance = 0;
            arg.lineAdvance = 0;
            arg.charDelay = 0;
            Text_Open(&w->nameText, &arg);
            switch (w->mode) {
            default:
            case 0:
                arg2.text = (int)Digi_GetDefaultName(Save_GameState.elems[w->rosterIndex].digiId);
                break;
            case 1:
                arg2.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x74));
                break;
            L34:
                w->cursorX = 10;
                w->cursorY = 7;
                Snd_PlayById(0x12, 0);
                goto keys_done;
            Lnone:
                Snd_PlayById(0x10, 0);
                goto keys_done;
            case 2:
                arg2.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x72));
                break;
            }
            arg2.color = 4;
            arg2.pos.x = 0x23;
            arg2.bigFont = 0;
            arg2.pos.y = 0x13;
            arg2.charAdvance = 0;
            arg2.lineAdvance = 0;
            arg2.charDelay = 0;
            Text_Open(&w->headerText, &arg2);
            Task_NextState1(a0);
        case 1:
            k = Pad_State[0].repeat;
            if (k & 0x2000) {
                if (w->cursorX != 10) {
                    if (++w->cursorX == 10) {
                        w->cursorY = 7;
                    }
                    Snd_PlayById(0x12, 0);
                }
            } else if (k & 0x8000) {
                if (w->cursorX != 0) {
                    w->cursorX--;
                    Snd_PlayById(0x12, 0);
                }
            } else if (k & 0x1000) {
                if (w->cursorY != 0) {
                    w->cursorY--;
                    if (w->cursorX == 10) {
                        w->cursorX--;
                    }
                    Snd_PlayById(0x12, 0);
                }
            } else if (k & 0x4000) {
                if (w->cursorY != 7) {
                    w->cursorY++;
                    Snd_PlayById(0x12, 0);
                }
            } else if (Pad_State[0].r1 > 0) {
                if (w->namePos != w->maxLen) {
                    w->namePos++;
                    Snd_PlayById(0x12, 0);
                }
            } else if (Pad_State[0].l1 > 0) {
                if (w->namePos != 0) {
                    w->namePos--;
                    Snd_PlayById(0x12, 0);
                }
            } else if (Pad_State[0].triangle > 0) {
                i = w->namePos;
                if (i != 0) {
                    do {
                        int n = i - 1;
                        w->namePos = n;
                        p[n] = 0xFD;
                        Snd_PlayById(0xB, 0);
                    } while (0);
                }
            } else if (Pad_State[0].start > 0) {
                goto L34;
            } else if (Pad_State[0].cross > 0) {
                if (w->cursorX < 10 || w->cursorY < 4) {
                    if (w->namePos != w->maxLen) {
                        p[w->namePos] = Menu_NameEntryGetChar(a0);
                        w->namePos++;
                        Snd_PlayById(0xE, 0);
                    }
                } else if (w->cursorY == 7) {
                    for (i = 0; i < w->maxLen; i++) {
                        if (p[i] != 0xFD) {
                            break;
                        }
                    }
                    j = w->maxLen - 1;
                    if (i != w->maxLen) {
                        for (; j >= 0; j--) {
                            if (p[j] != 0xFD) {
                                break;
                            }
                            p[j] = 0xFF;
                        }
                        Task_NextState0(a0);
                        Snd_PlayById(0xE, 0);
                    } else {
                        goto Lnone;
                    }
                }
            }
        keys_done:
            if (w->namePos == w->maxLen) {
                w->cursorX = 10;
                w->cursorY = 7;
            }
            if (Pad_State[0].repeat & 0xF000) {
                w->blinkTimer = 0;
            }
            break;
        }
        break;
    case 2:
        if (Sys_State.gameMode != 0x500) {
            Snd_RestoreSavedId();
        }
        Text_CloseArray(&w->gridText0, 5);
        Task_NextState0(a0);
        break;
    }
}

void Menu_NameEntryDrawParts(Actor *a) {
    MenuNameEntryWork *w = a->work;
    GfxPart *base = (GfxPart *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_FIGHT000, 0x18));
    GfxPart *p;
    int v;
    int x;

    w->blinkTimer += Sys_State.frameDelta;
    for (p = base; p->fileId != 0; p++) {
        if (p->groupMask & 0x20) {
            v = w->namePos;
            p->y = -0x48;
            p->x = v * 9 - 0x71;
            if (w->namePos == w->maxLen) {
                p->visible = 0;
            } else {
                p->visible = 1;
            }
        } else if (p->groupMask & 0x40) {
            v = w->cursorX;
            x = -0x73;
            if (v >= 10) {
                x = -0x6D;
            }
            if (v >= 5) {
                x += 6;
            }
            p->x = x + v * 19;
            p->y = w->cursorY * 18 - 0x2F;
        }
        x = 0;
        if (w->cursorX >= 10 && w->cursorY >= 4) {
            x = w->cursorY - 3;
        }
        if (p->groupMask & 0x7DC) {
            p->visible = 0;
        }
        if (!(w->blinkTimer & 0x10)) {
            switch (x) {
            case 0:
                if (p->groupMask & 0x40) {
                    p->visible = 1;
                }
                break;
            case 1:
                if (p->groupMask & 0x80) {
                    p->visible = 1;
                }
                break;
            case 2:
                if (p->groupMask & 0x100) {
                    p->visible = 1;
                }
                break;
            case 3:
                if (p->groupMask & 0x200) {
                    p->visible = 1;
                }
                break;
            case 4:
                if (p->groupMask & 0x400) {
                    p->visible = 1;
                }
                break;
            }
        }
        if (w->mode == 0 && (p->groupMask & 4)) {
            p->visible = 1;
        }
        if (w->mode == 1 && (p->groupMask & 8)) {
            p->visible = 1;
        }
        if (w->mode == 2 && (p->groupMask & 0x10)) {
            p->visible = 1;
        }
    }
    Gfx_DrawParts(base);
}
