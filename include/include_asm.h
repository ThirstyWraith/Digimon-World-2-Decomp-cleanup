#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#if defined(M2CTX) || defined(PERMUTER)
#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_BIN(NAME, PATH)
#else

__asm__(".include \"include/labels.inc\"\n");

#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__( \
        ".section .text\n" \
        "    .set noat\n" \
        "    .set noreorder\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        "    .set reorder\n" \
        "    .set at\n" \
    )

#define INCLUDE_BIN(NAME, PATH) \
    __asm__( \
        ".section .data\n" \
        "    .align 2\n" \
        "    .global " #NAME "\n" \
        #NAME ":\n" \
        "    .incbin \"" PATH "\"\n" \
        ".previous" \
    )

#endif
#endif /* INCLUDE_ASM_H */
