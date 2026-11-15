#ifndef STAG4000_TEXTOBJ_H
#define STAG4000_TEXTOBJ_H

/* Functions src/stag4000/textobj.c defines. */
Stg40Ent48 *Stg40_FindEntByDigiId(int id);
void Stg40_TextObjCommand(int *arg);
void Stg40_EndTextObjCmd(void);
short Stg40_IsTextObjCmdBusy(void);

#endif /* STAG4000_TEXTOBJ_H */
