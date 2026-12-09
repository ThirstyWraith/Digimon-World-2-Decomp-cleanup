#ifndef STAG2000_H
#define STAG2000_H

#include "common.h"
#include "main/156C.h"
#include "main/cd.h"
#include "main/task.h"
#include "stag2000/shopconfig.h"

/* STAG2000 (Ovl_FileIds id 2, gameMode 0x3xx). */

/* Work whose first word is set by Stg20_StaticBgInit / Stg20_MapBgInit / Stg20_ShadowInit. */
typedef struct {
    /* 0x00 */ int field_0;
} Stg20Work;

/* Three words copied into a task work by Stg20_XaStreamInit. */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
} Stg20Vec3;

/* Model task work (Stg20_WalkerIsPathDone, Stg20_WalkerSetAnim). */
typedef struct {
    u_char _pad00[0x2C];
    /* 0x2C */ int anim;
    u_char _pad30[0x44];
    /* 0x74 */ int done;
} Stg20ModelWork;

/* Work holding a 0x43-entry short list at 0x60 (Stg20_PartsListHas, Stg20_PartsListRemove). */
typedef struct {
    u_char _pad00[0x60];
    /* 0x60 */ short inv[0x43];
} Stg20ListWork;

/* Map position: two short indices into Stg20_MapGrid (Stg20_GetGridCell). */
typedef struct {
    /* 0x00 */ short x;
    /* 0x02 */ short y;
} Stg20Cell;

/* overlay data */
extern short Stg20_DirAngles[4];
extern u_char Stg20_MapGrid[24][24];

/* main exe */
extern GameState Save_GameState;
extern void Text_Close(int *);
extern void Text_CloseArray(int *arg0, int arg1);
extern int CdControlF(int, void *);
extern void Gfx_DrawParts(void *parts);
extern void Gfx_SetPartsNumber(GfxPart *, int, int, int);
extern void Anim_SetModelAnim(Actor *, int);
extern ActorModel *Gfx_AttachModel(Actor *, int);
extern void Actor_UpdateTransform(Actor *);
extern void Gfx_CalcModelBoneMatrices(Actor *);
extern void Gfx_DrawTexModel(Actor *, int);

/* overlay */
extern void Stg20_BuildMapGrid(Actor *);

extern u_char Stg20_DnaTypeIndexTbl[3][3];
extern u_char Stg20_DnaResultTbl[][3][8][8];
extern u_short Stg20_EngineHpTbl[];
extern u_short Stg20_BatteryEpTbl[];
extern Stg20Cell Stg20_CellTmp;
extern Stg20Cell Stg20_DirCellDelta[4];
extern Stg20Vec3 Stg20_MoveParams[];
extern const CVECTOR Stg20_JogBgWireColor;
extern const Halves Stg20_AreaNamePos;
extern int Gfx_ZeroVector[];

extern int Digi_GetType(int);
extern int Digi_GetDnaGroup(int);
extern int Tech_GetDescText(int);
extern void Digi_SortRoster(void);
extern void Anim_StepModelAnim(Actor *);
extern void Gfx_DrawWireModel(Actor *a0, int mode, CVECTOR *col);
extern void Text_OpenPacked(void *arg0, int arg1, u_int arg2, Halves arg3);
extern void Actor_InitTransform(Actor *, int *, int);
extern void Gfx_ResetModelBones(Actor *);

extern int Stg20_GetGridCell(Stg20Cell *c);
extern Stg20Cell *Stg20_GetActorCell(Actor *a);
extern Stg20Cell *Stg20_GetCellInDir(Actor *a, int dir);

/* Text work with records (Stg20_AreaSelectShowName). */
typedef struct {
    /* 0x00 */ int text;
    u_char _pad04[0x14];
} Stg20TextRec; /* size 0x18 */

typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int text;
    /* 0x08 */ int index;
    u_char _pad0C[0x04];
    /* 0x10 */ Stg20TextRec recs[1];
} Stg20PickWork;

/* Model draw work (Stg20_LabDigiModelDraw). */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int pos[3];
    u_char _pad10[0x04];
    /* 0x14 */ u_short rot;
    u_char _pad16[0x02];
    /* 0x18 */ int modelId;
    /* 0x1C */ int drawTex;
    /* 0x20 */ int drawWire;
    /* 0x24 */ CVECTOR wireColor;
    u_char _pad28[0x04];
    /* 0x2C */ int visible;
} Stg20DrawWork;

/* GsSetRefView2 block + coordinate at the head of a camera work (Stg20_CameraDraw). */

typedef struct {
    /* 0x00 */ GsRVIEW2 view;
    /* 0x20 */ Coord1F668 coord;
    /* 0x70 */ int proj;
    /* 0x74 */ int tx;
    /* 0x78 */ int ty;
    /* 0x7C */ int tz;
    u_char _pad80[0x04];
    /* 0x84 */ short rot[3];
    u_char _pad8A[0x02];
    /* 0x8C */ int timer;
    /* 0x90 */ int speed;
} Stg20CamWork;

extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void GsSetProjection(int);
extern int GsSetRefView2(GsRVIEW2 *);

/* Work of the cursor/marker task (Stg20_WalkerHalt). */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ short x;
    /* 0x06 */ short y;
    /* 0x08 */ short endX;
    /* 0x0A */ short endY;
    u_char _pad0C[0x0C];
    /* 0x18 */ int index;
    u_char _pad1C[0x40];
    /* 0x5C */ int wait;
    u_char _pad60[0x14];
    /* 0x74 */ int done;
} Stg20CursorWork;

/* Model work (Stg20_WalkerDraw). */
typedef struct {
    u_char _pad00[0x20];
    /* 0x20 */ int modelId;
    u_char _pad24[0x40];
    /* 0x64 */ int visible;
} Stg20Draw2Work;

/* 0xC-stride slot record at 0x48 of the roster menu work (Stg20_LabRosterFillSlots). */
typedef struct {
    /* 0x00 */ int used;
    /* 0x04 */ int enabled;
    /* 0x08 */ int slot;
} Stg20Slot;

typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ u_int timer;
    /* 0x08 */ int texts[16];
    /* 0x48 */ Stg20Slot slots[4];
} Stg20SlotWork;

typedef struct {
    /* 0x00 */ int menuAllowed;
    /* 0x04 */ int talkActive;
    /* 0x08 */ int result;
    /* 0x0C */ int labMode;
    /* 0x10 */ int excludeFirst;
    /* 0x14 */ int rosterTop;
    /* 0x18 */ int rosterCursor;
    /* 0x1C */ int pickedIndex;
    /* 0x20 */ int pickStep;
    /* 0x24 */ int infoMode;
    /* 0x28 */ int infoRosterIndex;
    /* 0x2C */ int evoTargetId;
    /* 0x30 */ int techRosterIndex;
    /* 0x34 */ int dnaParent0;
    /* 0x38 */ int dnaParent1;
    /* 0x3C */ int labIsDna;
    /* 0x40 */ int modelDigiId;
    /* 0x44 */ int modelNoGrow;
    /* 0x48 */ int modelSlide;
    /* 0x4C */ int dnaNewSlot;
    /* 0x50 */ int menuChoice;
    /* 0x54 */ int sellMode;
} Stg20MenuState;

/* 0x18-byte record of file 0xD28xxxx (Stg20_GetMapDest). */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int text;
    u_char _pad08[0x0B];
    /* 0x13 */ u_char relocated;
    u_char _pad14[0x04];
} Stg20FileRec; /* size 0x18 */

/* Five map cells with their countdown timers (Stg20_TickOccupantMarks). */
typedef struct {
    /* 0x00 */ Stg20Cell cell[5];
    /* 0x14 */ int timer[5];
} Stg20Marks;

extern const Halves Stg20_BitsLabelPos;
extern Stg20MenuState Stg20_MenuState;

/* Stg20_LabModeSelUpdate yes/no prompt */
typedef struct {
    /* 0x00 */ int sel;
    /* 0x04 */ int texts[2];
} Stg20YesNoWork;
extern const Halves Stg20_LabDigivolveTextPos;
extern const Halves Stg20_LabDnaTextPos;

/* Stg20_WalkerGetInput waypoint walker */
typedef struct {
    u_char _pad00[0x04];
    Stg20Cell path[5];
    int index;
    u_char _pad1C[0x08];
    int input;
    int held;
    u_char _pad2C[0x30];
    int wait;
    u_char _pad60[0x14];
    int done;
} Stg20WalkWork;
extern u_short Rand_Next();

extern void Mem_FillWordsNeg1(int *arg0, int arg1);
extern void Text_OpenById(void *a0, int a1, int a2, Halves a3);
extern int Actor_ProjectToScreen(Actor *a0);
extern void *Cd_GetFileOrNull(int arg0);
extern void Item_SortList(void);
extern void Text_Open(void *arg0, TextOpenArgs *arg1);
extern void Stg20_MarkGridOccupant(Stg20Cell *c, int set, int flag);

/* Map file 0x309xxxx header; offsets relocated by the file base on first use (Stg20_GetMapInfo). */
typedef struct {
    /* 0x00 */ int loaded;
    /* 0x04 */ int bgFileId;
    /* 0x08 */ int startRecs;
    /* 0x0C */ int exits;
    /* 0x10 */ u_char *bits;
    /* 0x14 */ short sndSlotContent;
    /* 0x16 */ short bgmId;
    /* 0x18 */ int stepSndBits;
    /* 0x1C */ int overlayParts;
    /* 0x20 */ int flagTableFile;
} Stg20MapFile;

/* City message task: text handle, message, name argument and choice state. */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int msgText;
    /* 0x08 */ u_char name[0x0E];
    u_char _pad16[0x02];
    /* 0x18 */ int msgPending;
    /* 0x1C */ int choice;
} Stg20MsgWinWork;

extern Stg20MapFile *Stg20_GetMapInfo(void);

/* Spawn record (Stg20_WalkerInit). */
typedef struct {
    /* 0x00 */ short id;
    /* 0x02 */ short facing;
    /* 0x04 */ Stg20Cell blk[6];
    /* 0x1C */ int flagEntry;
} Stg20Spawn;

typedef struct {
    /* 0x00 */ int facing;
    /* 0x04 */ Stg20Cell blk[6];
    /* 0x1C */ int flagEntry;
    u_char _pad20[0x44];
    /* 0x64 */ int visible;
} Stg20SpawnWork;

/* Work whose first word links to another actor (Stg20_ShadowUpdate). */
typedef struct {
    /* 0x00 */ Actor *target;
} Stg20LinkWork;

/* Work with a row index at 0x30 (Stg20_PartsUpgradeDraw). */
typedef struct {
    u_char _pad00[0x30];
    /* 0x30 */ int index;
} Stg20RowWork;

/* Map position as two words (Stg20_WalkerWarpToCell). */
typedef struct {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
} Stg20Pos2;

/* 0x20-byte record at 0x38 of the item list work (Stg20_UpgradeListRefresh). */
typedef struct {
    /* 0x00 */ u_char name[PART_TOTAL_STRING_LENGTH];
    /* 0x18 */ int price;
    /* 0x1C */ int item;
} Stg20ItemRec;

typedef struct {
    /* 0x00 */ int hdr[4];
    /* 0x10 */ int texts[6];
    /* 0x28 */ int descText;
    /* 0x2C */ int msgText;
    /* 0x30 */ int index;
    /* 0x34 */ int dirty;
    /* 0x38 */ Stg20ItemRec recs[6];
    /* 0xF8 */ int shownMsg;
    /* 0xFC */ int msg;
    /* 0x100 */ int msgArg;
} Stg20ItemWork;

/* 14-byte tech group at 0x70 of the tech menu work (Stg20_LabTechsGroup). */
typedef struct {
    /* 0x00 */ u_char list[13];
    /* 0x0D */ u_char count;
} Stg20TechGroup;

typedef struct {
    /* 0x00 */ int texts[19];
    /* 0x4C */ int col;
    /* 0x50 */ int cursor[4];
    /* 0x60 */ int top[4];
    /* 0x70 */ Stg20TechGroup groups[4];
    /* 0xA8 */ int tech;
} Stg20TechWork;

/* Work of the stage loader task (Stg20_StaticBgUpdate). */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ int ids[10];
    /* 0x2C */ int field_2C;
    /* 0x30 */ int geomY;
    /* 0x34 */ int settleFrames;
} Stg20LoadWork;

/* Item list work (Stg20_PartsListRefresh). */
typedef struct {
    /* 0x00 */ int hdr[7];
    /* 0x1C */ int descText;
    /* 0x20 */ int texts[10];
    /* 0x48 */ int bodyType;
    /* 0x4C */ int cannonCount;
    /* 0x50 */ int frameMode;
    /* 0x54 */ int hideMask0;
    /* 0x58 */ int hideMask1;
    /* 0x5C */ int dirty;
    /* 0x60 */ short inv[0x43];
    u_char _padE6[0x02];
    /* 0xE8 */ int count;
    /* 0xEC */ short items[0x43];
    /* 0x172 */ u_char colors[0x43];
    u_char _pad1B5[0x03];
    /* 0x1B8 */ int listShown;
    /* 0x1BC */ int cursorShown;
    /* 0x1C0 */ int cursor;
    /* 0x1C4 */ int top;
} Stg20ItemListWork;

extern Halves Stg20_BeetlePartsTextPos[];
extern int Item_GetNameText(int);
extern void Stg20_OpenMsgOrDesc(void *t, int id, Halves pos, int arg);
extern Stg20Pos2 Stg20_ShakeOffsets[4];
extern const Halves Stg20_ShopMenuBuyPos;
extern const Halves Stg20_ShopMenuSellPos;
extern PadState Pad_State[];
extern int Digi_GetExpToNextLevel(int, int, int);
extern void Snd_PlayById(int, int);

extern Stg20Cell Stg20_LabPairNamePos[2];
extern SysState Sys_State;
extern int Tech_GetType(int);
extern void SetGeomOffset(int, int);
extern void Gfx_FadeOutToBlack(int);
extern void Stg20_OpenText(void *t, int text, int id, Stg20Cell *pos, int color);
extern Halves Stg20_LabCaptionPos[3];
extern Halves Stg20_UpgradeTextPos[];
extern int Item_GetPrice(int);
extern int Flag_Test(int);
extern void Flag_Set(int, int);
extern int Math_CycleRange(int, int, int, int);
extern int Item_GetDescText(int);
extern u_char *Digi_GetDefaultName(int);

/* part 36 salvage */
typedef struct {
    /* 0x00 */ short items[50];
    /* 0x64 */ u_char names[50][SHOP_TOTAL_STRING_LENGTH];
} Stg20ShopList;
typedef struct {
    /* 0x00 */ int hdr[4];
    /* 0x10 */ int descText;
    /* 0x14 */ int text14;
    /* 0x18 */ int text18;
    /* 0x1C */ int texts[8];
    /* 0x3C */ int dirty;
    /* 0x40 */ int cursor;
    /* 0x44 */ int page;
    /* 0x48 */ int count;
    /* 0x4C */ int pages;
    /* 0x50 */ u_char field_50;
    /* 0x51 */ u_char field_51;
    u_char _pad52[0x06];
    /* 0x58 */ int ownedCount;
    /* 0x5C */ int msgId;
    /* 0x60 */ int promptId;
} Stg20ShopListWork;
extern Stg20ShopList Stg20_ShopItems;
extern void Stg20_FormatPrice(u_char *out, int v);
extern void Stg20_MsgWinShowSysMsg(int id);
extern void Stg20_LabDigivolve(Actor *a);
extern void Stg20_LabDnaDigivolve(Actor *a);
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ Actor *menu;
    /* 0x08 */ int timer;
    /* 0x0C */ int busy;
} Stg20CtrlWork;
extern int Stg20_ByteListHas(u_char *s, int c);
extern int Stg20_IsPartInstalled(int id);
extern u_char Stg20_PartsAnyBody[];
extern u_char Stg20_ShooterGunAmmo[];
extern u_char Stg20_ZCannonAmmo[];
extern u_char Stg20_PartsAdmantOnly[];
extern u_char Stg20_PartsSteelOnly[];
extern u_char Stg20_PartsNotAdmant[];
extern u_char Stg20_PartsTitanOnly[];
extern u_char Stg20_PartsNotSteel[];
extern u_char Stg20_MissileGunAmmo[];
extern u_char Stg20_RCannonAmmo[];
extern int Cd_GetFileLba(int arg0);
extern int CdControl(int, void *, void *);
extern int CdControlB(int, u_char *, u_char *);
extern u_char *CdIntToPos(int, CdlLOC *);
extern int CdPosToInt(void *);
extern int CdSync(int, u_char *);
extern int CdLastCom(void);
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ u_char channel;
    u_char _pad05[0x03];
    /* 0x08 */ int len;
    /* 0x0C */ int start;
    /* 0x10 */ int end;
} Stg20XaWork;
typedef struct {
    /* 0x00 */ u_char x;
    /* 0x01 */ u_char y;
    /* 0x02 */ u_char mode;
    /* 0x03 */ u_char arg;
} Stg20Exit;
typedef struct {
    /* 0x00 */ int mode;
    /* 0x04 */ int arg;
} Stg20ExitWork;
typedef struct {
    /* 0x00 */ int scroll;
    u_char _pad04[0x08];
    /* 0x0C */ int on;
    /* 0x10 */ int level;
} Stg20ScrollWork;
typedef struct {
    u_char _pad00[0x40];
    /* 0x40 */ int row;
    /* 0x44 */ int page;
    u_char _pad48[0x04];
    /* 0x4C */ int pages;
    u_char _pad50[0x08];
    /* 0x58 */ int ownedCount;
} Stg20ShopWork;
extern Halves Stg20_LabRosterTextPos[4][4];
extern int Digi_GetEvoLvl(int);

extern int Stg20_CellDistWeighted(Stg20Cell *c, int x, int y, int flag);

/* 0x18-byte pick record (Stg20_AreaSelectFindDir). */
typedef struct {
    /* 0x00 */ short id;
    /* 0x02 */ short flag;
    /* 0x04 */ int text;
    /* 0x08 */ int fileId;
    /* 0x0C */ int altFileId;
    /* 0x10 */ short mode;
    /* 0x12 */ u_char arg;
    u_char _pad13[0x01];
    /* 0x14 */ Stg20Cell cell;
} Stg20PickRec; /* size 0x18 */

typedef struct {
    /* 0x00 */ int redraw;
    /* 0x04 */ int text;
    /* 0x08 */ int index;
    /* 0x0C */ Stg20PickRec recs[1];
} Stg20NavWork;

extern GfxTexSlot *Gfx_FindOrLoadTexSlot(int);
extern CVECTOR Gfx_NeutralRgb;

extern int Stg20_LabRosterPanelIds[4];

extern Stg20Cell Stg20_LabTechsPositions[14];
extern int Stg20_LabTechsColHideMasks[4];
extern int Stg20_LabTechsArrowBlinkMasks[4];
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern int Math_PingPongRange(int v, int div, int lo, int hi);

extern int Stg20_BodyDiagramParts[2][3];
extern void Stg20_CalcBeetleHideMasks(Actor *a);

extern int Stg20_UpgradeSlots[6];
extern int Stg20_CanUpgradePart(int item);

extern int Stg20_AreaIconHideMasks[];
extern int Stg20_AreaScreenPartsIds[];

extern Halves Stg20_ShopListTextPos[6];
extern int Stg20_CountOwnedItem(int id);

/* 0xBE-byte new-game block copied over Save_GameState.hp .. beetleName (Stg20_ApplyStartPreset). */
typedef struct {
    /* 0x00 */ u_short data[0x5F];
} Stg20StartBlock;

extern Stg20StartBlock Stg20_StartPreset0;
extern Stg20StartBlock Stg20_StartPreset1;
extern u_char Stg20_PresetDigiNames[3][8];
extern void Digi_InitFromTable(int, int, DigiRosterEntry *);

extern int Item_GetCategory(int id);
extern int Item_GetBodyMask(int id);
extern void Stg20_InsertDescS16(short *list, int n, int v);

extern int Digi_GetModelFile(int id);
extern int Digi_GetAnimFile(int arg0, int arg1);
extern void Cd_QueueFile(int);
extern int Cd_GetFileState(int arg0);

/* Warp point: map cell, next game mode and field_24 value (Stg20_WarpPadUpdate). */
typedef struct {
    /* 0x00 */ Stg20Cell cell;
    /* 0x04 */ int nextMode;
    /* 0x08 */ int modeArg;
} Stg20Warp; /* size 0xC */

/* Task 7 creation args (Stg20_WarpPadUpdate). */
typedef struct {
    /* 0x00 */ int modelFileId;
    /* 0x04 */ int animFileId;
    /* 0x08 */ int x;
    /* 0x0C */ int y;
    /* 0x10 */ int z;
    /* 0x14 */ int rotY;
    /* 0x18 */ int duration;
} Stg20WarpFx;

extern Stg20Warp Stg20_WarpPads[];
extern void Stg20_WalkerHalt(Actor *a);

extern Stg20FileRec *Stg20_GetMapDest(int i);

extern int Item_GetBagCapacity(void);
extern int Stg20_OwnsDigi(int id);

extern void GsInitCoordinate2(Coord1F668 *, Coord1F668 *);
extern void Gfx_FadeOutToWhite(int);
extern void Gfx_FadeInFromWhite(int);

extern void Digi_AddNew(int);

extern int Tech_GetNameText(int);
extern const Halves Stg20_BeetleMenuPartsPos;
extern const Halves Stg20_BeetleMenuUpgradePos;
extern void Item_RemoveFromBag(int i);

/* Digimon info page work: 13 texts and the roster entry shown (Stg20_LabInfoUpdate). */
typedef struct {
    /* 0x00 */ int texts[13];
    u_char _pad34[0x28];
    /* 0x5C */ DigiRosterEntry *digi;
} Stg20InfoWork;

extern Stg20Cell Stg20_LabInfoTextPos[13];
extern u_char Stg20_DigivolveRuleTbl[4][4];
extern int Digi_GetElement(int);
extern int Digi_GetEvolutionTarget(int id, int val);

extern void Snd_StopById(int);
extern u_char Digi_GetLearnedTech(int);

extern void Gpu_AllocPacketBufs(int a0);
extern void Sys_SetFrameRate30(void);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Gfx_FadeSetBlack(void);
extern void Gfx_InitLights(void);
extern void Flag_SetTableFile(int arg0);
extern int Flag_FirstPassingEntry(void); /* main defines it void; its tail call leaves Flag_NextPassingEntry's result in v0 */
extern Blk12 *Flag_GetEntryPosList(int id);
extern short Flag_GetEntryDigiId(int id);
extern short Flag_GetEntryDir(int id);
extern int Flag_NextPassingEntry(void);
extern void Snd_UnloadSlot(int idx);
extern void Snd_SetSlotContent(int idx, int v);
extern void Mem_Zero(void *a0, int a1);
extern int Snd_AnySlotLoading(void);
extern int Menu_TopMenuResult;

/* Work of the stage main task (Stg20_StageMain). */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int bgmOn;
    /* 0x08 */ int _pad8;
    /* 0x0C */ int areaSelect;
} Stg20MainWork;

/* 4-byte start position record at Stg20MapFile.field_8 (Stg20_StageMain). */
typedef struct {
    /* 0x00 */ u_char x;
    /* 0x01 */ u_char y;
    /* 0x02 */ u_short dir;
} Stg20Start;

/* Byte pair of the 0xC-byte NPC block (Stg20_StageMain). */
typedef struct {
    /* 0x00 */ u_char x;
    /* 0x01 */ u_char y;
} Stg20BytePair;

extern void Stg20_SnapToCell(Actor *a, int doX, int doZ);
extern void Stg20_SetMoveParams(Actor *a, int i);
extern int Stg20_IsOnCellCenter(Actor *a);
extern int Stg20_IsCellBlocked(Actor *a, int dir);
extern void Stg20_AddOccupantMark(Actor *a, Stg20Marks *m, int dir, int timer);
extern void Stg20_TickOccupantMarks(Actor *a, Stg20Marks *m);
extern void Stg20_WalkerSetAnim(Actor *a, int anim);
extern void Stg20_WalkerGetInput(Actor *a);
extern int Stg20_InputToDir(Actor *a);
extern void Stg20_WalkerFaceDir(Actor *a, int i);

extern int Flag_SelectBranch(int arg0);
extern void Text_OpenMsgClearChoice(void *arg0, int arg1);
extern int Text_IsFinished(int id);
extern int Flag_GetTableBase(void);
extern void Actor_StopAxisMotion(Actor *arg0, int arg1);
extern int Actor_ApplyAxisMotion(Actor *a0, int i);

/* Work of the map walker/NPC model task (Stg20_WalkerUpdate). */
typedef struct {
    /* 0x00 */ int facing;
    /* 0x04 */ Stg20Cell blk[6];
    /* 0x1C */ int flagEntry;
    /* 0x20 */ int modelId;
    /* 0x24 */ int input;
    /* 0x28 */ int held;
    /* 0x2C */ int anim;
    /* 0x30 */ int dir;
    /* 0x34 */ Stg20Marks marks;
    /* 0x5C */ int wait;
    /* 0x60 */ int counter;
    /* 0x64 */ int visible;
    /* 0x68 */ Actor *target;
    /* 0x6C */ int text;
    /* 0x70 */ int timer;
} Stg20NpcWork;

extern int Stg20_PartsPageCategory[10];
extern int Stg20_PartsPageSlot[10];

extern int Tech_GetEvoLvl(int id);
extern int Tech_GetPower(int id);

extern void Stg20_MsgWinShowDigiMsg(int text, int digi);

extern void Stg20_LabTechsSetText(Actor *a);

/* Task descriptors (Stg20_TaskDescs rows). */
extern TaskDesc Stg20_MapBgDesc;
extern TaskDesc Stg20_StaticBgDesc;
extern TaskDesc Stg20_DigiLabDesc;
extern TaskDesc Stg20_ItemShopDesc;
extern TaskDesc Stg20_BeetleShopDesc;
extern TaskDesc Stg20_StageMainDesc;
extern TaskDesc Stg20_AreaSelectDesc;
extern TaskDesc Stg20_LabModeSelDesc;
extern TaskDesc Stg20_LabRosterDesc;
extern TaskDesc Stg20_MsgWinDesc;
extern TaskDesc Stg20_LabCaptionDesc;
extern TaskDesc Stg20_LabInfoDesc;
extern TaskDesc Stg20_LabTechsDesc;
extern TaskDesc Stg20_LabPairDesc;
extern TaskDesc Stg20_ShadowDesc;
extern TaskDesc Stg20_LabJogBgDesc;
extern TaskDesc Stg20_LabDigiModelDesc;
extern TaskDesc Stg20_MapExitDesc;
extern TaskDesc Stg20_WalkerDesc;
extern TaskDesc Stg20_XaStreamDesc;
extern TaskDesc Stg20_ShopBgDesc;
extern TaskDesc Stg20_ShopBitsDesc;
extern TaskDesc Stg20_ItemShopMenuDesc;
extern TaskDesc Stg20_BeetleShopMenuDesc;
extern TaskDesc Stg20_ShopListDesc;
extern TaskDesc Stg20_BeetlePartsDesc;
extern TaskDesc Stg20_PartsUpgradeDesc;
extern TaskDesc Stg20_WarpPadDesc;
extern TaskDesc Stg20_CameraDesc;
extern TaskDesc *Stg20_TaskDescs[];

#endif
