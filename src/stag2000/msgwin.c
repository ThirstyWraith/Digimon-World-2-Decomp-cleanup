#include "common.h"
#include "stag2000/stag2000.h"
#include "stag2000/msgwin.h"

/* Task callbacks the descriptors below need (defined further down). */
void Stg20_MsgWinInit(Actor *a, int v);
void Stg20_MsgWinUpdate(Actor *a);
void Stg20_MsgWinDestroy(Actor *a);
void Stg20_MsgWinDraw(Actor *a);

TaskDesc Stg20_MsgWinDesc = {
    Stg20_MsgWinInit, Stg20_MsgWinUpdate, Stg20_MsgWinDestroy, Stg20_MsgWinDraw, 0x20, 0,
};

void Stg20_MsgWinInit(Actor *a, int v) {
    a->param = v;
}

void Stg20_MsgWinUpdate(Actor *a) {
    Stg20MsgWinWork *w = (Stg20MsgWinWork *)a->work;
    TextOpenArgs args;

    switch (a->stateLevel0) {
    case 0:
        Mem_FillWordsNeg1((int *)w, 1);
        Flag_Set(0x10, 0);
        Task_NextState0(a);
        break;
    case 1:
        if (w->msgPending != 0) {
            args.text = w->msgText;
            args.bigFont = 1;
            args.color = 0;
            args.pos.x = 0x10;
            args.pos.y = 0xBA;
            args.charAdvance = 0;
            args.lineAdvance = 0x10;
            args.charDelay = 3;
            args.strArg0 = (int)w->name;
            Text_Open(w, &args);
            Flag_Set(0x10, 0);
            w->choice = -1;
            w->msgPending = 0;
        }
        if (w->choice == -1 && Flag_Test(0x10) != 0) {
            w->choice = Flag_Test(0x11);
        }
        break;
    case 2:
        break;
    }
}

void Stg20_MsgWinDestroy(Actor *a) {
    Text_CloseArray((int *)a->work, 1);
    Task_DefaultDestroy(a);
}

void Stg20_MsgWinDraw(Actor *a) {
    GfxPart *p;
    GfxPart *q;
    int id;

    id = 0x3120003;
    if (a->param != 0) {
        id = 0x3120001;
    }
    p = (GfxPart *)Cd_GetFileEntry(id);
    for (q = p; q->fileId != 0; q++) {
        q->unscaled = 1;
    }
    Gfx_DrawParts(p);
}

void Stg20_MsgWinClear(void) {
    Actor *e = Task_FindFirst(0x30D, -1, -1);

    if (e != NULL) {
        Text_Close((int *)e->work);
    }
}

void Stg20_MsgWinShowSkillDesc(int id) {
    Actor *e = Task_FindFirst(0x30D, -1, -1);

    if (e != NULL) {
        Stg20MsgWinWork *w = (Stg20MsgWinWork *)e->work;

        w->msgText = Skill_GetDescText(id);
        w->msgPending = 1;
    }
}

void Stg20_MsgWinShowSysMsg(int id) {
    Actor *e = Task_FindFirst(0x30D, -1, -1);

    if (e != NULL) {
        Stg20MsgWinWork *w = (Stg20MsgWinWork *)e->work;

        w->msgText = (int)Cd_GetFileEntry(id + 0x1FD0000);
        w->msgPending = 1;
    }
}

void Stg20_MsgWinShowDigiMsg(int text, int digi) {
    Actor *e = Task_FindFirst(0x30D, -1, -1);

    if (e != NULL) {
        Stg20MsgWinWork *w = (Stg20MsgWinWork *)e->work;
        u_char *name = Digi_GetDefaultName(digi);
        int i;

        for (i = 0; i < 0xE; i++) {
            w->name[i] = name[i];
        }
        w->msgText = (int)Cd_GetFileEntry(text + 0x1FD0000);
        w->msgPending = 1;
    }
}

int Stg20_MsgWinGetChoice(void) {
    Actor *e = Task_FindFirst(0x30D, -1, -1);

    if (e != NULL) {
        return ((Stg20MsgWinWork *)e->work)->choice;
    }
    return 0;
}
