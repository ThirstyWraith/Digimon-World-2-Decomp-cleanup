/* Overlay member; all members share Ovl_LoadArea at runtime. */
    .stag1000
    {
        stag1000_VRAM = .;
        stag1000_ROM_START = LOADADDR(.stag1000);
        FILL(0x00000000);
        stag1000_RODATA_START = .;
        build/USA/asm/USA/stag1000/data/stag1000_rodata.rodata.s.o(.rodata);
        build/USA/src/stag1000/stag1000.c.o(.rodata);
        build/USA/src/stag1000/title.c.o(.rodata);
        build/USA/src/stag1000/endscreen.c.o(.rodata);
        build/USA/src/stag1000/movie.c.o(.rodata);
        build/USA/src/stag1000/stag1000_libpress.c.o(.rodata);
        build/USA/src/stag1000/stag1000_tail.c.o(.rodata);
        . = ALIGN(., 4);
        stag1000_RODATA_END = .;
        stag1000_RODATA_SIZE = ABSOLUTE(stag1000_RODATA_END - stag1000_RODATA_START);
        stag1000_TEXT_START = .;
        build/USA/src/stag1000/stag1000.c.o(.text);
        build/USA/src/stag1000/title.c.o(.text);
        build/USA/src/stag1000/endscreen.c.o(.text);
        build/USA/src/stag1000/movie.c.o(.text);
        build/USA/src/stag1000/stag1000_libpress.c.o(.text);
        build/USA/src/stag1000/stag1000_tail.c.o(.text);
        . = ALIGN(., 4);
        stag1000_TEXT_END = .;
        stag1000_TEXT_SIZE = ABSOLUTE(stag1000_TEXT_END - stag1000_TEXT_START);
        stag1000_DATA_START = .;
        build/USA/asm/USA/stag1000/data/stag1000_rodata.rodata.s.o(.data);
        build/USA/src/stag1000/stag1000.c.o(.data);
        build/USA/src/stag1000/title.c.o(.data);
        build/USA/src/stag1000/endscreen.c.o(.data);
        build/USA/src/stag1000/movie.c.o(.data);
        build/USA/asm/USA/stag1000/data/stag1000_libpress.data.s.o(.data);
        build/USA/src/stag1000/stag1000_tail.c.o(.data);
        . = ALIGN(., 4);
        stag1000_DATA_END = .;
        stag1000_DATA_SIZE = ABSOLUTE(stag1000_DATA_END - stag1000_DATA_START);
        stag1000_BSS_START = .;
        build/USA/asm/USA/stag1000/retail_bss.s.o(.bss);
        . = ALIGN(., 4);
        stag1000_BSS_END = .;
        stag1000_BSS_SIZE = ABSOLUTE(stag1000_BSS_END - stag1000_BSS_START);
        stag1000_VRAM_END = .;
        stag1000_ROM_END = LOADADDR(.stag1000) + SIZEOF(.stag1000);
    }
