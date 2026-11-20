#include "common.h"
#include "stag3000/stag3000.h"
#include "stag3000/fightbg.h"
#include "file_ids.h"

int Stg30_FightBgModels[] = { CD_FILE_FTBG0000, CD_FILE_FTBG0001, CD_FILE_FTBG0002,
                              CD_FILE_FTBG0003, CD_FILE_FTBG0004, CD_FILE_FTBG0005 };
int Stg30_SpecialFightBgModel = CD_FILE_FTBG0006;
int Stg30_FightBgByFloorElem[] = { 5, 5, 0, 1, 2, 3, 4 };
TaskDesc Stg30_FightBgDesc = { 0, Stg30_FightBgUpdate, Task_DefaultDestroy, Stg30_FightBgDraw, 0, 0 };

void Stg30_FightBgUpdate(Actor *a0) {
    if (a0->stateLevel0 == 0) {
        if (Stg30_Battle.fromCity != 0) {
            a0->digiId = Stg30_SpecialFightBgModel;
        } else {
            a0->digiId = Stg30_FightBgModels[Stg30_FightBgByFloorElem[Dung_State.floorElement]];
        }
        Actor_InitTransform(a0, Gfx_ZeroVector, 0);
        Gfx_AttachModel(a0, a0->digiId)->otIndex = 5;
        Gfx_ResetModelBones(a0);
        Task_NextState0(a0);
    }
}

void Stg30_FightBgDraw(Actor *a0) {
    Gfx_AttachModel(a0, a0->digiId);
    Actor_UpdateTransform(a0);
    Gfx_CalcModelBoneMatrices(a0);
    Gfx_DrawTexModel(a0, 1);
}
