#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/cd.h"
#include "main/digilist.h"
#include "main/mem.h"


int Cd_QueueActive = 0;
/* Unreferenced: the number of CD files (Cd_FileLba entries). */
int Cd_FileCount = CD_FILE_COUNT;
/* CD file table: start LBA and size in sectors per file id (disc layout). */
INCLUDE_BIN(Cd_FileLba, "assets/main/cd_file_lba.bin");
INCLUDE_BIN(Cd_FileSectors, "assets/main/cd_file_sectors.bin");

void *Cd_GetFileEntry(u_int arg0) {
    u_int index;
    u_char *base;
    if (arg0 == 0) {
        return 0;
    }
    index = arg0 & 0xFFFF;
    base = (u_char *)Cd_GetFileSync(arg0 >> 16);
    return (void *)(((u_int *)base)[index] + (u_int)base);
}

int Mem_GetOffsetEntry(int arg0, int *arg1) {
    if (arg0 == 0) {
        return 0;
    }
    return arg1[(u_short)arg0] + (int)arg1;
}

void* Cd_GetFileOrNull(int fileId) {
    if (fileId == 0) {
        return NULL;
    } else {
        return Cd_GetFileSync(fileId);
    }
}

void Cd_ClearFileCache(void) {
    int i;
    CdCacheEntry *p = Cd_FileCache;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++, p++) {
        p->fileId = 0;
        p->data = 0;
        p->state = 0;
        p->locked = 0;
        p->lastUsed = 0;
    }
}

CdCacheEntry *Cd_FindCachedFile(int fileId) {
    int i;
    CdCacheEntry *p = Cd_FileCache;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++, p++) {
        if (p->fileId == fileId) return p;
    }
    return NULL;
}

CdCacheEntry *Cd_FindFreeCacheSlot(void) {
    int i;
    CdCacheEntry *p = Cd_FileCache;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++, p++) {
        if (p->fileId == 0) return p;
    }
    return NULL;
}

CdCacheEntry *Cd_FindLruCachedFile(void) {
    int min = Sys_State.frameCount;
    CdCacheEntry *p = Cd_FileCache;
    CdCacheEntry *best = 0;
    int i;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++, p++) {
        if (p->fileId == 0) continue;
        if (p->locked != 0) continue;
        if (p->state != 3) continue;
        if (min < p->lastUsed) continue;
        min = p->lastUsed;
        best = p;
    }
    return best;
}

int Cd_GetFileState(int fileId) {
    CdCacheEntry *e = Cd_FindCachedFile(fileId);

    if (e != 0) {
        e->lastUsed = Sys_State.frameCount;
        return e->state;
    }
    return 0;
}

void Cd_EvictLruFile(void) {
    CdCacheEntry *p = Cd_FindLruCachedFile();
    Mem_Free(p->data);
    p->fileId = 0;
    p->data = 0;
    p->lastUsed = 0;
    p->state = 0;
    p->locked = 0;
}

void Cd_QueueFile(int fileId) {
    CdCacheEntry *p = Cd_FindCachedFile(fileId);

    if (p != NULL) {
        p->lastUsed = Sys_State.frameCount;
    } else {
        p = Cd_FindFreeCacheSlot();
        p->fileId = fileId;
        p->data = Mem_Alloc(Cd_GetFileSectors(fileId) * CD_SECTOR_SIZE_DATA, 3);
        p->state = 1;
        p->lastUsed = 0;
        Cd_QueueActive = 1;
    }

}

void Cd_ServiceQueue(void) {
    int started;
    int busy;
    int i;
    CdCacheEntry *p;

    if (Cd_QueueActive == 0) {
        return;
    }
    if (Cd_PollRead() != 0) {
        return;
    }
    p = Cd_FileCache;
    started = 0;
    busy = 0;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++, p++) {
        if (p->fileId == 0) {
            continue;
        }
        if (p->state != 1) {
            if (p->state == 2) {
                p->state = 3;
                p->lastUsed = Sys_State.frameCount;
                busy = 1;
            }
        } else {
            busy = 1;
            if (started == 0) {
                Cd_ReadFileAsync(p->fileId, p->data);
                p->state = 2;
                p->lastUsed = Sys_State.frameCount;
                started = busy;
            }
        }
    }
    if (busy == 0) {
        Cd_QueueActive = 0;
    }
}

void Cd_LoadFileSync(int fileId) {
    Cd_QueueFile(fileId);
    do {
        Cd_ServiceQueue();
    } while (Cd_GetFileState(fileId) != 3);
}

void *Cd_GetFileSync(int fileId) {
    CdCacheEntry *p = Cd_FindCachedFile(fileId);
    if (p != NULL && p->state == 3) {
        p->lastUsed = Sys_State.frameCount;
    } else {
        while (Cd_PollRead() != 0) {
        }
        Cd_LoadFileSync(fileId);
    }
    return Cd_FindCachedFile(fileId)->data;
}

void Cd_FreeFile(int fileId) {
    CdCacheEntry *p = Cd_FindCachedFile(fileId);
    if (p != NULL) {
        if (p->state == 3) {
            Mem_Free(p->data);
            p->fileId = 0;
            p->data = 0;
            p->lastUsed = 0;
            p->state = 0;
        }
    }
}

void Cd_LockFile(int fileId) {
    CdCacheEntry *p = Cd_FindCachedFile(fileId);
    if (p != NULL) {
        if (p->state == 3) {
            p->locked = 1;
        }
    }
}

void Cd_UnlockFile(fileId) {
    CdCacheEntry *p = Cd_FindCachedFile(fileId);
    if (p != NULL) {
        if (p->state == 3) {
            p->locked = 0;
        }
    }
}

void Cd_FreeUnlockedFiles(void) {
    int i;
    for (i = 0; i < ARRAY_SIZE(Cd_FileCache); i++) {
        if (Cd_FileCache[i].fileId != 0 && Cd_FileCache[i].locked == 0) {
            Mem_Free(Cd_FileCache[i].data);
            Cd_FileCache[i].fileId = 0;
            Cd_FileCache[i].data = 0;
            Cd_FileCache[i].lastUsed = 0;
            Cd_FileCache[i].state = 0;
        }
    }
}

int Cd_IsFileValid(int fileId) {
    return Cd_FileLba[fileId] != 0;
}

int Cd_GetFileSectors(int fileId) {
    return Cd_FileSectors[fileId];
}

int Cd_GetFileLba(int fileId) {
    return Cd_FileLba[fileId];
}

void Cd_GetFilePos(int fileId, CdlLOC *pos) {
    CdIntToPos(Cd_FileLba[fileId], (u_char *)pos);
}
