#ifndef MAIN_DIGILIST_H
#define MAIN_DIGILIST_H

#include "main/game.h"

/* Functions src/main/digilist.c defines. */
extern s32 GsSetRefView2(GsRVIEW2 *);
extern void SsSetTableSize(void *, s16, s16);
extern void SsSetTickMode(s32);
extern void SsStart2();
extern void SsSetMVol(s16, s16);
extern void SsSetSerialAttr(s8, s8, s8);
extern void SsSetSerialVol(s8, s16, s16);
extern s16 SsUtSetReverbType(s16);
extern void SsUtSetReverbDepth(s16, s16);
extern void SsUtReverbOn();
extern void Cd_ServiceQueue();
extern Actor *Stg20_FindWalkerByDigiId(s32);
extern void Stg20_WalkerWarpToCell(void *, s32 *);
extern s32 Stg20_WalkerIsPathDone(void *);
extern void Stg20_WalkerSetAnim(Actor *, s32);
extern void Stg40_TextObjCommand(s32 *);
extern s32 Stg40_IsTextObjCmdBusy(void);
extern void Stg20_StartBgShake(void);
extern void ScaleMatrix(void *, s32 *);
extern void RotMatrixYXZ(s16 *, Mat1F668 *);
extern void ScaleMatrix(void *, s32 *);
void Menu_DigiTransferPlace(Actor *a0);
void Menu_DigiTransferPickSrc(Actor *a0);
void Menu_ConfirmMultiPick(Actor *a0);
void Menu_UndoLastPick(Actor *s0);
void Menu_UseItemOnDigi(Actor *a0);
void Menu_PickUseItemDirect(Actor *a0);
void Menu_ConfirmSinglePick(Actor *a0);
void Menu_BuildDigiList(MenuDigiListWork *w);
void Menu_DigiListDrawRows(MenuDigiListWork *a0, s32 a1);
void Menu_SetDigiListMode(Actor *a, s32 argument);
void Menu_DigiListTask(Actor *a0);
void Menu_DigiListDraw(Actor *actor);

#endif /* MAIN_DIGILIST_H */
