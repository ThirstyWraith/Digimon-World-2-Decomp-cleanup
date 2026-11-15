#ifndef MAIN_DIGILIST_H
#define MAIN_DIGILIST_H

#include "main/game.h"

/* Functions src/main/digilist.c defines. */
extern int GsSetRefView2(GsRVIEW2 *);
extern void SsSetTableSize(void *, short, short);
extern void SsSetTickMode(int);
extern void SsStart2();
extern void SsSetMVol(short, short);
extern void SsSetSerialAttr(signed char, signed char, signed char);
extern void SsSetSerialVol(signed char, short, short);
extern short SsUtSetReverbType(short);
extern void SsUtSetReverbDepth(short, short);
extern void SsUtReverbOn();
extern void Cd_ServiceQueue();
extern Actor *Stg20_FindWalkerByDigiId(int);
extern void Stg20_WalkerWarpToCell(void *, int *);
extern int Stg20_WalkerIsPathDone(void *);
extern void Stg20_WalkerSetAnim(Actor *, int);
extern void Stg40_TextObjCommand(int *);
extern int Stg40_IsTextObjCmdBusy(void);
extern void Stg20_StartBgShake(void);
extern void ScaleMatrix(void *, int *);
extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void ScaleMatrix(void *, int *);
void Menu_DigiTransferPlace(Actor *a0);
void Menu_DigiTransferPickSrc(Actor *a0);
void Menu_ConfirmMultiPick(Actor *a0);
void Menu_UndoLastPick(Actor *s0);
void Menu_UseItemOnDigi(Actor *a0);
void Menu_PickUseItemDirect(Actor *a0);
void Menu_ConfirmSinglePick(Actor *a0);
void Menu_BuildDigiList(MenuDigiListWork *w);
void Menu_DigiListDrawRows(MenuDigiListWork *a0, int a1);
void Menu_SetDigiListMode(Actor *a, int argument);
void Menu_DigiListTask(Actor *a0);
void Menu_DigiListDraw(Actor *actor);

#endif /* MAIN_DIGILIST_H */
