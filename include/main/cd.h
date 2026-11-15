#ifndef MAIN_CD_H
#define MAIN_CD_H

#include "main/game.h"

/* Functions src/main/cd.c defines. */
void *Cd_GetFileEntry(u_int arg0);
int Mem_GetOffsetEntry(int arg0, int *arg1);
int Cd_GetFileOrNull(int arg0);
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
void Cd_GetFilePos(int arg0, void *arg1);

#endif /* MAIN_CD_H */
