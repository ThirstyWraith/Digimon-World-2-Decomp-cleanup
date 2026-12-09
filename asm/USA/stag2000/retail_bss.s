#include "stag2000/shopconfig.h"
.include "macro.inc"

.section .bss

dlabel Stg20_MapGrid
/* 80070768 */ .space 0x240

dlabel Stg20_CellTmp
/* 800709A8 */ .space 0x8

dlabel Stg20_MenuState
/* 800709B0 */ .space 0x58

dlabel Stg20_ShopItems
/* 80070A08 */ .space 2 * 50 + 50 * SHOP_TOTAL_STRING_LENGTH
.align 2