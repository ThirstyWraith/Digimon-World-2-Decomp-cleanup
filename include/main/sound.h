#ifndef MAIN_SOUND_H
#define MAIN_SOUND_H

#include "main/game.h"

/* Functions src/main/sound.c defines. */
extern void Snd_SetSlotContent(int, int);
void Snd_ServiceSlotLoads(void);
int Snd_AnySlotLoading(void);
void Snd_StopAll(void);
void Snd_StopById(int id);
void Snd_UnloadSlot(int idx);
void Snd_SetSlotContent(int idx, int v);
void Snd_PlayById(int id, int set);
void Snd_Init(void);
void Snd_SaveCurrentId(void);
void Snd_RestoreSavedId(void);

#endif /* MAIN_SOUND_H */
