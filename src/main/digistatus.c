#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/digistatus.h"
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
#include "main/digilist.h"

/* Task callbacks the descriptor below names (defined further down). */
void Menu_DigiStatusInit(Actor *a0, int argument);
void Menu_DigiStatusTask(Actor *a);
void Menu_DigiStatusDraw(Actor *actor);

Prm1C Menu_DigiStatusView = { { 0, -0x180, -0x1E00, 0, 0, 0, 0x230 } };
TaskDesc Menu_DigiStatusDesc = {
    Menu_DigiStatusInit, Menu_DigiStatusTask, Task_DefaultDestroy, Menu_DigiStatusDraw, 0x150, 4,
};

void Menu_DigiStatusInit(Actor *a0, int argument) {
    short a1 = (short)argument;
    MenuDigiStatusWork *w;
    u_char *p;
    int i;
    Blk16 *b;
    int *q;

    w = (MenuDigiStatusWork *)a0->work;
    w->field_7C = a1;
    p = Menu_Ctx->selRecord;
    w->digimon = (DigiRosterEntry *)p;
    a0->digiId = p[1];
    Actor_InitTransform(a0, &w->pos.x, w->initRotY);
    w->modelFile = Digi_GetModelFile(a0->digiId);
    w->animFile = Digi_GetAnimFile(a0->digiId, 0);
    Gfx_AttachModel(a0, w->modelFile)->otIndex = 3;
    Cd_QueueFile(w->modelFile);
    Cd_QueueFile(w->animFile);
    w->modelPhase = 0;
    w->modelScale = 0;
    w->view = Menu_DigiStatusView;
    GsInitCoordinate2(0, &w->coordinate);
    w->field_148 = 1;
    w->rotSpeed[1] = 11;
    w->rotSpeed[0] = 0;
    w->rotSpeed[2] = 0;
    w->rot[0] = -0xE3;
    b = (Blk16 *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x1F));
    q = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x20));
    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &b[i]);
    }
    GsSetAmbient(q[0], q[1], q[2]);
    GsSetLightMode(0);
}

void Menu_DigiStatusTask(Actor *a) {
    MenuDigiStatusWork *w = (MenuDigiStatusWork *)a->work;
    Halves *h;
    DigiRosterEntry *r;
    const void **q;
    int i;
    Actor *t[1];
    short *p;
    short *s;
    PadState *d;

    switch (a->stateLevel0) {
    default:
    case 0:
        w->grid = *(MenuGridLayout *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x1C));
        Mem_FillWordsNeg1(w->texts, 0x1B);
        GsSetOffset(-0xA0, 0xB4);
        t[0] = a;
        Task_Create(6, a->children, (int)t);
        a->childCount = 0;
        Task_NextState0(a);
        break;
    case 1:
        switch (a->stateLevel1) {
        default:
        case 0:
            h = (Halves *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x1E));
            (*(Actor **)a->children)->model->otIndex = 4;
            if (Math_RampToOne(a, &w->ramp) != 0) {
                break;
            }
            Text_PrintIdList(w->texts, Cd_GetFileEntrySubPtr(0x513001D, 0), 1);
            r = w->digimon;
            Text_OpenPacked(&w->texts[20], (int)r->name, 0x81, h[0]);
            w->textArgs[0] = Digi_GetDefaultName(r->digiId);
            w->textArgs[1] = Cd_GetFileEntry(Digi_GetType(r->digiId) + 0x1FD00C3);
            w->textArgs[2] = Cd_GetFileEntry(Digi_GetEvoLvl(r->digiId) + 0x1FD00C6);
            w->textArgs[3] = Cd_GetFileEntry(Digi_GetElement(r->digiId) + 0x1FD00CA);
            q = &w->textArgs[4];
            for (i = 0; i < 2; i++) {
                if (r->parents[i] != 0) {
                    *q++ = Digi_GetDefaultName(r->parents[i]);
                }
            }
            *q = 0;
            Text_PrintList(&w->texts[21], &h[1], w->textArgs, 1);
            Task_NextState1(a);
            break;
        case 1:
            w->modelPhase = 1;
            GsSetOffset(-0xA0, w->rot[0] * 80 / 682 + 180);
            Task_NextState1(a);
            break;
        case 2:
            Math_RampToOne(a, &w->modelScale);
            p = w->rot;
            s = w->rotSpeed;
            a->childCount = 1;
            p[1] += s[1];
            if (Pad_State[0].left != 0) {
                s[1] = (s[1] - 5 < -0x22) ? -0x22 : s[1] - 5;
            }
            if (Pad_State[0].right != 0) {
                s[1] = (s[1] + 5 >= 0x23) ? 0x22 : s[1] + 5;
            }
            if (Pad_State[0].down != 0) {
                p[0] = (p[0] + 0xB > 0) ? 0 : p[0] + 0xB;
            }
            if (Pad_State[0].up != 0) {
                p[0] = (p[0] - 0xB < -0x2AA) ? -0x2AA : p[0] - 0xB;
            }
            GsSetOffset(-0xA0, p[0] * 80 / 682 + 180);
            d = Pad_State;
            if (d->triangle > 0 || d->circle > 0) {
                Task_SetState0(a, 2);
                if (d->circle > 0) {
                    Menu_Ctx->confirmed = -1;
                    Snd_PlayById(0xE, 0);
                } else {
                    Menu_Ctx->confirmed = 0;
                    Snd_PlayById(0xB, 0);
                }
            }
            break;
        }
        break;
    case 2:
        switch (a->stateLevel1) {
        default:
        case 0:
            Text_CloseArray(w->texts, 0x1B);
            Task_NextState1(a);
            break;
        case 1:
            Math_RampToZero(a, &w->modelScale);
            if (Math_RampToZero(a, &w->ramp) == 0) {
                GsSetOffset(0, 0);
                Task_SetState0(a, 3);
            }
            break;
        }
        break;
    }
}

extern int GsSetRefView2(GsRVIEW2 *);

void Menu_DigiStatusDraw(Actor *actor) {
    MenuDigiStatusWork *work;
    DigiRosterEntry *rec;
    int i;
    int *p;
    void *obj;
    ActorTransform *node;
    GsRVIEW2 ls;

    work = (MenuDigiStatusWork *)actor->work;
    if (work->ramp) {
        p = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x21));
        rec = (DigiRosterEntry *)work->digimon;
        for (i = 0; p[i] != 0; i++) {
            obj = Cd_GetFileEntry(p[i]);
            Gfx_SetPartsNumber(obj, 0x2, 3, rec->maxHp);
            Gfx_SetPartsNumber(obj, 0x4, 3, rec->hp);
            Gfx_SetPartsNumber(obj, 0x8, 3, rec->maxMp);
            Gfx_SetPartsNumber(obj, 0x10, 3, rec->mp);
            Gfx_SetPartsNumber(obj, 0x20, 2, rec->level);
            Gfx_SetPartsNumber(obj, 0x40, 3, rec->attack);
            Gfx_SetPartsNumber(obj, 0x80, 3, rec->defense);
            Gfx_SetPartsNumber(obj, 0x100, 3, rec->speed);
            Gfx_SetPartsNumber(obj, 0x200, 8, rec->exp);
            Gfx_SetPartsNumber(obj, 0x400, 8, Digi_GetExpToNextLevel(rec->level, rec->maxLevel, rec->exp));
            Gfx_SetPartsScale((GfxPart *)obj, 0x1000, work->ramp);
            Gfx_DrawParts(obj);
        }
    }
    work->field_148 = 0;
    RotMatrixYXZ(work->rot, &work->coordinate.coord);
    work->coordinate.coord.t[0] = work->pos.x;
    work->coordinate.coord.t[1] = work->pos.y;
    work->coordinate.coord.t[2] = work->pos.z;
    work->coordinate.flg = 0;
    ls.vpx = work->view.w[0];
    ls.vpy = work->view.w[1];
    ls.vpz = work->view.w[2];
    ls.vrx = work->view.w[3];
    ls.vry = work->view.w[4];
    ls.vrz = work->view.w[5];
    ls.rz = 0;
    ls.super = &work->coordinate;
    GsSetProjection(work->view.w[6]);
    GsSetRefView2(&ls);
    if (work->modelPhase == 0) {
        return;
    }
    if (work->modelScale == 0) {
        return;
    }
    if (work->modelPhase == 1) {
        Anim_SetModelAnim(actor, 0);
        work->modelPhase = work->modelPhase + 1;
    }
    node = actor->transform;
    node->scaleX = work->modelScale;
    node->scaleY = work->modelScale;
    node->scaleZ = work->modelScale;
    Gfx_AttachModel(actor, work->modelFile);
    Anim_StepModelAnim(actor);
    Actor_UpdateTransform(actor);
    Gfx_CalcModelBoneMatrices(actor);
    Gfx_DrawTexModel(actor, 0);
}
