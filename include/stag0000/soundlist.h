#ifndef STAG0000_SOUNDLIST_H
#define STAG0000_SOUNDLIST_H

/* Functions src/stag0000/soundlist.c defines. */
u_char *Stg00_GetSoundLabel(int arg0, int arg1);
u_char *Stg00_GetBankLabel(int arg0);
u_char *Stg00_GetSoundIdLabel(int arg0, int arg1);
int Stg00_CountSoundBanks(void);
int Stg00_CountBankSounds(int arg0);

#endif /* STAG0000_SOUNDLIST_H */
