#ifndef STAG0000_H
#define STAG0000_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* STAG0000 (Ovl_FileIds id 0, gameMode 0x1xx). */

/* Work area pointed to by Stg00_FontWork. */
typedef struct {
    /* 0x000 */ u_short clut[0x60];
    /* 0x0C0 */ u_short buf[0x400];
    /* 0x8C0 */ RECT clutRect;
    /* 0x8C8 */ RECT rectBig;
    /* 0x8D0 */ GfxTexSlot *texSlot;
    /* 0x8D4 */ short color;
    /* 0x8D6 */ u_char textBuf[0x102]; /* Stg00_FontTextBuf points here */
} Stg00Work; /* size 0x9D8 */

typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
} Stg00Vec3;

typedef struct {
    /* 0x00 */ int view[7];
} Stg00CameraArg;

extern SysState Sys_State;
extern u_char **Stg00_SoundBanks[];
extern u_char *Stg00_FontTextBuf;
extern Stg00Work *Stg00_FontWork;
extern u_char Stg00_FontGlyphs[];       /* 1bpp font bits unpacked by Stg00_FontInit */

extern void Gfx_ReleaseTexSlot(GfxTexSlot *arg0);
extern void Mem_Free(void *arg0);
extern int CdControlF(int, u_char *);
extern ActorModel *Gfx_AttachModel(Actor *, int);
extern void Actor_UpdateTransform(Actor *);
extern void Gfx_CalcModelBoneMatrices(Actor *);
extern void Gfx_DrawTexModel(Actor *, int);

void Stg00_FontFree(void);
void Stg00_FontDrawStr(int arg0, int arg1, u_char *arg2);

/* Actor.work of the objects moved by Stg00_CamMoveViewPoint family (0x1C now a GsCOORDINATE2). */
typedef struct {
    /* 0x00 */ int vpx;
    /* 0x04 */ int vpy;
    /* 0x08 */ int vpz;
    /* 0x0C */ int vrx;
    /* 0x10 */ int vry;
    /* 0x14 */ int vrz;
    /* 0x18 */ int projection;
    /* 0x1C */ Coord1F668 coord;
    /* 0x6C */ int originX;
    /* 0x70 */ int originY;
    /* 0x74 */ int originZ;
    u_char _pad78[0x04];
    /* 0x7C */ short rotX;
    /* 0x7E */ short rotY;
    /* 0x80 */ short rotZ;
    u_char _pad82[0x02];
    /* 0x84 */ int dirty;
} Stg00CameraWork;

/* Actor.work of the parts-drawing tasks (Stg00_LineupDraw / Stg00_GroupViewDraw). */
typedef struct {
    u_char _pad00[0x0C];
    /* 0x0C */ int winVariant;
} Stg00PartsWork;

/* Init arg of the model task (Stg00_DigiModelInit). */
typedef struct {
    /* 0x00 */ int digiId;
    /* 0x04 */ Vec3 pos;
    /* 0x10 */ int facing;
} Stg00ModelArg;

typedef struct {
    /* 0x00 */ int _pad0;
    /* 0x04 */ Vec3 homePos;
    /* 0x10 */ int facing;
    /* 0x14 */ int modelFile;
    u_char _pad18[0x04];
    /* 0x1C */ int subFrame;
    /* 0x20 */ int drawTex;
    /* 0x24 */ int drawWire;
    /* 0x28 */ CVECTOR wireColor;
    /* 0x2C */ int skillId;
} Stg00ModelWork;

/* Actor.work whose first word selects the display mode. */
typedef struct {
    /* 0x00 */ int videoMode;
} Stg00ModeWork;

/* File-relative pointer tables fixed up by Stg00_RelocDungFile. */
typedef struct {
    /* 0x00 */ u_int cellBits;
    /* 0x04 */ u_int spawnPoints;
    /* 0x08 */ u_int chests;
    /* 0x0C */ u_int cmdList;
    /* 0x10 */ u_int enemyParties;
} Stg00DungLayout;

/* 8-byte record of the list at Stg00DungLayout.field_C (tag 0xFF ends it). */
typedef struct {
    /* 0x00 */ union {
        u_char tag;
        u_int bits;
    } posPicks01;
    /* 0x04 */ u_int picks23;
} Stg00RelocCmd;

typedef struct {
    /* 0x00 */ u_char itemId;
    u_char _pad01[0x03];
} Stg00RelocFlag;

typedef struct {
    /* 0x00 */ u_int sel;
    /* 0x04 */ u_int chk;
} Stg00RelocPair;

typedef struct {
    /* 0x00 */ u_int name;
    u_char _pad04[0x04];
    /* 0x08 */ Stg00DungLayout *layouts[8];
    u_char _pad28[0x06];
    /* 0x2E */ short hazardLevel;
    u_char _pad30[0x04];
    /* 0x34 */ Stg00RelocFlag chests[8];
    /* 0x54 */ Stg00RelocPair hazardGroups[5];
} Stg00DungFloor;

/* Bit table copied to the stack by Stg00_CalcLayoutMask (5 groups of 6 words). */
typedef struct {
    /* 0x00 */ u_int bits[5][6];
} Stg00BitTbl; /* size 0x78 */
extern const Stg00BitTbl Stg00_LayoutMaskBits;

/* Actor.work of the select task (Stg00_DungSelTask and its states). */
typedef struct {
    /* 0x00 */ short dungeonIdx;
    /* 0x02 */ short floor;
    /* 0x04 */ short lastFloor;
    /* 0x06 */ short floorCount;
    /* 0x08 */ short layout;
    /* 0x0A */ short flagIdx;
    /* 0x0C */ u_int *floorTable;
    /* 0x10 */ u_int firstFloor;
    /* 0x14 */ int layoutMasks[8];
    /* 0x34 */ u_short maskBitCounts[8];
    /* 0x44 */ u_char maskGroupCounts[8][10];
} Stg00SelWork;

typedef struct {
    /* 0x00 */ short dungFileId;
    u_char _pad02[0x12];
} Stg00DungEntry; /* size 0x14 */

/* Task_Create arg blocks. */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
    /* 0x0C */ int field_C;
    /* 0x10 */ int field_10;
    /* 0x14 */ int field_14;
    /* 0x18 */ int field_18;
} Stg00TaskArgs;

typedef struct {
    /* 0x00 */ int digiId;
    /* 0x04 */ int posX;
    /* 0x08 */ int posY;
    /* 0x0C */ int posZ;
    /* 0x10 */ int facing;
} Stg00TaskArgs5;

typedef struct {
    /* 0x0 */ short posX;
    /* 0x2 */ short posZ;
} Stg00Pos;

/* Sorted list work (Stg00_LineupBuildList / Stg00_LineupSpawnModels). */
typedef struct {
    u_char _pad000[0x10];
    /* 0x010 */ int sortKeys[200];
    /* 0x330 */ int digiIds[200];
    /* 0x650 */ int count;
    /* 0x654 */ int scrollTop;
    /* 0x658 */ int layout;
} Stg00ListWork;

typedef struct {
    u_char _pad00[0x10];
    /* 0x10 */ int modelListIdx;
    /* 0x14 */ int nameText;
    /* 0x18 */ int nameTextSmall;
} Stg00NameWork;

typedef struct {
    /* 0x00 */ int scrollX;
    /* 0x04 */ int scrollY;
} Stg00ScrollWork;

extern CVECTOR Gfx_NeutralRgb;
extern int Gfx_ZeroVector[];
extern PadState Pad_State[];
extern DungState *Dung_StatePtr;
extern int Stg00_LineupWinMasks[];
extern int Stg00_GroupWinMasks[];
extern Stg00Pos Stg00_LineupLayouts[][9];
extern u_char Stg00_SoundLabelBuf[2][10];

extern void Gfx_HidePartsByMask(GfxPart *p, int mask);
extern void Gfx_DrawParts(void *parts);
extern void Actor_InitTransform(Actor *a0, int *a1, int a2);
extern void Gfx_ResetModelBones(Actor *);
extern void GsInitCoordinate2(Coord1F668 *, Coord1F668 *);
extern int Digi_GetModelFile(int id);
extern void Anim_StepModelAnim(Actor *);
extern void Gfx_DrawWireModel(Actor *a0, int mode, CVECTOR *col);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void GsSetProjection(int);
extern int GsSetRefView2(GsRVIEW2 *);
extern void Flag_Set(int, int);
extern int Digi_GetModelListId(int idx);
extern int func_8001E79C(int id);
extern int Digi_GetHitFxOffsetY(int id);
extern int Digi_GetModelListCount(void);
extern void Skill_GetFxSet(int id, int n, short *a, short *b);
extern u_short Rand_Next();
extern void Text_Close(int *);
extern void Text_Open(void *, TextOpenArgs *);
extern u_char *Digi_GetDefaultName(int);
extern int Skill_GetNameText(int);
extern u_char Stg00_DigiViewSkills[];

/* Stg00_DigiViewPages record: parts file id at 0 (Stg00_DigiViewDraw). */
typedef struct {
    /* 0x0 */ int partsFileId;
    /* 0x4 */ int maxRow;
} Stg00DigiViewPage; /* size 8 */
extern Stg00DigiViewPage Stg00_DigiViewPages[];

/* Actor.work of Stg00_DigiViewDraw (also Stg00_DigiViewTask: the same dialog-cursor state). */
typedef struct {
    /* 0x00 */ int cursors[2]; /* Digimon selector, then current page selector */
    /* 0x08 */ int panel;
    /* 0x0C */ int page;
    /* 0x10 */ int modelListIdx;
    /* 0x14 */ int nameText;
    /* 0x18 */ int nameTextSmall;
    /* 0x1C */ int skillTexts[14]; /* text handles */
    /* 0x54 */ int drawTex;
    /* 0x58 */ int lastDirUp;
    /* 0x5C */ int skillScroll;
    /* 0x60 */ int skillCol;
    /* 0x64 */ int skillRow;
} Stg00DigiViewWork;

extern void Text_CloseArray(int *arg0, int arg1);
extern void Stg00_DigiViewSpawnModel(Actor *arg0);
extern u_char Stg00_DigiViewPage2Anims[][4];
extern u_char Stg00_DigiViewPage3Anims[][4];

void Stg00_RelocPtr(u_int *arg0, u_int arg1);
void Stg00_DungSelPickFloor(Actor *arg0, Stg00SelWork *arg1);
void func_80064E44(void);
void Stg00_FontInit(void);
void Stg00_FontSetColor(short arg0);
u_char *Stg00_GetSoundLabel(int arg0, int arg1);

/* ---- functions ---- */

/* Actor.work of the fade task (Stg00_PopupTask). */
typedef struct {
    /* 0x00 */ int kind;
    u_char _pad04[0x08];
    /* 0x0C */ int scale;
    /* 0x10 */ int palette;
} Stg00FadeWork;

/* Actor.work of the counter task (Stg00_WindowTestTask) and parts task (Stg00_WindowTestDraw). */
typedef struct {
    /* 0x00 */ int cursor;
    /* 0x04 */ int holdDelay;
    /* 0x08 */ u_char counterDigits[6];
} Stg00CountWork;

/* Texture slot behind Stg00Work.field_8D0. */

/* POLY_FT4 packet. */
typedef struct {
    /* 0x00 */ GfxPartOTag tag;
    /* 0x04 */ u_char r0;
    /* 0x05 */ u_char g0;
    /* 0x06 */ u_char b0;
    /* 0x07 */ u_char code;
    /* 0x08 */ short x0;
    /* 0x0A */ short y0;
    /* 0x0C */ u_char u0;
    /* 0x0D */ u_char v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ short x1;
    /* 0x12 */ short y1;
    /* 0x14 */ u_char u1;
    /* 0x15 */ u_char v1;
    /* 0x16 */ u_short tpage;
    /* 0x18 */ short x2;
    /* 0x1A */ short y2;
    /* 0x1C */ u_char u2;
    /* 0x1D */ u_char v2;
    u_short _pad1E;
    /* 0x20 */ short x3;
    /* 0x22 */ short y3;
    /* 0x24 */ u_char u3;
    /* 0x25 */ u_char v3;
    u_short _pad26;
} Stg00PolyFT4; /* size 0x28 */


typedef struct {
    /* 0x00 */ int frontMask;
    /* 0x04 */ int backMask;
    /* 0x08 */ int spinMask;
    /* 0x0C */ int resetMask;
} Stg00PartMasks;

/* Actor.work of the panel task (Stg00_PopupDraw). */
typedef struct {
    /* 0x00 */ int kind;
    /* 0x04 */ int value;
    /* 0x08 */ int subPart;
    /* 0x0C */ int scale;
    /* 0x10 */ u_char palette;
} Stg00PanelWork;

typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
} Stg00TaskArgs3;

typedef struct {
    /* 0x00 */ int owner;
} Stg00TaskArg1;

/* Actor.work of the CD stream task (Stg00_XaPlayTask). */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ u_char xaChannel;
    u_char _pad05[0x03];
    /* 0x08 */ int track;
    /* 0x0C */ int startSector;
    /* 0x10 */ int endSector;
} Stg00CdWork;

/* Actor.work of the sound test task (Stg00_SoundTestTask). */
typedef struct {
    /* 0x00 */ int titleText;
    /* 0x04 */ int bankText;
    /* 0x08 */ int soundText;
    /* 0x0C */ int bank;
    /* 0x10 */ int sound;
    /* 0x14 */ int loadedBank;
    /* 0x18 */ int pendingSound;
} Stg00SndWork;

/* Actor.work of the random-pose viewer (Stg00_GroupViewTask). */
typedef struct {
    /* 0x00 */ int videoMode;
    /* 0x04 */ int _pad4;
    /* 0x08 */ int camPreset;
    /* 0x0C */ int winVariant;
} Stg00ViewWork;

/* ---- externs ---- */
typedef union {
    TaskDesc task;
    int words[6];
} Stg00ScrollDescriptor;
extern Stg00ScrollDescriptor Stg00_ScrollViewDesc;
extern int Stg00_WindowTestMasks[];
extern Stg00PartMasks Stg00_WindowTestParts[];
extern int Stg00_PopupItemMasks[];
extern int Stg00_PopupNumMasks[];
extern int Stg00_PopupNumParts[];
extern int Stg00_XaTrackStart[];
extern int Stg00_XaTrackLength[];
extern AxisMotion Stg00_HitReactHop1Motion;
extern AxisMotion Stg00_HitReactHop2Motion;
extern AxisMotion Stg00_HitReactPushMotion;
extern u_char Stg00_SoundTestTitle[];

extern void Sys_SetFrameRate60(void);
extern int Math_CycleRange(int, int, int, int);
extern void Gpu_AllocPacketBufs(int a0);
extern void Gfx_InitLights(void);
extern GfxTexSlot *Gfx_FindOrLoadTexSlot(int);
extern void Gfx_SetPartsNumber(GfxPart *p, int mask, int n, int val);
extern void Digi_GetCastFxOffsets(int a0, void *a1);
extern int Skill_GetPartsEntry(int);
extern int Skill_GetCastAnim(int id);
extern int Skill_GetPower(int id);
extern SkillShotXa *Skill_GetShotXa(int id);
extern int Cd_GetFileLba(int arg0);
extern int CdControl(int, u_char *, u_char *);
extern int CdControlB(int, u_char *, u_char *);
extern u_char *CdIntToPos(int, u_char *);
extern int CdPosToInt(void *);
extern int CdSync(int, u_char *);
extern int CdLastCom(void);
extern void Actor_StopAxisMotion(Actor *arg0, int arg1);
extern void Actor_SetAxisMotion(Actor *arg0, int arg1, AxisMotion *arg2);
extern int Actor_ApplyAxisMotion(Actor *a0, int i);
extern int Actor_ApplyAxisMotionRev(Actor *a0, int i);
extern int Anim_HasModelAnim(Actor *a0, int n);
extern void Anim_SetModelAnim(Actor *, int);
extern void Mem_FillWordsNeg1(int *arg0, int arg1);
extern void Snd_UnloadSlot(int idx);
extern void Snd_SetSlotContent(int idx, int v);
extern void Snd_PlayById(int id, int set);
extern void Snd_StopAll(void);
extern int Snd_AnySlotLoading(void);

void Stg00_InitTileSprt(Sprt1CE9C *arg0, GfxTexSlot *arg1, int arg2, int arg3);
int Stg00_CalcLayoutMask(Stg00DungFloor *arg0, int arg1);
void Stg00_LineupSetVideoMode(Actor *arg0);
void Stg00_LineupBuildList(Actor *arg0);
void Stg00_LineupSpawnModels(Actor *arg0);
void Stg00_GroupViewSetVideoMode(Actor *arg0);
void Stg00_SpawnRandomGroup(Actor *arg0);
void Stg00_SpawnSkillCastFx(Actor *arg0, int arg1);
void Stg00_SpawnSkillHitFx(Actor *arg0);
void Stg00_HitReactUpdate(Actor *arg0, int arg1, int arg2);
void Stg00_ResetToHomePos(Actor *arg0);
u_char *Stg00_GetBankLabel(int arg0);
u_char *Stg00_GetSoundIdLabel(int arg0, int arg1);
int Stg00_CountSoundBanks(void);
int Stg00_CountBankSounds(int arg0);
Actor *Stg00_FindCamera(void);
void Stg00_CamMoveViewPoint(Actor *arg0, int arg1, int arg2, int arg3);
void Stg00_CamMoveRefPoint(Actor *arg0, int arg1, int arg2, int arg3);
void Stg00_CamMoveOrigin(Actor *arg0, int arg1, int arg2, int arg3);
void Stg00_CamRotate(Actor *arg0, int arg1, int arg2, int arg3);

/* Task descriptors (Stg00_TaskDescs rows). */
extern TaskDesc Stg00_StageSetupDesc;
extern TaskDesc Stg00_DungSelDesc;
extern TaskDesc Stg00_FightBgDesc;
extern TaskDesc Stg00_DigiViewDesc;
extern TaskDesc Stg00_LineupDesc;
extern TaskDesc Stg00_VideoModeDesc;
extern TaskDesc Stg00_GroupViewDesc;
extern TaskDesc Stg00_DigiModelDesc;
extern TaskDesc Stg00_PopupDesc;
extern TaskDesc Stg00_XaPlayDesc;
extern TaskDesc Stg00_WindowTestDesc;
extern TaskDesc Stg00_SoundTestDesc;
extern TaskDesc Stg00_CameraDesc;
extern TaskDesc *Stg00_TaskDescs[];

/* ---- functions ---- */

#endif
