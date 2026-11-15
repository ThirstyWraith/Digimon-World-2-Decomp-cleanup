#include "common.h"
#include "main/game.h"
#include "main/12550.h"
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
#include "main/model.h"

/* Small data this unit defines (.sdata). Retail reaches it with %gp_rel here. */
DungState *Dung_StatePtr = &Dung_State;

/* Unnamed: empty stub, no callers, no table ref. */
void func_80021D50(void) {
}

/* Unnamed: empty stub, no callers, no table ref. */
void func_80021D58(void) {
}

int Bug_GetMaxMemBugLevel(void) {
    int best = 0;
    int i;
    int v;

    if (Dung_StatePtr->status.memBugCount != 0) {
        for (i = 0; i < Dung_StatePtr->status.memBugCount; i++) {
            best = (best < (v = Dung_StatePtr->status.memBugLevels[i])) ? v : best;
        }
    }
    return best;
}

void Save_ClearEventFlags(void) {
    int i;
    GameState *p; /* walks one byte per step: retail strength-reduced form */

    i = 0x1F;
    p = (GameState *)((u_char *)&Save_GameState + i);
    do {
        p->eventFlags.flags0[0] = 0;
        p = (GameState *)((u_char *)p - 1);
    } while (--i >= 0);
    i = 7;
    p = (GameState *)((u_char *)&Save_GameState + i);
    do {
        p->eventFlags.flags600[0] = 0;
        p = (GameState *)((u_char *)p - 1);
    } while (--i >= 0);
    i = 7;
    p = (GameState *)((u_char *)&Save_GameState + i);
    do {
        p->eventFlags.flags700[0] = 0;
        p = (GameState *)((u_char *)p - 1);
    } while (--i >= 0);
    i = 0xF;
    p = (GameState *)((u_char *)&Save_GameState + i);
    do {
        p->eventFlags.flags800[0] = 0;
        p = (GameState *)((u_char *)p - 1);
    } while (--i >= 0);
    Save_GameState.eventFlags.progress = 0;
}
