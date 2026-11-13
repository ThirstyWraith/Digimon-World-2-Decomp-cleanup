/* Overlay member; all members share Ovl_LoadArea at runtime. */
    .stag1100
    {
        stag1100_VRAM = .;
        stag1100_ROM_START = LOADADDR(.stag1100);
        FILL(0x00000000);
        stag1100_RODATA_START = .;
        build/USA/src/stag1100/stag1100.c.o(.rodata);
        build/USA/src/stag1100/bg.c.o(.rodata);
        build/USA/src/stag1100/modemenu.c.o(.rodata);
        build/USA/src/stag1100/cardmenu.c.o(.rodata);
        build/USA/src/stag1100/vsparty.c.o(.rodata);
        build/USA/src/stag1100/card.c.o(.rodata);
        . = ALIGN(., 4);
        stag1100_RODATA_END = .;
        stag1100_RODATA_SIZE = ABSOLUTE(stag1100_RODATA_END - stag1100_RODATA_START);
        stag1100_TEXT_START = .;
        build/USA/src/stag1100/stag1100.c.o(.text);
        build/USA/src/stag1100/bg.c.o(.text);
        build/USA/src/stag1100/modemenu.c.o(.text);
        build/USA/src/stag1100/cardmenu.c.o(.text);
        build/USA/src/stag1100/vsparty.c.o(.text);
        build/USA/src/stag1100/card.c.o(.text);
        . = ALIGN(., 4);
        stag1100_TEXT_END = .;
        stag1100_TEXT_SIZE = ABSOLUTE(stag1100_TEXT_END - stag1100_TEXT_START);
        stag1100_DATA_START = .;
        build/USA/src/stag1100/stag1100.c.o(.data);
        build/USA/src/stag1100/bg.c.o(.data);
        build/USA/src/stag1100/modemenu.c.o(.data);
        build/USA/src/stag1100/cardmenu.c.o(.data);
        build/USA/src/stag1100/vsparty.c.o(.data);
        build/USA/src/stag1100/card.c.o(.data);
        . = ALIGN(., 4);
        stag1100_DATA_END = .;
        stag1100_DATA_SIZE = ABSOLUTE(stag1100_DATA_END - stag1100_DATA_START);
        stag1100_BSS_START = .;
        build/USA/asm/USA/stag1100/retail_bss.s.o(.bss);
        . = ALIGN(., 4);
        stag1100_BSS_END = .;
        stag1100_BSS_SIZE = ABSOLUTE(stag1100_BSS_END - stag1100_BSS_START);
        stag1100_VRAM_END = .;
        stag1100_ROM_END = LOADADDR(.stag1100) + SIZEOF(.stag1100);
    }
