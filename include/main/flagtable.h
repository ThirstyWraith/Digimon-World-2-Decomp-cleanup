#ifndef MAIN_FLAGTABLE_H
#define MAIN_FLAGTABLE_H

#include "main/game.h"

/* Functions src/main/flagtable.c defines. */
void Flag_SetTableFile(int arg0);
Blk18 *Flag_GetEntryCondBlock(FlagEntryIdx *arg0);
Blk18 *Flag_GetBranchCondBlock(FlagEntryIdx *arg0, int arg1);
Blk18 *Flag_GetBranchSetBlock(FlagEntryIdx *arg0, int arg1);
int Flag_NextPassingEntry(void);
void Flag_FirstPassingEntry(void);
FlagBranchEntry *Flag_GetEntry(int index);
int Flag_SelectBranch(int arg0);
int Flag_GetTableBase(void);
Blk12 *Flag_GetEntryPosList(int);
short Flag_GetEntryDigiId(int);
short Flag_GetEntryDir(int);

#endif /* MAIN_FLAGTABLE_H */
