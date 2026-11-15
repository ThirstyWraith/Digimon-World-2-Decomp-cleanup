#ifndef MAIN_NAMEENTRY_H
#define MAIN_NAMEENTRY_H

#include "main/game.h"

/* Functions src/main/nameentry.c defines. */
extern u_char Menu_NameEntryGetChar(Actor *);
extern void Snd_SaveCurrentId(void);
extern void Snd_RestoreSavedId(void);
extern int Snd_AnySlotLoading(void);
u_char Menu_NameEntryGetChar(Actor *a0);
void Menu_NameEntryInit(Actor *a, int argument);
void Menu_NameEntryTask(Actor *a0);
void Menu_NameEntryDrawParts(Actor *a);

#endif /* MAIN_NAMEENTRY_H */
