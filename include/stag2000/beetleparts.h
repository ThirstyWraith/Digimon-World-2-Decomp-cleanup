#ifndef STAG2000_BEETLEPARTS_H
#define STAG2000_BEETLEPARTS_H

/* Functions src/stag2000/beetleparts.c defines. */
void Stg20_FilterPartsList(Actor *a, int mode);
void Stg20_OpenMsgOrDesc(void *t, int id, Halves pos, int arg);
void Stg20_PartsListToBag(Actor *a);
void Stg20_GatherPartsList(Actor *a);
int Stg20_PartsListHas(Actor *a, int v);
void Stg20_PartsListRemove(Actor *a, int v);
void Stg20_InsertDescS16(short *list, int n, int v);
void Stg20_PartsListRefresh(Actor *a);
void Stg20_BeetlePartsDestroy(Actor *a);
void Stg20_BeetlePartsDraw(Actor *a);
void Stg20_BeetlePartsUpdate(Actor *a);

#endif /* STAG2000_BEETLEPARTS_H */
