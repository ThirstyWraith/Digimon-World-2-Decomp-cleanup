#ifndef STAG3500_TEXTRECT_H
#define STAG3500_TEXTRECT_H

/* Functions src/stag3500/textrect.c defines. */
void Stg35_TextAlloc(Stg35TextHandle *arg0);
void Stg35_TextFree(Stg35TextHandle *arg0);
void Stg35_TextSetLayout(Stg35TextHandle *arg0, int arg1, int arg2, int arg3);
void Stg35_TextSetString(Stg35TextHandle *arg0, int arg1);
void Stg35_TextSetColor(Stg35TextHandle *arg0, int arg1);
void Stg35_TextSetSysMsg(Stg35TextHandle *arg0, int arg1);
void Stg35_TextSetSkillName(Stg35TextHandle *arg0, int arg1);
void Stg35_TextOpen(Stg35TextHandle *arg0);
void Stg35_TextClose(Stg35TextHandle *arg0);
void Stg35_RectAlloc(Stg35SpriteHandle *arg0);
void Stg35_RectFree(Stg35SpriteHandle *arg0);
void Stg35_RectDraw(Stg35SpriteHandle *arg0);
void Stg35_RectSetDrawMode(Stg35SpriteHandle *arg0, int arg1, short arg2, short arg3);
void Stg35_RectSetColor(Stg35SpriteHandle *arg0, int arg1, u_char arg2, u_char arg3, u_char arg4);
void Stg35_RectSetWidth(Stg35SpriteHandle *arg0, int arg1);
void Stg35_RectSetHeight(Stg35SpriteHandle *arg0, int arg1);
void Stg35_RectSetX(Stg35SpriteHandle *arg0, int arg1);
void Stg35_RectSetY(Stg35SpriteHandle *arg0, int arg1);
void Stg35_RectSetBounds(Stg35SpriteHandle *arg0, short arg1, short arg2, short arg3, short arg4);
int Stg35_ScaleBarLen(int arg0, int arg1, int arg2);

#endif /* STAG3500_TEXTRECT_H */
