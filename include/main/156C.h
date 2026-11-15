#ifndef MAIN_156C_H
#define MAIN_156C_H

#include "common.h"

/* Two halfwords copied as one 4-byte value (lwl/lwr). */
typedef struct {
    short values[2];
} S16Pair;

typedef struct {
    void *buffers[2];
    int size;
} GpuPacketBuffers;

/* Global struct Gfx_FadeState; only field_0 and field_8 are known so far. */
typedef struct {
    /* 0x00 */ int mode;
    /* 0x04 */ int speed;
    /* 0x08 */ int additive;
} FadeState;

/* Global object pointer D_80048F08 with method pointers at 0x38 / 0x3C. */
typedef struct {
    u_char _pad00[0x08];
    /* 0x08 */ int (*addque2)(int, int, int, int);
    /* 0x0C */ int clr;
    /* 0x10 */ void (*ctl)(int);
    /* 0x14 */ void (*cwb)(u_char *, int);
    /* 0x18 */ void (*cwc)(u_int *);
    /* 0x1C */ int (*drs)(int, int);
    /* 0x20 */ void (*dws)(int, int);
    u_char _pad24[0x08];
    /* 0x2C */ void (*otc)(int *, int);
    u_char _pad30[0x04];
    /* 0x34 */ int (*reset)(int);
    /* 0x38 */ int (*status)(void);
    /* 0x3C */ void (*sync)(void *);
} GpuFuncTable;

typedef struct CdCacheEntry CdCacheEntry;
CdCacheEntry *Cd_FindLruCachedFile();

/* Entry returned by the Flag_GetEntry table lookup (0x2C stride). */
typedef struct {
    /* 0x00 */ short digiId;
    /* 0x02 */ short dir;
    /* 0x04 */ u_char blockIndex;
    u_char _pad05[0x0F];
    /* 0x14 */ int branchOffsets[6];
} FlagBranchEntry;

/* Global struct Flag_EntryIter; field_0 is an id, 4/8 hold results, field_C walks the
 * Cd_GetFileEntry entry table and field_10 holds the entry Flag_NextPassingEntry picked. */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ int fileBase;
    /* 0x08 */ int entryIndex;
    /* 0x0C */ FlagBranchEntry *cursor;
    /* 0x10 */ FlagBranchEntry match;
} FlagEntryState;

/* Record cleared by Pad_ResetButtons. */
typedef struct {
    /* 0x00 */ int pressed;
    /* 0x04 */ int held;
    /* 0x08 */ int prevHeld;
    /* 0x0C */ int initialized;
    /* 0x10 */ int repeat;
    /* 0x14 */ u_char repeating;
    /* 0x15 */ u_char repeatTimer;
} PadButtons;

/* Global struct Task_FindFilter populated by Task_FindFirst. */
typedef struct {
    /* 0x00 */ int key0;
    /* 0x04 */ int key1;
    /* 0x08 */ int key2;
    /* 0x0C */ int nextIndex;
} TaskFindFilter;

/* Element of the Gfx_TexSlots array (stride 0x20), indexed by Gfx_GetTexSlot and
   initialized by Gfx_InitTexSlots. */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ int lastUsed;
    /* 0x08 */ int colorMode;
    /* 0x0C */ int uOffset;
    /* 0x10 */ short tpage;
    u_char _pad12[2];
    /* 0x14 */ int index;
    /* 0x18 */ int vramX;
    /* 0x1C */ int vramY;
} GfxTexSlot;

/* Seven camera parameters copied together. */
typedef struct {
    int words[7];
} Block1C;

/* Motion for one axis of ActorTransform: velocity, acceleration and limit. */
typedef struct {
    /* 0x0 */ int speed;
    /* 0x4 */ int accel;
    /* 0x8 */ int maxSpeed;
} AxisMotion;

/* Rotation portion of a packed animation key. */
typedef struct {
    /* 0x0 */ short m[3][3];
} Mat12; /* size 0x12 */

/* 3x3 rotation + translation (PsyQ MATRIX shape). */
typedef struct {
    short m[3][3];
    int t[3];
} Mat1F668; /* size 0x20 */

/* 0x18-byte part key: rotation plus a short translation. */
typedef struct {
    /* 0x00 */ Mat12 m;
    /* 0x12 */ short t[3];
} Rec18; /* size 0x18 */

/* Stride-0x84 destination element Gfx_ResetModelBones fills; the copied block lands
 * at offset 0x60. */
typedef struct {
    /* 0x00 */ Mat1F668 viewMat;
    /* 0x20 */ int worldM0;
    /* 0x24 */ int worldM1;
    /* 0x28 */ int worldM2;
    /* 0x2C */ int worldM3;
    /* 0x30 */ int worldM4;
    /* 0x34 */ int worldTx;
    /* 0x38 */ int worldTy;
    /* 0x3C */ int worldTz;
    /* 0x40 */ Mat1F668 lightMat;
    /* 0x60 */ Mat1F668 localMat;
    /* 0x80 */ int keyIndex;
} ModelBone; /* size 0x84 */

/* Three-word vector copied field-to-field by value in Actor_UpdateTransform. */
typedef struct {
    /* 0x0 */ int x;
    /* 0x4 */ int y;
    /* 0x8 */ int z;
} Vec3;

/* Actor_InitTransform allocates 0x90 bytes. Shared by main and every overlay. */
typedef struct {
    /* 0x00 */ Mat1F668 matrix;
    /* 0x20 */ Vec3 prevPos;
    u_char _pad2C[4];
    /* 0x30 */ Vec3 pos;
    u_char _pad3C[4];
    /* 0x40 */ short rotX;
    /* 0x42 */ short rotY;
    /* 0x44 */ short rotZ;
    u_char _pad46[2];
    /* 0x48 */ Vec3 moveDelta;
    u_char _pad54[4];
    /* 0x58 */ int scaleX;
    /* 0x5C */ int scaleY;
    /* 0x60 */ int scaleZ;
    u_char _pad64[4];
    /* 0x68 */ short screenX;
    /* 0x6A */ short screenY;
    /* 0x6C */ AxisMotion axisMotion[3];
} ActorTransform; /* size 0x90 */

/* Byte colour + GPU code, copied as a 4-byte unaligned struct. */
typedef struct {
    u_char r;
    u_char g;
    u_char b;
    u_char code;
} CVECTOR;

/* Model state allocated by Gfx_AttachModel (0x7C bytes). */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ struct GfxModelFile *file;
    /* 0x08 */ int boneCount;
    /* 0x0C */ struct GfxVectorBank **boneVerts;
    /* 0x10 */ struct GfxVectorBank **boneNormals;
    /* 0x14 */ struct GfxModelSection **bonePolys;
    /* 0x18 */ int *boneDepths;
    /* 0x1C */ int *texAnimParts;
    /* 0x20 */ int maxVerts;
    /* 0x24 */ int maxNormals;
    /* 0x28 */ int maxOpaqueTris;
    /* 0x2C */ int blinkTimer;
    /* 0x30 */ int texAnimTimer;
    /* 0x34 */ short clutRow;
    /* 0x36 */ short tpageFlags;
    /* 0x38 */ CVECTOR flatColor;
    /* 0x3C */ int otIndex;
    /* 0x40 */ int otzShift;
    /* 0x44 */ GfxTexSlot *texSlot;
    /* 0x48 */ int animFileId;
    /* 0x4C */ int animIndex;
    /* 0x50 */ int *animData;
    /* 0x54 */ int animId;
    /* 0x58 */ int animPos;
    /* 0x5C */ int animTimer;
    /* 0x60 */ int animDone;
    /* 0x64 */ int *animTable;
    /* 0x68 */ int *bonePoseTables;
    /* 0x6C */ int *screenXY;
    /* 0x70 */ int *vertOtz;
    /* 0x74 */ CVECTOR *vertColors;
    /* 0x78 */ ModelBone *bones;
} ActorModel;

/* Task header allocated by Task_Alloc. Work and model/transform data are separate allocations. */
typedef struct Actor {
    /* 0x00 */ int id;
    /* 0x04 */ int kind;
    /* 0x08 */ int param;
    /* 0x0C */ int digiId;
    /* 0x10 */ int stateLevel0;
    /* 0x14 */ int stateLevel1;
    /* 0x18 */ int stateLevel2;
    /* 0x1C */ int stateLevel3;
    /* 0x20 */ int stateLevel4;
    /* 0x24 */ int frameCount;
    /* 0x28 */ int elapsed;
    /* 0x2C */ void *work;
    /* 0x30 */ int childCount;
    /* 0x34 */ void *children; /* Task-owned child-slot buffer. */
    /* 0x38 */ ActorTransform *transform;
    /* 0x3C */ ActorModel *model;
} Actor; /* size 0x40, as allocated by Task_Alloc */

/* Entry returned by the Digi_FindBaseData table lookup (0x12 stride); accessed
 * fields only. */
typedef struct {
    /* 0x00 */ short id;
    /* 0x02 */ u_char learnedSkill;
    /* 0x03 */ u_char dnaGroup;
    union {
        /* 0x04 */ u_char attrsLo;
        /* 0x04 */ u_short field_4h;
    } u4;
    union {
        /* 0x06 */ u_char growthLo;
        /* 0x06 */ u_short field_6h;
    } u6;
    /* 0x08 */ u_char rangeBounds[5];
    /* 0x0D */ u_char rangeValues[4];
    u_char _pad11;
} DigiBaseData;

/* One 0x1E-byte row of the Enemy_FindSetById table as Enemy_InitRosterEntry reads it
   (rows start 8 bytes into the table; field_12 is a 4x3 byte matrix). */
typedef struct {
    /* 0x00 */ u_short digiId;
    /* 0x02 */ u_short hp;
    /* 0x04 */ u_short mp;
    /* 0x06 */ short exp;
    /* 0x08 */ u_short bits;
    /* 0x0A */ u_char level;
    /* 0x0B */ u_char attack;
    /* 0x0C */ u_short defense;
    /* 0x0E */ u_char speed;
    /* 0x0F */ u_char attr0;
    /* 0x10 */ u_char attr1;
    /* 0x11 */ u_char attr2;
    /* 0x12 */ u_char aiRules[4][3];
} EnemySetDigiRow; /* 0x1E */

/* ENEMYSET: one 0x64-byte set, with three 0x1E-byte combatant rows. */
typedef struct {
    union {
        /* 0x00 */ int field_0;
        struct { u_char id; u_char aiPace; short mapDigiId; } h;
    } u0;
    union {
        /* 0x04 */ u_int field_4;
        u_char likedGift;
        struct { u_char _b[2]; short pointsPerLevel; } h;
    } u4;
    /* 0x08 */ EnemySetDigiRow rows[3];
    u_char _pad62[2];
} EnemySet; /* size 0x64 */

/* Record Enemy_GetSetSummary fills from an EnemySet. */
typedef struct {
    /* 0x00 */ int mapDigiId;
    /* 0x04 */ int aiType;
    /* 0x08 */ int paceType;
    /* 0x0C */ int likedGift;
    /* 0x10 */ int useDungeonBgm;
    /* 0x14 */ int isBossFight;
    /* 0x18 */ int pointsPerLevel;
    /* 0x1C */ u_short digiIds[3];
    /* 0x22 */ u_short levels[3];
} EnemySetSummary;

EnemySet *Enemy_FindSetById(int id);

/* Entry returned by the Digi_FindDataById table lookup (0x28 stride). */
typedef struct {
    /* 0x00 */ int nameOffset;
    union {
        /* 0x04 */ u_int packedId;
        struct {
            u_char _b4[2];
            /* 0x06 */ short modelFile;
        } h4;
    } u4;
    /* 0x08 */ short animFiles[11];
    /* 0x1E */ short field_1E;
    /* 0x20 */ short hitFxOffsetY;
    /* 0x22 */ short castFxRow0;
    /* 0x24 */ short castFxRow1;
    /* 0x26 */ short castFxRow2;
} DigiData;

/* Packed record returned by the Skill_FindById lookup. Several 32-bit words hold
 * bitfields read at multiple widths, so overlapping offsets use unions. */
typedef struct {
    union {
        /* 0x00 */ u_int field_0;
        /* 0x00 */ short id;
        struct {
            u_char _b0[2];
            /* 0x02 */ u_short field_2;
        } h0;
        struct {
            u_char _b0[3];
            /* 0x03 */ u_char field_3;
        } b0;
    } u0;
    /* 0x04 */ u_char mpCost;
    /* 0x05 */ u_char shotXaChannel;
    /* 0x06 */ short shotXaFile;
    /* 0x08 */ short power;
    u_char _pad0A[0x02];
    /* 0x0C */ int partsEntry;
    union {
        /* 0x10 */ u_int field_10;
        /* 0x10 */ u_char field_10b;
    } u10;
    /* 0x14 */ u_int field_14;
    /* 0x18 */ u_int statusFlags;
    /* 0x1C */ u_int field_1C;
    /* 0x20 */ u_int field_20;
    /* 0x24 */ u_int nameOffset;
    /* 0x28 */ u_int descOffset;
    /* 0x2C */ short fxFiles[4][3]; /* -> size 0x44 (table stride) */
} EntED40;

/* Record returned by the Item_FindById lookup; two 32-bit words read at both
 * word and byte widths. */
typedef struct {
    union {
        /* 0x00 */ u_int field_0;
        /* 0x00 */ short id;
        struct {
            u_char _b0[2];
            /* 0x02 */ u_char category;
            /* 0x03 */ u_char field_3;
        } b0;
    } u0;
    union {
        /* 0x04 */ u_int field_4;
        struct {
            u_char _b4[3];
            /* 0x07 */ u_char bodyMask;
        } b4;
    } u4;
    /* 0x08 */ int nameOffset;
    /* 0x0C */ int descOffset;
} ItemTableEntry;

DigiBaseData *Digi_FindBaseData();
FlagBranchEntry *Flag_GetEntry();
DigiData *Digi_FindDataById(int id);

/* 6-byte record copied wholesale by Digi_GetCastFxOffsets from a stride-6 table (base is
 * the Cd_GetFileEntry lookup, index is DigiData.field_22/24/26). 2-byte alignment
 * makes the copy an unaligned lwl/lwr word plus an lh half. */
typedef struct {
    /* 0x0 */ short data[3];
} Row6;
EntED40 *Skill_FindById(int id);
ItemTableEntry *Item_FindById(int itemId);

void *Cd_GetFileEntry(u_int arg0);
int Cd_GetFileOrNull(int arg0);
int Skill_GetType(int id);

/* SDK ready/sync callbacks receive an event value and a result buffer. */
typedef void (*CdCallback)(int event, u_char *result);

/* Record returned by the Cd_FindCachedFile lookup. */
struct CdCacheEntry {
    /* 0x00 */ short state;
    /* 0x02 */ short locked;
    /* 0x04 */ int fileId;
    /* 0x08 */ int lastUsed;
    /* 0x0C */ void *data;
};

CdCacheEntry *Cd_FindCachedFile(int fileId);

/* 3-entry table at Snd_Slots, stride 0x2C, searched by Snd_AnySlotLoading. */
typedef struct {
    /* 0x00 */ int contentId;
    /* 0x04 */ int loadState;
    /* 0x08 */ short vabId;
    /* 0x0A */ short sepCount;
    /* 0x0C */ short sepIds[0xA];
    /* 0x20 */ int vbFileId;
    /* 0x24 */ int vhFileId;
    /* 0x28 */ int *headerBuf;
} SndSlot; /* 0x2C */

/* Integer stack at Text_ReturnStack (0x28 bytes): count, then 9 entries. Text_PushReturn pushes,
   Text_PopReturn pops. */
typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ int data[9];
} TextStack;

/* Asynchronous CD transport state. Ready interrupts advance the destination and
 * sector count; sync interrupts advance state, while Cd_PollRead observes it. */
typedef struct {
    /* 0x00 */ int state;
    /* 0x04 */ int sectorsLeft;
    /* 0x08 */ u_char *dest;
    /* 0x0C */ u_char cdMode;
    u_char _padD[0x3];
    /* 0x10 */ int sectorCount;
    /* 0x14 */ int fileId;
    /* 0x18 */ void *buf;
    /* 0x1C */ int nextLba;
} CdReadState;

/* A pair of 16-bit values passed by value in one register (Text_OpenPacked). */
typedef struct {
    /* 0x0 */ u_short lo;
    /* 0x2 */ u_short hi;
} Halves;

/* Source record read by Text_OpenDesc to fill an TextOpenArgs. */
typedef struct {
    /* 0x00 */ int text;
    /* 0x04 */ int strArg0;
    /* 0x08 */ int strArg1;
    /* 0x0C */ Halves pos;
    /* 0x10 */ u_char packedStyle;
    /* 0x11 */ u_char color;
} TextDesc;

typedef struct {
    short x;
    short y;
} TextPos;

/* 0x2C-byte parameter block built on the stack and passed to Text_Open
   (only the leading fields are written; the tail is left uninitialized). */
typedef struct {
    /* 0x00 */ int bigFont;
    /* 0x04 */ int color;
    /* 0x08 */ TextPos pos;
    /* 0x0C */ int charAdvance;
    /* 0x10 */ int lineAdvance;
    /* 0x14 */ int text;
    /* 0x18 */ int charDelay;
    /* 0x1C */ int strArg0;
    /* 0x20 */ int strArg1;
    /* 0x24 */ int strArg2;
    /* 0x28 */ int strArg3;
} TextOpenArgs;

/* Stride-0x34 record built by Text_Open into the Task_FindFirst array. */
typedef struct {
    /* 0x00 */ u_char inUse;
    /* 0x01 */ u_char bigFont;
    /* 0x02 */ u_char color;
    /* 0x03 */ u_char charAdvance;
    /* 0x04 */ u_char lineAdvance;
    u_char _pad5;
    /* 0x06 */ short charDelay;
    /* 0x08 */ int text;
    /* 0x0C */ int strArg0;
    /* 0x10 */ int strArg1;
    /* 0x14 */ int strArg2;
    /* 0x18 */ int strArg3;
    /* 0x1C */ TextPos pos;
    /* 0x20 */ u_char baseColor;
    /* 0x21 */ u_char delayTimer;
    /* 0x22 */ u_char visibleChars;
    /* 0x23 */ u_char finished;
    /* 0x24 */ u_char cmdFADone;
    /* 0x25 */ u_char cmdFBDone;
    /* 0x26 */ u_char cmdF9Done;
    /* 0x27 */ u_char waitingInput;
    /* 0x28 */ u_char choicesDone;
    /* 0x29 */ u_char choiceCursor;
    /* 0x2A */ u_char cmdF6Done;
    /* 0x2B */ u_char pausesDone;
    /* 0x2C */ u_char cmdF4TurnDone;
    /* 0x2D */ u_char cmdF4ObjDone;
    /* 0x2E */ u_char cmdF4TaskDone;
    /* 0x2F */ u_char soundsDone;
    /* 0x30 */ u_char padIndex;
    /* 0x31 */ u_char otIndex;
    u_char _pad32[2];
} TextBox;

/* 0x10-stride record; Gfx_FlatLights array, per-slot init by Gfx_InitLights. */
typedef struct {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int z;
    /* 0x0C */ u_char r;
    /* 0x0D */ u_char g;
    /* 0x0E */ u_char b;
    u_char _pad0F;
} Blk16;

/* 0xC-stride record returned by the Flag_GetEntryPosList getter (base is the
   Cd_GetFileEntry((Flag_EntryIter.field_0<<16)|1) lookup, index is FlagBranchEntry.field_4). */
typedef struct {
    u_char data[0xC];
} Blk12;

/* 0x18-stride record; the Flag_GetEntryCondBlock getter family returns &base[index] where
   base is the Cd_GetFileEntry((Flag_EntryIter.field_0<<16)|2) lookup result. */
typedef struct {
    u_char data[0x18];
} Blk18;

/* Argument to the Flag_GetEntryCondBlock getter family: a byte index lives at one of several
   offsets (0x5/0x6/0xC) and selects a Blk18. */
typedef struct {
    u_char _pad0[5];
    /* 0x5 */ u_char condIdx;
    /* 0x6 */ u_char altCondIdx;
    u_char _pad7[5];
    /* 0xC */ u_char altSetIdx;
} FlagEntryIdx;

/* 12-byte menu grid layout (the menu layout files 0x513xxxx / 0xD28xxxx hold arrays of these): grid
   size, screen origin of cell 0 and the step per cell (Menu_SetPartsGridPos: x = origin + cursor * step). */
typedef struct {
    /* 0x0 */ short gridSize[2];
    /* 0x4 */ short origin[2];
    /* 0x8 */ short cellStep[2];
} MenuGridLayout;

/* Per-channel bucket built by Menu_SkillListBuildTabs: a count at +0, then a count-indexed
   array of short slots. Stride 0x1A; four channels live at MenuSkillListWork.records. */
typedef struct {
    /* 0x00 */ short count;
    /* 0x02 */ short arr[12];
} Rec1A;

/* Skill-list work shared by initialization, update and draw (allocation 0x128). */
typedef struct {
    /* 0x00 */ int textBoxes[21]; /* labels/names 0..17, description 18, MP 19, name 20 */
    /* 0x54 */ S16Pair cursors[4];
    /* 0x64 */ MenuGridLayout grids[4];
    /* 0x94 */ int scroll[4];
    /* 0xA4 */ short mode;
    u_char _padA6[2];
    /* 0xA8 */ int ramp;
    /* 0xAC */ Rec1A records[4];
    /* 0x114 */ int activePane;
    /* 0x118 */ u_char *selRecord;
    /* 0x11C */ u_char numBuf[8];
    u_char _pad124[4];
} MenuSkillListWork;

/* Fixed-stride block indexed by Gpu_ClearOt (element size 0x4030). */
typedef struct {
    /* 0x0000 */ u_int entries[0x100C];
} GpuOtBuf;

/* Double-buffered ordering tables and their layer-layout selection. */
typedef struct {
    /* 0x0000 */ GpuOtBuf buffers[2];
    /* 0x8060 */ int layoutMode;
    u_char _pad8064[4];
} GpuOtState; /* size 0x8068 */

/* Event flags at Save_GameState.eventFlags (Save_GameState + 0x1004). Flag_Set / Flag_Test map flag
 * ids onto bit arrays by range (ids 0..599 run past flags0 into the next arrays). */
typedef struct {
    /* 0x00 */ u_char flags0[0x20];     /* ids 0..599 */
    /* 0x20 */ u_char flags600[0x8];    /* ids 600..699 */
    /* 0x28 */ u_char flags700[0x8];    /* ids 700..799 */
    /* 0x30 */ u_char flags800[0x10];   /* ids 800..999 */
    /* 0x40 */ int progress;        /* ids 1000..1999: value id - 1900 */
} EventFlags; /* size 0x44 */

/* One digimon: Save_GameState.elems[] (the tamer's 0x24 roster slots) and the battle copies
   (Stg30_Battle digis, Stg30_FighterStateBackup). */
typedef struct {
    /* 0x00 */ u_char state;                /* 0 = empty slot */
    /* 0x01 */ u_char digiId;
    u_char _pad02[0xB];
    /* 0x0D */ u_char level;
    /* 0x0E */ u_char dp;
    /* 0x0F */ u_char maxLevel;
    /* 0x10 */ int exp;
    /* 0x14 */ short maxHp;
    /* 0x16 */ short hp;
    /* 0x18 */ short maxMp;
    /* 0x1A */ short mp;
    /* 0x1C */ short attack;
    /* 0x1E */ short defense;
    /* 0x20 */ short speed;
    /* 0x22 */ u_char skills[12];           /* skill ids; 0..2 from the init row */
    /* 0x2E */ u_char learnableSkills[0x18]; /* DNA digivolve: the parents' other skills, learnable by rank */
    /* 0x46 */ u_char pendingSkill;         /* digivolve: the new form's skill, offered after a won battle */
    /* 0x47 */ u_char parents[2];           /* DNA digivolve parents (digimon ids) */
    /* 0x49 */ u_char isTransferred;        /* came from a memory card transfer */
    /* 0x4A */ u_short transferUid;
    /* 0x4C */ u_char name[14];
    u_char _pad5A[0x2];
} DigiRosterEntry; /* size 0x5C */

/* Save_GameState: the save data, one block of 0x1058 bytes (Save_ResetGameState zeroes it, the
   memory card code copies it whole). Everything one tamer owns: name, rank, bits, the DigiBeetle
   (hp/mp, part slots), the item bag, the 0x24-slot digimon roster, item storage and the event flags. */
typedef struct {
    /* 0x00 */ u_char automapMode;
    /* 0x01 */ u_char areaSelectArg;
    u_char _pad02[0x02];
    /* 0x04 */ int playTime;
    /* 0x08 */ int bits;
    u_char _pad0C[0x05];
    /* 0x11 */ u_char rankTitleSet;
    /* 0x12 */ u_char rank;
    u_char _pad13[0x01];
    /* 0x14 */ u_char playerName[0x10];
    /* 0x24 */ short hp;                  /* DigiBeetle */
    /* 0x26 */ short maxHp;
    /* 0x28 */ short mp;
    /* 0x2A */ short maxMp;
    /* 0x2C */ u_short slotItems[0x13];     /* DigiBeetle part item id per slot: 0 body, 5 tires, 8 gun,
                                           9 Z cannon, 10 R cannon, 11 missile gun */
    /* 0x52 */ u_char slotStatus[0x14];     /* per part slot, nonzero = broken */
    /* 0x66 */ u_short bagItems[0x30];      /* Flag_Set ids 2000..2236 store id - 2000 in the last one */
    u_char _padC6[0x0B];
    /* 0xD1 */ u_char beetleName[0x13];     /* a second name buffer (text escape F0 05) */
    /* 0xE4 */ DigiRosterEntry elems[0x24];
    /* 0xDD4 */ u_short storageCounts[0x100]; /* item storage, count per item id */
    u_char _padFD4[0x1004 - 0xFD4];
    /* 0x1004 */ EventFlags eventFlags;
    u_char _pad1048[0x10];
} GameState; /* size 0x1058 */

/* Table cleared by Task_ClearList: a count word followed by 100 entries. */
typedef struct {
    /* 0x00 */ int count;
    /* 0x04 */ Actor *entries[100];
    u_char _pad194[0xC];
} TaskList; /* size 0x1A0 */

/* Task callbacks. Init receives Task_Create's argument. */
typedef void (*TaskInitFn)(Actor *, int);
typedef void (*TaskFn)(Actor *);

/* Object type descriptor from the Task_DescTable[id >> 8][id & 0xFF] table
   (Task_Create, Task_Run): callbacks and the two buffer sizes. */
typedef struct {
    /* 0x00 */ TaskInitFn init;
    /* 0x04 */ TaskFn update;
    /* 0x08 */ TaskFn destroy;
    /* 0x0C */ TaskFn draw;
    /* 0x10 */ int workSize;
    /* 0x14 */ int auxSize;
} TaskDesc;

/* 5-byte slot descriptor walked by Pad_AllocActPower (PadPort field_4). */
typedef struct {
    u_char _pad0[2];
    /* 0x02 */ u_char size;
    /* 0x03 */ u_char curr;
    u_char _pad4;
} PadActSlot;

/* Argument to Pad_CalcInfoBufSize (byte/half fields deep in a large record). */
typedef struct PadPort {
    /* 0x00 */ int modeTable;
    /* 0x04 */ PadActSlot *actTable;
    /* 0x08 */ int combTable;
    /* 0x0C */ struct PadPort *field_C;
    /* 0x10 */ void *field_10;
    /* 0x14 */ void (*sendInfoHook)(void *);
    /* 0x18 */ int (*parseInfoHook)(void *);
    u_char _pad1C[0xC];
    /* 0x28 */ u_char *actData;
    /* 0x2C */ u_char *sendParams;
    /* 0x30 */ u_char *padBuf;
    /* 0x34 */ u_char actDataLen;
    /* 0x35 */ u_char rxLen;
    /* 0x36 */ u_char sendParamCount;
    /* 0x37 */ u_char sendCmd;
    /* 0x38 */ u_char field_38;
    /* 0x39 */ u_char field_39;
    u_char _pad3A[0x2];
    /* 0x3C */ volatile u_char *rxBuf;
    /* 0x40 */ u_char *field_40;
    /* 0x44 */ volatile u_char rxPos;
    /* 0x45 */ u_char xferPos;
    /* 0x46 */ u_char infoStep;
    /* 0x47 */ u_char infoIndex;
    u_char _pad48[0x1];
    /* 0x49 */ u_char state;
    /* 0x4A */ u_char retryCount;
    u_char _pad4B[0x1];
    /* 0x4C */ int errorCount;
    /* 0x50 */ u_char field_50;
    u_char _pad51[0x6];
    /* 0x57 */ u_char actEnabled[6];
    /* 0x5D */ u_char actAlign[6];
    /* 0x63 */ u_char infoBuf[0x80];
    /* 0xE3 */ u_char modeCount;
    /* 0xE4 */ u_char curModeIndex;
    u_char _padE5[0x1];
    /* 0xE6 */ u_short field_E6;
    /* 0xE8 */ u_char padType;
    /* 0xE9 */ u_char actCount;
    /* 0xEA */ u_char combCount;
    /* 0xEB */ u_char field_EB;
    /* 0xEC */ u_short combInfoSize;
    /* 0xEE */ u_short field_EE;
} PadPort;

/* Rotation halfwords as consumed by RotMatrixYXZ, including the resource pad. */
typedef struct {
    short values[4];
} GfxRotation;

/* XY is also compared as a packed word; both views belong to the same object. */
typedef union {
    GfxRotation angles;
    int xy;
} GfxPartRotation;

/* Zero-terminated 0x28-byte parts resource record, shared by menus and battle. */
typedef struct {
    int fileId;
    short x;
    short y;
    u_char _pad08[3];
    u_char otLayer;
    u_char palette;
    u_char frame;
    u_char unscaled;
    u_char visible;
    int scaleX;
    int scaleY;
    u_char _pad18[4];
    int groupMask;
    GfxPartRotation rotation;
} GfxPart;

/* Pad_Update destination record (stride 0x40): 14 word slots filled from
 * Pad_GetButtonState, three short copies at 0x38/0x3A/0x3C, and a flag at 0x3E. */
typedef struct {
    /* 0x00 */ int right;
    /* 0x04 */ int left;
    /* 0x08 */ int up;
    /* 0x0C */ int down;
    /* 0x10 */ int circle;
    /* 0x14 */ int cross;
    /* 0x18 */ int square;
    /* 0x1C */ int triangle;
    /* 0x20 */ int r1;
    /* 0x24 */ int r2;
    /* 0x28 */ int l1;
    /* 0x2C */ int l2;
    /* 0x30 */ int select;
    /* 0x34 */ int start;
    /* 0x38 */ u_short held;
    /* 0x3A */ u_short pressed;
    /* 0x3C */ u_short repeat;
    /* 0x3E */ short connected;
} PadState; /* size 0x40 */

/* Pad_Update control record (stride 0x22): field_0 is an enable flag, the
 * high nibble of field_1 selects the active mode. */
typedef struct {
    /* 0x0 */ u_char status;
    /* 0x1 */ u_char padType;
    u_char _pad2[0x20];
} PadBuf; /* size 0x22 */

/* Command block D_80062C18 handed to SpuSetReverbModeParam: field_0 is the command
 * id, the remaining fields are its arguments. */
typedef struct {
    /* 0x00 */ int mask;
    /* 0x04 */ int mode;
    /* 0x08 */ short depthLeft;
    /* 0x0A */ short depthRight;
    /* 0x0C */ int delay;
    /* 0x10 */ int feedback;
} SpuReverbAttr; /* size 0x14 */

int SpuSetReverbModeParam(SpuReverbAttr *cmd);

/* By-value argument block of the SsSepOpen handler table entries
 * (void handler(short, short, short, HandlerArg)). It starts in $a3 and continues on
 * the caller's stack, so the callee homes $a3 to keep it contiguous. Only the
 * fields matched so far are named. */
typedef struct {
    /* 0x00 */ u_char prior;
    /* 0x01 */ u_char mode;
    u_char _pad02[0x04];
    /* 0x06 */ u_char min;
    /* 0x07 */ u_char max;
    u_char _pad08[0x01];
    /* 0x09 */ u_char vibT;
    /* 0x0A */ u_char porW;
    u_char _pad0B[0x05];
    /* 0x10 */ u_short adsr1;
    /* 0x12 */ u_short adsr2;
    u_char _pad14[0x10];
    /* 0x24 */ int data;
} HandlerArg;

/* Element of the per-slot arrays Snd_SeqScores[slot] (stride 0xB0), indexed
 * Snd_SeqScores[a0][a1] by the SsSepOpen handler table and _SsSndStop. */
typedef struct {
    u_char *readPos;        /* 0x00 */
    u_char *volatile seqStart; /* 0x04 */
    int loopPos;        /* 0x08 */
    u_char *volatile field_C; /* 0x0C */
    int field_10;       /* 0x10 */
    u_char  playMode;       /* 0x14 */
    u_char  inLoop;       /* 0x15 */
    u_char  runningStatus;       /* 0x16 */
    u_char  channel;       /* 0x17 */
    u_char  rpn1;       /* 0x18 */
    u_char  rpn2;       /* 0x19 */
    u_char  nrpn1;       /* 0x1A */
    u_char  nrpn2;       /* 0x1B */
    u_char  loopCountPending;       /* 0x1C */
    u_char  nrpnLoopCount;       /* 0x1D */
    u_char  rpnCount;       /* 0x1E */
    u_char  nrpnCount;       /* 0x1F */
    u_char  loopCount;       /* 0x20 */
    u_char  playCount;       /* 0x21 */
    signed char  nextSeqAccess;       /* 0x22 */
    u_char  nextSepNo;       /* 0x23 */
    u_char  rhythmN;       /* 0x24 */
    u_char  rhythmD;       /* 0x25 */
    signed char  vabId;       /* 0x26 */
    u_char  panpot[0x10]; /* 0x27 */
    u_char  programs[0x10]; /* 0x37 */
    u_char  _p47[0x1];      /* 0x47 */
    short fadeVol;       /* 0x48 */
    short fadeVolDone;       /* 0x4A */
    short field_4C;       /* 0x4C */
    short tempoStep;       /* 0x4E */
    short resolution;       /* 0x50 */
    short field_52;       /* 0x52 */
    short field_54;       /* 0x54 */
    short field_56;       /* 0x56 */
    u_short volL;       /* 0x58 */
    u_short volR;       /* 0x5A */
    short curVolL;       /* 0x5C */
    short curVolR;       /* 0x5E */
    short channelVol[0x10]; /* 0x60 */
    short muteMask;       /* 0x80 */
    u_char  _p82[0x2];      /* 0x82 */
    int startDelta;       /* 0x84 */
    int elapsedTicks;       /* 0x88 */
    int tempo;       /* 0x8C */
    int deltaValue;       /* 0x90 */
    int tempoCur;       /* 0x94 */
    int flags;       /* 0x98 */
    int fadeFrames;       /* 0x9C */
    int fadeFrame;       /* 0xA0 */
    int field_A4;       /* 0xA4 */
    int tempoFrames;       /* 0xA8 */
    int tempoTarget;       /* 0xAC -> size 0xB0 */
} SndSeqScore;

/* Bit-flag block pointed to by D_8004FC68; D_8004FC70[] holds the masks
 * StartRCnt / StopRCnt set and clear in field_4. */
typedef struct {
    /* 0x00 */ int stat;
    /* 0x04 */ int mask;
} IrqRegs;

/* Callback table reached through D_8004FB80; the ResetCallback..80030DF8
 * wrappers forward their arguments to one slot each. */
typedef struct {
    /* 0x00 */ void (*fn_0)();
    /* 0x04 */ void (*fn_4)();
    /* 0x08 */ void (*fn_8)();
    /* 0x0C */ void (*fn_C)();
    /* 0x10 */ void (*fn_10)();
    /* 0x14 */ void (*fn_14)();
    /* 0x18 */ void (*fn_18)();
} IntrCallbackTable;

/* Status block polled through Pad_SioRegs (Pad_WaitSioRx spins on bit 1 of
 * field_4). */
typedef struct {
    /* 0x00 */ volatile u_char data;
    u_char _pad01[0x3];
    /* 0x04 */ volatile u_short stat;
    u_char _pad06[0x2];
    /* 0x08 */ u_short mode;
    /* 0x0A */ u_short ctrl;
    u_char _pad0C[0x2];
    /* 0x0E */ u_short baud;
} SioRegs;

/* Object reached through Menu_Ctx; Menu_SubMenuInit clears field_35C. */
typedef struct {
    /* 0x000 */ u_int flags;
    /* 0x004 */ u_int elapsed;
    u_char _pad008[0x100];
    /* 0x108 */ short itemId;
    /* 0x10A */ short bagSlot;
    u_char _pad10C[0x4];
    /* 0x110 */ u_char *selRecord;
    /* 0x114 */ u_char *pickedRecords[3];
    /* 0x120 */ short pickCount;
    /* 0x122 */ short pickConfirmed;
    /* 0x124 */ short subMenuCursor;
    /* 0x126 */ short transferDone;
    /* 0x128 */ DigiRosterEntry *transferRecord;
    u_char _pad12C[0x230];
    /* 0x35C */ short pickResult;
    /* 0x35E */ short confirmed;
    /* 0x360 */ short topMenuResult;
} MenuCtx;

/* Element of D_800624E8[] (stride 0x38); vmNoiseOff clears a slot. */
typedef struct {
    /* 0x00 */ short vagIdx;
    /* 0x02 */ u_short age;
    /* 0x04 */ short pitch;
    /* 0x06 */ u_short envx;
    /* 0x08 */ short vol;
    /* 0x0A */ u_char pan;
    u_char _pad0B;
    /* 0x0C */ short channel;
    /* 0x0E */ short note;
    /* 0x10 */ short seqSepNo;
    /* 0x12 */ short progIdx;
    /* 0x14 */ short prog;
    /* 0x16 */ short tone;
    /* 0x18 */ short vabId;
    /* 0x1A */ short prior;
    u_char _pad1C[0x1];
    /* 0x1D */ signed char keyStat;
    /* 0x1E */ short field_1E;
    /* 0x20 */ short field_20;
    /* 0x22 */ short field_22;
    /* 0x24 */ short field_24;
    /* 0x26 */ short field_26;
    u_char _pad28[0x2];
    /* 0x2A */ short field_2A;
    /* 0x2C */ short field_2C;
    /* 0x2E */ short field_2E;
    /* 0x30 */ short field_30;
    /* 0x32 */ short field_32;
    u_char _pad34[0x2];
    /* 0x36 */ short field_36;
} SndVoice; /* size 0x38 */

/* Hook pair at D_8004FC50; _SsTrapIntrVSync calls the optional fn_4, then fn_0. */
typedef struct {
    /* 0x00 */ void (*fn_0)(void);
    /* 0x04 */ void (*fn_4)(void);
} SsVSyncHooks;

/* Object passed to the D_80048E30 callback by func_800266D0; field_3C points at
 * a status byte cleared after the call. */
typedef struct {
    u_char _pad00[0xC];
    /* 0x0C */ struct PadSioSlot *field_C;
    /* 0x10 */ void *field_10;
    u_char _pad14[0x1C];
    /* 0x30 */ u_char *padBuf;
    u_char _pad34[0x3];
    /* 0x37 */ u_char sendCmd;
    /* 0x38 */ u_char field_38;
    /* 0x39 */ u_char field_39;
    u_char _pad3A[0x2];
    /* 0x3C */ u_char *rxBuf;
    /* 0x40 */ u_char *field_40;
    /* 0x44 */ u_char rxPos;
    /* 0x45 */ u_char xferPos;
} PadPortSio;

/* View of *Dung_StatePtr (main DungState) as this overlay uses it. */
typedef struct {
    /* 0x00 */ short cols;
    /* 0x02 */ short rows;
    /* 0x04 */ short field_4;
    u_char _pad06[0x04];
    /* 0x0A */ short wallStyle;
    /* 0x0C */ u_char hazardLevel;
    /* 0x0D */ u_char nameLen;      /* count of name bytes (Stg40_ApplyFloorLayout) */
    /* 0x0E */ u_char name[16];
    u_char _pad1E[0x02];
} Stg40FloorHeader;

typedef struct {
    /* 0x00 */ short ids[11];
    /* 0x16 */ short count;       /* count used by Stg40_TurnQueueNext */
    /* 0x18 */ short capacity;
    /* 0x1A */ short cursor;       /* index into ids */
} Stg40TurnQueue;

/* Map position block inside Stg40Ent48 (at 0x18); the x/y pair is also compared as one word
 * (Stg40_FindObjAtSameTile). Passed to Stg40_ScrollFollow / Stg40_ScrollToFollow. */
typedef struct {
    union {
        /* 0x00 */ int tileXY;
        /* 0x00 */ S16Pair pair;
    } u0;
    /* 0x04 */ S16Pair prevTile;
    /* 0x08 */ short moveFramesLeft;
    /* 0x0A */ short moveFrames;
    /* 0x0C */ int posX;
    /* 0x10 */ int posY;
    /* 0x14 */ int height;
    /* 0x18 */ int fallSpeed;
    /* 0x1C */ short moving;
    /* 0x1E */ u_short moveFlags;
} Stg40Loc;

/* Element of DungState.ents (stride 0x48, 41 entries; Stg40_RevealAllEnts). */
typedef struct {
    /* 0x00 */ int flags;
    /* 0x04 */ short digiId;
    /* 0x06 */ u_char field_6;
    /* 0x07 */ u_char turnId;
    /* 0x08 */ u_char kind;         /* kind, switched on by Stg40_FixtureUpdate */
    /* 0x09 */ u_char spawnKind;
    /* 0x0A */ u_char roomId;
    /* 0x0B */ u_char octant;         /* heading octant (Stg40_ObjStepMove) */
    /* 0x0C */ short heading;        /* current heading, turns toward targetHeading */
    /* 0x0E */ u_short targetHeading;
    /* 0x10 */ u_char *params;
    /* 0x14 */ Actor *actor;
    /* 0x18 */ Stg40Loc loc;
    /* 0x38 */ int scaleX;
    /* 0x3C */ int scaleY;
    /* 0x40 */ int scaleZ;
    u_char _pad44[0x04];
} Stg40Ent48;

/* x, y, value byte triple (DungState.trapCells; Stg40_ApplyTrapCells, Stg40_PickRandomPoint). */
typedef struct {
    /* 0x0 */ u_char x;
    /* 0x1 */ u_char y;
    /* 0x2 */ u_char kind;
} Stg40CellPoint;

/* Entries collected by Stg40_CheckEncounter (DungState.encounterList). */
typedef struct {
    /* 0x00 */ Stg40Ent48 *ents[8];
    /* 0x20 */ short count;       /* count */
} Stg40EncounterList;

/* 0x14-byte row of file 0xE20000A (Stg40_InitDungeonEntry). */
typedef struct {
    /* 0x00 */ short dungFileId;
    /* 0x02 */ short sndSlotContent;
    /* 0x04 */ short bgmId;
    /* 0x06 */ short bgmSet;
    /* 0x08 */ short battleBgmId;      /* sound id (Stg40_BeginTransition) */
    /* 0x0A */ short battleBgmSet;      /* sound arg (Stg40_BeginTransition) */
    /* 0x0C */ int floorTexId0;
    /* 0x10 */ int floorTexId1;
} Stg40DungEntry;

/* Dungeon status effects of the tamer's party (Stg40_TickStatusEffects walks them through one pointer). */
typedef struct {
    /* 0x00 */ int statusFlags;     /* bit 0 tested by Stg40_PlayerInput */
    /* 0x04 */ u_char confusionTurn;
    /* 0x05 */ u_char bugLevels[3];     /* bit bug, energy bug, return bug level */
    /* 0x08 */ u_char memBugCount;      /* count of memBugLevels */
    /* 0x09 */ u_char memBugLevels[12]; /* Bug_CompactMemBugs keeps the nonzero ones in front */
    /* 0x15 */ u_char bindTurns;
    u_char _pad16[0x02];
} DungStatus; /* size 0x18 */

/* Dung_State: the dungeon session (floor, entities, bugs, encounter state), main .bss, reached through
   Dung_StatePtr. STAG4000 fills it; main menus read the bug levels; STAG3000 reads floorSpecialty/giftLevel. */
typedef struct {
    /* 0x000 */ u_char entryMode;
    /* 0x001 */ u_char transitionReq;
    /* 0x002 */ u_char freeze;
    /* 0x003 */ u_char floor;
    /* 0x004 */ u_char floorLayout;
    /* 0x005 */ u_char field_5;
    /* 0x006 */ u_char fromMode32B;
    /* 0x007 */ u_char beetleDown;
    /* 0x008 */ int dungFileId;
    /* 0x00C */ short entCount;       /* count of live ents entries (Stg40_FindObjAtSameTile) */
    /* 0x00E */ short partyCount;       /* count of parties records (Stg40_AddEntity) */
    /* 0x010 */ short chestCount;      /* count of chests pairs (Stg40_SpawnChests) */
    /* 0x012 */ short hazardCount;      /* count of hazards pairs (Stg40_AddEntity) */
    /* 0x014 */ short trapCount;      /* count of live trapCells entries (Stg40_ApplyTrapCells) */
    u_char _pad016[0x02];
    /* 0x018 */ Stg40Ent48 ents[41];
    /* 0xBA0 */ DungStatus status;
    /* 0xBB8 */ u_char parties[9][0x1C]; /* per-entry data of kind 1 (Stg40_AddEntity) */
    u_char _padCB4[0xCCE - 0xCB4];
    /* 0xCCE */ u_char chests[12][2];
    u_char _padCE6[0x02];
    /* 0xCE8 */ u_char hazards[16][2]; /* per-entry data of kinds 5..12 (Stg40_AddEntity) */
    /* 0xD08 */ Stg40CellPoint trapCells[100];
    /* 0xE34 */ Stg40FloorHeader defaultFloorHdr;
    /* 0xE54 */ Stg40FloorHeader *floorHdr;
    /* 0xE58 */ void *cells;
    /* 0xE5C */ int revealedRooms[8];
    /* 0xE7C */ u_char visitedBits[0x180];
    /* 0xFFC */ Stg40TurnQueue turnQueue;
    /* 0x1018 */ Stg40EncounterList encounterList;
    u_char _pad103C[0x01];
    /* 0x103D */ u_char floorSpecialty;
    /* 0x103E */ u_short partyPointsPerLevel;
    /* 0x1040 */ short giftLevel;
    u_char _pad1042[0x02];
    /* 0x1044 */ Stg40DungEntry dungeon; /* row of file 0xE20000A picked by dungeonIdx */
    /* 0x1058 */ short dungeonIdx;
    u_char _pad105A[0x02];
    /* 0x105C */ int floorTexId0;
    /* 0x1060 */ int floorTexId1;
    /* 0x1064 */ Stg40Loc *scrollTarget;
    /* 0x1068 */ Stg40Loc *playerLoc;
    u_char _pad106C[0x1080 - 0x106C];
} DungState; /* size 0x1080: Save_GameState follows, 8-aligned */

/* Sound state block at D_80062D18 (splat splits it into small byte symbols);
 * note2pitch2 indexes the D_80062D08 table with field_7 * 16 + field_C. */
typedef struct {
    /* 0x00 */ signed char tones;
    /* 0x01 */ signed char vabId;
    /* 0x02 */ signed char note;
    /* 0x03 */ signed char field_3;
    /* 0x04 */ signed char vol;
    /* 0x05 */ u_char pan;
    /* 0x06 */ signed char prog;
    /* 0x07 */ signed char progIdx;
    u_char _pad8[0x2];
    /* 0x0A */ signed char mvol;
    /* 0x0B */ u_char mpan;
    /* 0x0C */ u_char tone;
    /* 0x0D */ signed char toneVol;
    /* 0x0E */ u_char tonePan;
    /* 0x0F */ u_char tonePrior;
    /* 0x10 */ u_char toneCenter;
    /* 0x11 */ u_char toneShift;
    /* 0x12 */ u_char toneMode;
    u_char _pad13[0x1];
    /* 0x14 */ short seqSepNo;
    /* 0x16 */ short vagIdx;
    /* 0x18 */ short voice;
} SndVmCur;

/* 0x20-byte record in the table D_80062D08 points at. */
typedef struct {
    /* 0x00 */ u_char prior;
    /* 0x01 */ u_char mode;
    /* 0x02 */ u_char vol;
    /* 0x03 */ u_char pan;
    /* 0x04 */ u_char center;
    /* 0x05 */ u_char shift;
    /* 0x06 */ u_char min;
    /* 0x07 */ u_char max;
    /* 0x08 */ u_char vibW;
    /* 0x09 */ u_char vibT;
    /* 0x0A */ u_char porW;
    /* 0x0B */ u_char porT;
    /* 0x0C */ u_char pbmin;
    /* 0x0D */ u_char pbmax;
    u_char _padE[0x2];
    /* 0x10 */ u_short adsr1;
    /* 0x12 */ u_short adsr2;
    /* 0x14 */ u_short prog;
    /* 0x16 */ u_short vag;
    u_char _pad18[0x8];
} VagAtr;

/* Two-word state Menu_NameEntryInit copies into the head of MenuNameEntryWork. */
typedef struct {
    /* 0x0 */ int mode;
    /* 0x4 */ int rosterIndex;
} MenuNameEntryArg;

/* SetDrawMove builds a GPU move-image packet (PsyQ SetDrawMove shape):
 * RECT is the 16-bit source rectangle, DR_MOVE the tagged packet. */
typedef struct {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
    /* 0x4 */ short w;
    /* 0x6 */ short h;
} RECT;
typedef struct {
    /* 0x00 */ u_char _pad00[3];
    /* 0x03 */ u_char len;
    /* 0x04 */ u_int code[5];
} DR_MOVE;

/* Status words behind Pad_IntrRegs; Pad_VBlankIrqVerify checks bit 0 of both. */
typedef struct {
    /* 0x00 */ int iStat;
    /* 0x04 */ int iMask;
} IntrRegs;

/* State block at D_80062F80 armed by MemCardAccept (field_0 = 2, arg in
 * field_10) before it pushes Card_AcceptTask as a state handler. */
typedef struct {
    /* 0x00 */ int cmd;
    /* 0x04 */ int result;
    /* 0x08 */ int done;
    /* 0x0C */ int field_C;
    /* 0x10 */ int chan;
    /* 0x14 */ int fd;
    /* 0x18 */ int offset;
    /* 0x1C */ int size;
    /* 0x20 */ int buf;
    /* 0x24 */ u_char path[0x20];
    /* 0x44 */ int callback;
    /* 0x48 */ int field_48[2];
    /* 0x50 */ int vsyncCount[2];
} CardState;

/* Stack command block passed to SpuSetCommonAttr (built by SsSetSerialAttr /
 * 80035024 / 800356D4): field_0 is a command/flag word. */
typedef struct {
    /* 0x00 */ int mask;
    /* 0x04 */ short mvolLeft;
    /* 0x06 */ short mvolRight;
    /* 0x08 */ short mvolmodeLeft;
    /* 0x0A */ short mvolmodeRight;
    u_char _pad0C[0x04];
    /* 0x10 */ short cdVolLeft;
    /* 0x12 */ short cdVolRight;
    /* 0x14 */ int cdReverb;
    /* 0x18 */ int cdMix;
    /* 0x1C */ short extVolLeft;
    /* 0x1E */ short extVolRight;
    /* 0x20 */ int extReverb;
    /* 0x24 */ int extMix;
} SpuCommonAttr;
void SpuSetCommonAttr(SpuCommonAttr *);

/* Two-word header SpuInitMalloc fills and publishes through Spu_MemList. */
typedef struct {
    /* 0x0 */ u_int addr;
    /* 0x4 */ int size;
} SpuMallocRec;

/* (id, arg) pair; Flag_ApplySets walks six of them, -1 id = unused slot. */
typedef struct {
    /* 0x0 */ short flag;
    /* 0x2 */ short value;
} FlagSetPair;

/* State blocks reset by func_8002ADE4. */
typedef struct {
    /* 0x0 */ short field_0;
    /* 0x2 */ u_char dither;
    /* 0x3 */ u_char field_3;
    /* 0x4 */ u_char field_4;
} St6191C;

typedef struct {
    /* 0x0 */ short xRes;
    /* 0x2 */ short yRes;
    u_char _pad04[0x08];
    /* 0xC */ u_char interlace;
    /* 0xD */ u_char vramMode;
} GfxScreenMode;

/* 16-byte slot record in the D_80062CFC array. */
typedef struct {
    /* 0x0 */ u_char tones;
    /* 0x1 */ u_char mvol;
    /* 0x2 */ u_char prior;
    /* 0x3 */ u_char mode;
    /* 0x4 */ u_char mpan;
    u_char _pad05[0x1];
    /* 0x6 */ u_short attr;
    /* 0x8 */ u_char reserved1;
    u_char _pad09[0x03];
    /* 0xC */ u_short vagLo;
    /* 0xE */ u_short vagHi;
} SndProgAtr;

/* short pair at D_80061900 filled by GsInit3D and handed to GsSetDrawBuffOffset. */
typedef struct {
    /* 0x0 */ short field_0;
    /* 0x2 */ short field_2;
} Pair61900;

/* GPU drawing environment (libgpu DRAWENV layout, 0x1C head); filled by
   SetDefDrawEnv. */
typedef struct {
    /* 0x00 */ short clip_x;
    /* 0x02 */ short clip_y;
    /* 0x04 */ short clip_w;
    /* 0x06 */ short clip_h;
    /* 0x08 */ short ofs[2];
    /* 0x0C */ short tw_x;
    /* 0x0E */ short tw_y;
    /* 0x10 */ short tw_w;
    /* 0x12 */ short tw_h;
    /* 0x14 */ u_short tpage;
    /* 0x16 */ u_char dtd;
    /* 0x17 */ u_char dfe;
    /* 0x18 */ u_char isbg;
    /* 0x19 */ u_char r0;
    /* 0x1A */ u_char g0;
    /* 0x1B */ u_char b0;
    /* 0x1C */ u_int dr_env[16];
} DrawEnv;

/* Zero-terminated list entry walked by Text_PrintIdList: low 12 bits of `key` pick
   the 0x1FD resource, bits 12-15 are mode flags; `h` is forwarded by value. */
typedef struct {
    /* 0x0 */ int key;
    /* 0x4 */ Halves h;
} TextIdListEntry;

/* Global D_8004EAF8: one-shot stream state opened by restartIntr. */
typedef struct {
    /* 0x00 */ u_short interruptsInitialized;
    /* 0x02 */ u_short inInterrupt;
    /* 0x04 */ int handlers[11];
    /* 0x30 */ u_short enabledInterruptsMask;
    /* 0x32 */ u_short savedMask;
    /* 0x34 */ int savedPcr;
    /* 0x38 */ int buf[12];
    /* 0x68 */ int stack[0x3EC];
    /* 0x1018 */ int stack_top[0x14];
} IntrEnv;

/* Work block (Actor.work) of the actor state machine Text_PortraitTask:
 * field_8 = step counter, field_C = pose id, field_10 = delay, field_14 = sub. */

/* Three status bytes at D_8004E9A4 reset by CD_flush (field_0 = 2,
 * field_1/field_2 cleared). */
typedef struct {
    /* 0x00 */ u_char syncIntr;
    /* 0x01 */ u_char readyIntr;
    /* 0x02 */ u_char endIntr;
    /* 0x03 */ u_char _pad3[6];
} CdIntrStatus;

/* Word pair at *D_80048DF0: PadStartCom writes -2 to 0x0 and sets bit 0 of 0x4. */
typedef struct {
    /* 0x0 */ volatile int stat;
    /* 0x4 */ volatile int mask;
} Reg48DF0;

/* Two-word state D_80060058, cleared by PadStartCom. */
typedef struct {
    /* 0x0 */ int field_0;
    /* 0x4 */ int field_4;
} State60058;

/* 0x10-byte state block at D_8004FDCC cleared by _SpuInit. */
typedef struct {
    /* 0x0 */ int mode;
    /* 0x4 */ short depthLeft;
    /* 0x6 */ short depthRight;
    /* 0x8 */ int delay;
    /* 0xC */ int feedback;
} SpuReverbState;

/* 0x38-byte record in the table at D_800624F8 (field_0 = id, matched by
 * _SsVmSeqKeyOff). */
typedef struct {
    /* 0x00 */ short field_0;
    u_char _pad2[0x36];
} SndVoiceField;

/* 0x28-byte model part record; lists end at field_0 == 0 (Menu_SetPartsGridPos, Gfx_SetPartsPalette). */

/* Static GPU packets at D_80048F9C; the VRAM-to-VRAM move packet (tag, GP0
 * 0x80 command, source xy, destination xy, size) starts at 0xC. */
typedef struct {
    /* 0x00 */ u_short vramH[3][2];
    /* 0x0C */ u_int move[5];
} Pkt48F9C;

/* Register block reached through the pointer at D_800506BC. */
typedef struct {
    u_char _pad0[0xA];
    /* 0xA */ short ctrl;
} Reg506BC;

/* GPU display environment (libgpu DISPENV layout) at D_80061968, set up by
   func_8002ACC8 and applied by PutDispEnv. */
typedef struct {
    /* 0x00 */ RECT disp;
    /* 0x08 */ RECT screen;
    /* 0x10 */ u_char isinter;
    /* 0x11 */ u_char isrgb24;
    /* 0x12 */ u_char pad0;
    /* 0x13 */ u_char pad1;
} DispEnv;

/* 16-byte GPU fill-rectangle packets at D_800618D0, one per display buffer
 * (libgpu BLK_FILL shape): tag, r g b code, x0 y0 w h. */
typedef struct {
    /* 0x0 */ u_char tag[3];
    /* 0x3 */ u_char len;
    /* 0x4 */ u_char r;
    /* 0x5 */ u_char g;
    /* 0x6 */ u_char b;
    /* 0x7 */ u_char code;
    /* 0x8 */ u_short x0;
    /* 0xA */ u_short y0;
    /* 0xC */ u_short w;
    /* 0xE */ u_short h;
} BlkFill618D0;

/* State block at D_8005CCF8; field_60 selects the row of the slot tables
 * read by Gpu_SetLayerOtPtrs. */
typedef struct {
    u_char _pad0[0x60];
    /* 0x60 */ int otLayout;
} Mode5CCF8;

/* Seven camera parameters copied from Menu_DigiStatusView into status-menu work. */
typedef struct {
    int w[7];
} Prm1C;

/* Per-channel hook table Snd_MarkCallbacks[ch][16] run by _SsContNrpn1. */
typedef void (*Hook33424)(short, short, u_char);

/* One 6-byte icon grid cell: item id, count, sound/effect arg. */
typedef struct {
    /* 0x0 */ u_short itemId;
    /* 0x2 */ short count;
    /* 0x4 */ short bagSlot;
} MenuItemCell;

/* Icon grid page: 16 sprite slots, item count/page at 0x6C/0x6E, 6-byte
   cells from 0x72 (id, count) and 4-byte count text buffers at 0x702. */
typedef struct {
    /* 0x000 */ int texts[21]; /* item cells 0..15, message 16, description 17, labels 19..20 */
    /* 0x054 */ S16Pair cursor;
    /* 0x058 */ MenuGridLayout gridLayout;
    /* 0x064 */ short menuMode;
    /* 0x066 */ short nextTaskIdx;
    /* 0x068 */ int fade;
    /* 0x06C */ short itemCount;
    /* 0x06E */ short scrollRow;
    /* 0x070 */ short hasItems;
    /* 0x072 */ MenuItemCell cells[280];
    /* 0x702 */ u_char countText[16][4];
} MenuItemWork;

/* 0x64-stride zero-terminated table (Cd_GetFileOrNull(0xC6F)) searched by
 * Enemy_FindSetById for the record whose leading id byte matches. */

/* Status word pair behind the D_800506C0 pointer (func_8003D850). */
typedef struct {
    /* 0x00 */ int stat;
    /* 0x04 */ int mask;
} Flags506C0;

/* Actor work block read by Menu_StatusDraw. */
typedef struct {
    /* 0x00 */ int texts[26]; /* labels 0..15, list 16..21, bugs 22..25 */
    u_char _pad68[4];
    /* 0x6C */ short mode;
    u_char _pad6E[2];
    /* 0x70 */ int scale;
    /* 0x74 */ const void *textArgs[11];
    /* 0xA0 */ DigiRosterEntry *digiList[3];
    /* 0xAC */ short digiCount;
} MenuStatusWork;

/* Enemy reward and four AI rules, filled by Enemy_InitRosterEntry (0x12 bytes). */
typedef struct {
    short bits;
    u_char skillIds[3];
    u_char conditions[4];
    u_char actionKinds[4];
    u_char targetModes[4];
    u_char _pad11;
} EnemyAi;

/* Retail's fourth rule reads byte +5 (conditions[0]) as its skill ID.
 * Read the complete record's byte representation, rather than indexing past
 * skillIds[3]. Some retail enemy sets actually use this fourth skill rule. */
static inline int Enemy_GetAiSkill(const EnemyAi *ai, int rule) {
    return ((const u_char *)ai)[2 + rule];
}

/* Gfx_DrawPartSprites: sprite-list record (arg0), its 0x10-stride part list, the
 * Gfx_TexSlots texture slot view and the SPRT + DR_TPAGE packets it emits. */

typedef struct {
    /* 0x0 */ int fileId;
    /* 0x4 */ u_short x;
    /* 0x6 */ u_short y;
    /* 0x8 */ CVECTOR color;
    /* 0xC */ u_char clutRow;
    /* 0xD */ u_char partGroup;
    u_char _padE[2];
    /* 0x10 */ int scaleX;
    /* 0x14 */ int scaleY;
} GfxPartSprite;

typedef struct {
    /* 0x0 */ u_char u;
    /* 0x1 */ u_char v;
    /* 0x2 */ u_short x;
    /* 0x4 */ u_short y;
    /* 0x6 */ u_char clutX;
    /* 0x7 */ u_char clutY;
    /* 0x8 */ u_char w;
    /* 0x9 */ u_char h;
    /* 0xA */ u_char clutRow;
    /* 0xB */ u_char blend;
    /* 0xC */ u_char frame;
    u_char _padD[3];
} GfxPartCell;

typedef struct {
    u_int addr : 24;
    u_int len : 8;
} GfxPartOTag;

typedef struct {
    /* 0x00 */ GfxPartOTag tag;
    /* 0x04 */ CVECTOR c;
    /* 0x08 */ short x0;
    /* 0x0A */ short y0;
    /* 0x0C */ u_char u0;
    /* 0x0D */ u_char v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ short w;
    /* 0x12 */ short h;
} Sprt1CE9C;

typedef struct {
    /* 0x0 */ GfxPartOTag tag;
    /* 0x4 */ u_int code;
} GfxPartDrTpage;

typedef union {
    Sprt1CE9C s;
    GfxPartDrTpage t;
} GfxPartPkt;

/* Primitive tag: next-pointer (24 bits) + word count (8 bits), PsyQ P_TAG shape. */
typedef struct {
    u_int addr : 24;
    u_int len : 8;
} Tag1F668;

/* Byte colour + GPU code, copied as a 4-byte unaligned struct. */
typedef struct {
    u_char r;
    u_char g;
    u_char b;
    u_char code;
} GfxQuadColor;

typedef struct {
    short x;
    short y;
} XY1F668;

/* Flat quad packet (PsyQ POLY_F4 shape). */
typedef struct {
    /* 0x00 */ Tag1F668 tag;
    /* 0x04 */ GfxQuadColor c;
    /* 0x08 */ XY1F668 xy[4];
} PolyF4_1F668; /* size 0x18 */

/* Draw-mode packet (PsyQ DR_MODE shape). */
typedef struct {
    /* 0x00 */ Tag1F668 tag;
    /* 0x04 */ u_int code[2];
} DrMode1F668; /* size 0xC */

/* Model-space vertex (PsyQ SVECTOR shape). */
typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} GfxQuadVert; /* size 0x8 */

/* Coordinate system GsInitCoordinate2 initialises (PsyQ GsCOORDINATE2 shape). */
typedef struct Coord1F668 {
    /* 0x00 */ int flg;
    /* 0x04 */ Mat1F668 coord;
    /* 0x24 */ Mat1F668 workm;
    /* 0x44 */ int param;
    /* 0x48 */ struct Coord1F668 *super;
    /* 0x4C */ struct Coord1F668 *sub;
} Coord1F668; /* size 0x50 */

/* Camera passed to the SDK GsSetRefView2 function. */
typedef struct {
    /* 0x00 */ int vpx;
    /* 0x04 */ int vpy;
    /* 0x08 */ int vpz;
    /* 0x0C */ int vrx;
    /* 0x10 */ int vry;
    /* 0x14 */ int vrz;
    /* 0x18 */ int rz;
    /* 0x1C */ Coord1F668 *super;
} GsRVIEW2;

/* 12-byte heap block header (Mem_InitHeap): prev, next, in-use flag. */
typedef struct MemBlock {
    /* 0x0 */ struct MemBlock *prev;
    /* 0x4 */ struct MemBlock *next;
    /* 0x8 */ int tag;
} MemBlock;

typedef struct {
    int size;
    MemBlock *head;
} MemHeap;

typedef struct {
    int file;
    int channel;
} SkillShotXa;

/* 6-byte rank table at Digi_StateSortRank, indexed by DigiRosterEntry.field_0 (Digi_SortRoster). */
typedef struct {
    u_char sortRank[6];
} DigiSortRank;

/* Sys_State: the global frame/display state (Sys_Main, Sys_VSyncHandler,
 * Gpu_InitDoubleBuffer, Gpu_SetLayerOtPtrs, Gfx_DrawFade). Double-buffered draw and
 * display environments, frame counters, the game-mode request, the primitive packet
 * cursor (Gpu_PrimBufs[bufIndex]) and the eight ordering-table layers of the current
 * buffer. Unions keep each access at the C type the code reads it with. */
typedef struct {
    /* 0x000 */ int frameCount;
    /* 0x004 */ int vsyncWait;
    /* 0x008 */ int frameDelta;           /* vsyncs since the last frame, capped at 6 */
    /* 0x00C */ int field_C;
    /* 0x010 */ int fadeLevel;            /* Gfx_DrawFade quad intensity 0..0xFF */
    /* 0x014 */ int drawPass;             /* 0/1: which Task_TryRun pass of the frame */
    /* 0x018 */ int gameMode;
    /* 0x01C */ int nextGameMode;
    /* 0x020 */ int prevGameMode;
    /* 0x024 */ int modeArg;
    /* 0x028 */ int bufIndex;             /* double-buffer index (0/1) */
    /* 0x02C */ union {
        void *ptr;
        int addr;
        DR_MOVE *drMove;
    } packet;                            /* primitive packet cursor */
    /* 0x030 */ DrawEnv draw[2];          /* isbg/r0/g0/b0 set by Gpu_SetBgClearColor */
    /* 0x0E8 */ DispEnv disp[2];
    /* 0x110 */ union {
        int s;
        u_short lo;
    } centerX;                           /* half screen width */
    /* 0x114 */ union {
        int s;
        u_short lo;
    } centerY;                           /* half screen height */
    /* 0x118 */ int otLayerLen[8];        /* Gpu_OtLayerLens[mode][i] */
    /* 0x138 */ union {
        int *s[8];
        u_int *u[8];
        int addr[8];
    } otLayers;                          /* &Gpu_Ot.buffers[bufIndex] + Gpu_OtLayerOffsets[mode][i] */
} SysState; /* size 0x158 */
/* Clear rectangle for ClearImage. */
typedef struct {
    short x;
    short y;
    short w;
    short h;
} SysClearRect;

/* Menu work block behind Actor.work for the item-use menu (Menu_UseItemDirect..func_80015914). */
typedef struct {
    /* 0x00 */ int texts[34]; /* items 0..19, message 20, broken 21, label 22, name 23, labels 28..33 */
    /* 0x88 */ short cursor[2];
    /* 0x8C */ MenuGridLayout grid;
    /* 0x98 */ short useMode;
    u_char _pad9A[0x2];
    /* 0x9C */ int ramp;
} MenuItemUseWork;

/* Title/main menu work block behind Actor.work (Menu_TopMenuTask). */
typedef struct {
    /* 0x00 */ int texts[8];
    /* 0x20 */ short cursor[2];
    /* 0x24 */ MenuGridLayout grid;
    /* 0x30 */ short mode;
    /* 0x32 */ short selection;
    /* 0x34 */ int ramp;
} MenuTopWork;

typedef struct {
    /* 0x00 */ u_char useType;
    /* 0x01 */ u_char effectType;
    /* 0x02 */ short amount;
} ItemStatEffect;

/* One cached icon slot: resource id and last-use stamp. */
typedef struct {
    /* 0x0 */ int id;
    /* 0x4 */ int t;
} GfxImageCacheSlot;

/* Icon cache (work of the type-10 actor): layout plus 18 VRAM slots. */
typedef struct {
    /* 0x00 */ GfxTexSlot *sheet;
    /* 0x04 */ GfxImageCacheSlot slot[18];
} GfxImageCache;

/* TIM block: byte length, VRAM rectangle, pixel data. */
typedef struct {
    /* 0x0 */ int bnum;
    /* 0x4 */ short x;
    /* 0x6 */ short y;
    /* 0x8 */ short w;
    /* 0xA */ short h;
    /* 0xC */ u_int data[1];
} TimBlkData;

/* short coordinate pair written back by Gfx_FindOrLoadImageSlot. */
typedef struct {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
} GfxVramPos;

void Gfx_FindOrLoadImageSlot(int id, GfxTexSlot *out, GfxVramPos *pos, GfxVramPos *clut);

/* TIM info filled by GsGetTimInfo: pixel rect/data then CLUT rect/data. */
typedef struct {
    /* 0x00 */ u_int mode;
    /* 0x04 */ SysClearRect prect;
    /* 0x0C */ u_int *paddr;
    /* 0x10 */ SysClearRect crect;
    /* 0x18 */ u_int *caddr;
} GsIMAGE;

/* Model polygon sections share this header, followed by n quad or triangle
 * records. The four sections are translucent/opaque quads, then triangles. */
typedef struct GfxModelSection {
    int n;
} GfxModelSection;

/* Vertex/normal banks have a six-byte header followed by packed Vert6Pmv data. */
typedef struct GfxVectorBank {
    short count;
    short reserved[2];
} GfxVectorBank;

/* Offset tables follow this header: vertices, normals, polygons, then depths.
 * The first three tables are relocated to pointers once after loading. */
typedef struct GfxModelFile {
    u_char _pad00[0x04];
    /* 0x04 */ int relocated;
    /* 0x08 */ int count;
} GfxModelFile;

/* Gfx_DrawPartQuadsRot: POLY_FT4 packet (four 8-byte x/y/u/v/clut-or-tpage vertices)
 * and the vectors used by ApplyMatrixSV. */
typedef struct {
    /* 0x0 */ u_short x;
    /* 0x2 */ u_short y;
    /* 0x4 */ u_char u;
    /* 0x5 */ u_char v;
    /* 0x6 */ u_short extra;
} PolyFT4Vert;

typedef struct {
    /* 0x00 */ GfxPartOTag tag;
    /* 0x04 */ CVECTOR c;
    /* 0x08 */ PolyFT4Vert v[4];
} GfxPartPolyFT4;

/* Menu_SubMenuTask view of Actor.work: cursor/dims pairs at 0x28/0x2C (the dims
 * pair heads the 12-byte block), selection state at 0x38..0x40. */
typedef struct {
    /* 0x00 */ int texts[10]; /* title 0, options 1..9 */
    /* 0x28 */ short cursor[2];
    /* 0x2C */ MenuGridLayout grid;
    /* 0x38 */ short menuId;
    /* 0x3A */ short selection;
    /* 0x3C */ short optionsHidden;
    u_char _pad3E[0x02];
    /* 0x40 */ int ramp;
} MenuSubMenuWork;

/* Work shared by the status menu init, update and draw callbacks. */
typedef struct {
    /* 0x000 */ int texts[27]; /* labels 0..19, name 20, details 21..26 */
    u_char _pad6C[4];
    /* 0x070 */ MenuGridLayout grid;
    /* 0x07C */ short field_7C;
    u_char _pad7E[2];
    /* 0x080 */ int ramp;
    /* 0x084 */ DigiRosterEntry *digimon;
    /* 0x088 */ const void *textArgs[7]; /* species/type/rank/specialty, up to two parents, NULL */
    u_char _padA4[0xC];
    /* 0x0B0 */ Vec3 pos;
    /* 0x0BC */ u_short initRotY;
    u_char _padBE[2];
    /* 0x0C0 */ int modelFile;
    /* 0x0C4 */ int animFile;
    /* 0x0C8 */ int modelPhase;
    /* 0x0CC */ Prm1C view;
    /* 0x0E8 */ Coord1F668 coordinate;
    /* 0x138 */ short rot[3];
    u_char _pad13E[2];
    /* 0x140 */ short rotSpeed[3];
    u_char _pad146[2];
    /* 0x148 */ int field_148;
    /* 0x14C */ int modelScale;
} MenuDigiStatusWork; /* size 0x150, Menu_DigiStatusDesc.workSize */

/* libspu reverb register image (0x44 bytes): SpuSetReverbModeParam copies a preset
 * from D_800503E8[] and patches it, _spu_setReverbAttr writes it out. */
typedef struct {
    /* 0x00 */ u_int mask;
    /* 0x04 */ u_short dApf1;
    /* 0x06 */ u_short dApf2;
    /* 0x08 */ u_short vIir;
    /* 0x0A */ u_short vComb1;
    /* 0x0C */ u_short vComb2;
    /* 0x0E */ u_short vComb3;
    /* 0x10 */ u_short vComb4;
    /* 0x12 */ u_short vWall;
    /* 0x14 */ u_short vApf1;
    /* 0x16 */ u_short vApf2;
    /* 0x18 */ u_short mLSame;
    /* 0x1A */ u_short mRSame;
    /* 0x1C */ u_short mLComb1;
    /* 0x1E */ u_short mRComb1;
    /* 0x20 */ u_short mLComb2;
    /* 0x22 */ u_short mRComb2;
    /* 0x24 */ u_short dLSame;
    /* 0x26 */ u_short dRSame;
    /* 0x28 */ u_short mLDiff;
    /* 0x2A */ u_short mRDiff;
    /* 0x2C */ u_short mLComb3;
    /* 0x2E */ u_short mRComb3;
    /* 0x30 */ u_short mLComb4;
    /* 0x32 */ u_short mRComb4;
    /* 0x34 */ u_short dLDiff;
    /* 0x36 */ u_short dRDiff;
    /* 0x38 */ u_short mLApf1;
    /* 0x3A */ u_short mRApf1;
    /* 0x3C */ u_short mLApf2;
    /* 0x3E */ u_short mRApf2;
    /* 0x40 */ u_short vLIn;
    /* 0x42 */ u_short vRIn;
} SpuReverbRegs; /* size 0x44 */

/* SPU voice attribute block (libspu SpuVoiceAttr layout) _SsVmInit fills
 * and hands to SpuSetVoiceAttr. */
typedef struct {
    /* 0x00 */ u_int voice;
    /* 0x04 */ u_int mask;
    /* 0x08 */ short vol_l;
    /* 0x0A */ short vol_r;
    /* 0x0C */ short volmode_l;
    /* 0x0E */ short volmode_r;
    /* 0x10 */ short volx_l;
    /* 0x12 */ short volx_r;
    /* 0x14 */ u_short pitch;
    /* 0x16 */ u_short note;
    /* 0x18 */ u_short sample_note;
    /* 0x1A */ short envx;
    /* 0x1C */ u_int addr;
    /* 0x20 */ u_int loop_addr;
    /* 0x24 */ int a_mode;
    /* 0x28 */ int s_mode;
    /* 0x2C */ int r_mode;
    /* 0x30 */ u_short ar;
    /* 0x32 */ u_short dr;
    /* 0x34 */ u_short sr;
    /* 0x36 */ u_short rr;
    /* 0x38 */ u_short sl;
    /* 0x3A */ u_short adsr1;
    /* 0x3C */ u_short adsr2;
    u_char _pad3E[0x2];
} VAttr36C54; /* size 0x40 */

/* One DMA channel register block (MADR, BCR, CHCR) at D_8004FBF4[ch]. */
typedef struct {
    /* 0x0 */ u_int madr;
    /* 0x4 */ u_int bcr;
    /* 0x8 */ u_int chcr;
    u_char _padC[0x4];
} DmaChanRegs;

/* Horizontal display range pair per video standard and width class,
 * D_80048FE4[pad0][k] (PutDispEnv). */
typedef struct {
    /* 0x0 */ u_short lo;
    /* 0x2 */ u_short hi;
} DispHRange;

/* Graphics-debug state at D_80048F10 (SetGraphDebug / DrawSyncCallback): debug
 * type 0x0, level 0x2, reverse 0x3, and the saved word at 0xC. */
typedef struct {
    /* 0x00 */ u_char type;
    /* 0x01 */ u_char queMode;
    /* 0x02 */ u_char level;
    /* 0x03 */ u_char reverse;
    /* 0x04 */ short vramW;
    /* 0x06 */ short vramH;
    /* 0x08 */ int syncPending;
    /* 0x0C */ int drawSyncCb;
    /* 0x10 */ u_char draw[0x5C];
    /* 0x6C */ volatile DispEnv disp; /* cached display environment */
} GpuEnv;

/* Variable-size entry list returned by Cd_GetFileOrNull for Task_SpawnListFromFile: ends
 * at field_0 == -1, field_C is the byte size of the entry. */
typedef struct {
    /* 0x00 */ int taskId;
    u_char _pad4[8];
    /* 0x0C */ int size;
    /* 0x10 */ int args;
} TaskSpawnEntry;

extern int D_80061B40;
extern int D_80061B44;

/* 0xF0-byte slots at PadPortSio.field_C; Pad_SioStepRecvId hands slots 2 and 3 to the D_80048E30 callback. */
typedef struct PadSioSlot {
    /* 0x00 */ PadPortSio e;
    u_char _pad48[0xA0];
    /* 0xE8 */ u_char padType;
    u_char _padE9[0x7];
} PadSioSlot; /* size 0xF0 */

/* Stat-regen config returned by Item_GetEffectRec, read by Item_UseRecoverAll. */
typedef struct {
    /* 0x00 */ u_char useType;
    /* 0x01 */ u_char effectType;
    /* 0x02 */ short amount;
} ItemRecoverEffect;

/* By-value struct arg spanning a3 + stack (0x28 bytes); only three fields
   are touched here. SsUtGetVagAtr/SsUtSetVagAtr receive its address. */
typedef struct {
    u_char pad0[0x10];
    /* 0x10 */ u_short adsr1;
    /* 0x12 */ u_short adsr2;
    u_char pad1[0x24 - 0x14];
    /* 0x24 */ u_char value;
    u_char pad2[0x28 - 0x25];
} Arg33;

/* One text-command handler slot in the dialogue op table. */
typedef void (*TextOp)();

void _SsNoteOn(int a0, int a1, int a2, int a3);
void _SsSetProgramChange(short arg0, short arg1, short arg2);
void _SsGetMetaEvent(short a0, short a1);
void _SsSetPitchBend(short a0, short a1);
void _SsSetControlChange(short a0, short a1, int a2);
void _SsContBankChange(short arg0, short arg1, short arg2);
void _SsContMainVol(short a0, short a1, u_char a2);
void _SsContPanpot(short a0, short a1, int a2);
void _SsContExpression(short a0, short a1, int a2);
void _SsContDamper(short a0, short a1, u_char a2);
void _SsContNrpn1(short a0, short a1, u_char a2);
void _SsContNrpn2();
void _SsContRpn1(short arg0, short arg1, short arg2);
void _SsContRpn2(short arg0, short arg1, short arg2);
void _SsContExternal(short a0, short a1, u_char a2);
void _SsContResetAll(short a0, short a1);
void _SsContDataEntry(short a0, short a1, short a2);
void _SsSetNrpnVabAttr0(short a0, short a1, short a2, HandlerArg arg);
void _SsSetNrpnVabAttr1(short a0, short a1, short a2, HandlerArg arg);
void _SsSetNrpnVabAttr2(short a0, short a1, short a2, HandlerArg d);
void _SsSetNrpnVabAttr3(short a0, short a1, short a2, HandlerArg d);
void _SsSetNrpnVabAttr4(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr5(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr6(short a0, short a1, short a2, HandlerArg d);
void _SsSetNrpnVabAttr7(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr8(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr9(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr10(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr11(short a0, short a1, short a2, Arg33 d);
void _SsSetNrpnVabAttr12(short a0, short a1, short a2, HandlerArg d);
void _SsSetNrpnVabAttr13(short a0, short a1, short a2, HandlerArg d);
void _SsSetNrpnVabAttr14(short a0, short a1, short a2, HandlerArg arg);
void _SsSetNrpnVabAttr15(short arg0, short arg1, short arg2, HandlerArg arg);
void _SsSetNrpnVabAttr16(short arg0, short arg1, short arg2, HandlerArg arg);
void _SsSetNrpnVabAttr17(short arg0, short arg1, short arg2, HandlerArg arg);
void _SsSetNrpnVabAttr18(short arg0, short arg1, short arg2, HandlerArg arg);
void _SsSetNrpnVabAttr19(short arg0, short arg1, short arg2, HandlerArg arg);

/* Card_MakeDevName: 6-byte text template (byte aligned) copied into the output
 * before the two hex-ish digit bytes 2 and 3 are patched in. */
typedef struct {
    u_char b[6];
} CardDevNameTmpl;

static inline u_int gpu_draw_mode(u_int base, u_int dither, int tpage) {
    return (base | (dither << 10)) | (tpage & 0x7FF);
}

extern int D_80061B2C;

/* TIM file block header (CLUT or pixel block): byte length incl. this header,
   then the VRAM rectangle; the block's data follows. */
typedef struct {
    /* 0x0 */ u_int bnum;
    /* 0x4 */ RECT rect;
} TimBlk;

/* Bug-text HUD slots in the item-use work allocation. */
typedef struct {
    u_char _pad00[0x60];
    /* 0x60 */ int slot[4];
} HudSlots153F4;

/* 4-byte record returned (as int *) by the Item_GetEffectRec id lookup. */
typedef struct {
    /* 0x00 */ u_char useType;
    /* 0x01 */ u_char effectType;
    /* 0x02 */ short amount;
} ItemEffect;

/* GPU command queue entry at D_800600B0 (stride 0x60, 64 entries). */
typedef struct {
    /* 0x00 */ void (*func)(int *, int);
    /* 0x04 */ int *ptr;
    /* 0x08 */ int x;
    /* 0x0C */ int param[21];
} GpuQueueEntry; /* size 0x60 */

/* Stream state block at D_8004FC48 (mode, busy flag, two hooks, three flag bytes), read by _SsStart. */
typedef struct {
    /* 0x00 */ int mode;
    /* 0x04 */ int flag;
    /* 0x08 */ void (*fn_0)(void);
    /* 0x0C */ void (*fn_4)(void);
    /* 0x10 */ signed char b0;
    /* 0x11 */ signed char b1;
    /* 0x12 */ signed char b2;
} Cd4FC48;

/* Screen fade packet Gfx_DrawFade writes at Sys_State.packet: a flat
 * semi-transparent quad (POLY_F4 layout) followed by a draw-mode word pair. */
typedef struct {
    /* 0x00 */ GfxPartOTag t;
    /* 0x04 */ u_int mode;
} GfxFadeMode;

typedef struct {
    /* 0x00 */ GfxPartOTag t;
    /* 0x04 */ u_char r;
    /* 0x05 */ u_char g;
    /* 0x06 */ u_char b;
    /* 0x07 */ u_char code;
    /* 0x08 */ short x0;
    /* 0x0A */ short y0;
    /* 0x0C */ short x1;
    /* 0x0E */ short y1;
    /* 0x10 */ short x2;
    /* 0x12 */ short y2;
    /* 0x14 */ short x3;
    /* 0x16 */ short y3;
    /* 0x18 */ GfxFadeMode m;
} GfxFadePkt;

/* Cd_StartDma: DMA control byte view (the byte at +2 holds one enable bit
 * per channel; the word is read back to flush the write). */
typedef union {
    int w;
    u_char b[4];
} DmaCtrlReg;

int _SsVmPitchBend(short a0, short a1, short a2, int a3);

/* Gfx_AnimateModelTex: 10-byte fixed part (field_1C list of ActorModel, 0xFF/0xFE ended),
 * 0x2A-byte animated part that follows a 0xFE marker, the position block at
 * ActorModel 0x44 and the Sys_State fields it reads. */
typedef struct {
    /* 0x0 */ u_char dstX;
    /* 0x1 */ u_char dstY;
    /* 0x2 */ u_char w;
    /* 0x3 */ u_char h;
    /* 0x4 */ u_char uv[6];
} GfxTexAnimPart;

typedef struct {
    /* 0x0 */ u_char dstX;
    /* 0x1 */ u_char dstY;
    /* 0x2 */ u_char w;
    /* 0x3 */ u_char h;
    /* 0x4 */ u_char dstX2;
    /* 0x5 */ u_char dstY2;
    /* 0x6 */ u_char w2;
    /* 0x7 */ u_char h2;
    /* 0x8 */ u_char period;
    /* 0x9 */ u_char timer;
    /* 0xA */ u_char uv[32];
} GfxModelTexAnim;

typedef struct {
    /* 0x00 */ int field_0[10];
} DirEntry;

/* CD command tables at 0x8004E80C: per-command result flag, then parameter byte count; read by CD_cw. */
typedef struct {
    /* 0x000 */ int clearsReadyIntr[64];
    /* 0x100 */ int nParams[64];
} CdComTables;

/* GTE color / light matrix (Gfx_GetLightColorMatrix reads, Gfx_SetLightColorMatrix sets the color one). */
typedef Mat1F668 S32;

/* libgpu primitive tag: next-packet address and word count. */
typedef struct {
    u_int addr : 24;
    u_int len : 8;
} PTag11854;

/* Textured quad packet (libgpu POLY_FT4 layout). */
typedef struct {
    /* 0x00 */ PTag11854 tag;
    /* 0x04 */ CVECTOR c;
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
    /* 0x1E */ u_short pad1;
    /* 0x20 */ short x3;
    /* 0x22 */ short y3;
    /* 0x24 */ u_char u3;
    /* 0x25 */ u_char v3;
    /* 0x26 */ u_short pad2;
} Ft4_11854;

/* memory card directory frame entry (0x20) written by Card_Format */
typedef struct {
    /* 0x00 */ int allocState;
    /* 0x04 */ int fileSize;
    /* 0x08 */ u_short nextBlock;
    /* 0x0A */ signed char name[0x16];
} CardDirFrame;

extern Mat1F668 D_800619C8;

/* Primitive tag: next-pointer (24 bits) + word count (8 bits), PsyQ P_TAG shape. */
typedef struct {
    u_int addr : 24;
    u_int len : 8;
} GfxModelOTag;

/* Four-point poly line packet (code 0x4E) closed by the 0x55555555 terminator. */
typedef struct {
    /* 0x00 */ GfxModelOTag tag;
    /* 0x04 */ CVECTOR c;
    /* 0x08 */ int xy[4];
    /* 0x18 */ int end;
} LINE_F4; /* size 0x1C */

/* Two-point line packet (code 0x42). */
typedef struct {
    /* 0x00 */ GfxModelOTag tag;
    /* 0x04 */ CVECTOR c;
    /* 0x08 */ int xy[2];
} LINE_F2; /* size 0x10 */

/* One-word draw-mode packet. */
typedef struct {
    /* 0x00 */ GfxModelOTag tag;
    /* 0x04 */ u_int code;
} Tpage21ABC; /* size 0x8 */

/* One eight-byte row in the Digimon list. */
typedef struct {
    u_char kind;
    u_char bugLevel;
    u_char pickState;
    u_char _pad03;
    DigiRosterEntry *digi;
} MenuDigiListRow;

/* Shared by Digimon-list init, selection, transfers, text and drawing (0x1A8). */
typedef struct {
    int texts[16];
    int promptText;
    int titleText;
    int cursorText;
    u_char _pad4C[4];
    S16Pair cursor;
    MenuGridLayout grid;
    short mode;
    short subTask;
    int scale;
    short scrollTop;
    short showCursor;
    MenuDigiListRow rows[38];
    short pickMax;
    short pickCount;
    short pickedIndices[3];
    short parity;
} MenuDigiListWork;

/* Text_UpdateAllBoxes (text renderer): the actor work block is 50 TextBox text boxes
 * followed by three counters; Sys_State viewed through the fields it reads. */
typedef struct {
    /* 0x000 */ TextBox rec[50];
    /* 0xA28 */ int blinkTimer;
    /* 0xA2C */ void *moveActor;
    /* 0xA30 */ int waitTimer;
} TextBoxWork;

/* Text_UpdateAllBoxes's child task slots (Actor.children). */
typedef struct {
    /* 0x00 */ Actor *fontTask;
    /* 0x04 */ Actor *box[0x32];  /* one per text box row */
    /* 0xCC */ Actor *num[2];     /* number display tasks */
    /* 0xD4 */ Actor *task;
} TextBoxKids;

/* POLY_FT4 packet; the colour word is copied with lwl/lwr. */
typedef struct {
    /* 0x00 */ union {
        u_int word;
        struct {
            u_char addr[3];
            u_char len;
        } b;
    } tag;
    /* 0x04 */ CVECTOR c;
    /* 0x08 */ u_short x0;
    /* 0x0A */ u_short y0;
    /* 0x0C */ u_char u0;
    /* 0x0D */ u_char v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ u_short x1;
    /* 0x12 */ u_short y1;
    /* 0x14 */ u_char u1;
    /* 0x15 */ u_char v1;
    /* 0x16 */ u_short tpage;
    /* 0x18 */ u_short x2;
    /* 0x1A */ u_short y2;
    /* 0x1C */ u_char u2;
    /* 0x1D */ u_char v2;
    u_short _pad1E;
    /* 0x20 */ u_short x3;
    /* 0x22 */ u_short y3;
    /* 0x24 */ u_char u3;
    /* 0x25 */ u_char v3;
    u_short _pad26;
} TextGlyphPoly;

#include "gte.h"
/* Screen coordinate pair (PsyQ DVECTOR shape). */
typedef struct {
    short vx;
    short vy;
} GfxScreenXY;

/* Packed model vertex (6 bytes, PsyQ SVECTOR without pad). */
typedef struct {
    short vx;
    short vy;
    short vz;
} Vert6Pmv; /* size 0x6 */

/* Scratchpad bone node (0x1F800000, stride 0x44): local matrix, world matrix
 * (parent world * local, also copied out as words) and the parent node. */
typedef struct GfxBoneScratchNode {
    /* 0x00 */ Mat1F668 local;
    /* 0x20 */ union {
        Mat1F668 m;
        int w[8];
    } world;
    /* 0x40 */ struct GfxBoneScratchNode *parent;
} GfxBoneScratchNode; /* size 0x44 */

/* Textured triangle record Gfx_AddTrisGT3 walks: vertex, colour, uv indices, clut, tpage. */
typedef struct {
    /* 0x00 */ u_char v[3];
    /* 0x03 */ u_char c[3];
    /* 0x06 */ u_char u0, v0, u1, v1, u2, v2;
    /* 0x0C */ u_short clut;
    /* 0x0E */ u_short tpage;
} GfxModelTriGT3; /* size 0x10 */

/* Textured quad record Gfx_AddQuadsGT4 walks. */
typedef struct {
    /* 0x00 */ u_char v[4];
    /* 0x04 */ u_char c[4];
    /* 0x08 */ u_char u0, v0, u1, v1, u2, v2, u3, v3;
    /* 0x10 */ u_short clut;
    /* 0x12 */ u_short tpage;
} ModelQuadGT4; /* size 0x14 */

/* PsyQ POLY_GT3 packet. */
typedef struct {
    /* 0x00 */ GfxModelOTag tag;
    /* 0x04 */ CVECTOR c0;
    /* 0x08 */ int xy0;
    /* 0x0C */ u_char u0, v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ CVECTOR c1;
    /* 0x14 */ int xy1;
    /* 0x18 */ u_char u1, v1;
    /* 0x1A */ u_short tpage;
    /* 0x1C */ CVECTOR c2;
    /* 0x20 */ int xy2;
    /* 0x24 */ u_char u2, v2;
    /* 0x26 */ u_short pad2;
} PolyGT3_20FD0; /* size 0x28 */

/* PsyQ POLY_GT4 packet. */
typedef struct {
    /* 0x00 */ GfxModelOTag tag;
    /* 0x04 */ CVECTOR c0;
    /* 0x08 */ int xy0;
    /* 0x0C */ u_char u0, v0;
    /* 0x0E */ u_short clut;
    /* 0x10 */ CVECTOR c1;
    /* 0x14 */ int xy1;
    /* 0x18 */ u_char u1, v1;
    /* 0x1A */ u_short tpage;
    /* 0x1C */ CVECTOR c2;
    /* 0x20 */ int xy2;
    /* 0x24 */ u_char u2, v2;
    /* 0x26 */ u_short pad2;
    /* 0x28 */ CVECTOR c3;
    /* 0x2C */ int xy3;
    /* 0x30 */ u_char u3, v3;
    /* 0x32 */ u_short pad3;
} PolyGT4_2130C; /* size 0x34 */

#endif /* MAIN_156C_H */
