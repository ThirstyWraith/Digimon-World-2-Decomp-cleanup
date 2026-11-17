#ifndef STAG1100_H
#define STAG1100_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* STAG1100 (Ovl_FileIds id 5, gameMode 0x6xx): save and menu tasks. */

/* 16-colour CLUT and 16x16 4bpp icon frame of a memory card header. */
typedef struct {
    u_char data[0x20];
} Stg11Clut;

typedef struct {
    u_char data[0x80];
} Stg11Icon;

/* Save/load work area of the task held in Stg11_CardTask (Actor.work). */
typedef struct {
    /* 0x00 */ int port;
    /* 0x04 */ int result;
    /* 0x08 */ int retryCount;
    /* 0x0C */ u_char fileName[0x15];
    /* 0x21 */ u_char isTransferFile;
    u_char _pad22[0x02];
    /* 0x24 */ int portResult[2][2];
    union {
        /* 0x34 */ u_short sum[0x2000];
        /* memory card block header + data */
        struct Stg11CardBlock {
            /* 0x34 */ u_char magic[2];
            /* 0x36 */ u_char iconFlag;
            /* 0x37 */ u_char blocks;
            /* 0x38 */ u_char title[0x40];
            /* 0x78 */ u_char reserved[0x1C];
            /* 0x94 */ Stg11Clut clut;
            /* 0xB4 */ Stg11Icon icons[3];
            /* 0x234 */ u_char data[0x3DFC];
            /* 0x4030 */ u_short version;
            /* 0x4032 */ u_short checksum;
        } s;
    } u34;
    /* 0x4034 */ u_char transferBuf[0x1E000];
    /* 0x22034 */ int curOp;
    /* 0x22038 */ int progressTotal;
    /* 0x2203C */ int progressDone;
    /* 0x22040 */ int opStarted;
} Stg11SaveWork;

/* Save slot list pointed to by Stg11MenuWork.field_90. */
typedef struct {
    /* 0x00 */ int used[3];
    /* 0x0C */ GameState slots[3];
} Stg11SaveList;

/* Task work passed as the second argument of the menu handlers (Actor.work of the menu task). */
/* Five 0x20-byte party rows in Stg11MenuWork at 0x98, built from a
   Stg11CardRec by Stg11_ConvertCardDigi. */
typedef struct {
    /* 0x00 */ short digiId;
    /* 0x02 */ short transferState;
    /* 0x04 */ short techCount;
    /* 0x06 */ u_char techs[8];
    /* 0x0E */ u_char level;
    /* 0x0F */ u_char maxLevel;
    /* 0x10 */ int exp;
    /* 0x14 */ short hp;
    /* 0x16 */ short mp;
    /* 0x18 */ short attack;
    /* 0x1A */ short defense;
    /* 0x1C */ short speed;
    /* 0x1E */ u_short uid;
} Stg11MenuRow; /* size 0x20 */

/* 0x100-byte digimon record stored in the save work card area
   (Stg11_CardGetTransferBuf() area + 0x1D880, five records). */
typedef struct {
    /* 0x00 */ u_char bytes[0x80];
    /* 0x80 */ u_int field_80;
    u_char _pad84[0xC];
    /* 0x90 */ u_short uid;
    /* 0x92 */ u_short hp;
    u_char _pad94[0x2];
    /* 0x96 */ u_short mp;
    u_char _pad98[0x2];
    /* 0x9A */ u_short attack;
    /* 0x9C */ u_short defense;
    u_char _pad9E[0x2];
    /* 0xA0 */ u_short speed;
    /* 0xA2 */ u_short speciesId;
    u_char _padA4[0x19];
    /* 0xBD */ u_char field_BD;
    u_char _padBE[0xB];
    /* 0xC9 */ u_char techCount;
    /* 0xCA */ u_char techs[0x36];
} Stg11CardRec; /* size 0x100 */

/* View of the Stg11_CardGetTransferBuf() area holding the card records. */
typedef struct {
    u_char _pad0[0x1D880];
    /* 0x1D880 */ Stg11CardRec cards[5];
} Stg11CardArea;

/* 12-byte per-species stat record (Cd_GetFileEntry(0xD280010)). */
typedef struct {
    /* 0x00 */ u_char level;
    u_char _pad1;
    /* 0x02 */ short exp;
    /* 0x04 */ short base;
    /* 0x06 */ short hpMax;
    /* 0x08 */ short statMax;
    /* 0x0A */ short speedMax;
} Stg11SpeciesRec;

typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int promptText;
    /* 0x08 */ int statusText;
    /* 0x0C */ int transferCountText;
    /* 0x10 */ int slotTexts[9];
    u_char _pad34[0x04];
    /* 0x38 */ int transferTexts[11];
    u_char _pad64[0x04];
    /* 0x68 */ short cursor[2];
    /* 0x6C */ MenuGridLayout grid;
    /* 0x78 */ short menuKind;
    /* 0x7A */ short isLoad;
    /* 0x7C */ short isVsLoad;
    /* 0x7E */ short padIndex;
    /* 0x80 */ short isTransfer;
    u_char _pad82[0x02];
    /* 0x84 */ short cardPort;
    /* 0x86 */ short listMode;
    /* 0x88 */ short pendingPromptMsg;
    u_char _pad8A[0x02];
    /* 0x8C */ int fade;
    /* 0x90 */ Stg11SaveList *saveList;
    /* 0x94 */ short progressMode;
    /* 0x96 */ short progress;
    /* 0x98 */ Stg11MenuRow transferRows[5];
    /* 0x138 */ short transferRemaining;
} Stg11MenuWork;

/* Work of the stage root task (Stg11_ModeMenuUpdate). */
typedef struct {
    /* 0x00 */ int texts[4];
    /* 0x10 */ short cursor[2];
    /* 0x14 */ MenuGridLayout menu;
    /* 0x20 */ short mode;
    u_char _pad22[0x02];
    /* 0x24 */ short padIndex;
    u_char _pad26[0x02];
    /* 0x28 */ int fade;
} Stg11ModeMenuWork;

/* Per-cell task launch entry (Cd_GetFileEntrySubPtr(0xD280003, ...)). */
typedef struct {
    /* 0x0 */ short id;
    /* 0x2 */ short arg;
} Stg11TaskEntry;

/* Party-select slot (stride 8) in Stg11VsPartyWork. */
typedef struct {
    /* 0x0 */ u_char kind;
    u_char _pad1[0x1];
    /* 0x2 */ u_char rowState;
    u_char _pad3[0x1];
    /* 0x4 */ DigiRosterEntry *entry;
} Stg11Slot;

/* Work of the party-select list task (Stg11_VsPartyUpdate, drawn by Stg11_VsPartyDraw). */
typedef struct {
    /* 0x00 */ int texts[0x14];
    /* 0x50 */ S16Pair cursor;
    /* 0x54 */ MenuGridLayout menu;
    /* 0x60 */ short kind;
    u_char _pad62[0x02];
    /* 0x64 */ short padIndex;
    /* 0x66 */ short scrollTop;
    /* 0x68 */ short isRosterList;
    /* 0x6A */ short rosterCount;
    /* 0x6C */ Stg11Slot rows[0x26];
    /* 0x19C */ int scale;
    /* 0x1A0 */ short pickCount;
    /* 0x1A2 */ short pickedRows[3];
} Stg11VsPartyWork;

/* Stg11_VsParty: a save's GameState pointer followed by the three chosen party entries. */
typedef struct {
    /* 0x00 */ GameState *gameState;
    /* 0x04 */ DigiRosterEntry members[3];
    u_char _pad118[0x08];
} Stg11Party;

/* Complete 16x16, 4-bit TIM with a 16-color CLUT (0xC0 bytes). */
typedef struct {
    u_int magic;
    u_int flags;
    u_int clutSize;
    RECT clutRect;
    Stg11Clut clut;
    u_int imageSize;
    RECT imageRect;
    Stg11Icon icon;
} Stg11IconTim;

/* PsyQ POLY_G4 packet. */
typedef struct {
    /* 0x00 */ union {
        u_int word;
        struct {
            u_char addr[3];
            u_char len;
        } b;
    } tag;
    /* 0x04 */ u_char r0;
    /* 0x05 */ u_char g0;
    /* 0x06 */ u_char b0;
    /* 0x07 */ u_char code;
    /* 0x08 */ short x0;
    /* 0x0A */ short y0;
    /* 0x0C */ u_char r1;
    /* 0x0D */ u_char g1;
    /* 0x0E */ u_char b1;
    u_char _pad0F;
    /* 0x10 */ short x1;
    /* 0x12 */ short y1;
    /* 0x14 */ u_char r2;
    /* 0x15 */ u_char g2;
    /* 0x16 */ u_char b2;
    u_char _pad17;
    /* 0x18 */ short x2;
    /* 0x1A */ short y2;
    /* 0x1C */ u_char r3;
    /* 0x1D */ u_char g3;
    /* 0x1E */ u_char b3;
    u_char _pad1F;
    /* 0x20 */ short x3;
    /* 0x22 */ short y3;
} Stg11PolyG4; /* size 0x24 */

extern PadState Pad_State[];
extern void Snd_PlayById(int, int);
extern void Text_Close(int *);
extern void Text_CloseArray(int *arg0, int arg1);
extern int Text_IsFinished(int id);
extern void Text_OpenDesc(void *arg0, TextDesc *arg1);
extern u_char *memset(u_char *s, int c, int n);
extern u_char *strcpy(u_char *dst, const u_char *src);

extern Halves Stg11_PromptPos;
extern Halves Stg11_StatusPos;
/* BSS storage and padding are defined in asm/USA/stag1100/retail_bss.s.
 * These declarations do not control allocation order. */
extern Stg11Party Stg11_VsParty;
extern short Stg11_LoadDone;
extern Actor *Stg11_CardTask;
extern Stg11SaveWork *Stg11_CardWork;

int Stg11_CardGetResult(void);
void Stg11_CardStartOp(u_char arg0, int arg1);

extern int Text_WaitYesNo(int arg0);
extern const u_char Stg11_TransferFileName[];
extern const u_char Stg11_SaveFileName[];
void Stg11_SetStatusMsg(Stg11MenuWork *arg0, int arg1);
void Stg11_CloseSlotText(Actor *arg0, Stg11MenuWork *arg1);
void Stg11_SetPromptMsg(Stg11MenuWork *arg0, int arg1, int arg2);
int Stg11_WatchCardRemoved(Actor *arg0, Stg11MenuWork *arg1);
void Stg11_ScanTransferCards(Actor *arg0, Stg11MenuWork *arg1);
void Stg11_OpenTransferText(Actor *arg0, Stg11MenuWork *arg1);
void Stg11_TransferSelected(Actor *arg0, Stg11MenuWork *arg1);
void Stg11_CardSetFileName(const u_char *arg0, u_char arg1);
u_char *Stg11_CardGetDataBuf(void);
u_char *Stg11_CardGetTransferBuf(void);
void Stg11_CardSetTitle(const u_char *arg0);
int Stg11_CardGetProgress(int arg0);
int Stg11_CardChecksum(Stg11SaveWork *arg0);
void Stg11_CardInitHeader(void);
extern u_char *Digi_GetDefaultName(int);
extern void Gpu_AllocPacketBufs(int a0);
extern void Sys_SetFrameRate30(void);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Gfx_FadeOutToBlack(int);
extern void Snd_StopAll(void);
extern void Snd_UnloadSlot(int);
extern void Snd_SetSlotContent(int, int);
extern int Snd_AnySlotLoading(void);
extern SysState Sys_State;
extern short Sys_VsPartyConfirmed;
extern Halves Stg11_TransferCountPos;
int Stg11_CardAsyncOp(Stg11SaveWork *arg0, int arg1, int arg2);
int Stg11_CardFileOp(Stg11SaveWork *arg0, int arg1, int arg2);
extern int Math_CycleRange(int, int, int, int);
extern void Gfx_DrawParts(void *parts);
extern void Gfx_SetPartsPalette(GfxPart *, int, int);
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern void Gfx_SetPartsScale(GfxPart *, int, int);
extern void Gfx_SetPartsNumber(GfxPart *, int, int, int);
extern int Menu_GridIndexColMajor(short *arg0, short *arg1);
extern int Menu_MoveGridCursor(short *a0, short *a1, int a2);
typedef struct {
    /* 0x0 */ int bgmStarted;
} Stg11MainWork;

extern int MemCardSync(int wait, int *a1, int *a2);
extern int MemCardOpen(int a0, int a1, int a2);
extern int MemCardCreateFile(int a0, int a1, int a2);
extern int MemCardFormat(int chan);
extern int MemCardExist(int arg0);
extern int MemCardAccept(int arg0);
extern int MemCardReadFile(int a0, int a1, int a2, int a3, int a4);
extern int MemCardWriteFile(int a0, int a1, int a2, int a3, int a4);
extern void Card_CloseFile(void);
extern GameState *Save_GameStatePtr;
extern void Mem_FillWordsNeg1(int *arg0, int arg1);
extern int Math_RampToOne(Actor *arg0, int *arg1);
extern int Math_RampToZero(Actor *arg0, int *arg1);
extern int Text_PrintIdList(int *a0, TextIdListEntry *a1, u_int a2);
extern void Text_OpenPacked(void *arg0, int arg1, u_int arg2, Halves arg3);
extern void Text_SetInputPad(int a0, int a1);
extern int Digi_GetEvoLvl(int id);
extern u_char Digi_GetLearnedTech(int id);
extern int Digi_CalcMaxLevel(int x);
extern u_short Stg11_VsRowMasks[];
extern TaskDesc Stg11_RootDesc;
extern TaskDesc Stg11_BgDesc;
extern TaskDesc Stg11_ModeMenuDesc;
extern TaskDesc Stg11_CardMenuDesc;
extern TaskDesc Stg11_VsPartyDesc;
extern TaskDesc Stg11_CardTaskDesc;
extern TaskDesc *Stg11_TaskDescs[];
extern Stg11IconTim Stg11_CardIconTim1;
extern Stg11IconTim Stg11_CardIconTim2;
extern Stg11IconTim Stg11_CardIconTim3;
extern const u_char Stg11_CardTitle[32];
extern Halves Stg11_ModeHelpPos;
extern MenuGridLayout Stg11_VsPartyLayout;
extern Halves Stg11_VsPromptPos;
extern Halves D_80068208;

#endif
