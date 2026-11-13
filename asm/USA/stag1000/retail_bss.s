.include "macro.inc"

.section .bss

dlabel Stg10_StrRingBuf
/* 800661E8 */ .space 0x4

dlabel Stg10_VlcBuf0
/* 800661EC */ .space 0x4

dlabel Stg10_VlcBuf1
/* 800661F0 */ .space 0x4

dlabel Stg10_ImgBuf0
/* 800661F4 */ .space 0x4

dlabel Stg10_ImgBuf1
/* 800661F8 */ .space 0x4

dlabel Stg10_StrEndFlag
/* 800661FC */ .space 0x4

dlabel Stg10_MovieFileId
/* 80066200 */ .space 0x4

dlabel Stg10_MovieEndFrame
/* 80066204 */ .space 0x4

dlabel Stg10_DecEnv
/* 80066208 */ .space 0x38

dlabel Stg10_VlcTable
/* 80066240 */ .space 0x4
