#ifndef STAG3000_COMMANDINPUT_H
#define STAG3000_COMMANDINPUT_H

/* Functions src/stag3000/commandinput.c defines. */
void Stg30_DimFightersExcept(int sel, int from, int to);
void Stg30_UndimPartyFighters(void);
void Stg30_CommandInputTask(Actor *a0);

#endif /* STAG3000_COMMANDINPUT_H */
