#include "common.h"
#include "stag3000/stag3000.h"
#include "stag3000/battlescript.h"

TaskDesc Stg30_BattleScriptDesc = { 0, Stg30_BattleScriptTask, Task_DefaultDestroy, 0, 4, 0x18 };

void Stg30_BuildGuardScript(int idx) {
    short *p = Stg30_BattleScript;

    *p++ = 2;
    *p++ = idx + 10;
    *p++ = 3;
    *p++ = idx;
    *p++ = 0xE;
    *p++ = 4;
    *p++ = 1;
    *p++ = 0;
    p[0] = 0x78;
    p[1] = 0x18;
    Stg30_Battle.digis[idx].mp += Stg30_Battle.digis[idx].maxMp / 10;
    if (Stg30_Battle.digis[idx].maxMp < Stg30_Battle.digis[idx].mp) {
        Stg30_Battle.digis[idx].mp = Stg30_Battle.digis[idx].maxMp;
    }
}

int Stg30_PrepareAction(int idx) {
    switch (Stg30_Battle.turns[idx].turnType) {
    case TURN_ATTACK:
    case TURN_COUNTER_ATTACK:
    case TURN_INTERRUPT:
    case TURN_ASSIST:
    default:
        Stg30_BuildSkillScript(idx);
        return 1;
    case TURN_GUARD:
        Stg30_BuildGuardScript(idx);
        return 1;
    }
}

void Stg30_BattleScriptTask(Actor *a0) {
    Stg30WorkPc *w = (Stg30WorkPc *)a0->work;
    Stg30Slots *sl = a0->children;
    int a[2];
    Stg30PopupArgs b;
    Stg30PopupArgs c;
    Stg30PopupArgs d;
    Stg30PopupArgs e;
    Stg30PopupArgs f;
    Stg30XaArgs g;
    short *h[1];
    Actor *t;
    SkillShotXa *q;
    int cont;
    int v;

    switch (a0->stateLevel0) {
    case 0:
        w->pc = Stg30_BattleScript;
        Task_NextState0(a0);
        break;
    case 1:
        cont = 1;
        do {
            switch (*w->pc) {
            case 0:
                switch (a0->stateLevel1) {
                case 0:
                default:
                    a0->elapsed = 0;
                    a0->stateLevel1++;
                case 1:
                    if (w->pc[1] < a0->elapsed) {
                        a0->stateLevel1 = 0;
                        w->pc += 2;
                    } else {
                        cont = 0;
                    }
                    break;
                }
                break;
            case 1:
                t = Task_FindFirst(0x509, -1, w->pc[1]);
                if (((Actor *)t)->stateLevel0 == 2) {
                    cont = 0;
                } else {
                    w->pc += 2;
                }
                break;
            case 2:
                Stg30_SetCameraShot(w->pc[1]);
                cont = 0;
                w->pc += 2;
                break;
            case 3:
                for (t = Task_FindFirst(0x509, -1, -1); t != NULL; t = Task_FindNext()) {
                    if (t->param == w->pc[1]) {
                        Stg30_FighterSetVisible((Actor *)t, 1);
                        Stg30_FighterQueueHomeReset((Actor *)t);
                    } else {
                        Stg30_FighterSetVisible((Actor *)t, 0);
                    }
                }
                w->pc += 2;
                break;
            case 4:
                for (t = Task_FindFirst(0x509, -1, -1); t != NULL; t = Task_FindNext()) {
                    if (t->param < 3) {
                        Stg30_FighterSetVisible((Actor *)t, 1);
                        Stg30_FighterQueueHomeReset((Actor *)t);
                    }
                }
                w->pc += 1;
                break;
            case 5:
                for (t = Task_FindFirst(0x509, -1, -1); t != NULL; t = Task_FindNext()) {
                    if (t->param >= 3) {
                        Stg30_FighterSetVisible((Actor *)t, 1);
                        Stg30_FighterQueueHomeReset((Actor *)t);
                    }
                }
                w->pc += 1;
                break;
            case 6:
                for (t = Task_FindFirst(0x509, -1, -1); t != NULL; t = Task_FindNext()) {
                    Stg30_FighterSetVisible((Actor *)t, 1);
                    Stg30_FighterQueueHomeReset((Actor *)t);
                }
                w->pc += 1;
                break;
            case 7:
                t = Task_FindFirst(0x509, -1, w->pc[1]);
                Task_SetState0((Actor *)t, 2);
                Task_SetState1((Actor *)t, 0);
                w->pc += 2;
                break;
            case 9:
                if (w->pc[1] != 6) {
                    t = Task_FindFirst(0x509, -1, w->pc[1]);
                    Task_SetState0((Actor *)t, 2);
                    Task_SetState1((Actor *)t, 1);
                    Task_SetState4((Actor *)t, (u_char)w->pc[2]);
                }
                w->pc += 3;
                break;
            case 10:
                Stg30_SetDigiAction(Task_FindFirst(0x509, -1, w->pc[1]), 3, w->pc[2]);
                w->pc += 3;
                break;
            case 11:
                Stg30_SetDigiAction(Task_FindFirst(0x509, -1, w->pc[1]), 4, w->pc[2]);
                w->pc += 3;
                break;
            case 12:
                Stg30_SetDigiAction(Task_FindFirst(0x509, -1, w->pc[1]), 5, w->pc[2]);
                if (w->pc[1] >= 3) {
                    Stg30_Battle.joinCandidate = w->pc[1];
                }
                w->pc += 3;
                break;
            case 13:
                Stg30_SetDigiAction(Task_FindFirst(0x509, -1, w->pc[1]), 6, w->pc[2]);
                w->pc += 3;
                break;
            case 8:
                Stg30_SetDigiAction(Task_FindFirst(0x509, -1, w->pc[1]), 0xC, w->pc[2]);
                w->pc += 3;
                break;
            case 19:
                switch (a0->stateLevel1) {
                case 0:
                default:
                    Task_Create(0x510, &sl->interruptTask, 0);
                    Task_NextState1(a0);
                case 1:
                    cont = 0;
                    if (sl->interruptTask == 0) {
                        w->pc += 1;
                        Task_SetState1(a0, 0);
                    }
                    break;
                }
                break;
            case 20:
                if (Stg30_Battle.turns[3].turnType == TURN_INTERRUPT) {
                    Stg30_Battle.interruptSlot = 3;
                } else if (Stg30_Battle.turns[4].turnType == TURN_INTERRUPT) {
                    Stg30_Battle.interruptSlot = 4;
                } else if (Stg30_Battle.turns[5].turnType == TURN_INTERRUPT) {
                    Stg30_Battle.interruptSlot = 5;
                }
                w->pc += 1;
                break;
            case 14:
                a[0] = w->pc[1];
                a[1] = w->pc[2];
                Task_Create(0x50C, &sl->field_0, (int)a);
                if (Stg30_Battle.statusMsg != 0) {
                    b.kind = 8;
                    b.status = Stg30_Battle.statusMsg;
                    Task_Create(0x50D, &sl->field_8, (int)&b);
                }
                w->pc += 3;
                break;
            case 15:
                c.kind = 0;
                c.value = w->pc[1];
                c.status = 0;
                Task_Create(0x50D, &sl->field_4, (int)&c);
                w->pc += 2;
                break;
            case 17:
                d.kind = w->pc[1] + 4;
                d.status = 0;
                Task_Create(0x50D, &sl->field_0, (int)&d);
                w->pc += 2;
                break;
            case 18:
                e.kind = 7;
                e.status = 0;
                Task_Create(0x50D, &sl->field_8, (int)&e);
                w->pc += 1;
                break;
            case 16:
                f.kind = w->pc[2];
                v = w->pc[1];
                if (v < 0) {
                    v = -v;
                }
                f.value = v;
                f.status = w->pc[3];
                Task_Create(0x50D, &sl->field_4, (int)&f);
                w->pc += 4;
                break;
            case 21:
                h[0] = Stg30_BattleScript;
                Task_Create(0x50E, &sl->actionLoadTask, (int)h);
                w->pc += 1;
                break;
            case 22:
                if (sl->actionLoadTask->stateLevel0 != 1) {
                    cont = 0;
                } else {
                    w->pc += 1;
                }
                break;
            case 23:
                switch (a0->stateLevel1) {
                case 0:
                default:
                    q = Skill_GetShotXa(w->pc[1]);
                    g.file = q->file;
                    g.channel = q->channel;
                    g.track = w->pc[2];
                    Task_Create(0x511, &sl->xaTask, (int)&g);
                    Task_NextState1(a0);
                case 1:
                    if (sl->xaTask->stateLevel0 != 1) {
                        cont = 0;
                        break;
                    }
                    Task_SetState0(sl->xaTask, 2);
                    w->pc += 3;
                    Task_SetState1(a0, 0);
                    break;
                }
                break;
            case 24:
                Task_SetState0(a0, 3);
                cont = 0;
                break;
            }
        } while (cont);
        break;
    }
}
