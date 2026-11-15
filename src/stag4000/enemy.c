#include "common.h"
#include "stag4000/stag4000.h"
#include "stag4000/enemy.h"
#include "stag4000/stag4000_funcs.h"
#include "stag4000/linkedmodel.h"
#include "stag4000/floor.h"
#include "stag4000/hud.h"
#include "stag4000/bitswin.h"
#include "stag4000/itemmenu.h"
#include "stag4000/enemyinfo.h"
#include "stag4000/msgwin.h"
#include "stag4000/obj.h"
#include "stag4000/player.h"

int Stg40_AiPathFlee(Stg40Ent48 *e, S16Pair *out) {
    Stg40Loc *loc = &e->loc;
    S16Pair c[3];
    short dx = Stg40_RootState->playerEnt->loc.u0.pair.values[0] - loc->u0.pair.values[0];
    short dy = Stg40_RootState->playerEnt->loc.u0.pair.values[1] - loc->u0.pair.values[1];
    int n;
    int i;

    if (abs(dx) >= 3 || abs(dy) >= 3) {
        return 0;
    }
    if (abs(dx) >= abs(dy)) {
        c[0].values[0] = dx >= 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
        c[0].values[1] = loc->u0.pair.values[1];
        if (dy == 0) {
            switch (e->octant) {
            case 0:
            case 1:
            case 7:
                dy--;
                break;
            }
        }
        c[1].values[0] = loc->u0.pair.values[0];
        c[1].values[1] = dy < 0 ? loc->u0.pair.values[1] + 1 : loc->u0.pair.values[1] - 1;
        c[2].values[0] = loc->u0.pair.values[0];
        c[2].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
    } else {
        c[0].values[1] = dy >= 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
        c[0].values[0] = loc->u0.pair.values[0];
        if (dx == 0) {
            switch (e->octant) {
            case 5:
            case 6:
            case 7:
                dx--;
                break;
            }
        }
        c[1].values[1] = loc->u0.pair.values[1];
        c[1].values[0] = dx < 0 ? loc->u0.pair.values[0] + 1 : loc->u0.pair.values[0] - 1;
        c[2].values[1] = loc->u0.pair.values[1];
        c[2].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
    }
    for (i = 0, n = 0; i < 3; i++) {
        out[n].values[0] = c[i].values[0];
        out[n].values[1] = c[i].values[1];
        n++;
    }
    return n;
}

int Stg40_AiPathToTarget(Stg40Ent48 *e, S16Pair *out) {
    S16Pair *p = &e->loc.u0.pair;
    short dx = Stg40_RootState->cmdArgs.values[0] - p->values[0];
    short dy = Stg40_RootState->cmdArgs.values[1] - p->values[1];

    if (dx == 0 && dy == 0) {
        return 0;
    }
    if (abs(dx) >= abs(dy)) {
        out->values[0] = dx < 0 ? p->values[0] - 1 : p->values[0] + 1;
        out->values[1] = p->values[1];
    } else {
        out->values[0] = p->values[0];
        out->values[1] = dy < 0 ? p->values[1] - 1 : p->values[1] + 1;
    }
    return 1;
}

int Stg40_AiPathChase(Stg40Ent48 *e, S16Pair *out) {
    Stg40Loc *loc = &e->loc;
    S16Pair c[3];
    short dx = Stg40_RootState->playerEnt->loc.u0.pair.values[0] - loc->u0.pair.values[0];
    short dy = Stg40_RootState->playerEnt->loc.u0.pair.values[1] - loc->u0.pair.values[1];
    int n;
    int i;

    if (abs(dx) + abs(dy) < 2) {
        return 0;
    }
    if (abs(dx) >= abs(dy)) {
        c[0].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
        c[0].values[1] = loc->u0.pair.values[1];
        c[1].values[0] = loc->u0.pair.values[0];
        c[1].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
        c[2].values[0] = loc->u0.pair.values[0];
        c[2].values[1] = dy >= 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
    } else {
        c[0].values[0] = loc->u0.pair.values[0];
        c[0].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
        c[1].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
        c[1].values[1] = loc->u0.pair.values[1];
        c[2].values[0] = dx >= 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
        c[2].values[1] = loc->u0.pair.values[1];
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        if (c[i].values[0] != loc->prevTile.values[0] || c[i].values[1] != loc->prevTile.values[1]) {
            out[n].values[0] = c[i].values[0];
            out[n].values[1] = c[i].values[1];
            n++;
        }
    }
    if (n != 3) {
        out[n].values[0] = loc->prevTile.values[0];
        out[n].values[1] = loc->prevTile.values[1];
        n++;
    }
    return n;
}

int Stg40_AiPathChaseInRoom(Stg40Ent48 *e, S16Pair *out) {
    short k = e->params[4];
    int i;
    int n;
    int m = 0;
    Stg40Loc *loc = &e->loc;
    S16Pair c[3];
    short dx = Stg40_RootState->playerEnt->loc.u0.pair.values[0] - loc->u0.pair.values[0];
    short dy = Stg40_RootState->playerEnt->loc.u0.pair.values[1] - loc->u0.pair.values[1];

    if (dx != 0) {
        if (dy != 0) {
            if (abs(dx) >= abs(dy)) {
                c[0].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
                c[0].values[1] = loc->u0.pair.values[1];
                c[1].values[0] = loc->u0.pair.values[0];
                c[1].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
            } else {
                c[1].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
                c[1].values[1] = loc->u0.pair.values[1];
                c[0].values[0] = loc->u0.pair.values[0];
                c[0].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
            }
            m = 2;
        } else {
            c[0].values[0] = dx < 0 ? loc->u0.pair.values[0] - 1 : loc->u0.pair.values[0] + 1;
            c[0].values[1] = loc->u0.pair.values[1];
            m = 1;
        }
    } else if (dy != 0) {
        c[0].values[0] = loc->u0.pair.values[0];
        c[0].values[1] = dy < 0 ? loc->u0.pair.values[1] - 1 : loc->u0.pair.values[1] + 1;
        m = 1;
    }
    for (i = 0, n = 0; i < m; i++) {
        if (k == (short)(Stg40_GetCellFlags(c[i].values[0], c[i].values[1]) & 0xF)) {
            out[n].values[0] = c[i].values[0];
            out[n].values[1] = c[i].values[1];
            n++;
        }
    }
    return n;
}

int Stg40_AiTryStep(Stg40Ent48 *e, int mode) {
    S16Pair buf[3];
    S16Pair *sel = NULL;
    Stg40Loc *loc = &e->loc;
    int i;
    int n;

    for (i = 0; i < 3; i++) {
        buf[i].values[0] = buf[i].values[1] = -1;
    }
    switch (mode) {
    case 0:
    default:
        n = Stg40_AiPathChase(e, buf);
        break;
    case 1:
        n = Stg40_AiPathFlee(e, buf);
        break;
    case 2:
        n = Stg40_AiPathChaseInRoom(e, buf);
        break;
    case 4:
        n = Stg40_AiPathToTarget(e, buf);
        break;
    case 3:
        return 0;
    }
    for (i = 0; i < n; i++) {
        if ((Stg40_GetCellFlags(buf[i].values[0], buf[i].values[1]) & 0x4020) == 0x4000) {
            sel = &buf[i];
            break;
        }
    }
    if (sel == NULL) {
        return 0;
    }
    e->targetHeading = (Stg40_DeltaToOctant(sel->values[0] - loc->u0.pair.values[0], sel->values[1] - loc->u0.pair.values[1]) << 16) >> 7;
    loc->prevTile.values[0] = loc->u0.pair.values[0];
    loc->prevTile.values[1] = loc->u0.pair.values[1];
    loc->u0.pair.values[0] = sel->values[0];
    loc->u0.pair.values[1] = sel->values[1];
    loc->moveFramesLeft = loc->moveFrames = 12;
    Stg40_ClearCellOccupied(loc->prevTile.values[0], loc->prevTile.values[1]);
    Stg40_SetCellOccupied(loc->u0.pair.values[0], loc->u0.pair.values[1], 1);
    loc->moving = 1;
    return 1;
}

const CVECTOR Stg40_EnemyFadeColor = { 0x80, 0x80, 0x80, 0 };
void Stg40_EnemyUpdate(Actor *a0) {
    Stg40ActWork *w = (Stg40ActWork *)a0->work;
    Stg40Ent48 *e = w->ent;
    Stg40Ent48 *other = Stg40_RootState->playerEnt;
    ActorModel *m;
    int lvl2;
    int n;
    int v;

    Stg40_SetCellOccupied(e->loc.u0.pair.values[0], e->loc.u0.pair.values[1], 1);
    if (e->flags & 0x1000) {
        Stg40_AutomapMoveMarker(e->loc.u0.pair.values[0], e->loc.u0.pair.values[1],
                      e->loc.prevTile.values[0], e->loc.prevTile.values[1], e->kind);
    }
    if (a0->stateLevel1 != 4) {
        Stg40EnemyParty *info = (Stg40EnemyParty *)e->params;
        int t = info->giftPoints / (short)info->pointsPerLevel;
        int lvl;
        lvl = 3;
        if (t < 4) {
            lvl = t;
        }
        v = lvl;
        if (v != 0) {
            v += 7;
            if (w->linkedModel != v) {
                w->pendingLinkedModel = v;
            }
        }
    }
    switch (a0->stateLevel1) {
    case 0:
    default:
        Stg40_ObjSetAnimIfNew(a0, 0x28);
        if (e->roomId == other->roomId) {
            Stg40_TurnQueueAdd(e->turnId);
            Task_SetState1(a0, 1);
            ((Stg40EnemyParty *)e->params)->idleCount = 0;
            ((Stg40EnemyParty *)e->params)->stepCount = 0;
            e->loc.prevTile.values[0] = e->loc.u0.pair.values[0];
            e->loc.prevTile.values[1] = e->loc.u0.pair.values[1];
            e->flags |= 0x1000;
        }
        break;
    case 1:
        Stg40_ObjSetAnimIfNew(a0, 0x28);
        if (Dung_StatePtr->freeze != 0) {
            break;
        }
        if (e->roomId != other->roomId) {
            Stg40_TurnQueueRemove(e->turnId);
            Task_SetState1(a0, 0);
            break;
        }
        if (Stg40_TurnQueueCurrent() != e->turnId) {
            break;
        }
        ((Stg40EnemyParty *)e->params)->idleCount++;
        if (((Stg40EnemyParty *)e->params)->idleCount > ((Stg40EnemyParty *)e->params)->idleTicks) {
            Task_SetState1(a0, 2);
            ((Stg40EnemyParty *)e->params)->idleCount = 0;
        } else {
            Stg40_TurnQueueNext();
        }
        break;
    case 2:
        switch (a0->stateLevel2) {
        case 0:
        default:
            if (Stg40_AiTryStep(e, ((Stg40EnemyParty *)e->params)->pathMode) == 1) {
                Stg40_ObjSetAnimIfNew(a0, 0x29);
                Task_SetState2(a0, 1);
            } else {
                Stg40_ObjSetAnim(a0, 0x28);
                Task_SetState2(a0, 2);
            }
            break;
        case 1:
            if (w->ent->loc.moveFramesLeft != 0) {
                break;
            }
            ((Stg40EnemyParty *)e->params)->stepCount++;
            if (((Stg40EnemyParty *)e->params)->stepCount >= ((Stg40EnemyParty *)e->params)->stepsPerBurst) {
                Task_SetState2(a0, 2);
            } else {
                Task_SetState2(a0, 0);
            }
            break;
        case 2:
            ((Stg40EnemyParty *)e->params)->stepCount = 0;
            Stg40_TurnQueueNext();
            if (Stg40_IsEntAdjacent(e, other) == 1) {
                Task_SetState1(a0, 3);
            } else {
                Task_SetState1(a0, 1);
            }
            break;
        }
        break;
    case 3:
        switch (a0->stateLevel2) {
        case 1:
            break;
        case 0:
        default:
            Stg40_ObjSetAnim(a0, 0x28);
            e->targetHeading = (Stg40_DeltaToOctant(other->loc.u0.pair.values[0] - e->loc.u0.pair.values[0],
                                         other->loc.u0.pair.values[1] - e->loc.u0.pair.values[1]) << 16) >> 7;
            Task_SetState2(a0, 1);
            break;
        }
        break;
    case 4:
        if (a0->digiId < 0x1F5) {
            switch (a0->stateLevel2) {
            case 0:
            default:
                Stg40_ObjSetAnim(a0, 0x28);
                Task_NextState2(a0);
                break;
            case 1:
                if (a0->stateLevel3++ < 10) {
                    break;
                }
                Task_NextState2(a0);
                e->flags |= 0x80;
                break;
            case 2:
                v = e->scaleX - 0x51;
                if (v < 0) {
                    v = 0;
                }
                e->scaleX = v;
                e->scaleZ = v;
                n = a0->stateLevel3;
                e->targetHeading += (n << 13) / 360;
                n++;
                a0->stateLevel3 = n;
                e->targetHeading &= 0xFFF;
                e->heading = e->targetHeading;
                if (++a0->stateLevel3 == 6) {
                    Snd_PlayById(0x17, 0);
                    w->pendingLinkedModel = 7;
                }
                if (e->scaleZ == 0) {
                    Task_NextState2(a0);
                }
                break;
            case 3:
                Task_SetState1(a0, 6);
                break;
            }
        } else {
            lvl2 = a0->stateLevel2;
            m = (ActorModel *)a0->model;
            switch (lvl2) {
            case 0:
                Stg40_ObjSetAnim(a0, 0x28);
                Task_NextState2(a0);
                break;
            case 1:
                if (a0->stateLevel3++ < 10) {
                    break;
                }
                Task_NextState2(a0);
                e->flags |= 0x80;
                m->tpageFlags = 0x20;
                m->clutRow = lvl2;
                m->flatColor = Stg40_EnemyFadeColor;
                Snd_PlayById(0x1F, 0);
                w->pendingLinkedModel = lvl2;
                break;
            case 2: {
                int v = e->scaleX - 0x51;
                if (v < 0) {
                    v = 0;
                }
                e->scaleX = v;
                e->scaleZ = v;
                if (m->flatColor.r != 0xFF) {
                    m->flatColor.r++;
                    m->flatColor.g++;
                    m->flatColor.b++;
                }
                if (e->scaleZ == 0) {
                    Task_NextState2(a0);
                }
                break;
            }
            case 3:
                Task_SetState1(a0, 6);
                break;
            }
        }
        break;
    case 6:
        Stg40_TurnQueueRemove(e->turnId);
        Stg40_ClearCellOccupied(e->loc.u0.pair.values[0], e->loc.u0.pair.values[1]);
        Stg40_AutomapMoveMarker(-1, -1, e->loc.u0.pair.values[0], e->loc.u0.pair.values[1], e->kind);
        e->flags = 0;
        if (a0 == Stg40_RootState->cmdActor) {
            Stg40_RootState->cmdActor = NULL;
            Stg40_EndTextObjCmd();
        }
        Task_SetState0(a0, 3);
        break;
    case 5:
        switch (a0->stateLevel2) {
        case 0:
        default:
            if (Stg40_AiTryStep(e, 4) == 1) {
                Stg40_ObjSetAnimIfNew(a0, 0x29);
                Task_SetState2(a0, 1);
            } else {
                Stg40_ObjSetAnim(a0, 0x28);
                Stg40_EndTextObjCmd();
                Task_SetState2(a0, 2);
            }
            break;
        case 2:
            break;
        case 1:
            if (w->ent->loc.moveFramesLeft != 0) {
                break;
            }
            Task_SetState2(a0, 0);
            break;
        }
        break;
    }
}
