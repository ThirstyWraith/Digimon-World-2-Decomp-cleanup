#include "common.h"
#include "main/mem.h"
#include "stag3500/stag3500.h"
#include "stag3500/parts.h"
#include "stag3500/bg.h"
#include "stag3500/fightbg.h"
#include "stag3500/actionload.h"
#include "stag3500/stag3500_funcs.h"
#include "stag3500/vsmenu.h"
#include "stag3500/matchup.h"
#include "stag3500/battle.h"

void Stg35_PartsAlloc(Stg35PartsHandle *arg0) {
    Stg35PartsLayout *p = Mem_Alloc(sizeof(Stg35PartsLayout), 2);

    arg0->load = p;
    Mem_Zero(p, sizeof(Stg35PartsLayout));
    arg0->load->scaleY = 0x1000;
}

void Stg35_PartsFree(Stg35PartsHandle *arg0) {
    if (arg0->load != NULL) {
        Mem_Free(arg0->load);
        arg0->load = NULL;
    }
}

void Stg35_PartsSetFile(Stg35PartsHandle *arg0, int arg1) {
    arg0->load->fileId = arg1;
}

void Stg35_PartsDraw(Stg35PartsHandle *arg0) {
    Stg35PartsLayout *l = arg0->load;
    Stg35Part *p = (Stg35Part *)Cd_GetFileEntry(l->fileId);
    Stg35Part *q;
    Stg35Part *r;
    Stg35Slide *s;
    int f;
    int c;
    short t;
    int k;

    switch (l->mode) {
    case 1:
        l->scaleY += 0x200;
        f = l->scaleY >= 0x1000;
        q = p;
        if (q->fileId != 0) {
            r = q;
            do {
                r->unscaled = f;
                r->scaleY = l->scaleY;
                q++;
                r++;
            } while (q->fileId != 0);
        }
        if (f) {
            l->mode = 0;
        }
        break;
    case 2:
        l->scaleY -= 0x200;
        q = p;
        if (q->fileId != 0) {
            r = q;
            do {
                r->unscaled = 0;
                r->scaleY = l->scaleY;
                q++;
                r++;
            } while (q->fileId != 0);
        }
        if (l->scaleY == 0) {
            l->mode = 0;
        }
        break;
    }
    for (k = 0; k < 2; k++) {
        if (l->slide[k].active != 0) {
            q = p;
            if (q->fileId != 0) {
                r = q;
                do {
                    if (r->groupMask & l->slide[k].mask) {
                        if (l->slide[k].dir != 0) {
                            l->slide[k].accum += l->slide[k].speed;
                            r->x += (short)l->slide[k].accum >> 8;
                            l->slide[k].accum = (u_char)l->slide[k].accum;
                            c = l->slide[k].target > r->x;
                        } else {
                            l->slide[k].accum += l->slide[k].speed;
                            r->x -= (short)l->slide[k].accum >> 8;
                            l->slide[k].accum = (u_char)l->slide[k].accum;
                            c = r->x > l->slide[k].target;
                        }
                        t = l->slide[k].target;
                        if (!c) {
                            r->x = t;
                            l->slide[k].active = 0;
                        }
                    }
                    q++;
                    r++;
                } while (q->fileId != 0);
            }
        }
    }
    Gfx_DrawParts(p);
}

void Stg35_PartsHideByMask(Stg35PartsHandle *arg0, int arg1) {
    Gfx_HidePartsByMask((GfxPart *)Cd_GetFileEntry(arg0->load->fileId), arg1);
}

void Stg35_PartsShowGroup(Stg35PartsHandle *arg0, int mask) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(arg0->load->fileId);
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->visible = 1;
        }
        p++;
        q++;
    }
}

void Stg35_PartsHideGroup(Stg35PartsHandle *arg0, int mask) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(arg0->load->fileId);
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->visible = 0;
        }
        p++;
        q++;
    }
}

void Stg35_PartsStartOpen(Stg35PartsHandle *arg0) {
    Stg35PartsLayout *l = arg0->load;
    l->mode = 1;
    l->scaleY = 0;
}

void Stg35_PartsStartScaleOut(Stg35PartsHandle *arg0) {
    Stg35PartsLayout *l = arg0->load;
    l->mode = 2;
    l->scaleY = 0x1000;
}

void Stg35_PartsSetPalette(Stg35PartsHandle *arg0, int mask, int v) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(arg0->load->fileId);
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->palette = v;
        }
        p++;
        q++;
    }
}

void Stg35_PartsSetX(Stg35PartsHandle *arg0, int mask, int v) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(arg0->load->fileId);
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->x = v;
        }
        p++;
        q++;
    }
}

void Stg35_PartsSetY(Stg35PartsHandle *arg0, int mask, int v) {
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(arg0->load->fileId);
    GfxPart *q = p;

    while (p->fileId != 0) {
        if (q->groupMask & mask) {
            q->y = v;
        }
        p++;
        q++;
    }
}

void Stg35_PartsStartSlideX(Stg35PartsHandle *arg0, int idx, int mask, int v, int target, int speed) {
    Stg35PartsLayout *l = arg0->load;
    GfxPart *p = (GfxPart *)Cd_GetFileEntry(l->fileId);
    GfxPart *q;

    l->slide[idx].mask = mask;
    l->slide[idx].active = 1;
    l->slide[idx].target = target;
    if (speed < 0) {
        l->slide[idx].dir = 0;
        l->slide[idx].speed = -speed;
    } else {
        l->slide[idx].dir = 1;
        l->slide[idx].speed = speed;
    }
    if (p->fileId != 0) {
        q = p;
        do {
            if (q->groupMask & mask) {
                q->x = v;
            }
            p++;
            q++;
        } while (p->fileId != 0);
    }
}

void Stg35_PartsSetNumber(Stg35PartsHandle *arg0, int arg1, int arg2, int arg3) {
    Gfx_SetPartsNumber((GfxPart *)Cd_GetFileEntry(arg0->load->fileId), arg1, arg2, arg3);
}
