#ifndef MAIN_CD_H
#define MAIN_CD_H

#include "main/156C.h"

#define CD_SECTOR_SIZE_DATA 2048

#define CdlNop        1
#define CdlSetloc     2
#define CdlPlay       3
#define CdlForward    4
#define CdlBackward   5
#define CdlReadN      6
#define CdlStandby    7
#define CdlStop       8
#define CdlPause      9
#define CdlMute      11
#define CdlDemute    12
#define CdlSetfilter 13
#define CdlSetmode   14
#define CdlGetparam  15
#define CdlGetlocL   16
#define CdlGetlocP   17
#define CdlGetTN     19
#define CdlGetTD     20
#define CdlSeekL     21
#define CdlSeekP     22
#define CdlReadS     27

#define CdlModeStream  0x100
#define CdlModeStream2 0x120
#define CdlModeSpeed    0x80
#define CdlModeRT       0x40
#define CdlModeSize1    0x20
#define CdlModeSize0    0x10
#define CdlModeSF       0x08
#define CdlModeRept     0x04
#define CdlModeAP       0x02
#define CdlModeDA       0x01

#define CdlNoIntr      0
#define CdlDataReady   1
#define CdlComplete    2
#define CdlAcknowledge 3
#define CdlDataEnd     4
#define CdlDiskError   5

typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} CdlLOC;
typedef struct {
	u_char file;
	u_char chan;
	u_short pad;
} CdlFILTER;

/* Functions src/main/cd.c defines. */
void *Cd_GetFileEntry(u_int arg0);
int Mem_GetOffsetEntry(int arg0, int *arg1);
void *Cd_GetFileOrNull(int arg0);
void Cd_ClearFileCache(void);
CdCacheEntry *Cd_FindCachedFile(int fileId);
CdCacheEntry *Cd_FindFreeCacheSlot(void);
CdCacheEntry *Cd_FindLruCachedFile(void);
int Cd_GetFileState(int arg0);
void Cd_EvictLruFile(void);
void Cd_QueueFile(int id);
void Cd_ServiceQueue(void);
void Cd_LoadFileSync(int arg0);
void *Cd_GetFileSync(int arg0);
void Cd_FreeFile(int);
void Cd_LockFile(int a0);
void Cd_UnlockFile(int a0);
void Cd_FreeUnlockedFiles(void);
int Cd_IsFileValid(int arg0);
int Cd_GetFileSectors(int arg0);
int Cd_GetFileLba(int arg0);
void Cd_GetFilePos(int fileId, CdlLOC *pos);

#endif /* MAIN_CD_H */
