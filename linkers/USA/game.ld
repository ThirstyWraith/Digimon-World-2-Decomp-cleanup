/* Link the executable and all seven overlays together, then extract sections. */
SECTIONS
{
    /* Address of the first small-data variable, not its stored heap pointer. */
    _gp = Mem_HeapStart;

    /* Fixed external addresses used by the SDK assembly, not game definitions. */
    PROVIDE(D_A000DF80 = 0xA000DF80);
    PROVIDE(D_A000DFAC = 0xA000DFAC);

    #include "main.ld"

    /* Separate file images, one shared runtime address. Main may reference any
     * overlay, but no overlay may directly reference another overlay member. */
    OVERLAY Ovl_LoadArea : NOCROSSREFS AT(main_ROM_END) SUBALIGN(4)
    {
        #include "stag0000.ld"
        #include "stag1000.ld"
        #include "stag1100.ld"
        #include "stag2000.ld"
        #include "stag3000.ld"
        #include "stag3500.ld"
        #include "stag4000.ld"
    }

    /DISCARD/ : { *(*); }
}
