#include "common.h"
#include "string.h"
#include "main/mem.h"
#include "main/game.h"
#include "main/model.h"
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
#include "main/digistatus.h"
#include "main/skilllist.h"
#include "main/spawnlist.h"
#include "main/winframe.h"
#include "main/sound.h"
#include "main/text.h"
#include "main/gpu.h"
#include "main/fade.h"
#include "main/ot.h"
#include "main/primbuf.h"
#include "main/texslot.h"
#include "main/parts.h"
#include "main/digibase.h"
#include "main/gamedata.h"
#include "main/flagtable.h"
#include "main/digidata.h"
#include "main/shadow.h"
#include "main/skill.h"
#include "main/anim.h"

ActorModel *Gfx_AttachModel(Actor *a0, int id) {
    int fresh = 0;
    GfxModelFile *m = (GfxModelFile *)Cd_GetFileOrNull(id);
    GfxModelFile *base = m;
    ActorModel *t = a0->model;
    ActorModel *s;
    int i;
    GfxModelSection *p;
    GfxModelSection *q;
    GfxModelSection *r;
    int v;
    ModelQuadGT4 *e;

    if (t == NULL) {
        a0->model = Mem_Alloc(sizeof(ActorModel), 2);
        Mem_Zero(a0->model, sizeof(ActorModel));
        fresh = 1;
    } else if (t->file == m && m->relocated != 0) {
        return t;
    }
    s = a0->model;
    s->fileId = id;
    s->file = base;
    s->boneCount = m->count;
    s->boneVerts = (GfxVectorBank **)(base + 1);
    s->boneNormals = s->boneVerts + s->boneCount;
    s->bonePolys = (GfxModelSection **)(s->boneNormals + s->boneCount);
    s->boneDepths = (int *)(s->bonePolys + s->boneCount);
    s->texAnimParts = s->boneDepths + s->boneCount;
    if (m->relocated == 0) {
        for (i = 0; i < s->boneCount; i++) {
            s->boneVerts[i] = (GfxVectorBank *)((u_int)s->boneVerts[i] + (u_int)base);
            s->boneNormals[i] = (GfxVectorBank *)((u_int)s->boneNormals[i] + (u_int)base);
            s->bonePolys[i] = (GfxModelSection *)((u_int)s->bonePolys[i] + (u_int)base);
        }
        m->relocated = 1;
    }
    if (fresh) {
        s->maxVerts = 0;
        s->maxNormals = 0;
        for (i = 0; i < s->boneCount; i++) {
            if (s->maxVerts < s->boneVerts[i]->count) {
                s->maxVerts = s->boneVerts[i]->count;
            }
            if (s->maxNormals < s->boneNormals[i]->count) {
                s->maxNormals = s->boneNormals[i]->count;
            }
        }
        s->maxOpaqueTris = 0;
        for (i = 0; i < s->boneCount; i++) {
            p = s->bonePolys[i];
            e = (ModelQuadGT4 *)(p + 1);
            q = (GfxModelSection *)(e + p->n);
            e = (ModelQuadGT4 *)(q + 1);
            r = (GfxModelSection *)(e + q->n);
            /* Skip the translucent triangles to the opaque triangle count. */
            v = ((GfxModelSection *)((u_int)r + ((u_int)r->n << 4)) + 1)->n;
            if (s->maxOpaqueTris < v) {
                s->maxOpaqueTris = v;
            }
        }
        s->bones = Mem_Alloc(s->boneCount * sizeof(ModelBone), 2);
        s->screenXY = Mem_Alloc(s->maxVerts * 4, 2);
        s->vertOtz = Mem_Alloc(s->maxVerts * 4, 2);
        s->vertColors = Mem_Alloc(s->maxNormals * 4, 2);
    }
    return s;
}

void Gfx_CalcModelBoneMatrices(Actor *a0) {
    Mat1F668 cam;
    Mat1F668 light;
    ActorModel *s;
    ActorTransform *o;
    ModelBone *d;
    GfxBoneScratchNode *sp;
    GfxBoneScratchNode *e;
    Mat1F668 *r;
    Mat1F668 *in;
    Mat1F668 *out;
    int i;
    int j;
    int k;
    int n;

    s = a0->model;
    o = a0->transform;
    d = s->bones;
    cam = GsWSMATRIX;
    light = D_800619A8;
    sp = (GfxBoneScratchNode *)0x1F800000;
    sp[0].parent = 0;
    sp[0].local = o->matrix;
    sp[0].local.t[0] = o->pos.x;
    sp[0].local.t[1] = o->pos.y;
    sp[0].local.t[2] = o->pos.z;
    sp[0].world.m = sp[0].local;
    for (i = 1; i < 9; i++) {
        sp[i].parent = &sp[i - 1];
    }
    n = s->boneCount;
    for (j = 0; j < n; j++, d++) {
        e = &sp[s->boneDepths[j] + 1];
        e->local = d->localMat;
        for (k = 0; k < 3; k++) {
            switch (k) {
            default:
            case 0:
                r = &e->parent->world.m;
                in = &e->local;
                out = &e->world.m;
                break;
            case 1:
                r = &cam;
                in = &e->world.m;
                out = &d->viewMat;
                break;
            case 2:
                r = &light;
                in = &e->world.m;
                out = &d->lightMat;
                break;
            }
            gte_SetRotMatrix(r);
            gte_ldclmv(&in->m[0][0]);
            gte_rtir();
            if (k == 1) {
                d->worldM0 = e->world.w[0];
                d->worldM1 = e->world.w[1];
            }
            gte_stclmv(&out->m[0][0]);
            gte_ldclmv(&in->m[0][1]);
            gte_rtir();
            if (k == 1) {
                d->worldM2 = e->world.w[2];
                d->worldM3 = e->world.w[3];
            }
            gte_stclmv(&out->m[0][1]);
            gte_ldclmv(&in->m[0][2]);
            gte_rtir();
            if (k == 1) {
                d->worldM4 = e->world.w[4];
                d->worldTx = e->world.w[5];
            }
            gte_stclmv(&out->m[0][2]);
            gte_SetTransMatrix(r);
            gte_ldlv0(in->t);
            gte_rtv0tr();
            if (k == 1) {
                d->worldTy = e->world.w[6];
                d->worldTz = e->world.w[7];
            }
            gte_stlvnl(out->t);
        }
    }
}

void Gfx_DrawTexModel(Actor *a0, int mode) {
    ActorModel *s;
    ModelBone *e;
    GfxModelSection *p;
    ModelQuadGT4 *q;
    GfxModelTriGT3 *r;
    int i;
    int j;
    int n;

    s = a0->model;
    i = 0;
    e = s->bones;
    s->texSlot = Gfx_FindOrLoadTexSlot(s->fileId << 16);
    s->otzShift = Sys_State.otLayerLen[s->otIndex] - 2;
    for (; i < s->boneCount; i++, e++) {
        p = s->bonePolys[i];
        gte_SetRotMatrix(&e->viewMat);
        gte_SetTransMatrix(&e->viewMat);
        if (mode == 0 && Gfx_IsOriginOffscreen() != 0) {
            continue;
        }
        if (Gfx_ProjectModelVerts(s->boneVerts[i], s, mode) != 0) {
            continue;
        }
        gte_SetLightMatrix(&e->lightMat);
        Gfx_CalcNormalColors(s->boneNormals[i], s);
        for (j = 0; j < 2; j++) {
            n = p->n;
            q = (ModelQuadGT4 *)(p + 1);
            if (n != 0) {
                if (s->clutRow == 1) {
                    Gfx_AddQuadsGT4(q, n, s, 2);
                } else {
                    Gfx_AddQuadsGT4(q, n, s, j);
                }
                q += n;
            }
            p = (GfxModelSection *)q;
        }
        for (j = 0; j < 2; j++) {
            n = p->n;
            r = (GfxModelTriGT3 *)(p + 1);
            if (n != 0) {
                if (s->clutRow == 1) {
                    Gfx_AddTrisGT3(r, n, s, 2);
                } else {
                    Gfx_AddTrisGT3(r, n, s, j);
                }
                r += n;
            }
            p = (GfxModelSection *)r;
        }
    }
    Gfx_AnimateModelTex(a0);
}

void Gfx_DrawWireModel(Actor *a0, int mode, CVECTOR *col) {
    ActorModel *s;
    ModelBone *e;
    GfxModelSection *p;
    ModelQuadGT4 *q;
    GfxModelTriGT3 *r;
    int i;
    int j;
    int n;

    i = 0;
    s = a0->model;
    e = s->bones;
    s->otzShift = Sys_State.otLayerLen[s->otIndex] - 2;
    for (; i < s->boneCount; i++, e++) {
        p = s->bonePolys[i];
        gte_SetRotMatrix(&e->viewMat);
        gte_SetTransMatrix(&e->viewMat);
        if (mode == 0 && Gfx_IsOriginOffscreen() != 0) {
            continue;
        }
        if (Gfx_ProjectModelVerts(s->boneVerts[i], s, mode) != 0) {
            continue;
        }
        for (j = 0; j < 2; j++) {
            n = p->n;
            q = (ModelQuadGT4 *)(p + 1);
            if (n != 0) {
                Gfx_DrawWireQuads(q, n, s, col);
                q += n;
            }
            p = (GfxModelSection *)q;
        }
        for (j = 0; j < 2; j++) {
            n = p->n;
            r = (GfxModelTriGT3 *)(p + 1);
            if (n != 0) {
                Gfx_DrawWireTris(r, n, s, col);
                r += n;
            }
            p = (GfxModelSection *)r;
        }
    }
}

extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void ScaleMatrix(void *, int *);

void Actor_UpdateTransform(Actor *arg0) {
    ActorTransform *obj = arg0->transform;
    int local[3];

    obj->prevPos = obj->pos;
    RotMatrixYXZ(&obj->rotX, &obj->matrix);
    ApplyMatrixLV(&obj->matrix, &obj->moveDelta.x, local);
    obj->pos.x += local[0];
    obj->pos.y += local[1];
    obj->pos.z += local[2];
    if (obj->scaleX == 0x1000 && obj->scaleY == obj->scaleX &&
        obj->scaleZ == obj->scaleY) {
    } else {
        ScaleMatrix(&obj->matrix, &obj->scaleX);
    }
    obj->moveDelta.z = 0;
    obj->moveDelta.y = 0;
    obj->moveDelta.x = 0;
}

int Actor_ProjectToScreen(Actor *a0) {
    Mat1F668 m;
    ActorTransform *p;
    int *t;
    int x, y;

    p = a0->transform;
    t = p->matrix.t;
    memcpy(t, &p->pos, sizeof(p->matrix.t));
    gte_SetRotMatrix(&GsWSMATRIX);
    gte_ldclmv(&p->matrix.m[0][0]);
    gte_rtir();
    gte_stclmv(&m.m[0][0]);
    gte_ldclmv(&p->matrix.m[0][1]);
    gte_rtir();
    gte_stclmv(&m.m[0][1]);
    gte_ldclmv(&p->matrix.m[0][2]);
    gte_rtir();
    gte_stclmv(&m.m[0][2]);
    gte_SetTransMatrix(&GsWSMATRIX);
    gte_ldlv0(t);
    gte_rtv0tr();
    gte_stlvnl(m.t);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(Gfx_ZeroSVector);
    gte_rtps();
    gte_stsxy(&p->screenX);
    x = 0x160;
    y = 0x110;
    if (p->screenX < -x) return 1;
    if (p->screenX > x) return 1;
    if (p->screenY < -y) return 1;
    return p->screenY > y;
}

void Actor_RefreshTransform(Actor *arg0) {
    Actor_UpdateTransform(arg0);
    Actor_ProjectToScreen(arg0);
}

extern void Mem_Zero(void *, int);

void Actor_InitTransform(Actor *a0, int *a1, int a2) {
    ActorTransform *p;
    if (a0->transform == 0) {
        a0->transform = Mem_Alloc(sizeof(ActorTransform), 2);
    }
    Mem_Zero(a0->transform, sizeof(ActorTransform));
    p = a0->transform;
    p->scaleZ = 0x1000;
    p->scaleY = 0x1000;
    p->scaleX = 0x1000;
    if (a1 != 0) {
        p->pos.x = a1[0];
        p->pos.y = a1[1];
        p->pos.z = a1[2];
    }
    p->rotY = a2;
    Actor_RefreshTransform(a0);
}

void Actor_StepAxisMotion(AxisMotion *a0, int a1) {
    int v = a0->speed + a0->accel;
    a0->speed = v;
    if (v > 0) {
        if (v >= a0->maxSpeed) {
            a0->speed = a0->maxSpeed;
        }
    } else if (a1 == 0) {
        a0->maxSpeed = 0;
        a0->accel = 0;
        a0->speed = 0;
    } else {
        if (v >= a0->maxSpeed) {
            a0->speed = -a0->maxSpeed;
        }
    }
}

int Actor_ApplyAxisMotion(Actor *a0, int i) {
    ActorTransform *p = a0->transform;
    AxisMotion *e = &p->axisMotion[i];

    if (i != 1) {
        Actor_StepAxisMotion(e, 0);
    } else {
        Actor_StepAxisMotion(e, 1);
    }
    if (i != 2) {
        (&p->moveDelta.x)[i] += e->speed >> 8;
    } else {
        p->moveDelta.z -= e->speed >> 8;
    }
    return e->speed >> 8;
}

int Actor_ApplyAxisMotionRev(Actor *a0, int i) {
    ActorTransform *p = a0->transform;
    AxisMotion *e = &p->axisMotion[i];

    Actor_StepAxisMotion(e, 0);
    switch (i) {
    case 0:
    case 1:
        (&p->moveDelta.x)[i] -= e->speed >> 8;
        break;
    case 2:
        p->moveDelta.z += e->speed >> 8;
        break;
    }
    return e->speed >> 8;
}

void Actor_SetAxisMotion(Actor *arg0, int arg1, AxisMotion *arg2) {
    AxisMotion *e = &arg0->transform->axisMotion[arg1];
    e->speed = arg2->speed;
    e->accel = arg2->accel;
    e->maxSpeed = arg2->maxSpeed;
}

void Actor_StopAxisMotion(Actor *arg0, int arg1) {
    AxisMotion *e = &arg0->transform->axisMotion[arg1];
    e->maxSpeed = 0;
    e->accel = 0;
    e->speed = 0;
}

void Gfx_CalcNormalColors(const GfxVectorBank *data, ActorModel *o) {
    int n;
    CVECTOR *c;
    int i;
    const u_char *v = (const u_char *)data;

    n = ((const GfxVectorBank *)v)->count;
    c = o->vertColors;
    v += sizeof(GfxVectorBank);
    if (o->clutRow != 0) {
        for (i = 0; i < n; i++) {
            *c = o->flatColor;
            c++;
        }
        return;
    }
    gte_ldv0u(v);
    gte_ncs();
    gte_strgb(c);
    v += sizeof(Vert6Pmv);
    for (i = 1; i < n; ) {
        gte_ldv0u(v);
        gte_ncs();
        v += sizeof(Vert6Pmv);
        c++;
        i++;
        gte_strgb(c);
    }
}

void Gfx_AddTrisGT3(GfxModelTriGT3 *t, int n, ActorModel *s, int mode) {
    int sxy[3];
    int opz;
    int *xy;
    int *sz;
    CVECTOR *col;
    GfxTexSlot *tex;
    int idx;
    u_char code;
    PolyGT3_20FD0 *p;
    int i;
    int z;

    xy = s->screenXY;
    col = (CVECTOR *)s->vertColors;
    sz = s->vertOtz;
    tex = (GfxTexSlot *)s->texSlot;
    idx = s->otIndex;
    code = 0x36;
    if (mode == 1) {
        code = 0x34;
    }
    p = (PolyGT3_20FD0 *)Sys_State.packet.ptr;
    for (i = 0; i < n; i++, t++) {
        do {
            sxy[0] = xy[t->v[0]];
            sxy[1] = xy[t->v[1]];
            sxy[2] = xy[t->v[2]];
            gte_ldsxy3(sxy[0], sxy[1], sxy[2]);
            gte_nclip();
            if (sxy[0] == sxy[1]) {
                break;
            }
            if (sxy[0] == sxy[2]) {
                break;
            }
            if (sxy[1] == sxy[2]) {
                break;
            }
            gte_stopz(&opz);
            if (opz <= 0) {
                break;
            }
            p->tag.len = 9;
            p->c0.code = 0x34;
            p->xy0 = sxy[0];
            p->xy1 = sxy[1];
            p->xy2 = sxy[2];
            p->c0 = col[t->c[0]];
            p->c1 = col[t->c[1]];
            p->c2 = col[t->c[2]];
            p->c0.code = code;
            z = (sz[t->v[0]] + sz[t->v[1]] + sz[t->v[2]]) / 3;
            if (mode == 2) {
                p->tpage = tex->tpage | s->tpageFlags;
            } else {
                p->tpage = tex->tpage | t->tpage;
            }
            p->clut = t->clut + (((tex->vramY + s->clutRow) << 6) | ((tex->vramX >> 4) & 0x3F));
            p->u0 = t->u0 + tex->uOffset;
            p->u1 = t->u1 + tex->uOffset;
            p->u2 = t->u2 + tex->uOffset;
            p->v0 = t->v0;
            p->v1 = t->v1;
            p->v2 = t->v2;
            p->tag.addr = ((GfxModelOTag *)&Sys_State.otLayers.s[idx][z])->addr;
            ((GfxModelOTag *)&Sys_State.otLayers.s[idx][z])->addr = (u_int)p;
            p++;
        } while (0);
    }
    Sys_State.packet.addr = (int)p;
}

void Gfx_AddQuadsGT4(ModelQuadGT4 *t, int n, ActorModel *s, int mode) {
    int sxy[4];
    int opz;
    int *xy;
    int *sz;
    CVECTOR *col;
    GfxTexSlot *tex;
    int idx;
    u_char code;
    PolyGT4_2130C *p;
    int i;
    int z;
    SysState *g;

    tex = (GfxTexSlot *)s->texSlot;
    xy = s->screenXY;
    col = (CVECTOR *)s->vertColors;
    sz = s->vertOtz;
    idx = s->otIndex;
    code = 0x3E;
    if (mode == 1) {
        code = 0x3C;
    }
    g = &Sys_State;
    p = (PolyGT4_2130C *)g->packet.ptr;
    for (i = 0; i < n; i++, t++) {
        do {
            sxy[0] = xy[t->v[0]];
            sxy[1] = xy[t->v[1]];
            sxy[2] = xy[t->v[2]];
            sxy[3] = xy[t->v[3]];
            gte_ldsxy3(sxy[0], sxy[1], sxy[2]);
            gte_nclip();
        } while (0);
        if (sxy[0] == sxy[1] || sxy[0] == sxy[2] || sxy[0] == sxy[3] ||
            sxy[1] == sxy[2] || sxy[1] == sxy[3] || sxy[2] == sxy[3]) {
            continue;
        }
        gte_stopz(&opz);
        if (opz <= 0) {
            continue;
        }
        p->tag.len = 12;
        p->c0.code = 0x3C;
        do {
            p->xy0 = sxy[0];
            p->xy1 = sxy[1];
            p->xy2 = sxy[2];
            p->xy3 = sxy[3];
            p->c0 = col[t->c[0]];
            p->c1 = col[t->c[1]];
            p->c2 = col[t->c[2]];
            p->c3 = col[t->c[3]];
            p->c0.code = code;
            z = (sz[t->v[0]] + sz[t->v[1]] + sz[t->v[2]] + sz[t->v[3]]) / 4;
            if (mode == 2) {
                p->tpage = tex->tpage | s->tpageFlags;
            } else {
                p->tpage = tex->tpage | t->tpage;
            }
            p->clut = t->clut + (((tex->vramY + s->clutRow) << 6) | ((tex->vramX >> 4) & 0x3F));
            p->u0 = t->u0 + tex->uOffset;
            p->u1 = t->u1 + tex->uOffset;
            p->u2 = t->u2 + tex->uOffset;
            p->u3 = t->u3 + tex->uOffset;
            p->v0 = t->v0;
            p->v1 = t->v1;
            p->v2 = t->v2;
            p->v3 = t->v3;
            p->tag.addr = ((GfxModelOTag *)&g->otLayers.s[idx][z])->addr;
            ((GfxModelOTag *)&g->otLayers.s[idx][z])->addr = (u_int)p;
            p++;
        } while (0);
    }
    Sys_State.packet.addr = (int)p;
}

int Gfx_ProjectModelVerts(const GfxVectorBank *data, ActorModel *o, int noCheck) {
    int otz;
    int flag;
    int n;
    GfxScreenXY *sxy;
    int *z;
    int zs;
    int xs;
    int ys;
    int i;
    SysState *scr;
    const u_char *v = (const u_char *)data;

    n = ((const GfxVectorBank *)v)->count;
    v += sizeof(GfxVectorBank);
    scr = &Sys_State;
    sxy = (GfxScreenXY *)o->screenXY;
    z = o->vertOtz;
    zs = o->otzShift;
    xs = scr->centerX.s != 320;
    ys = scr->centerY.s != 240;
    gte_ldv0u(v);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(&otz);
    v += sizeof(Vert6Pmv);
    for (i = 1; i < n; ) {
        gte_ldv0u(v);
        gte_rtps();
        v += sizeof(Vert6Pmv);
        i++;
        *z = otz >> zs;
        z++;
        sxy->vx >>= xs;
        sxy->vy >>= ys;
        sxy++;
        gte_stsxy(sxy);
        gte_stszotz(&otz);
        if (!noCheck) {
            gte_stflg(&flag);
            if (flag < 0) {
                return 1;
            }
        }
    }
    *z = otz >> zs;
    sxy->vx >>= xs;
    sxy->vy >>= ys;
    return 0;
}

int Gfx_IsOriginOffscreen(void) {
    GfxScreenXY sxy;
    int flag;

    gte_ldv0(Gfx_ZeroVector);
    gte_rtps();
    gte_stflg(&flag);
    if (flag < 0) {
        return 1;
    }
    gte_stsxy(&sxy);
    if (sxy.vx < -0x160) {
        return 1;
    }
    if (sxy.vx > 0x160) {
        return 1;
    }
    if (sxy.vy < -0x110) {
        return 1;
    }
    return sxy.vy > 0x110;
}

void Gfx_DrawWireTris(GfxModelTriGT3 *t, int n, ActorModel *o, CVECTOR *col) {
    int i;
    int z;
    u_int *ot;
    int *sxy;
    int *sz;
    GfxModelOTag *pk;
    LINE_F4 *l;
    Tpage21ABC *tp;
    int idx;

    pk = (GfxModelOTag *)Sys_State.packet.ptr;
    sxy = o->screenXY;
    sz = o->vertOtz;
    idx = o->otIndex;
    for (i = 0; i < n; i++, t++) {
        do {
            z = (sz[t->v[0]] + sz[t->v[1]] + sz[t->v[2]]) / 3;
            ot = (u_int *)Sys_State.otLayers.s[idx] + z;
            l = (LINE_F4 *)pk;
            l->c = *col;
            l->tag.len = 6;
            l->c.code = 0x4E;
            l->end = 0x55555555;
            l->xy[0] = l->xy[3] = sxy[t->v[0]];
            l->xy[1] = sxy[t->v[1]];
            l->xy[2] = sxy[t->v[2]];
            pk->addr = ((GfxModelOTag *)ot)->addr;
            ((GfxModelOTag *)ot)->addr = (u_int)pk;
            pk = (GfxModelOTag *)((LINE_F4 *)pk + 1);
            tp = (Tpage21ABC *)pk;
            tp->tag.len = 1;
            tp->code = 0xE1000620;
            pk->addr = ((GfxModelOTag *)ot)->addr;
            ((GfxModelOTag *)ot)->addr = (u_int)pk;
            pk = (GfxModelOTag *)((Tpage21ABC *)pk + 1);
        } while (0);
    }
    Sys_State.packet.addr = (int)pk;
}

void Gfx_DrawWireQuads(ModelQuadGT4 *q, int n, ActorModel *o, CVECTOR *col) {
    int i;
    int z;
    u_int *ot;
    int xy[4];
    int *sxy;
    int *sz;
    GfxModelOTag *pk;
    LINE_F4 *l4;
    LINE_F2 *l2;
    int *layer;
    Tpage21ABC *tp;
    ModelQuadGT4 *last;
    int idx;

    pk = (GfxModelOTag *)Sys_State.packet.ptr;
    sxy = o->screenXY;
    sz = o->vertOtz;
    idx = o->otIndex;
    for (i = 0; i < n; i++, q++) {
        do {
            z = (sz[q->v[0]] + sz[q->v[1]] + sz[q->v[2]] + sz[q->v[3]]) / 4;
            layer = Sys_State.otLayers.s[idx];
            ot = (u_int *)layer;
            xy[0] = sxy[q->v[0]];
            xy[1] = sxy[q->v[1]];
            xy[2] = sxy[q->v[2]];
            last = q;
            xy[3] = sxy[last->v[3]];
            l4 = (LINE_F4 *)pk;
            l4->c = *col;
            l4->tag.len = 6;
            l4->c.code = 0x4E;
            l4->end = 0x55555555;
            l4->xy[0] = xy[0];
            l4->xy[1] = xy[1];
            l4->xy[2] = xy[3];
            l4->xy[3] = xy[2];
            ot += z;
            pk->addr = ((GfxModelOTag *)ot)->addr;
            ((GfxModelOTag *)ot)->addr = (u_int)pk;
            pk = (GfxModelOTag *)((LINE_F4 *)pk + 1);
            l2 = (LINE_F2 *)pk;
            l2->c = *col;
            l2->tag.len = 3;
            l2->c.code = 0x42;
            l2->xy[0] = xy[2];
            l2->xy[1] = xy[0];
            pk->addr = ((GfxModelOTag *)ot)->addr;
            ((GfxModelOTag *)ot)->addr = (u_int)pk;
            pk = (GfxModelOTag *)((LINE_F2 *)pk + 1);
            tp = (Tpage21ABC *)pk;
            tp->tag.len = 1;
            tp->code = 0xE1000620;
            pk->addr = ((GfxModelOTag *)ot)->addr;
            ((GfxModelOTag *)ot)->addr = (u_int)pk;
            pk = (GfxModelOTag *)((Tpage21ABC *)pk + 1);
        } while (0);
    }
    Sys_State.packet.addr = (int)pk;
}
