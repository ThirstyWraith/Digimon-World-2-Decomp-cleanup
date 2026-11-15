#ifndef STAG4000_DUNGFILE_H
#define STAG4000_DUNGFILE_H

/* Functions src/stag4000/dungfile.c defines. */
void Stg40_LoadDungFile(int id);
void Stg40_PickFloorLayout(void);
void Stg40_ApplyFloorLayout(void);
void Stg40_RelocPtr(u_int *p, u_int n);
int Stg40_RelocDungFile(int *p);
int Stg40_PickRandomPoint(Stg40CellPos *out, Stg40CellPoint *e, u_char key);
void Stg40_PickSpawnPoints(void);
int Stg40_RandPercent(void);
int Stg40_RandInt(int n);

#endif /* STAG4000_DUNGFILE_H */
