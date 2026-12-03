#ifndef STAG4000_H
#define STAG4000_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* Root-task work; fields not accessed by current code remain unknown. */
typedef struct {
    int nextGameMode;
    u_char _pad04[4];
    int musicStarted;
    u_char _pad0C[8];
} Stg40RootWork; /* size 0x14 */

/* STAG4000 (Ovl_FileIds id 1, gameMode 0x2xx). */

/* Output pair written by Stg40_PickRandomPoint. */
typedef struct {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
} Stg40CellPos;

/* 4-byte record of Stg40DungLayout.field_8 (Stg40_SpawnChests): cell x, y, four 1-based picks into Stg40DungFloor.field_34. */
typedef struct {
    /* 0x0 */ u_int x : 8;           /* 0xFF terminates the list */
    u_int y : 8;
    u_int pick0 : 4;
    u_int pick1 : 4;
    u_int pick2 : 4;
    u_int pick3 : 4;
} Stg40Drop;

/* Element of Stg40DungFloor.field_34 (stride 4). */
typedef struct {
    /* 0x0 */ u_char itemId;
    /* 0x1 */ u_char trapLevel;
    u_char _pad2[0x02];
} Stg40ChestDef;

/* 8-byte spawn record (Stg40_SpawnFixedHazards): cell x, y, then four (kind, offset) nibble pairs. */
typedef struct {
    /* 0x0 */ u_int x : 8;           /* 0xFF terminates the list */
    u_int y : 8;
    u_int kind0 : 4;
    u_int val0 : 4;
    u_int kind1 : 4;
    u_int val1 : 4;
    /* 0x4 */ u_int kind2 : 4;
    u_int val2 : 4;
    u_int kind3 : 4;
    u_int val3 : 4;
    u_int _rest : 16;
} Stg40Spawn;

/* Element picked from Stg40DungFloor.field_8 into Stg40B60.field_14 (Stg40_PickSpawnPoints). */
typedef struct {
    /* 0x00 */ u_int *cellBits;      /* 4-bit cell codes, 8 per word (Stg40_ReadFloorBits) */
    /* 0x04 */ Stg40CellPoint *spawnPoints;  /* 0xFF-terminated, passed to Stg40_PickRandomPoint */
    /* 0x08 */ Stg40Drop *chests;  /* 0xFF-terminated (Stg40_SpawnChests) */
    /* 0x0C */ Stg40Spawn *hazards; /* 0xFF-terminated (Stg40_SpawnFixedHazards) */
    /* 0x10 */ Stg40Drop *enemyParties; /* 0xFF-terminated (Stg40_SpawnEnemyParties) */
} Stg40DungLayout;

/* Stg40Ent48.field_10 viewed as the info block Stg40_EnemyInfoDraw draws. */
typedef struct {
    /* 0x00 */ short setId;
    /* 0x02 */ u_char useDungeonBgm;
    /* 0x03 */ u_char likedGift;
    /* 0x04 */ u_char cellCode;
    /* 0x05 */ u_char pathMode;
    /* 0x06 */ u_char idleTicks;
    /* 0x07 */ u_char stepsPerBurst;
    /* 0x08 */ u_char idleCount;
    /* 0x09 */ u_char stepCount;
    /* 0x0A */ u_char giftsTaken;
    /* 0x0B */ u_char digiCount;          /* count of used levels entries */
    /* 0x0C */ short giftPoints;
    /* 0x0E */ u_short pointsPerLevel;
    /* 0x10 */ short digiIds[3];     /* digimon ids (Stg40_EnemyInfoUpdate) */
    /* 0x16 */ short levels[3];
} Stg40EnemyParty;

/* Stg40DungLayout / Stg40DungFloor as file offsets before Stg40_RelocDungFile relocates them. */
typedef struct {
    /* 0x00 */ u_int offsets[5];
} Stg40DungLayoutRel;

typedef struct {
    /* 0x00 */ u_int name;
    u_char _pad04[0x04];
    /* 0x08 */ u_int layouts[8];
} Stg40DungFloorRel;

/* Element of Stg40DungFloor.field_54 (Stg40_SpawnRandomHazards): four random value nibbles, four random count nibbles. */
typedef struct {
    /* 0x0 */ u_int val0 : 4;
    u_int val1 : 4;
    u_int val2 : 4;
    u_int val3 : 4;
    u_int _rest0 : 16;
    /* 0x4 */ u_int cnt0 : 4;
    u_int cnt1 : 4;
    u_int cnt2 : 4;
    u_int cnt3 : 4;
    u_int _rest1 : 16;
} Stg40MapGen;

/* Five ids copied from Stg40_RandomHazardKinds (Stg40_SpawnRandomHazards). */
typedef struct {
    int id[5];
} Stg40Ids5;

/* Map header behind Stg40B60.field_10 (Stg40_ApplyFloorLayout). */
typedef struct {
    /* 0x00 */ u_char *name;       /* 0xFF-terminated byte list */
    /* 0x04 */ int eventTable;       /* flag script (Stg40_LoadEventTiles) */
    /* 0x08 */ Stg40DungLayout *layouts[8];
    /* 0x28 */ u_short wallStyle;
    u_char _pad2A[0x02];
    /* 0x2C */ short paletteIdx;      /* index into Stg40_SpecialFloorValues */
    /* 0x2E */ u_char hazardLevel;
    /* 0x2F */ u_char enemySets[5];     /* 1-based ids picked by Stg40_SpawnEnemyParties */
    /* 0x34 */ Stg40ChestDef chests[8];
    /* 0x54 */ Stg40MapGen hazardGroups[5];
} Stg40DungFloor;

/* Element of the grid behind DungState.field_E58 (field_E54 dims; Stg40_GetCellFlags). */
typedef struct {
    /* 0x00 */ u_short flags;
    /* 0x02 */ u_char roomId;
    /* 0x03 */ u_char wallBits;
} Stg40Cell;

/* Work of the task behind Stg40_ItemMenuTask (init Stg40_ItemMenuInit). */
typedef struct {
    /* 0x00 */ int rowTexts[6];     /* text handles of the list rows */
    /* 0x18 */ int descText;       /* text handle of the description */
    /* 0x1C */ int scale;       /* scale; 0 = hidden (Stg40_ItemMenuDraw) */
    /* 0x20 */ int hasDesc;
    /* 0x24 */ int refresh;
    /* 0x28 */ int rowTextIds[6];    /* row text ids (filled through Stg40_ItemMenuGetTextIds) */
    /* 0x40 */ int descTextId;       /* description text id */
    /* 0x44 */ u_char rowCount;
    /* 0x45 */ u_char arrowFlags;
    /* 0x46 */ u_char cursorRow;
} Stg40ItemMenuWork;

/* Init args of Stg40_LinkedModelInit. */
typedef struct {
    /* 0x00 */ Actor *parent;
    /* 0x04 */ u_short tableIndex;
} Stg40LinkedModelArg;

/* Element of Stg40_LinkedModelTable (Stg40_LinkedModelUpdate): model id and an animation flag. */
typedef struct {
    /* 0x0 */ short digiId;
    /* 0x2 */ short field_2;
} Stg40LinkedModelDef;

/* Work of the task initialised by Stg40_LinkedModelInit. */
typedef struct {
    /* 0x00 */ int digiId;        /* model id */
    /* 0x04 */ int pos[3];     /* position (Actor_InitTransform) */
    /* 0x10 */ int rotY;       /* rotation, read as u_short */
    /* 0x14 */ int modelFile;       /* model file */
    /* 0x18 */ int animFile;       /* anim file */
    u_char _pad1C[0x04];
    /* 0x20 */ Actor *parent;
    /* 0x24 */ u_short tableIndex;       /* index into Stg40_LinkedModelTable */
    u_char _pad26[0x02];
    /* 0x28 */ int offsetY;
} Stg40LinkedModelWork;

/* Actor.work of the objects driven by Stg40_ObjStartFlash / Stg40_ObjSetAnim. */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int posX;
    /* 0x08 */ int posY;
    /* 0x0C */ int posZ;
    /* 0x10 */ int rotY;
    /* 0x14 */ int modelFile;       /* model file */
    /* 0x18 */ int animFile;       /* anim file */
    u_char _pad1C[0x04];
    /* 0x20 */ short field_20;
    /* 0x22 */ u_char field_22;
    /* 0x23 */ u_char field_23;
    /* 0x24 */ u_char field_24;
    u_char _pad25[0x01];
    /* 0x26 */ u_char flashKind;
    /* 0x27 */ u_char flashFrame;
    /* 0x28 */ u_char requeueTimer;
    u_char _pad29[0x03];
    /* 0x2C */ Stg40Ent48 *ent;
    /* 0x30 */ short pendingAnim;
    /* 0x32 */ short curAnim;
    /* 0x34 */ short drawn;
    /* 0x36 */ short pendingLinkedModel;       /* pending child task arg, -1 = none (Stg40_ObjUpdate) */
    /* 0x38 */ short linkedModel;       /* last child task arg */
} Stg40ActWork;

/* Automap task work: 16x2 CLUT, 4bpp pixel rows and upload/draw state. */
typedef struct {
    /* 0x000 */ u_short palette[32];
    /* 0x040 */ u_short pixels[50 * 18];
    /* 0x748 */ RECT clut;
    /* 0x750 */ RECT rect;
    /* 0x758 */ GfxTexSlot *slot;
    /* 0x75C */ int clutTimer;
    /* 0x760 */ short texDirty;
    /* 0x762 */ short modeFade[2];
    /* 0x766 */ short cols;
    /* 0x768 */ short rows;
    /* 0x76A */ short field_76A;
    /* 0x76C */ short lastPlayerX;     /* last drawn player cell x (Stg40_AutomapRevealAround) */
    /* 0x76E */ short lastPlayerY;     /* last drawn player cell y */
    u_char _reserved770[0x400];
} Stg40AutomapWork;

/* Element of Stg40B60.field_144 (stride 8, 5 entries; Stg40_CheckEventTile). */
typedef struct {
    union {
        /* 0x0 */ int tileXY;
        /* 0x0 */ S16Pair pair;
    } u0;
    /* 0x4 */ int entry;
} Stg40EventTile;

typedef struct {
    /* 0x000 */ int roomCount;
    /* 0x004 */ Stg40Ent48 *playerEnt;
    /* 0x008 */ Actor *playerActor;
    /* 0x00C */ int *floorTable;      /* Cd_GetFileOrNull table (Stg40_LoadDungFile) */
    /* 0x010 */ int floorMap;      /* Stg40DungFloor * (Stg40_ApplyFloorLayout) */
    /* 0x014 */ Stg40DungLayout *layout;
    /* 0x018 */ short floorCount;      /* count of non-zero floorTable words */
    u_char _pad01A[0x02];
    /* 0x01C */ int dungFileId;
    /* 0x020 */ Stg40CellPos startPos;
    /* 0x024 */ Stg40CellPos gatePos;
    /* 0x028 */ Stg40CellPos exitPos;
    /* 0x02C */ int viewX;
    /* 0x030 */ int viewY;
    /* 0x034 */ int msgAnim;
    /* 0x038 */ int msgNextState;
    /* 0x03C */ Actor *targetActor;
    /* 0x040 */ Stg40Ent48 *targetEnt;
    /* 0x044 */ int msgId;
    /* 0x048 */ int msgArg0;
    /* 0x04C */ int msgArg1;
    /* 0x050 */ int trapDisarmRank;
    /* 0x054 */ int trapEffect;      /* Stg40_RollTrapEffect result (Stg40_PlayerTriggerTrap) */
    /* 0x058 */ int damage;
    u_char _pad05C[0x04];
    /* 0x060 */ u_char statusCodes[8];    /* stack indexed by statusCount (Stg40_PlayerShowStatusMsgs) */
    /* 0x068 */ short statusCount;
    /* 0x06A */ u_char lostDigiName[0x0E];
    /* 0x078 */ int brokenPartText;
    u_char _pad07C[0x02];
    /* 0x07E */ short automapMode;
    /* 0x080 */ Stg40Ent48 *enemyList[10]; /* matching entries (Stg40_PlayerCheckEnemyInfo) */
    /* 0x0A8 */ int enemyCount;      /* count of enemyList */
    /* 0x0AC */ int enemyIndex;      /* index into enemyList */
    /* 0x0B0 */ u_char itemIds[0x30]; /* item ids listed by Stg40_ItemMenuRefresh */
    /* 0x0E0 */ u_char selItem;       /* item id counted by Stg40_PlayerShootObstacle */
    /* 0x0E1 */ u_char itemCount;
    /* 0x0E2 */ u_char cursor;       /* cursor, 0..itemCount-1 (Stg40_ItemMenuMoveCursor) */
    /* 0x0E3 */ u_char scrollTop;       /* first visible row (Stg40_ItemMenuRefresh) */
    /* 0x0E4 */ u_char giftMenu;
    u_char _pad0E5[0x03];
    /* 0x0E8 */ int shotAngle;      /* heading to the target (Stg40_PlayerShootGift) */
    /* 0x0EC */ int shotStepX;      /* step x */
    /* 0x0F0 */ int shotStepY;      /* step y */
    /* 0x0F4 */ int shotX;      /* position x << 14 */
    /* 0x0F8 */ int shotY;
    /* 0x0FC */ int shotTargetX;      /* target x << 14 */
    /* 0x100 */ int shotTargetY;
    u_char _pad104[0x04];
    /* 0x108 */ Stg40Loc shotLoc;
    /* 0x128 */ short partyIdx[12]; /* roster indices picked by Stg40_ListPartyDigi */
    /* 0x140 */ short partyCount;
    u_char _pad142[0x02];
    /* 0x144 */ Stg40EventTile eventTiles[5];
    /* 0x16C */ u_int eventTileCount;
    /* 0x170 */ int eventEntry;
    /* 0x174 */ int eventText;     /* text handle (Stg40_PlayerRunEvent) */
    /* 0x178 */ int cmdDigiId;
    /* 0x17C */ S16Pair cmdArgs;  /* target cell (Stg40_AiPathToTarget) */
    /* 0x180 */ short cmdBusy;
    u_char _pad182[0x02];
    /* 0x184 */ Actor *cmdActor;
    /* 0x188 */ int hazardMask;     /* spawned object mask (Stg40_SpawnHazard) */
    /* 0x18C */ short hazardTypeCount;     /* spawned object count, max 12 */
} Stg40B60;

/* Argument of Stg40_ListUsableItems: an event id, up to 4 item-category keys (-1 = unused), a result base. */
typedef struct {
    /* 0x0 */ short partSlot;
    /* 0x2 */ short itemCategories[4];
    u_char _padA[0x02];
    /* 0xC */ int msgBase;
} Stg40ItemReq;

/* 0x20-byte block copied by Stg40_CamStartMove. */
typedef struct {
    int words[8];
} Stg40Blk20;

/* Command record walked by Stg40_CamNextCommand (stride 0x2C). */
typedef struct {
    /* 0x00 */ int frames;
    /* 0x04 */ int rotYEnd;
    /* 0x08 */ int rotYDelta;
    /* 0x0C */ Stg40Blk20 goal;
} Stg40CamCmd;

/* Work of the task initialised by Stg40_CameraInit (Stg40_CameraTask). */
typedef struct {
    /* 0x00 */ Block1C view;    /* view: words 0..5 = vp/vr, word 6 = projection */
    /* 0x1C */ Coord1F668 coord;
    /* 0x6C */ int originX;
    /* 0x70 */ int originY;
    /* 0x74 */ int originZ;
    u_char _pad78[0x04];
    /* 0x7C */ short rot[4];     /* rotation (RotMatrixYXZ) */
    /* 0x84 */ int dirty;
    /* 0x88 */ Stg40Blk20 moveGoal;
    /* 0xA8 */ int moveFrames;
    /* 0xAC */ int rotYEnd;
    /* 0xB0 */ int rotYDelta;
    /* 0xB4 */ Stg40CamCmd *scriptPos;
    /* 0xB8 */ int scriptLeft;
    /* 0xBC */ Stg40CamCmd script[1]; /* filled by Stg40_CamLoadScript up to a zero view record; count unknown */
} Stg40CameraWork;

/* Three words at Cd_GetFileEntry(0xE200002): ambient r, g, b (Stg40_InitDisplay). */
typedef struct {
    /* 0x0 */ int r;
    /* 0x4 */ int g;
    /* 0x8 */ int b;
} Stg40Rgb;

/* Element of Stg40FloorWork.field_F20 (stride 0xC; Stg40_DrawFloorTiles / Stg40_DrawTileTop). */
typedef struct {
    /* 0x0 */ u_short flags;         /* 0 = untextured floor */
    /* 0x2 */ u_char wallBits;
    /* 0x3 */ u_char primIdx;          /* template index (low 7 bits) into Stg40_FloorPrimIdx */
    /* 0x4 */ int texOtz;
    /* 0x8 */ int otz;         /* ordering table index of the flat quad */
} Stg40Tile;

/* One projected corner (Stg40_DrawTileTop): screen x/y and a visibility weight. */
typedef struct {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
    /* 0x4 */ int otz;
    u_char _pad8[0x02];
    /* 0xA */ short flag;
} Stg40VSet;

/* Grid vertex of Stg40FloorWork.field_0 (stride 0x20): set 0 textured, set 1 flat. */
typedef struct {
    /* 0x00 */ Stg40VSet s[2];
    /* 0x18 */ int otzRight;
    /* 0x1C */ int otzDown;
} Stg40Vtx;

/* GPU packet tag word; byte 3 is the packet length. */
typedef union {
    u_int word;
    struct {
        u_char addr[3];
        u_char len;
    } b;
    struct {
        u_int addr : 24;
        u_int len : 8;
    } f;
} Stg40Tag;

/* POLY_FT4-shaped packet (0x28), copied whole from Stg40FloorWork.field_143C. */
typedef struct {
    /* 0x00 */ Stg40Tag tag;
    /* 0x04 */ u_char r0, g0, b0, code;
    /* 0x08 */ short x0, y0;
    /* 0x0C */ u_char u0, v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ short x1, y1;
    /* 0x14 */ u_char u1, v1;
    /* 0x16 */ u_short tpage;
    /* 0x18 */ short x2, y2;
    /* 0x1C */ u_char u2, v2;
    u_short _pad1E;
    /* 0x20 */ short x3, y3;
    /* 0x24 */ u_char u3, v3;
    u_short _pad26;
} Stg40FT4;

/* POLY_F4-shaped packet (0x18). */
typedef struct {
    /* 0x00 */ Stg40Tag tag;
    /* 0x04 */ u_char r0, g0, b0, code;
    /* 0x08 */ short x0, y0;
    /* 0x0C */ short x1, y1;
    /* 0x10 */ short x2, y2;
    /* 0x14 */ short x3, y3;
} Stg40F4;

/* 8-byte sprite record of a texture's table (Cd_GetFileEntry(id + 1)); u 0xFF ends it (Stg40_FloorInit). */
typedef struct {
    /* 0x0 */ u_char u;
    /* 0x1 */ u_char v;
    /* 0x2 */ u_char w;                /* width / 4 */
    /* 0x3 */ u_char h;
    /* 0x4 */ u_char cx;               /* clut x * 4 */
    /* 0x5 */ u_char cy;
    u_char _pad6[0x02];
} Stg40TexRec;

/* Actor.work of the task driven by Stg40_FloorDraw. */
typedef struct {
    /* 0x0000 */ Stg40Vtx verts[11][11];
    /* 0x0F20 */ Stg40Tile tiles[10][10];
    /* 0x13D0 */ short gridCols;   /* columns built by Stg40_ProjectGrid */
    /* 0x13D2 */ short gridRows;   /* rows */
    /* 0x13D4 */ GfxTexSlot *texSlots[8]; /* texture slots (Stg40_FloorInit) */
    /* 0x13F4 */ Stg40TexRec *texRecs[8]; /* sprite tables of those textures */
    /* 0x1414 */ int texCount;   /* count of the three arrays above */
    /* 0x1418 */ int texIds[8]; /* texture ids, -1 terminated */
    /* 0x1438 */ int primCount;   /* count of prims */
    /* 0x143C */ Stg40FT4 prims[66]; /* floor/wall/shadow templates; [26] is semi-transparent */
    u_char _pad1E8C[4];
    /* 0x1E90 */ int scrollGoalX;
    /* 0x1E94 */ int scrollGoalY;
    /* 0x1E98 */ int scrollStartX;
    /* 0x1E9C */ int scrollStartY;
    /* 0x1EA0 */ int scrollFrames;
} Stg40FloorWork;

/* main exe */
extern DungState *Dung_StatePtr;

/* 13-byte const table copied to a stack local (Stg40_BeginTransition). */
typedef struct { u_char b[13]; } Blk13;
extern const Blk13 Stg40_FloorElementByCell;
extern GameState *Save_GameStatePtr;
extern int Cd_PreloadIds[];
extern int Cd_PreloadCount;
extern void Gfx_ReleaseTexSlot(GfxTexSlot *arg0);
extern void Mem_Free(void *arg0);
extern void Text_Close(int *);
extern int Text_IsFinished(int id);
extern int Text_WaitYesNo(int arg0);
extern u_short Rand_Next(void);
extern int Beetle_GetPart(int i);
extern int Item_GetLevel(int item); /* main defines it (void); the overlay passes an item id */
extern void Gfx_SetPartsNumber(GfxPart *, int, int, int);
extern void Gfx_SetPartsScale(GfxPart *, int, int);
extern void Gfx_DrawParts(void *parts);
extern int GsSetFlatLight(int, Blk16 *);
extern void GsSetAmbient(int, int, int);
extern void GsSetLightMode(int);

extern void Cd_QueueFile(int);
extern void Sys_SetFrameRate30(void);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Gpu_AllocPacketBufs(int a0);
extern void Text_Open(void *, TextOpenArgs *);
extern GfxTexSlot *Gfx_FindOrLoadTexSlot(int);
extern void Snd_PlayById(int, int);
extern void *Cd_GetFileOrNull(int arg0);
extern void Flag_SetTableFile(int arg0);
extern int Flag_FirstPassingEntry(void); /* main defines it void; its tail call leaves Flag_NextPassingEntry's result in v0 */
extern Blk12 *Flag_GetEntryPosList(int index);
extern int Flag_NextPassingEntry(void);
extern PadState Pad_State[];
extern int Flag_Test(int arg0);

/* overlay data */
extern int D_80072944;
extern u_char Stg40_TrapEffectTable[];
extern short Stg40_TrapPartSlots[];
extern short Stg40_PadDirTable[];
extern u_char Stg40_TrapDisarmRanks[][6];
extern int Stg40_TrapDisarmChance[];
extern int Stg40_StatusMsgIds[];
extern u_char Stg40_RandomPartSlots[];
extern u_char Stg40_HazardRevealChance[6][5];
extern u_char Stg40_BugNestRevealChance[4][3];
extern u_char *memset(u_char *s, int c, int n);
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern int Stg40_EnemyInfoParts[];
void Stg40_AutomapMoveMarker(int x, int y, int ox, int oy, int dir);
extern GameState Save_GameState;
extern int Stg40_HudParts[];
extern void Gfx_FadeOutToBlack(int arg0);
extern int Item_GetNameText(int arg0);
extern int Item_AddToBag(int id);
extern void Item_SortList(void);
extern int Digi_GetModelFile(int id);
extern int Digi_GetAnimFile(int arg0, int arg1);
void Stg40_TurnQueueAdd(int a0);
Stg40Ent48 *Stg40_FindEntByDigiId(int id);
extern void RotMatrixYXZ(short *, Mat1F668 *);
extern Mat1F668 GsWSMATRIX;
extern void PushMatrix(void);
extern void SetRotMatrix(Mat1F668 *m);
extern void SetTransMatrix(Mat1F668 *m);
extern int RotTransPers(GfxQuadVert *v, short *out, int *dtz, int *flag);
extern void PopMatrix(void);

/* Four ground-quad corner offsets (x, z) read by Stg40_DrawEntityShadow. */
typedef struct {
    short v[8];
} Stg40Quad;

extern u_char Stg40_ShadowPrimIdx;          /* tile template index into Stg40FloorWork.field_143C */
extern const Stg40Quad Stg40_ShadowCorners;
extern void GsSetProjection(int);
extern void GsInitCoordinate2(Coord1F668 *, Coord1F668 *);
extern int GsSetRefView2(GsRVIEW2 *);
void Stg40_CamNextCommand(Actor *a0);
void Stg40_CamMoveStep(Actor *a0);
void Stg40_DamageBeetle(int n);
int Stg40_AddEntity(int kind, int a1, int a2, int a3, int x, int y); /* K&R definition (a3, x, y are short) */
void Stg40_AutomapDrawWindow(Stg40AutomapWork *w, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
u_char *Stg40_NumToDigits(int i, int v);
int Stg40_DrawTileTop(Stg40FloorWork *w, int pkt, int x, int y);
int Stg40_DrawTileWalls(Stg40FloorWork *w, int pkt, int x, int y);
int Stg40_PickRandomPoint(Stg40CellPos *out, Stg40CellPoint *e, u_char key);

/* overlay functions */
void Stg40_ClearVisitedBits(void);
void Stg40_SyncVisitedBits(int arg0);
int Stg40_GetBeetlePart();
void Stg40_AutomapReleaseTex(Stg40AutomapWork *arg0);
void Stg40_ObjSetAnim(); /* K&R definition: callers pass an int unconverted */
int Stg40_ObjWaitAnimOrSkip(Actor *a0);
int Stg40_GetPartLevel(int i);
void Stg40_AutomapDrawModes(Stg40AutomapWork *w);
void Stg40_AllocCellGrid(void);
void Stg40_FreeCellGrid(void);
void Stg40_FillCellGrid(void);
void Stg40_LabelRooms(void);
void Stg40_ApplyFloorLayout(void);
int Stg40_MsgWinIsFinished(int i);
void Stg40_MsgWinClose(int i);
int Stg40_MsgWinCloseIfDone(int i);
int Stg40_RandPercent(void);
int Stg40_RandInt(int n);
int Stg40_TickStatusEffects(Actor *a0);
void Stg40_ScrollFollow(Stg40Loc *loc);
int Stg40_ObjAnimDone(Actor *a0);
void Stg40_MsgWinOpen(int a0, int a1, int a2, int a3);
int Stg40_SpawnHazard(int a0, int a1, int a2, int a3); /* K&R definition (a2, a3 are short) */
int Stg40_GetRegionCells(u_char (*tbl)[2], int n);
int Stg40_CheckEncounter(void);
void Stg40_ObjSetAnimIfNew(Actor *a0, int a1);
void Stg40_ObjQueueFiles(Stg40ActWork *a0, int a1, int a2);
short *Stg40_TurnQueueFind(short v);
short Stg40_TurnQueueCurrent(void);
void Stg40_CamStartMove(Stg40Blk20 *blk, int a1, int a2, int a3);
void Stg40_SetLights(Blk16 *l, int r, int g, int b);
u_short Stg40_GetCellFlags(int x, int y);
void Stg40_AutomapSetCell(int idx, int row, int val);
void Stg40_ScrollUpdate(Actor *a0);
void Stg40_ProjectGrid(Stg40FloorWork *w);
void Stg40_FillTileCache(Stg40FloorWork *w);
int Stg40_PlayerTryMove(Stg40Ent48 *e);
short Stg40_TurnQueueNext(void);
void Stg40_AutomapInitTex(Stg40AutomapWork *w);
void Stg40_AutomapRevealAround(Stg40AutomapWork *w);
void Stg40_AutomapCycleClut(Stg40AutomapWork *a0);
void Stg40_AutomapFlush(Stg40AutomapWork *a0);
short Stg40_AutomapInitDims(Stg40AutomapWork *a0);
void Stg40_AutomapRedraw(Stg40AutomapWork *a0);
Stg40Cell *Stg40_GetCell2(int x, int y);
void Stg40_DrawFloorTiles(Stg40FloorWork *w);
int Stg40_RelocDungFile(int *p);
void Stg40_RelocPtr(u_int *p, u_int n);
void Stg40_ObjStartFlash(Actor *a0, u_char a1);
void Stg40_PlayerShowMsg(Actor *a0, int a1, int a2, int a3, int a4, int a5);
void Stg40_ItemMenuRefresh(void);
void Stg40_AutomapLoadClut(Stg40AutomapWork *a0);
int Stg40_PlayerCheckTileEvent(Actor *a0);
int Stg40_PlayerCheckSporeBounce(Actor *a0);
int Stg40_PlayerCheckStepHazard(Actor *a0);
int Stg40_IsEntAdjacent(Stg40Ent48 *a, Stg40Ent48 *b);
void Stg40_ItemMenuSetCursor(); /* K&R definition: Stg40_ItemMenuRefresh passes ints unconverted */
int *Stg40_ItemMenuGetTextIds(void);
extern int Item_GetDescText(int arg0);
extern int Item_GetCategory(int id);
extern int ratan2(int y, int x);
extern int rsin(int a);
extern int rcos(int a);
extern u_char Stg40_GiftTakeChance[];
extern u_char Stg40_GiftPointsByLevel[];
extern void Actor_InitTransform(Actor *a0, int *a1, int a2); /* main: Actor * */
extern void Anim_SetModelAnim(Actor *, int);
int Stg40_GetTrapDisarmRank(int i);
int Stg40_GetPartState(); /* defined (void); Stg40_PlayerChestTrapPrompt passes 7 (forwarded to Stg40_GetBeetlePart) */
int Stg40_MsgWinGetChoice(int i);
extern Stg40LinkedModelDef Stg40_LinkedModelTable[];
extern const CVECTOR Stg40_PlayerExitFadeColor;
extern const CVECTOR Stg40_EnemyFadeColor;
int Stg40_ListUsableItems(Stg40ItemReq *a);
void Stg40_GateUpdate(Actor *a0); /* void: Stg40_FixtureUpdate returns its leftover v0 through a cast */
int Stg40_ChestUpdate(Actor *a0);
int Stg40_MineUpdate(Actor *a0);
int Stg40_SporeUpdate(Actor *a0);
int Stg40_RockUpdate(Actor *a0);
int Stg40_BugUpdate(Actor *a0);
Stg40Ent48 *Stg40_FindObjAtSameTile(Stg40Ent48 *a0);
int Stg40_RollTrapDisarm(int i);
/* Flood-fill queue entry in Stg40_FloodFillRoom's work buffer. */
typedef struct {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
} Stg40FillPt;

extern int Stg40_FillNeighbours[8]; /* 4 neighbour (dx, dy) pairs */

/* 4 neighbour (dx, dy) pairs as short, copied whole to the stack by Stg40_RevealRoom. */
typedef struct {
    short v[8];
} Stg40Offs8;
extern const Stg40Offs8 Stg40_NeighborOffsets;

/* Ordering-table link word (24-bit next pointer, 8-bit length). */
typedef struct {
    u_int addr : 24;
    u_int len : 8;
} Stg40OTag;

/* Per-face record of Stg40_WallSides (Stg40_DrawTileWalls): corner indices and shift per side. */
typedef struct {
    /* 0x0 */ u_short wallMask;
    /* 0x2 */ u_char wallBitShift;
    /* 0x3 */ u_char ax;
    /* 0x4 */ u_char ay;
    /* 0x5 */ u_char bx;
    /* 0x6 */ u_char by;
    /* 0x7 */ u_char otX;
    /* 0x8 */ u_char otY;
    /* 0x9 */ u_char shade;
} Stg40WallSide;
extern Stg40WallSide Stg40_WallSides[];
extern u_char Stg40_WallPrimIdx[];

/* Interleaved x/y direction deltas, including two wraparound pairs. */
extern short Stg40_DirOffsets[20];
extern Stg40ItemReq Stg40_ObstacleItemReqs[];
extern int Item_CheckId(int arg0);
extern Stg40Ent48 *Stg40_FindEntAt(short x, short y);

/* 14-byte, 2-aligned record copied whole (DigiRosterEntry.name -> Stg40B60.field_6A). */
typedef struct {
    /* 0x0 */ short chars[7];
} Stg40DigiName;
void Stg40_FloodFillRoom(Stg40FillPt *buf, int a1, int x, int y, int flag);
void Stg40_LabelFilledCells(void);

/* part 36 salvage */
extern ActorModel *Gfx_AttachModel(Actor *, int);
extern void Actor_UpdateTransform(Actor *);
extern void Gfx_CalcModelBoneMatrices(Actor *);
extern void Gfx_DrawTexModel(Actor *, int);
extern void Anim_StepModelAnim(Actor *);
void Stg40_ClearCellOccupied(int x, int y);
void Stg40_SetCellOccupied(int x, int y, int flag);
void Stg40_ScrollStep(Actor *a0);
extern GfxTexSlot *Gfx_ReserveTexSlot(void);
extern u_short Stg40_AutomapClut[];
extern int Flag_SelectBranch(int arg0);
extern void Text_OpenMsgClearChoice(void *arg0, int arg1);

/* p36 agent d */
int Stg40_RollTrapEffect(void);
void Stg40_ApplyTrapEffect(int a0, int a1);
void Stg40_ShowTrapEffectMsg(int a0, int a1);

typedef struct {
    /* 0x0 */ int text;         /* text handle */
    /* 0x4 */ int scale;         /* scale ramp */
    /* 0x8 */ int shownBits;         /* shown value, follows Save_GameStatePtr->shownBits */
} Stg40BitsWinWork;

typedef struct {
    /* 0x0 */ int id;
    /* 0x4 */ Halves pos;
} Stg40TextPos;

extern Stg40TextPos Stg40_BitsLabelText;
extern Stg40TextPos Stg40_HudLabels[];

/* Actor.work of the HP/MP status task Stg40_HudUpdate. */
typedef struct {
    /* 0x00 */ int labelText0;   /* text handle */
    /* 0x04 */ int labelText1;   /* text handle */
    /* 0x08 */ int nameText;   /* text handle */
    /* 0x0C */ int scale;   /* scale ramp */
    /* 0x10 */ short partMask;  /* part mask */
    /* 0x12 */ short shownHp;  /* displayed HP */
    /* 0x14 */ short shownMp;  /* displayed MP */
} Stg40HudWork;

/* Actor.children container of Stg40_HudUpdate: a child task handle at 0. */
typedef struct {
    /* 0x0 */ Actor *bitsWinTask;
} Stg40HudChildren;

extern void Mem_FillWordsNeg1(int *arg0, int arg1);
extern void Text_CloseArray(int *arg0, int arg1);
extern int Math_RampToOne(Actor *arg0, int *arg1);
extern int Math_RampToZero(Actor *arg0, int *arg1);
extern void Text_OpenById(void *a0, int a1, int a2, Halves a3);
extern void Text_SetOtLayer(int a0, int a1);

extern int Stg40_ItemMenuParts[];

int Stg40_PlayerInteract(Actor *a0);
int Stg40_PlayerCheckEnemyInfo(Actor *a0);

void Stg40_RevealRoom(Stg40AutomapWork *w, int x, int y);
void Stg40_RevealCell(Stg40AutomapWork *w, int x, int y);

int Stg40_ListPartyDigi(int mode);

int Stg40_AiPathChase(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathFlee(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathChaseInRoom(Stg40Ent48 *e, S16Pair *out);
int Stg40_AiPathToTarget(Stg40Ent48 *e, S16Pair *out);
int Stg40_DeltaToOctant(int dx, int dy);

extern int Stg40_ShootMsgIds[];

extern const Stg40Ids5 Stg40_RandomHazardKinds;
void Stg40_SpawnHazardAtRandom(u_char (*tbl)[2], int a1, int a2);

extern SysState Sys_State;
extern void Digi_SortRoster(void);

/* Task_Create arg block of task 0x207 (Stg40_ObjUpdate). */
typedef struct {
    /* 0x0 */ Actor *parent;
    /* 0x4 */ short tableIndex;
} Stg40Arg207;

void Stg40_PlayerUpdate(Actor *a0);
void Stg40_EnemyUpdate(Actor *a0);
int Stg40_ObjStepMove(Stg40Ent48 *e);
Stg40Cell *Stg40_GetCell(int x, int y);

void Stg40_ChestQueueModel(Stg40ActWork *a0, int a1);

/* Actor.work of the task behind Stg40_EnemyInfoTask (Stg40_EnemyInfoUpdate). */
typedef struct {
    /* 0x00 */ int scale;        /* scale ramp */
    u_char _pad04[0x04];
    /* 0x08 */ int texts[12];    /* text handles */
} Stg40EnemyInfoWork;

extern u_short Stg40_EnemyInfoTextPos[];
extern u_char *Digi_GetDefaultName(int);
extern int Digi_GetType(int);
extern int Digi_GetEvoLvl(int);

/* Four model ids copied from Stg40_BugModelIds (Stg40_SpawnHazard). */
typedef struct {
    int id[4];
} Stg40Ids4;

extern const Stg40Ids4 Stg40_BugModelIds;

extern u_char Stg40_FloorPrimIdx[];

void Stg40_PlayerWaitTurn(Actor *a0);
void Stg40_PlayerMoveEnd(Actor *a0);
void Stg40_PlayerAfterAction(Actor *a0);
void Stg40_PlayerEndTurn(Actor *a0);
void Stg40_PlayerShowStatusMsgs(Actor *a0);
void Stg40_PlayerResumeAfterBattle(Actor *a0);
void Stg40_PlayerAnimThenMsgUpdate(Actor *a0);
void Stg40_PlayerWaitAnim(Actor *a0);
void Stg40_PlayerWaitMsg(Actor *a0);
void Stg40_PlayerFoundObject(Actor *a0);
void Stg40_PlayerHurtAnim(Actor *a0);
void Stg40_PlayerBugInvade(Actor *a0);
void Stg40_PlayerOpenChest(Actor *a0);
void Stg40_PlayerExitFloor(Actor *a0);
void Stg40_PlayerItemMenu(Actor *a0);
void Stg40_PlayerEnemyInfo(Actor *a0);
void Stg40_PlayerShootGift(Actor *a0);
void Stg40_PlayerRunEvent(Actor *a0);
void Stg40_PlayerMoveStep(Actor *a0);
void Stg40_PlayerDestroyMine(Actor *a0);
void Stg40_PlayerSporeDamage(Actor *a0);
void Stg40_PlayerChestTrapPrompt(Actor *a0);
void Stg40_PlayerTakeChestItem(Actor *a0);
void Stg40_PlayerBeetleDown(Actor *a0);
void Stg40_PlayerInput(Actor *a0);
void Stg40_PlayerTriggerTrap(Actor *a0);
void Stg40_PlayerShootObstacle(Actor *a0);

/* Fixed prefix of the dungeon root's child slots. */
typedef struct {
    Actor *textBoxTask;
    /* 0x04 */ Actor *menuTask;        /* Stg40_RootUpdate */
    /* 0x08 */ Actor *hudTask;        /* Stg40_RootUpdate */
    Actor *reserved0C;
    /* 0x10 */ Actor *itemMenuTask;
    /* 0x14 */ Actor *enemyInfoTask;       /* Stg40_PlayerEnemyInfo */
} Stg40RootTasks;

extern u_short Stg40_FloorBitsPal[10];
extern u_short Stg40_SpecialFloorValues[6];

/* Base levels by slot item (Stg40_BeetleDigiIds, Stg40_SetupStage). */
typedef struct {
    short digiIds[18];
} Stg40BeetleIdTable;
extern const Stg40BeetleIdTable Stg40_BeetleDigiIds;
extern int Menu_TopMenuResult;
extern void Item_CompactBag(void);
void Stg40_ScrollToFollow(Stg40Loc *loc, int a1);
void Stg40_ItemMenuMoveCursor(void);

/* p36 agent g */
extern void Enemy_GetSetSummary(int id, EnemySetSummary *out);
extern u_char Stg40_EnemyAiTable[];
extern u_char Stg40_EnemyPaceTable[];
int Stg40_IsScrollDone(void);
extern Stg40ItemReq Stg40_GiftGunReq;
void Stg40_DrawEntityShadow(Stg40Loc *loc);
void Stg40_SetModelTint(Actor *a0, u_char on, u_char r, u_char g, u_char b);
extern u_char Stg40_FlashPattern[];
extern CVECTOR Stg40_FlashColors[];
int Stg40_PickRandomPart(void);
void Beetle_SetPartBroken(int i, int v);
extern int Digi_CountByState(int mode);
extern int Beetle_GetDigiCapacity(void);

/* Task descriptors (Stg40_TaskDescs rows). */
extern TaskDesc Stg40_RootDesc;
extern TaskDesc Stg40_LinkedModelDesc;
extern TaskDesc Stg40_FloorDesc;
extern TaskDesc Stg40_HudDesc;
extern TaskDesc Stg40_BitsWinDesc;
extern TaskDesc Stg40_ItemMenuDesc;
extern TaskDesc Stg40_EnemyInfoDesc;
extern TaskDesc Stg40_MsgWinDesc;
extern TaskDesc Stg40_ObjDesc;
extern TaskDesc Stg40_AutomapDesc;
extern TaskDesc Stg40_CameraDesc;
extern TaskDesc *Stg40_TaskDescs[];

/* BSS storage and padding are defined in asm/USA/stag4000/retail_bss.s.
 * These declarations do not control allocation order. */
/* stag4000.c */
extern Actor *Stg40_RootTask;
extern Stg40RootTasks *Stg40_RootChildren;
extern u_char D_80072AA8[0x18];
extern u_char D_80072AC0[0xA0];
extern Stg40B60 *Stg40_RootState;
/* floor.c */
extern Actor *Stg40_FloorTask;
extern Stg40FloorWork *Stg40_FloorWork;
/* itemmenu.c */
extern Actor *Stg40_ItemMenuTask;
/* enemyinfo.c */
extern Actor *Stg40_EnemyInfoTask;
/* msgwin.c */
extern Actor *Stg40_MsgWinTask;
extern int *Stg40_MsgWinTexts;
extern int D_80072B88[2];
extern u_char Stg40_DigitBufs[4][8];
/* automap.c */
extern Stg40AutomapWork *Stg40_AutomapWork;
/* cellgrid.c */
extern int Stg40_LabelRoomsCur;
/* camera.c */
extern Actor *Stg40_CameraTask;

typedef enum {
  DUNG_STATUS_IMMOBILE = 0x1,
  DUNG_STATUS_SCRAMBLED = 0x2,
  DUNG_STATUS_UPDATE_IMMOBILE = 0x40,
  DUNG_STATUS_UPDATE_SCRAMBLED = 0x80,
  DUNG_STATUS_BUGGED_BIT = 0x100,
  DUNG_STATUS_BUGGED_ENERGY = 0x200,
  DUNG_STATUS_BUGGED_RETURN = 0x400,
  DUNG_STATUS_BUGGED_MEMORY = 0x800,
} DungeonStatusFlags;

#endif
