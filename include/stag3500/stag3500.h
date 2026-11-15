#ifndef STAG3500_H
#define STAG3500_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* STAG3500 (Ovl_FileIds id 6, gameMode 0x7xx). */

/* Part-slide slot (Stg35_PartsStartSlideX sets, Stg35_PartsDraw steps): parts matching mask
   move by speed (8.8 fixed, accum carries the fraction) towards target. */
typedef struct {
    /* 0x00 */ u_char active;
    /* 0x01 */ u_char dir;
    /* 0x02 */ short target;
    /* 0x04 */ u_short accum;
    /* 0x06 */ short speed;
    /* 0x08 */ int mask;
} Stg35Slide;

/* Parts file request and two slide controllers (Stg35_PartsDraw). */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ int mode;
    /* 0x08 */ int scaleY;
    /* 0x0C */ Stg35Slide slide[2];
} Stg35PartsLayout; /* size 0x24 (Stg35_PartsAlloc allocates 0x24) */

/* Handle whose first word points at a Stg35PartsLayout (Stg35_PartsDraw argument). */
typedef struct {
    /* 0x00 */ Stg35PartsLayout *load;
} Stg35PartsHandle;

/* Four-byte colour entries at 0x04 of Stg35Sprite. */
typedef struct {
    /* 0x00 */ u_char r;
    /* 0x01 */ u_char g;
    /* 0x02 */ u_char b;
    /* 0x03 */ u_char code;
} Stg35Rgb;

/* Gouraud quad packet (PsyQ POLY_G4 shape) built by Stg35_RectDraw. */
typedef struct {
    /* 0x00 */ union {
        u_int word;
        struct {
            u_char _pad0[3];
            /* 0x03 */ u_char len;
        } b;
    } tag;
    /* 0x04 */ Stg35Rgb c0;
    /* 0x08 */ short x0;
    /* 0x0A */ short y0;
    /* 0x0C */ Stg35Rgb c1;
    /* 0x10 */ short x1;
    /* 0x12 */ short y1;
    /* 0x14 */ Stg35Rgb c2;
    /* 0x18 */ short x2;
    /* 0x1A */ short y2;
    /* 0x1C */ Stg35Rgb c3;
    /* 0x20 */ short x3;
    /* 0x22 */ short y3;
} Stg35PolyG4; /* size 0x24 */

/* Draw-mode packet (PsyQ DR_MODE shape). */
typedef struct {
    /* 0x00 */ u_int tag;
    /* 0x04 */ u_int code[2];
} Stg35DrMode; /* size 0xC */

typedef struct {
    /* 0x00 */ int otLayer;
    /* 0x04 */ Stg35Rgb colors[4];
    /* 0x14 */ short semiTrans;
    /* 0x16 */ short abr;
    /* 0x18 */ short x;
    /* 0x1A */ short y;
    /* 0x1C */ short w;
    /* 0x1E */ short h;
} Stg35Sprite;

typedef struct {
    /* 0x00 */ Stg35Sprite *sprite;
} Stg35SpriteHandle;

/* 0x1C-byte object allocated by Stg35_TextAlloc (field_0 = -1), closed by Text_Close. */
typedef struct {
    /* 0x00 */ int slot;
    /* 0x04 */ int text;
    /* 0x08 */ int bigFont;
    /* 0x0C */ int color;
    /* 0x10 */ int x;
    /* 0x14 */ int y;
    /* 0x18 */ int charDelay;
} Stg35TextObj;

typedef struct {
    /* 0x00 */ Stg35TextObj *text;
} Stg35TextHandle;

typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
} Stg35Vec3;

/* Actor.work of the stage tasks. */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int homeX;
    /* 0x08 */ int homeY;
    /* 0x0C */ int homeZ;
    /* 0x10 */ int facing;
    /* 0x14 */ int modelFile;          /* model file (Digi_GetModelFile) */
    /* 0x18 */ int drawTex;          /* draw textured */
    /* 0x1C */ int drawWire;          /* draw wireframe */
    /* 0x20 */ CVECTOR wireColor;      /* wireframe colour */
    u_char _pad24[0x04];
    /* 0x28 */ int visible;
    /* 0x2C */ int skillId;
    /* 0x30 */ int homeResetTimer;
    /* 0x34 */ int curAnim;
    /* 0x38 */ int startDowned;
} Stg35FighterWork;

/* Actor.work of the task at Stg35_XaPlayInit: a 12-byte vector at 0. */
typedef struct {
    /* 0x00 */ Stg35Vec3 field_0;
} Stg35VecWork;

/* Work of the task 0x708 read by Stg35_HudStartGauge .. Stg35_HudPeekGaugeLevel. */
typedef struct {
    /* 0x00 */ int hpTarget;           /* target */
    /* 0x04 */ int hpShown;           /* shown value */
    /* 0x08 */ int maxHp;           /* max */
} Stg35HpBar;

typedef struct {
    /* 0x00 */ Stg35PartsHandle load[3];
    /* 0x0C */ Stg35TextHandle text[7];
    /* 0x28 */ Stg35SpriteHandle sprite[10];
    /* 0x50 */ int _pad50;
    /* 0x54 */ int gauge[2];
    /* 0x5C */ int gaugeSkills[6];
    /* 0x74 */ int gaugeLevel;
    /* 0x78 */ int gaugeDone;
    /* 0x7C */ int gaugeSkill;
    /* 0x80 */ Stg35HpBar hpBars[6];
} Stg35HudWork;

/* Work with 3 load handles, 7 text handles and 10 sprite handles
   (Stg35_BattleHudDestroy destroy, Stg35_BattleHudDraw draw). */
typedef struct {
    /* 0x00 */ Stg35PartsHandle load[3];
    /* 0x0C */ Stg35TextHandle text[7];
    /* 0x28 */ Stg35SpriteHandle sprite[10];
} Stg35Work3;

/* Work with 4 load handles and 7 text handles (Stg35_VsMenuDestroy destroy,
   Stg35_VsMenuDraw draw). */
typedef struct {
    /* 0x00 */ Stg35PartsHandle load[4];
    /* 0x10 */ Stg35TextHandle text[7];
    /* 0x2C */ int phase;
    /* 0x30 */ int promptDirty;
    /* 0x34 */ int p1Loaded;
    /* 0x38 */ int p2Loaded;
    /* 0x3C */ int backPressed;
    /* 0x40 */ int musicStarted;
} Stg35VsMenuWork;

/* Work with 1 load handle and 14 text handles (Stg35_MatchupDestroy destroy). */
typedef struct {
    /* 0x00 */ Stg35PartsHandle load[1];
    /* 0x04 */ Stg35TextHandle text[14];
} Stg35Work1;

/* Sorted list work (Stg35_ActionLoadAddSorted inserts, Stg35_ActionLoadDestroy frees files).
   Stg35_ActionLoadUpdate fills it from the battle script: field_1E8/field_2DC and
   field_260/field_2E0 are the two file-id lists, field_8/field_F8 the
   (file id, LBA) list sorted by LBA. */
typedef struct {
    /* 0x000 */ short *script;         /* battle script */
    /* 0x004 */ int loadTimer;          /* wait timer */
    /* 0x008 */ int sortedFileIds[60];
    /* 0x0F8 */ int sortedLbas[60];
    /* 0x1E8 */ int keptFiles[30];
    /* 0x260 */ int tempFiles[30];
    /* 0x2D8 */ int sortedCount;
    /* 0x2DC */ int keptCount;
    /* 0x2E0 */ int tempCount;
    u_char _pad2E4[0x04];
    /* 0x2E8 */ int casterDigiId;        /* player digi id */
    /* 0x2EC */ int targetDigiIds[6];     /* enemy digi ids */
    /* 0x304 */ int targetReactKinds[6];     /* enemy kinds */
    /* 0x31C */ int skillId;
} Stg35ActionLoadWork;

/* Object holding six child actors at 0x2C (Stg35_ShowWinnerSide, Stg35_ShowAllDigi). */
typedef struct {
    u_char _pad00[0x2C];
    /* 0x2C */ Actor *fighters[6];
} Stg35BattleChildren;

typedef struct {
    u_char _pad00[0x34];
    /* 0x34 */ Stg35BattleChildren *children;
} Stg35ChildOwner;

extern GameState Save_GameState;

/* 6-byte entries of the lists pointed to by Stg35_SkillGroups (end at field_0 == 0). */
typedef struct {
    /* 0x00 */ short skillId;
    /* 0x02 */ short field_2;
    /* 0x04 */ short targetType;
} Stg35SkillGroupEntry;

/* Per-party-slot pick table filled by Stg35_BuildCommandList. */
typedef struct {
    /* 0x00 */ int actionState;
    /* 0x04 */ int target;
    /* 0x08 */ int skillId;
    /* 0x0C */ u_char skills[6];
    /* 0x12 */ short targetTypes[6];
    /* 0x1E */ short field_1E[6];
    u_char _pad2A[0x02];
} Stg35Action;

/* Stg35_Battle (Stg35_ClearBattle zeroes all 0x358 bytes). */
typedef struct {
    u_char _pad000[0x10];
    /* 0x010 */ DigiRosterEntry rec[6];
    /* 0x238 */ Stg35Action actions[6];
    /* 0x340 */ int scriptTargets[6];
} Stg35Battle; /* size 0x358 */

/* Camera work (Stg35_CameraDraw), same layout as STAG0000 Stg00CameraWork. */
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
} Stg35CamWork;

/* 7-word argument block passed to Task_Create(7, ...) (Stg35_SpawnSkillHitFx, Stg35_SpawnSkillCastFx). */
typedef struct {
    /* 0x00 */ int modelFile;
    /* 0x04 */ int animFile;
    /* 0x08 */ int posX;
    /* 0x0C */ int posY;
    /* 0x10 */ int posZ;
    /* 0x14 */ int facing;
    /* 0x18 */ int duration;
} Stg35SpawnArgs;

/* One- and three-word Task_Create argument blocks. */
typedef struct {
    /* 0x00 */ int field_0;
} Stg35Arg1;

typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int field_8;
} Stg35Arg3;

/* Actor.work of Stg35_RoundBannerTask: one load handle and a fade counter. */
typedef struct {
    /* 0x00 */ Stg35PartsHandle load[1];
    /* 0x04 */ int fade;
} Stg35RoundBannerWork;

/* Actor.work of the CD stream task Stg35_XaPlayTask. */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ int channel;
    /* 0x08 */ int track;             /* 1-based index into Stg35_XaTrackStart/Stg35_XaTrackLength */
    /* 0x0C */ int start;             /* start sector */
    /* 0x10 */ int end;               /* end sector */
} Stg35CdWork;

/* Actor.work of the battle script runner Stg35_BattleScriptTask. */
typedef struct {
    /* 0x00 */ short *script;
} Stg35ScriptWork;

/* Actor.work of the battle main task Stg35_BattleUpdate. */
typedef struct {
    /* 0x00 */ int _pad0;
    /* 0x04 */ int round;           /* turn count */
    /* 0x08 */ int _pad8;
    /* 0x0C */ int winnerSide;           /* winning side */
} Stg35BattleWork;

/* GfxPart with the fade fields Stg35_PartsDraw writes (0x0E, 0x14). */
typedef struct {
    /* 0x00 */ int fileId;
    /* 0x04 */ short x;
    /* 0x06 */ short y;
    u_char _pad8[4];
    /* 0x0C */ u_char palette;
    /* 0x0D */ u_char frame;
    /* 0x0E */ u_char unscaled;
    /* 0x0F */ u_char visible;
    u_char _pad10[4];
    /* 0x14 */ int scaleY;
    u_char _pad18[4];
    /* 0x1C */ int groupMask;
    u_char _pad20[8];
} Stg35Part; /* size 0x28 */

/* short screen position pairs (Stg35_MatchupLabelPos, Stg35_MatchupPartyPos, Stg35_MatchupTamerPos, Stg35_HpBarPosP1, Stg35_HpBarPosP2). */
typedef struct {
    /* 0x00 */ short x;
    /* 0x02 */ short y;
} Stg35XY;

extern int Stg35_TurnOrder[];
extern Stg35Battle Stg35_Battle;
extern Stg35SkillGroupEntry Stg35_SkillGroup0[];
extern int Stg35_DefaultTargets[];
extern Stg35SkillGroupEntry *Stg35_SkillGroups[6];
extern int Gfx_ZeroVector[];

extern void Actor_InitTransform(Actor *a0, int *a1, int a2);
extern void Gfx_ResetModelBones(Actor *);
extern void Cd_FreeFile(int fileId);
extern void Text_Open(void *, TextOpenArgs *);
extern void Gfx_SetPartsNumber(GfxPart *, int, int, int);
extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void GsSetProjection(int);
extern int GsSetRefView2(GsRVIEW2 *);
extern void Stg35_TextFree(Stg35TextHandle *arg0);
extern void Stg35_RectFree(Stg35SpriteHandle *arg0);
extern void Stg35_RectDraw(Stg35SpriteHandle *arg0);
extern void Stg35_FighterSetVisible(Actor *arg0, int arg1);
extern void Stg35_FighterQueueHomeReset(Actor *arg0);

extern void Text_Close(int *slot);
extern void Mem_Zero(void *a0, int a1);
extern void Stg35_PartsDraw(Stg35PartsHandle *arg0);
extern void Stg35_BuildSkillScript(int arg0);
extern void Mem_Free(void *arg0);
extern int Skill_GetNameText(int arg0);
extern int func_8001E8D0(int id);
extern int CdControlF(int, u_char *);
extern void Snd_PlayById(int, int);
extern void Gpu_InitDoubleBuffer(int w, int h, int mode, int inter);
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern void Anim_SetModelAnim(Actor *, int);
extern ActorModel *Gfx_AttachModel(Actor *, int);
extern void Actor_UpdateTransform(Actor *);
extern void Gfx_CalcModelBoneMatrices(Actor *);
extern void Gfx_DrawTexModel(Actor *, int);
extern int Math_CycleRange(int, int, int, int);
extern void Stg35_PartsAlloc(Stg35PartsHandle *arg0);
extern void Stg35_PartsFree(Stg35PartsHandle *arg0);
extern void Stg35_PartsSetFile(Stg35PartsHandle *arg0, int arg1);
extern void Stg35_PartsSetPalette(Stg35PartsHandle *arg0, int arg1, int arg2);
extern void Stg35_PartsHideByMask(Stg35PartsHandle *arg0, int arg1);
extern void Stg35_TextSetLayout(Stg35TextHandle *arg0, int arg1, int arg2, int arg3);
extern void Stg35_TextSetColor(Stg35TextHandle *arg0, int arg1);
extern void Stg35_TextSetSysMsg(Stg35TextHandle *arg0, int arg1);
extern void Stg35_TextSetSkillName(Stg35TextHandle *arg0, int arg1);
extern void Stg35_TextOpen(Stg35TextHandle *arg0);
extern int Stg35_CamEaseStep(int arg0, int arg1);
extern void Stg35_RectSetColor(Stg35SpriteHandle *arg0, int arg1, u_char arg2, u_char arg3, u_char arg4);
extern void Stg35_RectSetWidth(Stg35SpriteHandle *arg0, int arg1);
extern void Stg35_RectSetHeight(Stg35SpriteHandle *arg0, int arg1);
extern void Stg35_RectSetX(Stg35SpriteHandle *arg0, int arg1);
extern void Stg35_RectSetY(Stg35SpriteHandle *arg0, int arg1);
extern void Stg35_RectSetDrawMode(Stg35SpriteHandle *arg0, int arg1, short arg2, short arg3);
extern void Stg35_RectSetBounds(Stg35SpriteHandle *arg0, short arg1, short arg2, short arg3, short arg4);
extern int Stg35_ScaleBarLen(int arg0, int arg1, int arg2);
extern int Stg35_ApplySkillDamage(int arg0, int arg1, int arg2);
extern void Stg35_FindSkillGroup(u_char arg0, int *arg1, int *arg2, int *arg3, int *arg4);
extern void Stg35_TextAlloc(Stg35TextHandle *arg0);
extern void Stg35_TextSetString(Stg35TextHandle *arg0, int arg1);
extern void Stg35_TextClose(Stg35TextHandle *arg0);
extern void Stg35_RectAlloc(Stg35SpriteHandle *arg0);
extern void Stg35_TurnOrderClear(void);
extern void Stg35_TurnOrderInsert(int arg0, int arg1);
extern void Stg35_TurnOrderRemove(int arg0);
extern int Stg35_TurnOrderFreeIndex(void);
extern int Stg35_TurnOrderGet(int arg0);
extern void Stg35_BuildTurnOrder(void);
extern void Stg35_SetChosenAction(int arg0, int arg1);
extern void Stg35_PartsShowGroup(Stg35PartsHandle *arg0, int mask);
extern void Stg35_PartsHideGroup(Stg35PartsHandle *arg0, int mask);
extern void Stg35_PartsStartOpen(Stg35PartsHandle *arg0);
extern void Stg35_PartsStartScaleOut(Stg35PartsHandle *arg0);
extern void Stg35_PartsSetX(Stg35PartsHandle *arg0, int mask, int v);
extern void Stg35_PartsSetY(Stg35PartsHandle *arg0, int mask, int v);
extern void Stg35_PartsStartSlideX(Stg35PartsHandle *arg0, int idx, int mask, int v, int target, int speed);
extern void Stg35_PartsSetNumber(Stg35PartsHandle *arg0, int arg1, int arg2, int arg3);
extern void Stg35_FighterSetAnim(Actor *arg0, int arg1);
extern void Stg35_SpawnSkillCastFx(Actor *arg0, int arg1);
extern void Stg35_SpawnSkillHitFx(Actor *arg0);
extern void Stg35_PlayHitReactSound(Actor *arg0);
extern void Stg35_HitReactUpdate(Actor *arg0, int arg1);
extern void Stg35_ClearBattle(void);
extern void Stg35_HudUpdateSkillList(Actor *arg0);
extern void Stg35_HudUpdateGaugeColumn(Actor *arg0, int arg1);
extern void Stg35_HudUpdateGaugeBar(Actor *arg0, int arg1);
extern void Stg35_HudStartGauge(int arg0, int *arg1);
extern int Stg35_HudGetGaugeStatus(void);
extern void Stg35_HudSyncHp(void);
extern int Stg35_HudGetGaugeLevel(void);
extern int Stg35_HudPeekGaugeLevel(int arg0);
extern int Stg35_PrepareAction(int arg0);
extern void Stg35_CamEaseToward(Stg35CamWork *arg0, int *arg1);
extern void Stg35_SetCameraShot(int arg0);
extern void Stg35_BuildCommandList(int arg0);
extern void Stg35_ActionLoadAddSorted(Actor *arg0, int arg1, int arg2);
extern void Stg35_SetDigiAction(Actor *arg0, int arg1, int arg2);
extern void Stg35_ShowWinnerSide(Stg35ChildOwner *arg0, int arg1);
extern void Stg35_ShowAllDigi(Stg35ChildOwner *arg0);

/* Main-exe functions, declared the way this overlay calls them. */
extern void Gpu_AllocPacketBufs(int a0);
extern void Sys_SetFrameRate30(void);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Gfx_FadeOutToBlack(int arg0);
extern void Gfx_InitLights(void);
extern void Gfx_DrawParts(void *parts);
extern void Gfx_DrawWireModel(Actor *a0, int mode, CVECTOR *col);
extern void SetDrawMode(Stg35DrMode *p, int dfe, int dtd, int tpage, int tw);
extern void GsInitCoordinate2(Coord1F668 *, Coord1F668 *);
extern void Anim_StepModelAnim(Actor *);
extern int Digi_GetAnimFile(int arg0, int arg1);
extern int Anim_HasModelAnim(Actor *a0, int n);
extern void Actor_StopAxisMotion(Actor *arg0, int arg1);
extern void Actor_SetAxisMotion(Actor *arg0, int arg1, AxisMotion *arg2);
extern int Digi_GetModelFile(int id);
extern u_char *Digi_GetDefaultName(int);
extern int Math_PingPongRange(int v, int div, int lo, int hi);
extern u_short Rand_Next();
extern u_char *memset(u_char *s, int c, int n);
extern int Snd_AnySlotLoading(void);
extern void Snd_UnloadSlot(int idx);
extern void Snd_SetSlotContent(int idx, int v);
extern void Cd_FreeUnlockedFiles(void);
extern void Cd_QueueFile(int);
extern int Cd_GetFileState(int arg0);
extern int Cd_GetFileLba(int arg0);
extern int CdControl(int, u_char *, u_char *);
extern int CdControlB(u_char com, u_char *param, u_char *result);
extern u_char *CdIntToPos(int i, u_char *p);
extern int CdPosToInt(void *);
extern int CdSync(int mode, u_char *result);    /* the main C stub is void(void) */
extern int CdLastCom(void);
extern int func_8001E79C(int id);
extern int Digi_GetHitFxOffsetY(int id);
extern void Digi_GetCastFxOffsets(int a0, void *a1);
extern void Skill_GetFxSet(int id, int n, short *a, short *b);
extern int Skill_GetCastAnim(int id);
extern int Skill_GetPartsEntry(int id);
extern SkillShotXa *Skill_GetShotXa(int id);
extern int Skill_GetPower(int id);
extern int Skill_GetSpecialty(int id);

extern SysState Sys_State;
extern PadState Pad_State[];
extern short Sys_VsPartyConfirmed;

extern int Stg35_VsMenuPromptMsgs[];
extern int Stg35_VsMenuPhaseMasks[];
extern Stg35XY Stg35_MatchupLabelPos[];
extern short Stg35_MatchupLabelMsgs[];
extern Stg35XY Stg35_MatchupPartyPos[];
extern Stg35XY Stg35_MatchupTamerPos[];
extern int Stg35_GaugeDefPercent[];
extern AxisMotion Stg35_HitReactHop1Motion;
extern AxisMotion Stg35_HitReactHop2Motion;
extern AxisMotion Stg35_HitReactPushMotion;
extern int Stg35_XaTrackStart[];
extern int Stg35_XaTrackLength[];
extern Stg35XY Stg35_HpBarPosP1[];
extern Stg35XY Stg35_HpBarPosP2[];
extern short Stg35_CloseUpRotY[];
extern short Stg35_CloseUpVpz[];
extern short Stg35_CloseUpVry[];
extern short Stg35_BattleScript[];              /* battle script buffer (bss) */
extern int Stg35_CamShotVariant;

/* rodata {1, 2, 0x10}: Stg35_RoundBannerTask copies it to the stack as a whole (the local's initializer) */
typedef struct {
    /* 0x0 */ int v[3];
} Stg35Masks;
extern const Stg35Masks Stg35_RoundBannerMasks;

/* Task descriptors (Stg35_TaskDescs rows). */
extern TaskDesc Stg35_BgDesc;
extern TaskDesc Stg35_FightBgDesc;
extern TaskDesc Stg35_ActionLoadDesc;
extern TaskDesc Stg35_RootDesc;
extern TaskDesc Stg35_VsMenuDesc;
extern TaskDesc Stg35_MatchupDesc;
extern TaskDesc Stg35_BattleDesc;
extern TaskDesc Stg35_FighterDesc;
extern TaskDesc Stg35_RoundBannerDesc;
extern TaskDesc Stg35_XaPlayDesc;
extern TaskDesc Stg35_BattleHudDesc;
extern TaskDesc Stg35_BattleScriptDesc;
extern TaskDesc Stg35_CameraDesc;
extern TaskDesc Stg35_WinBannerDesc;
extern TaskDesc *Stg35_TaskDescs[];

#endif
