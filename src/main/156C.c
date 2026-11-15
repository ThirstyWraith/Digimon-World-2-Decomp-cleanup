#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* Start of main .text: crt0 (hand asm) and the task runner. Built with -G0: under -G8
 * cc1 writes C function text after all top-level asm, which would move the C
 * functions behind the crt0 asm. Nothing here reads small data. */

/* Main's own task descriptors (defined by their modules) and the overlays' rows. */
extern TaskDesc Text_PortraitDesc, Gfx_TexSlotDesc, Menu_NameEntryDesc, Sys_GameModeDesc, Menu_TopMenuDesc, Menu_SubMenuDesc;
extern TaskDesc Menu_StatusDesc, Menu_ItemUseDesc, Menu_ItemDesc, Menu_DigiListDesc, Menu_DigiStatusDesc, Menu_SkillListDesc;
extern TaskDesc Task_SpawnListDesc, Text_WinFrameDesc, Text_BoxDesc, Gfx_ShadowDesc, Fx_ModelDesc;
extern TaskDesc *Stg00_TaskDescs[], *Stg10_TaskDescs[], *Stg11_TaskDescs[], *Stg20_TaskDescs[];
extern TaskDesc *Stg30_TaskDescs[], *Stg35_TaskDescs[], *Stg40_TaskDescs[];

/* Unreferenced. */
int D_80040CF0 = 0;
/* Task_DescTable[0]: main's task ids 0x000-0x016. */
TaskDesc *Task_MainDescs[] = {
    0, &Sys_GameModeDesc, 0, &Task_SpawnListDesc, &Text_WinFrameDesc, &Text_PortraitDesc, &Gfx_ShadowDesc, &Fx_ModelDesc,
    0, &Text_BoxDesc, &Gfx_TexSlotDesc, &Menu_TopMenuDesc, &Menu_SubMenuDesc, &Menu_StatusDesc, &Menu_ItemUseDesc, &Menu_ItemDesc,
    &Menu_DigiListDesc, &Menu_DigiStatusDesc, &Menu_SkillListDesc, &Menu_DigiStatusDesc, &Menu_DigiStatusDesc, &Menu_DigiStatusDesc, &Menu_NameEntryDesc,
};
/* Task ids are (row << 8) | index; row 0 is main, rows 1-7 the overlay that is loaded. */
TaskDesc **Task_DescTable[] = {
    Task_MainDescs, Stg00_TaskDescs, Stg40_TaskDescs, Stg20_TaskDescs,
    Stg10_TaskDescs, Stg30_TaskDescs, Stg11_TaskDescs, Stg35_TaskDescs,
};

INCLUDE_ASM("src/main/asm/crt0", func_80010D6C);

/* Overlay load address: every STAGxxxx.PRO is read to and runs from here. Ovl_LoadArea
 * starts right after main's .bss (the image's bytes there are leftovers, kept as a bin). */
extern u_char Ovl_LoadArea[];
u_char *const Ovl_LoadAddr = Ovl_LoadArea;
/* Unnamed: empty stub, only caller Sys_Main (first call, before ResetCallback), no table ref;
 * role unknown. */
void func_80010D74(void) {
}

INCLUDE_ASM("src/main/asm/crt0", Sys_Start);

void Task_RunChildren(Actor *a0) {
    int n = a0->childCount;
    Actor **arr = a0->children;
    int i;

    for (i = 0; i < n; i++) {
        if (arr[i] != 0) {
            arr[i] = Task_Run(arr[i]);
        }
    }
}

Actor *Task_TryRun(Actor *arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return Task_Run(arg0);
}

void Task_Destroy(Actor **arg0) {
    if (*arg0 != 0) {
        Task_SetState0(*arg0, 3);
        do {
            *arg0 = Task_TryRun(*arg0);
        } while (*arg0 != 0);
        *arg0 = 0;
    }
}

extern SysState Sys_State;

/* The update and draw callbacks run on a stack in the scratchpad: the old sp is saved at
 * 0x1F8003FC and the callback runs with sp = 0x1F8003F8. Plain C cannot move sp, so the
 * switch is two small asm statements (the original did the same). They do nothing for
 * behaviour, so a non-matching build drops them. */
#define SCRATCH_STACK_TOP 0x1F8003FC
#ifdef NON_MATCHING
#define SCRATCH_STACK_ENTER(top)
#define SCRATCH_STACK_LEAVE()
#else
#define SCRATCH_STACK_ENTER(top) __asm__ volatile( \
    "move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(top) : "$8", "memory")
#define SCRATCH_STACK_LEAVE() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
#endif

Actor *Task_Run(Actor *arg0) {
    Actor *t = arg0;
    TaskDesc *d = (TaskDesc *)Task_DescTable[t->id >> 8][t->id & 0xFF];

    if (Sys_State.drawPass != 0) {
        if (d->draw != 0 && t->frameCount != 0) {
            if (t->stateLevel0 == 0) {
                goto children;
            }
            if (t->stateLevel0 != 3) {
                SCRATCH_STACK_ENTER(SCRATCH_STACK_TOP);
                d->draw(t);
                SCRATCH_STACK_LEAVE();
            }
        }
        if (t->stateLevel0 != 0) {
            int *c = &t->frameCount;
            *c += 1;
            c = &t->elapsed;
            *c += Sys_State.frameDelta;
        }
    } else {
        if (t->stateLevel0 == 3) {
            d->destroy(t);
            return 0;
        }
        SCRATCH_STACK_ENTER(SCRATCH_STACK_TOP);
        d->update(t);
        SCRATCH_STACK_LEAVE();
    }
children:
    Task_RunChildren(t);
    return t;
}
