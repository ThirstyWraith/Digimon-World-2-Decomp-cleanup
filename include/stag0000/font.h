#ifndef STAG0000_FONT_H
#define STAG0000_FONT_H

/* Functions src/stag0000/font.c defines. */
void Stg00_FontInit(void);
void func_80064E44(void);
void Stg00_FontSetColor(short arg0);
void Stg00_FontFree(void);
void Stg00_FontDrawStr(int arg0, int arg1, u_char *arg2);
void Stg00_FontDrawSheet(void);
void Stg00_FontPrintBuf(int arg0, int arg1);
void Stg00_FontPrintBufCentered(int arg0, int arg1);

#endif /* STAG0000_FONT_H */
