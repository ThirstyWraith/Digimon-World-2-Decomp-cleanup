#ifndef MAIN_MEM_H
#define MAIN_MEM_H

#include "main/156C.h"

/* Functions src/main/mem.c defines. */
void Mem_Free(void *arg0);
void Mem_FreeTag(int tag);
void Mem_InitHeap(MemBlock *heap, int size);
void *Mem_TryAlloc(int arg0, int tag);
void *Mem_Alloc(int arg0, int arg1);
void Mem_Zero(void *a0, int a1);
void Mem_SumSizesByTag(int *tbl);
u_int Mem_GetLargestFree(void);

#endif /* MAIN_MEM_H */
