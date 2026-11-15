#ifndef STAG4000_TURNQUEUE_H
#define STAG4000_TURNQUEUE_H

/* Functions src/stag4000/turnqueue.c defines. */
void Stg40_TurnQueueReset(void);
short *Stg40_TurnQueueFind(short v);
void Stg40_TurnQueueAdd(int v);
void Stg40_TurnQueueRemove(short v);
short Stg40_TurnQueueNext(void);
short Stg40_TurnQueueCurrent(void);

#endif /* STAG4000_TURNQUEUE_H */
