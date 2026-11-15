#ifndef STAG1000_H
#define STAG1000_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* STAG1000: the movie stage (Psy-Q movie sample STR player + libpress). */

/* STR movie decode environment (the Psy-Q movie sample's DECENV). */
typedef struct {
    /* 0x00 */ u_int *vlcbuf[2];
    /* 0x08 */ int vlcid;
    /* 0x0C */ u_int *imgbuf[2];
    /* 0x14 */ int imgid;
    /* 0x18 */ RECT rect[2];
    /* 0x28 */ int rectid;
    /* 0x2C */ RECT slice;
    /* 0x34 */ volatile int isdone; /* Set by the MDEC output interrupt. */
} StrDecEnv; /* size 0x38 */

/* STR sector header returned by StGetNext. */
typedef struct {
    u_char _pad00[0x08];
    /* 0x08 */ u_int frameCount;
    u_char _pad0C[0x04];
    /* 0x10 */ u_short width;
    /* 0x12 */ u_short height;
} StrHeader;

/* Cd_GetFileEntry(0xD760000) record, stride 0x28, list ends at fileId == 0. */
typedef struct {
    /* 0x00 */ int fileId;
    u_char _pad04[0x08];
    /* 0x0C */ u_char palette;
    u_char _pad0D[0x1B];
} Stg10EndPart; /* size 0x28 */

/* Work of the title menu task (Stg10_TitleUpdate, Stg10_TitleDraw). */
typedef struct {
    /* 0x00 */ int field_0;         /* only cleared at task start, never read */
    u_char _pad04[0x04];
    /* 0x08 */ int menuOpen;
    /* 0x0C */ int cursor;          /* 0 new game, 1 -> gameMode 0x602, 2 -> 0x701 (two pads) */
    /* 0x10 */ int padWarning;
} Stg10TitleWork;

/* 0x28-stride part record of resource 0x1840000 (zero fileId ends the list). */
typedef struct {
    /* 0x00 */ int fileId;
    u_char _pad04[0x2];
    /* 0x06 */ short scrollX;
    u_char _pad08[0x4];
    /* 0x0C */ u_char palette;
    u_char _pad0D[0x1];
    /* 0x0E */ u_char unscaled;
    /* 0x0F */ u_char visible;
    u_char _pad10[0xC];
    /* 0x1C */ int partMask;
    u_char _pad20[0x8];
} Stg10TitlePart; /* size 0x28 */

/* The movie task's work area (Actor.work). */
typedef union {
    /* 0x00 */ int count;
    /* 0x00 */ u_char byte;
} StgWork;

/* main exe */
extern void DMACallback();
extern void printf();
extern void Gpu_AllocPacketBufs(int a0);
extern void Sys_SetFrameRate30(void);
extern void Sys_SetFrameRate60(void);
extern void Gfx_InitTexSlots(void);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Gfx_FadeClear(void);
extern void Snd_StopAll(void);
extern int Cd_GetFileSectors(int arg0);
extern int Cd_PollRead(void);
extern void Cd_GetFilePos(int arg0, void *arg1);
extern int Math_CycleRange(int, int, int, int);
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern void ResetCallback(void);
extern u_char Sys_MovieActive;
extern PadState Pad_State[];
extern SysState Sys_State;
extern u_char StCdIntrFlag;              /* int in the main exe; read as a byte here (StCdIntrFlag) */
extern int CdControl(int, u_char *, u_char *);
extern int CdRead2(int);
extern void StSetRing(u_int *buffer, int sectors);
extern void StSetStream(int, int, int, int, int);
extern int StFreeRing(u_int *);
extern int StGetNext(u_int **, StrHeader **);
extern int CdControlB(u_char, u_char *, u_char *);
extern void StUnSetRing(void);
extern void Mem_Free(void *arg0);
extern void Snd_PlayById(int id, int set);
extern void Snd_StopById(int id);
extern void Gfx_FadeOutToBlack(int arg0);
extern void Save_ResetGameState(void);
extern int ResetGraph(int);
extern void ClearImage2();
extern void DrawSync();
extern void Gpu_ClearScreens(void);
extern void Gfx_DrawPartsNoResScale(void *parts);
extern void StCdInterrupt(void);

/* this overlay */
extern int Stg10_AttractCount;
extern void func_8006359C(void);
extern char D_80063360[];
extern char D_8006337C[];
extern char D_8006338C[];
extern char D_8006339C[];
extern RECT Stg10_VramClearRect;
extern short Stg10_MovieFileIds[];
extern u_int D_80065258;
extern u_int D_8006525C[16];
extern u_int D_8006529C[16];
extern u_int D_800652DC;
extern u_int D_800652E0[32];
extern volatile u_int *D_80065368;
extern volatile u_int *D_8006536C;
extern volatile u_int *D_80065370;
extern volatile u_int *D_80065374;
extern volatile u_int *D_80065378;
extern volatile u_int *D_8006537C;
extern volatile u_int *D_80065398;
extern volatile u_int *D_800653A0;
extern u_char Stg10_VlcTablePacked[];
extern int Stg10_StrWidth;
extern int Stg10_StrHeight;
extern RECT Stg10_VramClearRect2;
extern volatile u_int *D_8006539C;
extern u_int *Stg10_StrRingBuf;
extern u_int *Stg10_VlcBuf0;
extern u_int *Stg10_VlcBuf1;
extern u_int *Stg10_ImgBuf0;
extern u_int *Stg10_ImgBuf1;
extern int Stg10_StrEndFlag;
extern int Stg10_MovieFileId;
extern int Stg10_MovieEndFrame;
extern StrDecEnv Stg10_DecEnv;
extern u_int *Stg10_VlcTable;

u_int *Stg10_StrNext(StrDecEnv *dec);
void DecDCTReset(int arg0);
void DecDCTout(u_int *buf, int size);
void DecDCToutCallback(void (*func)(void));
void MDEC_reset(int arg0);
void MDEC_in(u_int *buf, u_int size);
void MDEC_out(u_int *buf, u_int size);
int MDEC_in_sync(void);
int MDEC_out_sync(void);
int func_80064CB4(void);
int func_80064CCC(char *msg);
void Stg10_StrSetDefDecEnv(StrDecEnv *dec, short x0, short y0, short x1, short y1);
void Stg10_StrInit(u_char *arg0, void (*arg1)(void));
int Stg10_StrNextVlc(StrDecEnv *dec);
void Stg10_StrCallback(void);
void Stg10_StrSync(StrDecEnv *dec, int mode);
void DecDCTin(u_int *buf, int mode);
void Stg10_BuildVlcTable(void *buffer);
void DecDCTvlc2(u_int *, u_int *, u_int *);

/* Data one module defines and another uses (R3a split of stag1000.c). */
extern TaskDesc Stg10_EndScreenDesc;
extern TaskDesc Stg10_StageSetupDesc;
extern TaskDesc Stg10_TitleDesc;

#endif
