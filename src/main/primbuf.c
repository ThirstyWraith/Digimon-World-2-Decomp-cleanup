#include "common.h"
#include "main/mem.h"
#include "main/game.h"
#include "main/primbuf.h"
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

GpuPacketBuffers Gpu_PrimBufs = { 0 };

/* Unnamed: returns 0, no callers, no table ref. */
int func_8001C92C(void) {
    return 0;
}

void Gpu_FreePrimBufs(void) {
    if (Gpu_PrimBufs.buffers[0] != 0) {
        Mem_Free(Gpu_PrimBufs.buffers[0]);
        Gpu_PrimBufs.buffers[0] = 0;
        Mem_Free(Gpu_PrimBufs.buffers[1]);
        Gpu_PrimBufs.buffers[1] = 0;
    }
    Sys_State.packet.addr = 0;
}

void Gpu_ResetPrimBuf(void) {
    Sys_State.packet.ptr = Gpu_PrimBufs.buffers[Sys_State.bufIndex];
}


void Gpu_AllocPacketBufs(int a0) {
    Gpu_PrimBufs.size = a0;
    Gpu_PrimBufs.buffers[0] = Mem_Alloc(a0, 2);
    Gpu_PrimBufs.buffers[1] = Mem_Alloc(a0, 2);
    Sys_State.packet.ptr = Gpu_PrimBufs.buffers[Sys_State.bufIndex];
}
