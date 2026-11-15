#ifndef MAIN_FADE_H
#define MAIN_FADE_H

#include "main/game.h"

/* Functions src/main/fade.c defines. */
void Gfx_FadeInFromBlack(int arg0);
void Gfx_FadeOutToBlack(int arg0);
void Gfx_FadeInFromWhite(int arg0);
void Gfx_FadeOutToWhite(int arg0);
void Gfx_FadeClear(void);
void Gfx_FadeSetBlack(void);
void Gfx_DrawFade(void);

#endif /* MAIN_FADE_H */
