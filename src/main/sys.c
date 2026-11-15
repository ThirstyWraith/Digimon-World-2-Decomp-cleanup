#include "common.h"
#include "main/game.h"
#include "main/sys.h"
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
#include "main/12550.h"
#include "main/flags.h"
#include "main/savedata.h"
#include "main/mem.h"
#include "main/pad.h"

/* RCS id of the original sys.c. */
const char Sys_RcsId[] = "$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $";

/* Small data in retail order. Retail reaches the Sys_ ones with %gp_rel; the others are read
 * elsewhere (model.c Gfx_ZeroSVector, 187C/77DC Gfx_NeutralRgb, STAG1000 Sys_MovieActive). */
int Sys_VSyncsSinceFlip = 0;
RECT Sys_BootImageRect = { 0, 0, 320, 480 };
int Sys_LastVSyncTime = 0;
/* Unreferenced. */
int D_8005073C = 0x10000;
u_char D_80050740 = 0;
/* 1 while the stag1000 movie task runs (written only). */
u_char Sys_MovieActive = 0;
/* Unreferenced. */
short D_80050742 = 0;
GfxQuadVert Gfx_ZeroSVector[1] = { 0 };
CVECTOR Gfx_NeutralRgb = { 0x80, 0x80, 0x80, 0 };
/* Required for matching GP-relative accesses; SBSS storage is assembly-owned. */
/* Main requests a flip; the VBlank handler clears it after drawing. */
volatile int Sys_FlipPending;
int Rand_Index;

/* Rand_Next's table of 0x1000 random halfwords. */
INCLUDE_BIN(Rand_Table, "assets/main/rand_table.bin");
/* Gfx_ZeroVector and the matrices sit in this unit's data in retail order (E280 and model.c
 * use them). */
int Gfx_ZeroVector[4] = { 0 };
Mat1F668 Gfx_IdentityMatrix = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
/* Unreferenced: the same with x, y, then x and y scaled by 2. */
Mat1F668 Gfx_MatrixScaleX2 = { { { 0x2000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
Mat1F668 Gfx_MatrixScaleY2 = { { { 0x1000, 0, 0 }, { 0, 0x2000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
Mat1F668 Gfx_MatrixScaleXY2 = { { { 0x2000, 0, 0 }, { 0, 0x2000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };

void Sys_VSyncHandler(void) {
    int t = Sys_State.vsyncWait - (Sys_State.vsyncWait != 0);

    if (Sys_FlipPending != 0 && Sys_VSyncsSinceFlip >= t) {
        Sys_State.bufIndex = (Sys_State.bufIndex == 0);
        PutDispEnv(&Sys_State.disp[Sys_State.bufIndex]);
        PutDrawEnv(&Sys_State.draw[Sys_State.bufIndex]);
        Gpu_DrawOt(Sys_State.bufIndex ^ 1);
        Sys_FlipPending = 0;
        Sys_VSyncsSinceFlip = 0;
    } else {
        Sys_VSyncsSinceFlip++;
    }
    SsSeqCalledTbyT();
}

void Sys_Main(void) {
    SysClearRect r;
    GsIMAGE tim;
    u_char buf;
    Actor *slot;
    int i;
    int t;
    int d;
    int u;

    func_80010D74();
    ResetCallback();
    VSync(0);
    SetDispMask(0);
    ResetGraph(0);
    VSyncCallback(Sys_VSyncHandler);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0x1FF;
    ClearImage((int)&r, 0, 0, 0);
    DrawSync(0);
    GsInitGraph(0x140, 0xF0, 1, 1, 0);
    GsInit3D();
    SsInit();
    InitGeom();
    Gpu_InitDoubleBuffer(0x140, 0x280, 1, 0);
    PutDrawEnv(&Sys_State.draw[0]);
    PutDispEnv(&Sys_State.disp[0]);
    VSync(0);
    GsGetTimInfo((u_int *)(Ovl_LoadAddr + 4), &tim);
    VSync(0);
    LoadImage(&Sys_BootImageRect, tim.paddr);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    CdInit();
    CdSetDebug(0);
    SetGraphDebug(0);
    Mem_InitHeap(Mem_HeapStart, 0x801FF000 - (int)Mem_HeapStart);
    Cd_ClearFileCache();
    Snd_Init();
    Sys_State.frameCount = 0;
    Sys_State.vsyncWait = 0;
    Sys_State.bufIndex = 1;
    Gpu_FreePrimBufs();
    Gpu_SetOtLayout(0);
    Gpu_SetLayerOtPtrs();
    Rand_Seed(0);
    MemCardInit(0);
    MemCardStart();
    Pad_Init();
    buf = 0x80;
    while (CdControl(0xE, &buf, 0) == 0) {
    }
    VSync(3);
    CdControlB(9, 0, 0);
    Task_ClearList();
    Gfx_InitTexSlots();
    Gpu_ClearOt(0);
    Gpu_ClearOt(1);
    Sys_State.frameCount = 1;
    Sys_State.gameMode = 0x402;
    Sys_State.nextGameMode = 0x402;
    Sys_State.modeArg = 0;
    Sys_State.field_C = 0;
    Save_ResetGameState();
    Dung_StatePtr->entryMode = 0;
    Gfx_FadeSetBlack();
    Gfx_DrawFade();
    slot = 0;
    for (;;) {
        if (slot == 0) {
            Task_ClearList();
            Gpu_FreePrimBufs();
            Mem_FreeTag(2);
            Gpu_ClearOt(0);
            Gpu_ClearOt(1);
            {
                int cur = Sys_State.gameMode;
                int next = Sys_State.nextGameMode;

                Sys_State.nextGameMode = 0;
                Sys_State.prevGameMode = cur;
                Sys_State.gameMode = next;
            }
            for (i = 0; i < 0x11; i++) {
                Flag_Set(i, 0);
            }
            Task_Create(1, &slot, 0);
        }
        Gfx_DrawFade();
        Sys_State.drawPass = 0;
        slot = Task_TryRun(slot);
        Sys_State.drawPass = 1;
        slot = Task_TryRun(slot);
        Gpu_SkipEmptyOtEntries(Sys_State.bufIndex);
        DrawSync(0);
        Sys_FlipPending = 1;
        while (Sys_FlipPending != 0) {
        }
        Gpu_ResetPrimBuf();
        Gpu_SetLayerOtPtrs();
        Gpu_ClearOt(Sys_State.bufIndex);
        t = VSync(-1);
        u = Sys_LastVSyncTime;
        Sys_LastVSyncTime = t;
        d = t - u;
        Sys_State.frameDelta = d;
        Save_GameState.playTime += d;
        if (d > 6) {
            Sys_State.frameDelta = 6;
        }
        Sys_State.frameCount++;
        Pad_Update();
        Rand_Step();
        Cd_ServiceQueue();
        Snd_ServiceSlotLoads();
    }
}

void Rand_Seed(int a0) {
    Rand_Index = a0 & 0xFFF;
}

void Rand_Step(void) {
    Rand_Index = (Rand_Index + 1) & 0xFFF;
}

u_short Rand_Next(void) {
    Rand_Step();
    return Rand_Table[Rand_Index];
}

u_short Rand_GetAt(u_int arg0) {
    return Rand_Table[arg0 & 0xFFF];
}

void Sys_SetFrameRate60(void) {
    Sys_State.vsyncWait = 0;
}

void Sys_SetFrameRate30(void) {
    Sys_State.vsyncWait = 2;
}

void Sys_SetFrameRate20(void) {
    Sys_State.vsyncWait = 3;
}

void Sys_SetFrameRate15(void) {
    Sys_State.vsyncWait = 4;
}
