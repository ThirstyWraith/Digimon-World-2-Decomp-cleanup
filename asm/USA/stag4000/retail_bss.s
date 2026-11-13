.include "macro.inc"

.section .bss

dlabel Stg40_RootTask
/* 80072AA0 */ .space 0x4

dlabel Stg40_RootChildren
/* 80072AA4 */ .space 0x4

dlabel D_80072AA8
/* 80072AA8 */ .space 0x18

dlabel D_80072AC0
/* 80072AC0 */ .space 0xA0

dlabel Stg40_RootState
/* 80072B60 */ .space 0x8

dlabel Stg40_FloorTask
/* 80072B68 */ .space 0x4

dlabel Stg40_FloorWork
/* 80072B6C */ .space 0x4

dlabel Stg40_ItemMenuTask
/* 80072B70 */ .space 0x8

dlabel Stg40_EnemyInfoTask
/* 80072B78 */ .space 0x8

dlabel Stg40_MsgWinTask
/* 80072B80 */ .space 0x4

dlabel Stg40_MsgWinTexts
/* 80072B84 */ .space 0x4

dlabel D_80072B88
/* 80072B88 */ .space 0x8

dlabel Stg40_DigitBufs
/* 80072B90 */ .space 0x20

dlabel Stg40_AutomapWork
/* 80072BB0 */ .space 0x8

dlabel Stg40_LabelRoomsCur
/* 80072BB8 */ .space 0x8

dlabel Stg40_CameraTask
/* 80072BC0 */ .space 0x8
