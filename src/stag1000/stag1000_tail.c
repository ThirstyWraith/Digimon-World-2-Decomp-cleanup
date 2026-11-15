#include "common.h"
#include "stag1000/stag1000.h"

/* Packed MDEC VLC decode table (unpacked by Stg10_BuildVlcTable). */
INCLUDE_BIN(Stg10_VlcTablePacked, "assets/stag1000/vlc_table_packed.bin");

void Stg10_BuildVlcTable(void *buffer) {
    u_char *dst = buffer;
    u_char *src;
    u_char *p;
    int back;
    int c; u_char b;
    int i;

    back = 0;
    src = Stg10_VlcTablePacked;
    p = dst;
    do {
        b = *src++; c = b;
        if (b < 0xF0) {
            if (back != 0) {
                for (; c >= 0; c--) {
                    *p = *(p - back);
                    p++;
                }
            } else {
                for (; c >= 0; c--) {
                    *p++ = *src++;
                }
            }
        } else {
            back = 0;
            if (c != 0xF0) {
                back = ((c << 8) | *src++) - 0xF0FF;
            }
        }
    } while (back != 0xF00);
    for (i = 4; i < 0x8800; i++) {
        ((u_short *)dst)[i] ^= ((u_short *)dst)[i - 4];
    }
}
