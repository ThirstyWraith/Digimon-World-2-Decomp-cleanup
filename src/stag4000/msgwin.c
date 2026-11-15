#include "common.h"
#include "stag4000/stag4000.h"
#include "stag4000/stag4000_funcs.h"
#include "stag4000/linkedmodel.h"
#include "stag4000/msgwin.h"

TaskDesc Stg40_MsgWinDesc = {
    Stg40_MsgWinInit, Stg40_MsgWinUpdate, Task_DefaultDestroy, Stg40_MsgWinDraw, 0x28, 0,
};

u_char *Stg40_NumToDigits(int i, int v) {
    int d = 10000;
    int nz = 0;
    u_char *p = Stg40_DigitBufs[i];
    int k;
    int q;

    v = (v > 99999) ? 99999 : v;
    for (k = 0; k < 4; k++) {
        q = v / d;
        *p = q;
        if (*p != 0) {
            nz = -1;
        }
        v -= q * d;
        p -= nz;
        d /= 10;
    }
    p[1] = 0xFF;
    p[0] = v;
    p = Stg40_DigitBufs[i];
    return p;
}

void Stg40_MsgWinOpen(int i, int file, int a2, int a3) {
    TextOpenArgs arg;
    int *p;

    arg.bigFont = 1;
    arg.color = 0;
    arg.pos.x = 0;
    arg.pos.y = 0;
    arg.charAdvance = 0;
    arg.lineAdvance = 0xF;
    arg.text = (int)Cd_GetFileEntry(file);
    arg.charDelay = 1;
    p = &Stg40_MsgWinTexts[i];
    p[5] = 0;
    arg.strArg0 = a2;
    arg.strArg1 = a3;
    Text_Open(p, &arg);
}

void Stg40_MsgWinClose(int i) {
    Text_Close(&Stg40_MsgWinTexts[i]);
}

int Stg40_MsgWinIsFinished(int i) {
    int *p = &Stg40_MsgWinTexts[i];

    return Text_IsFinished(*p);
}

int Stg40_MsgWinCloseIfDone(int i) {
    int r = 0;

    if (Stg40_MsgWinIsFinished(i) == 1) {
        Stg40_MsgWinClose(i);
        r = 1;
    }
    return r;
}

int Stg40_MsgWinGetChoice(int i) {
    int *p = &Stg40_MsgWinTexts[i];

    return Text_WaitYesNo(*p);
}

void Stg40_MsgWinInit(Actor *task, int argument) {
}

void Stg40_MsgWinUpdate(Actor *a0) {
    int *w = (int *)a0->work;
    int i;
    int m;

    switch (a0->stateLevel0) {
    case 1:
    case 2:
        break;
    case 0:
    default:
        m = -1;
        Stg40_MsgWinTask = a0;
        Stg40_MsgWinTexts = w;
        for (i = 4; i >= 0; i--) {
            w[i] = m;
        }
        Task_NextState0(a0);
        break;
    }
}

void Stg40_MsgWinDraw(Actor *task) {
}
