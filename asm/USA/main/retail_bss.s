.include "macro.inc"

.section .bss

dlabel Task_List
/* 80050798 */ .space 0x1A0

dlabel Task_FindFilter
/* 80050938 */ .space 0x10

dlabel Cd_PreloadIds
/* 80050948 */ .space 0x100

dlabel Snd_SeqAttrTable
/* 80050A48 */ .space 0x4200

dlabel Snd_Slots
/* 80054C48 */ .space 0x88

dlabel Text_ReturnStack
/* 80054CD0 */ .space 0x28

dlabel Gpu_Ot
/* 80054CF8 */ .space 0x8068

dlabel Gfx_TexSlots
/* 8005CD60 */ .space 0x800

dlabel Flag_EntryIter
/* 8005D560 */ .space 0x40

dlabel Dung_State
/* 8005D5A0 */ .space 0x1080

dlabel Save_GameState
/* 8005E620 */ .space 0x1058

dlabel Pad_PortButtons
/* 8005F678 */ .space 0x30

dlabel Pad_RecvBufs
/* 8005F6A8 */ .space 0x48

dlabel Pad_State
/* 8005F6F0 */ .space 0x80

dlabel Sys_State
/* 8005F770 */ .space 0x158

dlabel Cd_FileCache
/* 8005F8C8 */ .space 0x500

dlabel Cd_SectorHeader
/* 8005FDC8 */ .space 0x10
