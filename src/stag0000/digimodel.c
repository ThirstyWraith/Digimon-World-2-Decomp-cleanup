#include "common.h"
#include "stag0000/stag0000.h"
#include "stag0000/digimodel.h"
#include "stag0000/stag0000_funcs.h"
#include "stag0000/scrollview.h"
#include "stag0000/dungsel.h"
#include "stag0000/font.h"
#include "stag0000/fightbg.h"
#include "stag0000/digiview.h"
#include "stag0000/lineup.h"
#include "stag0000/videomode.h"
#include "stag0000/groupview.h"

/* Task callbacks of this unit (defined further down; the descriptor comes first). */
void Stg00_DigiModelInit(Actor *arg0, int argument);
void Stg00_DigiModelTask(Actor *arg0);
void Stg00_DigiModelDraw(Actor *arg0);

AxisMotion Stg00_HitReactHop1Motion = { -0x18000, 0x2666, 0x320000 };
AxisMotion Stg00_HitReactHop2Motion = { -0x14000, 0x2666, 0x320000 };
AxisMotion Stg00_HitReactPushMotion = { 0x18000, -0x2000, 0x320000 };
TaskDesc Stg00_DigiModelDesc = {
    Stg00_DigiModelInit, Stg00_DigiModelTask, Task_DefaultDestroy, Stg00_DigiModelDraw, 0x30, 0x18,
};

void Stg00_DigiModelInit(Actor *arg0, int argument) {
    Stg00ModelArg * arg1 = (Stg00ModelArg *)argument;
    Stg00ModelWork *w;

    arg0->digiId = arg1->digiId;
    w = (Stg00ModelWork *)arg0->work;
    w->modelFile = Digi_GetModelFile(arg1->digiId);
    w->homePos = arg1->pos;
    w->facing = arg1->facing;
}

void Stg00_SpawnSkillCastFx(Actor *arg0, int arg1) {
    Stg00ModelWork *w = (Stg00ModelWork *)arg0->work;
    Actor **slot = arg0->children;
    Stg00TaskArgs args;
    short a[3];
    short b[3];
    Row6 rows[3];
    Stg00TaskArgs3 args2;
    Row6 *r;
    int i;

    Skill_GetFxSet(w->skillId, 0, a, b);
    Digi_GetCastFxOffsets(arg0->digiId, rows);
    r = &rows[arg1];
    for (i = 0; i < 3; i++) {
        if (a[i] != 0) {
            args.field_0 = a[i];
            args.field_4 = b[i];
            args.field_14 = w->facing;
            args.field_8 = w->homePos.x;
            args.field_C = w->homePos.y;
            args.field_10 = w->homePos.z;
            args.field_18 = 0x78;
            switch (i) {
            case 0:
                args.field_C -= func_8001E79C(arg0->digiId) + 0x280;
                break;
            case 1:
                args.field_C -= r->data[1];
                if (args.field_14 == 0) {
                    args.field_8 += r->data[0];
                    args.field_10 -= 0x100 + r->data[2];
                } else {
                    args.field_8 -= r->data[0];
                    args.field_10 += 0x100 + r->data[2];
                }
                break;
            case 2:
                break;
            }
            Task_Create(7, &slot[i + 1], (int)&args);
        }
    }
    args2.field_4 = w->skillId;
    args2.field_0 = 0;
    args2.field_8 = 0;
    Task_Create(0x10B, &slot[4], (int)&args2);
}

void Stg00_SpawnSkillHitFx(Actor *arg0) {
    Stg00ModelWork *w = (Stg00ModelWork *)arg0->work;
    Actor **slot = arg0->children;
    Stg00TaskArgs args;
    short a[3];
    short b[3];
    int i;

    Skill_GetFxSet(w->skillId, 1, a, b);
    for (i = 0; i < 3; i++) {
        if (a[i] != 0) {
            args.field_0 = a[i];
            args.field_4 = b[i];
            args.field_14 = w->facing;
            args.field_8 = w->homePos.x;
            args.field_C = w->homePos.y;
            args.field_10 = w->homePos.z;
            args.field_18 = 0x3C;
            switch (i) {
            case 0:
                args.field_C -= func_8001E79C(arg0->digiId) + 0x280;
                break;
            case 1:
                args.field_C -= Digi_GetHitFxOffsetY(arg0->digiId);
                break;
            case 2:
                break;
            }
            Task_Create(7, &slot[i + 1], (int)&args);
        }
    }
}

void Stg00_HitReactUpdate(Actor *arg0, int arg1, int arg2) {
    ActorTransform *t = arg0->transform;

    if (arg0->stateLevel3 == 0 && arg0->stateLevel4 == 0) {
        Actor_StopAxisMotion(arg0, 1);
    } else {
        Actor_ApplyAxisMotion(arg0, 1);
        Actor_ApplyAxisMotionRev(arg0, 2);
    }
    switch (arg0->stateLevel3) {
    case 0:
    default:
        switch (arg0->stateLevel4) {
        case 0:
        default:
            if (arg2) {
                Actor_SetAxisMotion(arg0, 2, &Stg00_HitReactPushMotion);
            }
            if (!Anim_HasModelAnim(arg0, 0x14)) {
                Task_NextState3(arg0);
                break;
            }
            Anim_SetModelAnim(arg0, 0x14);
            Actor_SetAxisMotion(arg0, 1, &Stg00_HitReactHop1Motion);
            Task_NextState4(arg0);
            return;
        case 1:
            if (t->pos.y > 0) {
                Actor_StopAxisMotion(arg0, 1);
                t->pos.y = 0;
                t->moveDelta.y = 0;
                Task_NextState3(arg0);
            }
            return;
        }
    case 1:
        switch (arg0->stateLevel4) {
        case 0:
        default:
            if (!Anim_HasModelAnim(arg0, 0x15)) {
                Task_NextState3(arg0);
                break;
            }
            Anim_SetModelAnim(arg0, 0x15);
            Actor_SetAxisMotion(arg0, 1, &Stg00_HitReactHop2Motion);
            Task_NextState4(arg0);
            return;
        case 1:
            if (t->pos.y > 0) {
                Actor_StopAxisMotion(arg0, 1);
                t->pos.y = 0;
                t->moveDelta.y = 0;
                Task_NextState3(arg0);
            }
            return;
        }
    case 2:
        switch (arg0->stateLevel4) {
        case 0:
        default:
            Anim_SetModelAnim(arg0, 0x16);
            Task_NextState4(arg0);
            break;
        case 1:
            if (arg0->model->animDone < 0) {
                if (arg1 == 0) {
                    Task_NextState3(arg0);
                }
                Task_NextState3(arg0);
            }
            break;
        }
        break;
    case 3:
        switch (arg0->stateLevel4) {
        case 0:
        default:
            Anim_SetModelAnim(arg0, 0x64);
            Task_NextState4(arg0);
            break;
        case 1:
            if (arg0->model->animDone == 0) {
                break;
            }
            arg0->elapsed = 0;
            Task_NextState4(arg0);
        case 2:
            if (arg0->elapsed >= 0x5A) {
                Task_NextState3(arg0);
            }
            break;
        }
        break;
    case 4:
        switch (arg0->stateLevel4) {
        case 0:
        default:
            Anim_SetModelAnim(arg0, 0x5A);
            Task_NextState4(arg0);
            break;
        case 1:
            if (arg0->model->animDone < 0) {
                Task_SetState1(arg0, 0);
            }
            break;
        }
        break;
    }
}

void Stg00_ResetToHomePos(Actor *arg0) {
    Stg00ModelWork *w = (Stg00ModelWork *)arg0->work;
    ActorTransform *t = arg0->transform;
    t->pos.x = w->homePos.x;
    t->pos.y = w->homePos.y;
    t->pos.z = w->homePos.z;
}

void Stg00_DigiModelTask(Actor *arg0) {
    Stg00ModelWork *w = (Stg00ModelWork *)arg0->work;
    Actor **slot = arg0->children;
    ActorModel *m;
    Stg00TaskArg1 a1;
    Stg00TaskArgs3 a3;
    SkillShotXa *p;
    int k;

    switch (arg0->stateLevel0) {
    case 0:
        Actor_InitTransform(arg0, (int *)&w->homePos, (u_short)w->facing);
        Gfx_AttachModel(arg0, w->modelFile)->otIndex = 3;
        Anim_SetModelAnim(arg0, 0);
        a1.owner = (int)arg0;
        Task_Create(6, arg0->children, (int)&a1);
        w->drawTex = 1;
        w->drawWire = 0;
        Task_NextState0(arg0);
        break;
    case 1:
        break;
    case 2:
        switch (arg0->stateLevel1) {
        default:
            Anim_SetModelAnim(arg0, arg0->stateLevel2);
            Task_SetState0(arg0, 1);
            break;
        case 0:
            switch (arg0->stateLevel2) {
            case 0:
                Anim_SetModelAnim(arg0, 0);
            default:
                arg0->stateLevel2++;
                break;
            case 0x28:
                Stg00_ResetToHomePos(arg0);
                Task_SetState0(arg0, 1);
                break;
            }
            break;
        case 1:
            Stg00_ResetToHomePos(arg0);
            Anim_SetModelAnim(arg0, 0x32);
            Task_SetState0(arg0, 1);
            break;
        case 2:
            Stg00_ResetToHomePos(arg0);
            Anim_SetModelAnim(arg0, 0x3C);
            Task_SetState0(arg0, 1);
            break;
        case 3:
            Stg00_ResetToHomePos(arg0);
            Anim_SetModelAnim(arg0, 0x46);
            Task_SetState0(arg0, 1);
            break;
        case 4:
            Stg00_ResetToHomePos(arg0);
            Anim_SetModelAnim(arg0, 0x50);
            Task_SetState0(arg0, 1);
            break;
        case 5:
            switch (arg0->stateLevel2) {
            case 0:
            default:
                Anim_SetModelAnim(arg0, 0xA);
                Task_NextState2(arg0);
                break;
            case 1:
                if (arg0->model->animDone < 0) {
                    Task_SetState1(arg0, 0);
                }
                break;
            }
            break;
        case 6:
        case 7:
            w = (Stg00ModelWork *)arg0->work;
            w->subFrame += Sys_State.frameDelta;
            while (w->subFrame >= 2) {
                w->subFrame -= 2;
                Stg00_HitReactUpdate(arg0, arg0->stateLevel1 - 6, 0);
            }
            break;
        case 8:
            m = arg0->model;
            switch (arg0->stateLevel2) {
            case 0:
            default:
                w->drawWire = 1;
                m->clutRow = 1;
                m->tpageFlags = 0x20;
                m->flatColor.r = m->flatColor.g = m->flatColor.b = 0x7C;
                w->wireColor.r = w->wireColor.g = w->wireColor.b = 0;
                Task_NextState2(arg0);
                break;
            case 1:
                if (m->flatColor.r == 0) {
                    m->clutRow = 0;
                    m->tpageFlags = 0;
                    w->drawTex = 0;
                    w->wireColor.g = 0xFF;
                    Task_SetState0(arg0, 1);
                } else {
                    m->flatColor.g = m->flatColor.b = (m->flatColor.r -= 4);
                    w->wireColor.g += 8;
                }
                break;
            }
            break;
        case 9:
            m = arg0->model;
            switch (arg0->stateLevel2) {
            case 0:
            default:
                w->drawTex = 1;
                m->clutRow = 1;
                m->tpageFlags = 0x20;
                m->flatColor.r = m->flatColor.g = m->flatColor.b = 0;
                Task_NextState2(arg0);
                break;
            case 1:
                if (m->flatColor.r == 0x7C) {
                    m->clutRow = 0;
                    m->tpageFlags = 0;
                    w->drawWire = 0;
                    Task_SetState0(arg0, 1);
                } else {
                    m->flatColor.g = m->flatColor.b = (m->flatColor.r += 4);
                    w->wireColor.g -= 8;
                }
                break;
            }
            break;
        case 10:
            switch (arg0->stateLevel2) {
            case 0:
            default:
                switch (arg0->stateLevel3) {
                case 0:
                default:
                    w->skillId = arg0->stateLevel4;
                    Stg00_ResetToHomePos(arg0);
                    p = Skill_GetShotXa(w->skillId);
                    a3.field_0 = p->file;
                    a3.field_4 = p->channel;
                    a3.field_8 = 1;
                    Task_Create(0x10C, &slot[5], (int)&a3);
                    Task_NextState3(arg0);
                case 1:
                    if (slot[5]->stateLevel0 == 1) {
                        Task_NextState0(slot[5]);
                        k = Skill_GetCastAnim(w->skillId);
                        Stg00_SpawnSkillCastFx(arg0, k);
                        switch (k) {
                        case 0:
                        default:
                            Anim_SetModelAnim(arg0, 0x32);
                            break;
                        case 1:
                            Anim_SetModelAnim(arg0, 0x3C);
                            break;
                        case 2:
                            Anim_SetModelAnim(arg0, 0x46);
                            break;
                        }
                        Task_NextState2(arg0);
                        arg0->elapsed = 0;
                    }
                    break;
                }
                break;
            case 1:
                if (arg0->elapsed < 0x96) {
                    break;
                }
                Anim_SetModelAnim(arg0, 0);
                Task_NextState2(arg0);
                arg0->elapsed = 0;
            case 2:
                if (arg0->elapsed < 0x1E) {
                    break;
                }
                Stg00_SpawnSkillHitFx(arg0);
                Task_NextState2(arg0);
                if (Skill_GetPower(w->skillId) == 0) {
                    Task_NextState2(arg0);
                    break;
                }
            case 3:
                w = (Stg00ModelWork *)arg0->work;
                w->subFrame += Sys_State.frameDelta;
                while (w->subFrame >= 2) {
                    w->subFrame -= 2;
                    Stg00_HitReactUpdate(arg0, 0, 1);
                }
                break;
            case 4:
                break;
            }
            break;
        }
        break;
    }
}

void Stg00_DigiModelDraw(Actor *arg0) {
    Stg00ModelWork *w = (Stg00ModelWork *)arg0->work;

    Gfx_AttachModel(arg0, w->modelFile);
    Anim_StepModelAnim(arg0);
    Actor_UpdateTransform(arg0);
    Gfx_CalcModelBoneMatrices(arg0);
    if (w->drawTex != 0) {
        Gfx_DrawTexModel(arg0, 0);
    }
    if (w->drawWire != 0) {
        Gfx_DrawWireModel(arg0, 0, &w->wireColor);
    }
}
