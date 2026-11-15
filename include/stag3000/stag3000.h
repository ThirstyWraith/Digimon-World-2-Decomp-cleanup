#ifndef STAG3000_H
#define STAG3000_H

#include "common.h"
#include "main/156C.h"
#include "main/task.h"

/* STAG3000 (Ovl_FileIds id 4, gameMode 0x5xx). */

/* Fight-message work: scale and palette (two words). */
typedef struct {
    /* 0x00 */ int scale;
    /* 0x04 */ int palette;
} Stg30FightMsgWork; /* size 0x8 */

/* Work of task D_80073040 (Stg30_ActionLoadUpdate, Stg30_ActionLoadAddSorted, Stg30_ActionLoadDestroy): two
   (file, lba) lists kept sorted by lba, plus a list of files to free. */
typedef struct {
    /* 0x000 */ short *script;  /* short command script (Stg30_ActionLoadUpdate) */
    /* 0x004 */ int loadTimer;
    /* 0x008 */ int files[60];
    /* 0x0F8 */ int lbas[60];
    /* 0x1E8 */ int keptFiles[30];
    /* 0x260 */ int tempFiles[30];
    /* 0x2D8 */ int count;
    /* 0x2DC */ int keptCount;
    /* 0x2E0 */ int tempCount;
    u_char _pad2E4[0x04];
    /* 0x2E8 */ int casterDigiId;
    /* 0x2EC */ int targetDigiIds[6];
    /* 0x304 */ int targetReactKinds[6];
    /* 0x31C */ int skillId;
    /* 0x320 */ int itemAction;
} Stg30ActionLoadWork; /* size 0x324 */

/* Work of task D_8007343C (camera, Stg30_CameraDraw). */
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
} Stg30CamWork; /* size 0x84 */

/* Work of task D_80073078 (destroy Stg30_CommandMenuDestroy). */
typedef struct {
    /* 0x00 */ short scale;
    u_char _pad02[0x02];
    /* 0x04 */ int text[4];
} Stg30CommandMenuWork; /* size 0x14 */

/* Work of task D_800732B8 (Stg30_FighterDestroy, Stg30_FighterSetVisible, Stg30_FighterQueueHomeReset, Stg30_FighterSetAnim). */
typedef struct {
    u_char _pad00[0x04];
    /* 0x04 */ int homeX;
    /* 0x08 */ int homeY;
    /* 0x0C */ int homeZ;
    /* 0x10 */ int facing;
    /* 0x14 */ int modelFile;
    /* 0x18 */ int drawTex;
    /* 0x1C */ int drawWire;
    /* 0x20 */ CVECTOR color;
    /* 0x24 */ int lastHudFlag;
    /* 0x28 */ int visible;
    /* 0x2C */ int skillId;
    /* 0x30 */ int homeResetTimer;
    /* 0x34 */ int anim;
    /* 0x38 */ int startDowned;
} Stg30FighterWork; /* size 0x3C */

/* Work of task D_80073358 (Stg30_InterruptSelectTask, Stg30_InterruptSelectDraw). */
typedef struct {
    /* 0x00 */ short scaleX;
    /* 0x02 */ short scaleY;
    /* 0x04 */ int palette;
    /* 0x08 */ int cursorPalette;
    /* 0x0C */ int choice;
    /* 0x10 */ int slot;
} Stg30InterruptSelectWork; /* size 0x14 */

/* XA task initialization: file ID, channel, and one-based macro-track. */
typedef struct {
    int file;
    int channel;
    int track;
} Stg30XaArgs;

/* XA work: copied arguments followed by the resolved LBA range. */
typedef struct {
    /* 0x00 */ Stg30XaArgs args;
    /* 0x0C */ int start;
    /* 0x10 */ int end;
} Stg30CdWork; /* size 0x14 */

/* Popup command supplied by BattleScript, not a world-space position. */
typedef struct {
    int kind;
    int value;
    int status;
} Stg30PopupArgs;

/* Work of Stg30_PopupDesc (0x14 bytes). */
typedef struct {
    /* 0x00 */ Stg30PopupArgs args;
    /* 0x0C */ int scale;
    /* 0x10 */ int palette;
} Stg30PopupWork; /* size 0x14 */

/* Work of task D_800734F8 (Stg30_FighterHudInit, Stg30_FighterHudDestroy). */
typedef struct {
    /* 0x00 */ Actor *ref;
    /* 0x04 */ short openScale;
    u_char _pad06[0x02];
    /* 0x08 */ int labelSlide;
    /* 0x0C */ int text[2];
} Stg30FighterHudWork;

/* Two-word init arg of task D_80073718. */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
} Stg30Pair;

/* Work of task D_80073718 (Stg30_ResultInit, Stg30_ResultDestroy). */
typedef struct {
    /* 0x00 */ Stg30Pair pair;
    /* 0x08 */ u_char buf0[8];
    /* 0x10 */ u_char buf1[8];
    /* 0x18 */ int expToNext[3];
    /* 0x24 */ int text[14];
} Stg30ResultWork;

/* Work of task D_800737C8 (Stg30_JoinPromptInit, Stg30_JoinPromptDraw). */
typedef struct {
    /* 0x00 */ int index;
    /* 0x04 */ int text[2];
    /* 0x0C */ Actor *fighter;
    /* 0x10 */ int windowVisible;
} Stg30JoinPromptWork;

/* 16-byte record of the Stg30_Battle.field_2AC array. */
typedef struct {
    /* 0x00 */ int turnType;
    /* 0x04 */ short target;
    /* 0x06 */ short skillId;
    /* 0x08 */ short effectKind;
    u_char _pad0A[0x02];
    /* 0x0C */ short hpDelta;  /* hp delta of the last hit */
    /* 0x0E */ u_char noCounter;
    /* 0x0F */ u_char noInterrupt;
} Stg30Turn;

/* Stg30_Battle: overlay state block (Stg30_InitBattle clears 0x3E0 bytes from here). */
typedef struct {
    /* 0x000 */ int fromCity;
    /* 0x004 */ int escapeResult;
    /* 0x008 */ int inputSlot;
    /* 0x00C */ int chosenTarget;
    /* 0x010 */ int menuChoice;
    /* 0x014 */ int cancelled;
    /* 0x018 */ DigiRosterEntry digis[6];  /* 0..2 the tamer's party (copies of Save_GameState.elems), 3..5 enemies */
    /* 0x240 */ EnemyAi enemyAi[6];
    /* 0x2AC */ Stg30Turn turns[7];
    /* 0x31C */ u_int statusFlags[6];
    /* 0x334 */ u_char killBuildup[6];
    u_char _pad33A[0x06];
    /* 0x340 */ u_char debuffed[6];
    /* 0x346 */ u_char buffed[6];
    /* 0x34C */ u_char leveledUp[3];
    /* 0x34F */ u_char preventFlags[6];  /* per-slot flag bytes (4 = no status recovery) */
    u_char _pad355[0x01];
    /* 0x356 */ short attackCur[6];
    /* 0x362 */ short defenseCur[6];
    /* 0x36E */ short speedCur[6];
    /* 0x37A */ short attackBase[6];
    /* 0x386 */ short defenseBase[6];
    /* 0x392 */ short speedBase[6];
    /* 0x39E */ short powerBuff[6];
    u_char _pad3AA[0x02];
    /* 0x3AC */ int itemId;
    /* 0x3B0 */ short statusMsg;
    /* 0x3B2 */ short itemColumn;
    /* 0x3B4 */ short actionTaken;
    u_char _pad3B6[0x02];
    /* 0x3B8 */ int lastTargets[6];
    /* 0x3D0 */ int interruptSlot;
    /* 0x3D4 */ int interruptActive;
    /* 0x3D8 */ int joinCandidate;
    /* 0x3DC */ int isBossFight;
} Stg30Battle; /* size 0x3E0 */

/* Battle child slots; the six fighter tasks begin at slot 11. */
typedef struct {
    /* 0x00 */ Actor *textBoxTask;
    Actor *reserved04[2];
    /* 0x0C */ Actor *commandTask;
    /* 0x10 */ Actor *cameraTask;
    /* 0x14 */ Actor *fightBgTask;
    Actor *reserved18[3];
    /* 0x24 */ Actor *bannerTask;
    /* 0x28 */ Actor *resultTask;
    /* 0x2C */ Actor *actors[6];
    Actor *reserved44;
    /* 0x48 */ Actor *scriptTask;
} Stg30BattleChildren;

/* Work of task D_800737A0 (init Stg30_SkillLearnInit, Stg30_SkillLearnCompact). */
typedef struct {
    /* 0x00 */ int slot;
    /* 0x04 */ int labelTexts[4];
    /* 0x14 */ int texts[20];
    /* 0x64 */ int text[3];
    /* 0x70 */ int descText;
    /* 0x74 */ short skillLists[2][12];
    /* 0xA4 */ int column;
    /* 0xA8 */ int cursorRow[2];
    /* 0xB0 */ int scroll[2];
    /* 0xB8 */ int count[2];
    /* 0xC0 */ int mpCost;
    /* 0xC4 */ int buttonIndex;
    /* 0xC8 */ int buttonRowActive;
} Stg30SkillLearnWork; /* size 0xCC */

/* Work of task D_800730D0 (init Stg30_ItemMenuInit; Stg30_ItemMenuBuildLists fills three id lists). */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int titleText;  /* first of 14 text words cleared by Stg30_ItemMenuUpdate */
    /* 0x08 */ int descText;
    /* 0x0C */ int columnTitles[3];
    /* 0x18 */ int texts[3][3];
    /* 0x3C */ int openScale;
    /* 0x40 */ int columnEnabled[3];
    /* 0x4C */ int columnBroken[3];
    /* 0x58 */ u_char itemLists[3][0x30];
    /* 0xE8 */ int itemCounts[3];
    /* 0xF4 */ int shownItem;
} Stg30ItemMenuWork; /* size 0xF8 */

/* Work of task D_80073138 (update Stg30_SkillMenuUpdate -> Stg30_SkillMenuRefreshText). */
typedef struct {
    /* 0x00 */ int texts[18]; /* [5] is the description text, [6 + row * 3 + col] the grid */
    /* 0x48 */ int shownSkill;
    /* 0x4C */ short openScale;
    u_char _pad4E[0x02];
    /* 0x50 */ int mpCost;
} Stg30SkillMenuWork; /* size 0x54 */

/* 0x1B-byte records of Stg30_SkillMenuLists (Stg30_SkillMenuRefreshText). */
typedef struct {
    /* 0x00 */ u_char disabled[0x0D];
    /* 0x0D */ u_char skillIds[0x0E];
} Stg30SkillList;

/* Init arg of task D_800737A0. */
typedef struct {
    /* 0x00 */ int slot;
    /* 0x04 */ short skillIds[12];
} Stg30SkillLearnArgs;

/* Stg30_FighterStateBackup: saved copy of the Stg30_Battle roster (Stg30_SaveFighterStates / Stg30_RestoreFighterStates). */
typedef struct {
    /* 0x000 */ DigiRosterEntry digis[6];
    /* 0x228 */ int statusFlags[6];
    /* 0x240 */ u_char debuffed[6];
    /* 0x246 */ u_char buffed[6];
    /* 0x24C */ short attackCur[6];
    /* 0x258 */ short defenseCur[6];
    /* 0x264 */ short speedCur[6];
} Stg30FighterBackup; /* size 0x270 */

/* Seven target words Stg30_CamEaseToward eases a Stg30CamWork camera toward. */
typedef struct {
    /* 0x00 */ int rotY;
    /* 0x04 */ int vpx;
    /* 0x08 */ int vpy;
    /* 0x0C */ int vpz;
    /* 0x10 */ int vry;
    /* 0x14 */ int originX;
    /* 0x18 */ int originZ;
} Stg30CamGoal;

/* Work of task D_80073170 (update Stg30_TargetSelectUpdate, draw Stg30_TargetSelectDraw). */
typedef struct {
    /* 0x00 */ int highlightDone;
    /* 0x04 */ int target;
    /* 0x08 */ int targetMode;
    /* 0x0C */ int firstSlot;
    /* 0x10 */ int lastSlot;
    /* 0x14 */ int effectKind;
    /* 0x18 */ int skillId;
    /* 0x1C */ int team;
} Stg30TargetSelectWork; /* size 0x20 */

extern AxisMotion Stg30_HitReactHop1Motion;
extern AxisMotion Stg30_HitReactHop2Motion;
extern AxisMotion Stg30_HitReactPushMotion;
extern void Actor_StopAxisMotion(Actor *arg0, int arg1);
extern void Actor_SetAxisMotion(Actor *arg0, int arg1, AxisMotion *arg2);
extern int Actor_ApplyAxisMotion(Actor *a0, int i);
extern int Actor_ApplyAxisMotionRev(Actor *a0, int i);
extern int Anim_HasModelAnim(Actor *a0, int n);
extern void Stg30_FighterSetAnim(Actor *a0, int anim);
extern void Stg30_PlayHitReactSound(Actor *a0);

/* 8-byte text layout records of Stg30_ResultTextLayout (Stg30_ResultUpdate). */
typedef struct {
    /* 0x00 */ u_char slot;
    /* 0x01 */ u_char src;
    /* 0x02 */ u_char color;
    /* 0x03 */ u_char bigFont;
    /* 0x04 */ TextPos pos;
} Stg30TextRec;

extern Stg30TextRec Stg30_ResultTextLayout[];
extern int Digi_GetExpToNextLevel(int, int, int);
extern u_char *Stg30_NumToDigits(u_char *out, int n);
extern void Stg30_LevelUpStats(DigiRosterEntry *);

extern int Stg30_FighterHudParts[];
extern int Stg30_StatusIconGroups[];
extern int Stg30_StatusIconFlags[];
extern TextPos Stg30_StatusIconPos[];
extern void Stg30_SetGaugeParts(GfxPart *p, int unit, int num, int den);

extern int Stg30_SkillMenuArrowBlinkMasks[];
extern TextPos Stg30_SkillMenuCursorPos[];
extern int Stg30_SkillMenuColHideMasks[];

extern int Stg30_TargetCursorMasks[];
extern int Stg30_TargetAllEnemiesMask;
extern int Stg30_TargetAllAlliesMask;
extern int func_8001F0E4(int id);
extern int func_8001F020(int id);
extern int Stg30_FighterHudFadeDelay[];
extern TextPos Stg30_FighterHudNamePos[];
extern u_char Stg30_OrderLabelMsgs[];
extern Halves Stg30_OrderLabelPos[];
extern void Mem_FillWordsNeg1(int *arg0, int arg1);

extern u_char Stg30_CursorBlinkPalettes[];
extern int Stg30_ResultParts[];
extern TextPos Stg30_ItemListTextPos[];
extern const TextPos Stg30_ItemDescTextPos;
extern TextPos Stg30_SkillListTextPos[];
extern const TextPos Stg30_SkillDescTextPos;
extern int Stg30_InterruptCursorMasks[];
extern int Stg30_XaTrackStart[];
extern int Stg30_XaTrackLength[];
extern int Stg30_PopupItemMasks[];
extern int Stg30_PopupNumMasks[];
extern int Stg30_PopupNumParts[];
extern int Stg30_BannerParts[];
extern Halves Stg30_SkillLearnTextPos[];
extern DungState Dung_State;
extern short Stg30_CloseUpRotY[];  /* camera goal x per party slot (Stg30_CameraUpdate) */
extern short Stg30_CloseUpVpz[];  /* camera goal tables indexed by digimon height step */
extern short Stg30_CloseUpVry[];
extern int Stg30_FightBgModels[];
extern int Stg30_SpecialFightBgModel;
extern int Stg30_FightBgByFloorElem[];
extern int Stg30_FightMsgParts[];
extern SysState Sys_State;
extern GameState Save_GameState;
extern int Gfx_ZeroVector[];

/* main exe */
extern void Text_CloseArray(int *arg0, int arg1);
extern int CdControlF(int, u_char *);
extern void Anim_SetModelAnim(Actor *, int);
extern int func_8001E8D0(int id);
extern int Skill_GetRank(int id);
extern void Snd_PlayById(int, int);
extern void Gfx_DrawParts(void *parts);
extern ActorModel *Gfx_AttachModel(Actor *, int);
extern void Actor_UpdateTransform(Actor *);
extern void Gfx_CalcModelBoneMatrices(Actor *);
extern void Gfx_DrawTexModel(Actor *, int);
extern void Digi_InitFromTable(int, int, DigiRosterEntry *);
extern int Skill_GetPower(int id);
extern int Skill_GetCureFlags(int id);
extern int Skill_GetMpCost(int id);
extern void Cd_FreeFile(int);
extern void *Cd_GetFileEntry(u_int);
extern int Item_GetDescText(int);
extern int Item_GetNameText(int);
extern int Skill_GetDescText(int);
extern int Skill_GetNameText(int);
extern void Text_Open(void *, TextOpenArgs *);
extern void Mem_Zero(void *, int);
extern int Flag_Test(int);
extern void Actor_InitTransform(Actor *a0, int *a1, int a2);
extern void Gfx_ResetModelBones(Actor *);
extern void RotMatrixYXZ(short *, Mat1F668 *);
extern void GsSetProjection(int);
extern void GsInitCoordinate2(Coord1F668 *, Coord1F668 *);
extern int GsSetRefView2(GsRVIEW2 *);
extern void Gpu_InitDoubleBuffer(int, int, int, int);
extern int Math_CycleRange(int, int, int, int);
extern void Gfx_HidePartsByMask(GfxPart *, int);
extern void Text_Close(int *);
extern void Text_OpenById(void *, int, int, Halves);
extern int Digi_GetModelFile(int id);
extern void Anim_StepModelAnim(Actor *);
extern void Gfx_DrawWireModel(Actor *, int, CVECTOR *);
extern void Gfx_SetPartsScale(GfxPart *, int, int);
extern void Gfx_FadeOutToBlack(int);
extern void Skill_GetFxSet(int id, int n, short *a, short *b);
extern int func_8001E79C(int id);
extern int Digi_GetHitFxOffsetY(int id);
extern int Skill_GetType(int id);
extern void Gfx_SetPartsNumber(GfxPart *, int, int, int);
extern void Digi_GetCastFxOffsets(int a0, void *a1);
extern int Math_PingPongRange(int v, int div, int lo, int hi);
extern int Item_GetCategory(int id);
extern void Text_OpenPacked(void *, int, u_int, Halves);
extern int Skill_GetSpecialty(int id);
extern int Digi_GetSpecialty(int id);
extern int Cd_GetFileLba(int);
extern int CdControl(int, u_char *, u_char *);
extern int CdControlB(int, u_char *, u_char *);
extern u_char *CdIntToPos(int, u_char *);
extern int CdSync(int, u_char *);
extern int CdLastCom(void);
extern int CdPosToInt(u_char *);
extern int Skill_GetPartsEntry(int id);
extern int func_8001F044(int id);
extern u_short Rand_Next(void);

/* overlay */
extern void Stg30_FighterSetVisible(Actor *a0, int a1);
extern void Stg30_FighterQueueHomeReset(Actor *a0);
extern void Stg30_BuildSkillScript(int);
extern void Stg30_BuildGuardScript(int);
extern int Stg30_CamEaseStep(int a, int b);
extern void Stg30_SetCameraShot(int state);
extern int Stg30_AiCheckCondition(int, int);
extern int Stg30_PickTarget(int, int, int);
extern int Stg30_GetSkillEffectKind(int id);
extern int Stg30_TurnOrderGet(int i);
extern void Stg30_OpenItemText(void *a0, int id, int color, TextPos pos, int name, int delay);
extern void Stg30_OpenSkillText(void *a0, int id, int color, TextPos pos, int name, int delay);
extern void Stg30_ShowPartyFighters(Actor *a0);

/* part 36 salvage */
extern int Skill_GetTarget(int id);
extern void Stg30_TurnOrderClear(void);
extern void Stg30_TurnOrderInsert(int idx, int v);
extern void Stg30_TurnOrderRemove(int i);
extern int Stg30_TurnOrderFind(int v);
extern int Stg30_TurnOrderFreeIndex(void);
extern int Stg30_StatusWearOff4Masks[];
extern u_short Stg30_StatusWearOff4Labels[];
extern int Stg30_StatusWearOff3Masks[];
extern u_short Stg30_StatusWearOff3Labels[];
extern int Skill_GetCastAnim(int id);
extern u_short Stg30_HpMpGrowth[6][3][4];
extern u_short Stg30_AtkDefGrowth[5][3][4];
extern u_short Stg30_SpeedGrowth[5][3][4];
extern int Digi_GetRank(int id);
extern int Digi_GetStatGrowth(int id, int k);
extern int Digi_GetType(int id);
extern PadState Pad_State[];
extern const Halves Stg30_SkillMenuTitlePos;
extern Halves Stg30_SkillColumnLabelPos[];
extern void Stg30_SkillMenuRefreshText(Actor *a0);
extern void Stg30_ItemMenuRefreshText(Actor *a0);
extern int Stg30_TargetFirst(int team, int flag, int mode);
extern int Stg30_TargetPrev(int team, int cur, int flag, int mode);
extern int Stg30_TargetNext(int team, int cur, int flag, int mode);
extern int Stg30_ItemToSkillId(int c);
extern const Halves Stg30_ItemMenuTitlePos;
extern Halves Stg30_ItemColumnLabelPos[];
extern int Stg30_ItemMenuArrowBlinkMasks[];
extern int Stg30_ItemMenuColHideMasks[];
extern TextPos Stg30_ItemMenuCursorPos[];
extern void Stg30_SkillLearnRefreshList(Actor *a0);
extern void Stg30_SkillLearnRefreshButtons(Actor *a0);
extern void Stg30_SkillLearnCompact(Actor *a0, int row);
extern int Stg30_CalcCannonDamage(int idx, int id, int lvl);
extern int Skill_GetStatusFlags(int id);
extern int func_8001F10C(int id);
extern int Skill_GetBuffFlags(int id);
extern int func_8001F158(int id);
extern int Stg30_CompareTypes(int a, int b);
extern int Stg30_CompareSpecialty(int a, int b);
extern int Stg30_GetFloorSpecialty(void);
extern void Stg30_StatDebuff(short *max, short *b, short *c);
extern void Stg30_StatBuff(short *max, short *b, short *c);
extern int Stg30_ApplySkillStatus(int attacker, int target, int tech, short *p4, short *p5);
extern int Stg30_CureStatusMasks[];
extern short Stg30_CureStatusLabels[];

extern const Halves Stg30_TamerNameTextPos;

extern Halves Stg30_JoinPromptTextPos[];
extern u_char Stg30_MemoryCapacity[];
extern DungState *Dung_StatePtr;
extern u_char *Digi_GetDefaultName(int);
extern void Digi_SortRoster(void);
extern void Flag_Set(int, int);
extern void Stg30_JoinCreateDigi(Actor *a0, int a1);
extern void Stg30_DimFightersExcept(int sel, int from, int to);
extern void Stg30_UndimPartyFighters(void);
extern short Stg30_JoinChance[][3];
extern int Digi_GetAnimFile(int arg0, int arg1);
extern void Cd_QueueFile(int);
extern int Cd_GetFileState(int arg0);
extern void Cd_QueueStag4000Files(void);
extern int Stg30_HasSkillOrNew(DigiRosterEntry *a0, short *a1, u_char id);
extern int Stg30_RankCanLearnSkill(int a0, u_char a1);
extern void Stg30_ActionLoadAddSorted(Actor *a0, int file, int lba);
extern int Item_GetBagCapacity(void);
extern void Item_SortList(void);
extern int Stg30_ApplyItemEffect(int target, int tech, short *p3, short *p4);

/* Work of the battle script runner (Stg30_BattleScriptTask): program counter into Stg30_BattleScript. */
typedef struct {
    /* 0x00 */ short *pc;
} Stg30WorkPc;

/* Child-task slots at Actor.children of the script runner (Task_Create completion words). */
typedef struct {
    /* 0x00 */ Actor *field_0;
    /* 0x04 */ Actor *field_4;
    /* 0x08 */ Actor *field_8;
    /* 0x0C */ Actor *interruptTask;
    /* 0x10 */ Actor *actionLoadTask;
    /* 0x14 */ Actor *xaTask;
} Stg30Slots;

extern void Stg30_SetDigiAction(Actor *a0, int a1, int a2);
extern SkillShotXa *Skill_GetShotXa(int id);

/* Work of the battle main task D_800731A0 (update Stg30_BattleUpdate). */
typedef struct {
    /* 0x00 */ int field_0;
    /* 0x04 */ int field_4;
    /* 0x08 */ int counterQueued;
} Stg30BattleWork; /* size 0xC */

extern void Stg30_InitBattle(void);
extern void Snd_SetSlotContent(int idx, int v);
extern int Snd_AnySlotLoading(void);
extern void Cd_FreeUnlockedFiles(void);
extern void Gpu_AllocPacketBufs(int a0);
extern void Gfx_InitLights(void);
extern void Sys_SetFrameRate30(void);
extern void Gpu_SetBgClearColor(int a0, int a1, int a2);
extern void Gpu_ClearScreens(void);
extern void Gfx_FadeInFromBlack(int arg0);
extern void Enemy_InitRosterEntry(int a0, int a1, DigiRosterEntry *e, EnemyAi *o);
extern void Enemy_GetSetSummary(int id, EnemySetSummary *out);
extern void Stg30_ResetPartyStats(void);
extern void Stg30_AiChooseEnemyTurns(void);
extern void Stg30_BuildTurnOrder(void);
extern int Stg30_UpdateTurnStatus(int idx);
extern void Stg30_SaveFighterStates(void);
extern void Stg30_RetargetAction(void);
extern int Stg30_PrepareAction(int idx);
extern void Stg30_RestoreFighterStates(void);
extern void Stg30_BattleLostUpdate(Actor *a0);
extern void Stg30_ResetAllFightersHome(Actor *a0);
extern void Stg30_ShowAllFighters(Actor *a0);
extern void Stg30_BuildItemScript(void);
extern void Stg30_BattleWonUpdate(Actor *a0);
extern int func_8001F180(int id);
extern int Stg30_ApplySkillDamage(int attacker, int target, int tech, short *p4, short *p5);
extern int Stg30_SkillHitCheck(int idx, short *tgt, int n, int id);
extern int Stg30_RepeatSkillCount;

/* Task descriptors (Stg30_TaskDescs rows). */
extern TaskDesc Stg30_BannerDesc;
extern TaskDesc Stg30_FightBgDesc;
extern TaskDesc Stg30_ActionLoadDesc;
extern TaskDesc Stg30_CommandInputDesc;
extern TaskDesc Stg30_CommandMenuDesc;
extern TaskDesc Stg30_ItemMenuDesc;
extern TaskDesc Stg30_SkillMenuDesc;
extern TaskDesc Stg30_TargetSelectDesc;
extern TaskDesc Stg30_BattleDesc;
extern TaskDesc Stg30_BattleScriptDesc;
extern TaskDesc Stg30_FighterDesc;
extern TaskDesc Stg30_FightMsgDesc;
extern TaskDesc Stg30_PopupDesc;
extern TaskDesc Stg30_InterruptSelectDesc;
extern TaskDesc Stg30_XaPlayDesc;
extern TaskDesc Stg30_CameraDesc;
extern TaskDesc Stg30_FighterHudDesc;
extern TaskDesc Stg30_ResultDesc;
extern TaskDesc Stg30_SkillLearnDesc;
extern TaskDesc Stg30_JoinPromptDesc;
extern TaskDesc *Stg30_TaskDescs[];

/* BSS storage and padding are defined in asm/USA/stag3000/retail_bss.s.
 * These declarations do not control allocation order. */
/* stag3000_100C.c */
extern int Stg30_CommandMenuCursor;
extern u_char D_800737E4[4];
extern short Stg30_ItemMenuColumn;
extern u_char D_800737EA[6];
extern short Stg30_ItemMenuRow[3];
extern u_char D_800737F6[2];
extern short Stg30_ItemMenuScroll[3];
extern u_char D_800737FE[2];
extern short Stg30_SkillMenuColumn;
extern u_char D_80073802[6];
extern short Stg30_SkillMenuRow[4];
extern short Stg30_SkillMenuScroll[4];
extern u_char D_80073818[8];
extern Stg30SkillList Stg30_SkillMenuLists[4];
extern u_char D_8007388C[4];
/* stag3000_6A88.c */
extern short Stg30_BattleScript[0xC8];
/* stag3000_AF5C.c */
extern int Stg30_TurnOrder[12];
extern Stg30FighterBackup Stg30_FighterStateBackup;
extern Stg30Battle Stg30_Battle;
/* stag3000_CC70.c */
extern int Stg30_CamShotVariant; /* random camera variant (0..3) */

typedef enum {
    ELEMENT_WATER    = 0,
    ELEMENT_FIRE     = 1,
    ELEMENT_NATURE   = 2,
    ELEMENT_MACHINE  = 3,
    ELEMENT_DARKNESS = 4,
    ELEMENT_NONE     = 5,
    ELEMENT_RANDOM   = 6
} Element;

typedef enum {
    TILE_WATER = 2,
    TILE_FIRE  = 3,
    TILE_GREEN = 4,
    TILE_GOLD  = 5,
    TILE_BLACK = 6
} FloorTile;

typedef enum {
    APPLY_CANT_RECOVER_HP       = 1 << 1,
    APPLY_CANT_RECOVER_STATUS   = 1 << 2,
    PREVENT_COUNTERS_INTERRUPTS = 1 << 3,
    APPLY_INVINCIBILITY         = 1 << 4
} ApplyTechPreventFlags;

typedef enum {
    CANT_RECOVER_HP      = 1 << 1,
    CANT_RECOVER_STATUS  = 1 << 2,
    INVINCIBLE_THIS_TURN = 1 << 3
} TechPreventFlagsStatus;

typedef enum {
    ATTACK_DEBUFF  = 1 << 0,
    ATTACK_BUFF    = 1 << 1,
    DEFENSE_DEBUFF = 1 << 2,
    DEFENSE_BUFF   = 1 << 3,
    SPEED_DEBUFF   = 1 << 4,
    SPEED_BUFF     = 1 << 5,
    REMOVE_DEBUFFS = 1 << 8,
    REMOVE_BUFFS   = 1 << 9,
    VACCINE_DEBUFF = 1 << 10,
    VIRUS_DEBUFF   = 1 << 11,
    DATA_DEBUFF    = 1 << 12
} TechBuffFlags;


typedef enum {
    STATUS_POISONED          = 1 << 0,
    STATUS_PARALYZED         = 1 << 1,
    STATUS_CONFUSED          = 1 << 2,
    STATUS_DEMOTIVATED       = 1 << 3,
    STATUS_UNKNOWN           = 1 << 5,
    STATUS_POISON_ATTACKER   = 1 << 6,
    STATUS_POISONING_POWER   = 1 << 7,
    STATUS_PARALYZING_POWER  = 1 << 8,
    STATUS_CONFUSING_POWER   = 1 << 9,
    STATUS_ALL_TECH_WATER    = 1 << 10,
    STATUS_ALL_TECH_FIRE     = 1 << 11,
    STATUS_ALL_TECH_NATURE   = 1 << 12,
    STATUS_ALL_TECH_MACHINE  = 1 << 13,
    STATUS_ALL_TECH_DARKNESS = 1 << 14,
    STATUS_ZOMBIE            = 1 << 15,
    STATUS_UNTARGETABLE      = 1 << 16
} StatusEffects;

typedef enum {
    ONE_THIRD_POISON          = 1 << 0,
    TWO_THIRDS_POISON         = 1 << 1,
    POISON_IF_COUNTERING      = 1 << 2,
    ONE_THIRD_PARALYZE        = 1 << 4,
    TWO_THIRDS_PARALYZE       = 1 << 5,
    PARALYZE_IF_COUNTERING    = 1 << 6,
    PARALYZE_IF_INTERRUPTING  = 1 << 7,
    ONE_THIRD_CONFUSE         = 1 << 8,
    TWO_THIRDS_CONFUSE        = 1 << 9,
    CONFUSE_IF_COUNTERING     = 1 << 10,
    APPLY_DEMOTIVATION        = 1 << 12,
    APPLY_UNKNOWN_EFFECT      = 1 << 14,
    MAKE_TARGET_POISONOUS     = 1 << 15,
    APPLY_POISONING_POWER     = 1 << 16,
    MAKE_TARGET_TECH_FIRE     = 1 << 17,
    MAKE_TARGET_TECH_WATER    = 1 << 18,
    APPLY_PARALYZING_POWER    = 1 << 19,
    APPLY_CONFUSING_POWER     = 1 << 20,
    MAKE_TARGET_TECH_NATURE   = 1 << 21,
    MAKE_TARGET_TECH_MACHINE  = 1 << 22,
    MAKE_TARGET_TECH_DARKNESS = 1 << 23,
    ZOMBIE_ON_DEAD_TARGET     = 1 << 24,
    APPLY_UNTARGETABLE        = 1 << 25
} TechStatusFlags;

typedef enum  {
    CURE_POISON          = 1 << 0,
    CURE_PARALYZE        = 1 << 1,
    CURE_CONFUSION       = 1 << 2,
    CURE_DEMOTIVATION    = 1 << 3,
    REVIVE_AND_FULL_HEAL = 1 << 17
} TechCureFlags;

typedef enum {
    DMG_150_PERCENT_RETURNED                   = 1 << 0,
    HEAL_TARGET_IF_DISADVANTAGE                = 1 << 1,
    COUNTER_FAIL_UNTRIGGERED                   = 1 << 2,
    FAST_PRIORITY_MOVE                         = 1 << 3,
    PWR_BUILDUP_PER_USE                        = 1 << 4,
    DMG_150_PERC_IF_COUNTER                    = 1 << 5,
    DMG_150_PERC_IF_SELF_POISONED              = 1 << 6,
    DMG_150_PERC_IF_TARGET_INTERRUPTS          = 1 << 7,
    DMG_150_PERC_IF_TARGET_COUNTERS            = 1 << 8,
    /* only if interrupt isn't performed */
    DMG_150_PERC_IF_TARGET_COUNTERS_INTERRUPTS = 1 << 9,
    UNKNOWNFLAG1                               = 1 << 10,
    ABSORB_HP_FROM_DMG                         = 1 << 11,
    COUNTER_MP_PAYBACK                         = 1 << 12,
    STEAL_UP_TO_100MP                          = 1 << 13,
    ABSORB_TARGET_TECH_MP                      = 1 << 14
} TechUnk1Flags;

typedef enum {
    DEAL_HALF_HP_DMG        = 1 << 1,
    FULL_HEAL               = 1 << 2,
    KILL_IF_UNDER_60        = 1 << 3,
    KILL_ON_THIRD_HIT       = 1 << 4,
    RANDOM_REDUCE_MP_4_7    = 1 << 5,
    RANDOM_REDUCE_MP_13_20  = 1 << 6,
    TRANSFER_STATUS_EFFECTS = 1 << 9
} TechUnk2Flags;

typedef enum {
    DISADVANTAGE = -1,
    NEUTRAL      = 0,
    ADVANTAGE    = 1
} AdvantageState;

typedef enum {
    TURN_ATTACK         = 1,
    TURN_COUNTER_ATTACK = 2,
    TURN_INTERRUPT      = 3,
    TURN_ASSIST         = 4,
    TURN_GUARD          = 5
} BattleTurnType;

typedef enum {
    ROOKIE   = 0,
    CHAMPION = 1,
    ULTIMATE = 2,
    MEGA     = 3
} EvoStage;



#endif
