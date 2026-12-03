#ifndef MAIN_CDREAD_H
#define MAIN_CDREAD_H

#include "main/game.h"

/* Functions src/main/cdread.c defines. */
int Cd_CheckNextSector(void);
void Cd_ReadSectorCallback(int a0, u_char *result);
void Cd_ReadSyncCallback(int ev, u_char *result);
int Cd_PollRead(void);
void Cd_ReadFileAsync(int fileId, void *dest);

#endif /* MAIN_CDREAD_H */
