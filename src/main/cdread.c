#include "common.h"
#include "main/game.h"
#include "main/cdread.h"
#include "main/cd.h"

/* The asynchronous CD file read. */

CdReadState Cd_ReadState = { 0 };

int Cd_CheckNextSector(void) {
    
    CdGetSector(Cd_SectorHeader, 3);
    if (CdPosToInt(Cd_SectorHeader) == Cd_ReadState.nextLba) {
        Cd_ReadState.nextLba++;
        return 0;
    } else {
        return -1;
    }
}

void Cd_ReadSectorCallback(int a0, u_char *result) {
    if (a0 == 1 && Cd_CheckNextSector() == 0) {
        CdGetSector(Cd_ReadState.dest, CD_SECTOR_SIZE_DATA / 4);
        Cd_ReadState.dest += CD_SECTOR_SIZE_DATA;
        Cd_ReadState.sectorsLeft--;
        if (Cd_ReadState.sectorsLeft == 0) {
            CdReadyCallback(NULL);
            CdControlF(CdlPause, NULL);
        }
    } else {
        Cd_ReadState.sectorsLeft = -1;
        CdReadyCallback(NULL);
        CdControlF(CdlPause, NULL);
    }
}

void Cd_ReadSyncCallback(int ev, u_char *result) {
    if (ev == 5) {
        if (Cd_ReadState.state == 4) {
            CdControlF(CdlPause, NULL);
        } else {
            Cd_ReadState.state = 0;
            Cd_ReadState.sectorsLeft = Cd_ReadState.sectorCount;
            Cd_ReadFileAsync(Cd_ReadState.fileId, Cd_ReadState.buf);
        }
    } else if (ev == 2) {
        switch (Cd_ReadState.state) {
        case 1:
            Cd_ReadState.cdMode = CdlModeSpeed | CdlModeSize1;
            CdControlF(CdlSetmode, &Cd_ReadState.cdMode);
            Cd_ReadState.state++;
            break;
        case 2:
            CdReadyCallback(Cd_ReadSectorCallback);
            CdControlF(CdlReadN, NULL);
            Cd_ReadState.state++;
            break;
        case 3:
            Cd_ReadState.state = 4;
            break;
        case 4:
            if (Cd_ReadState.sectorsLeft == 0) {
                Cd_ReadState.state = 5;
                CdSyncCallback(NULL);
            } else {
                Cd_ReadState.state = 0;
                Cd_ReadState.sectorsLeft = Cd_ReadState.sectorCount;
                Cd_ReadFileAsync(Cd_ReadState.fileId, Cd_ReadState.buf);
            }
            break;
        }
    }
}

int Cd_PollRead(void) {
    switch (Cd_ReadState.state) {
    case 0:
        return 0;
    case 5:
        Cd_ReadState.state = 0;
        return 2;
    }
    return 1;
}

void Cd_ReadFileAsync(int fileId, void *dest) {
    CdlLOC pos;

    if (Cd_ReadState.state != 0) {
        while (Cd_PollRead() != 0) {}
    }
    Cd_GetFilePos(fileId, &pos);
    Cd_ReadState.sectorsLeft = Cd_GetFileSectors(fileId);
    Cd_ReadState.dest = dest;
    Cd_ReadState.sectorCount = Cd_ReadState.sectorsLeft;
    Cd_ReadState.fileId = fileId;
    Cd_ReadState.buf = dest;
    Cd_ReadState.nextLba = Cd_GetFileLba(fileId);
    Cd_ReadState.state += 1;
    CdSyncCallback(Cd_ReadSyncCallback);
    CdControlF(CdlSetloc, &pos);
}
