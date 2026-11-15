#include "common.h"
#include "file_ids.h"
#include "main/game.h"
#include "main/skilllist.h"
#include "main/task.h"
#include "main/cdpreload.h"
#include "main/portrait.h"
#include "main/faceslot.h"
#include "main/itemeffect.h"
#include "main/nameentry.h"
#include "main/gamemode.h"
#include "main/topmenu.h"
#include "main/submenu.h"
#include "main/status.h"
#include "main/itemuse.h"
#include "main/itemmenu.h"
#include "main/skill.h"
#include "main/parts.h"

/* Small data this file defines (.sdata). Retail reaches it with %gp_rel here. */
Halves Menu_SkillMsgPos = { 0x10, 0xBA };

/* Task callbacks the descriptor below names (defined further down). */
void Menu_SkillListInit(Actor *arg0, int argument);
void Menu_SkillListTask(Actor *a0);
void Menu_SkillListDraw(Actor *actor);

u_short Menu_SkillPaneMasks[] = { 0xAC, 0xCA, 0xB2, 0x12A };
TaskDesc Menu_SkillListDesc = {
    Menu_SkillListInit, Menu_SkillListTask, Task_DefaultDestroy, Menu_SkillListDraw, 0x128, 4,
};

void Menu_SkillListBuildTabs(a)
MenuSkillListWork *a;
{
    u_char *tbl;
    int i;
    int r, c;
    u_char *q;
    void *base;

    tbl = a->selRecord;

    for (i = 3; i >= 0; i--) {
        a->records[i].count = 0;
    }

    for (i = 0; i < 0xC; i++) {
        q = tbl + i;
        if (q[0x22] == 0) continue;
        r = Skill_GetType(q[0x22]);
        c = a->records[r].count;
        a->records[r].arr[c] = q[0x22];
        a->records[r].count = (u_short)a->records[r].count + 1;
    }

    for (i = 0; i < 4; i++) {
        base = Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x22));
        a->grids[i] = ((MenuGridLayout *)base)[i];
        a->scroll[i] = 0;
        a->cursors[i].values[0] = 0;
        a->grids[i].gridSize[1] = a->records[i].count;
    }
}

void Menu_SkillListOpenNames(MenuSkillListWork *w, int arg1)
{
  int new_var;
  TextDesc st;
  int i;
  int new_var2;
  int ch;
  int n;
  int j;
  int k;
  int d0;
  int d;
  int f;
  int m;
  for (i = 6; i < 18; i++)
  {
    Text_Close(&w->textBoxes[i]);
  }

  st.strArg0 = 0;
  st.packedStyle = arg1;
  for (ch = 0; ch < 4; ch++)
  {
    st.pos = ((Halves *) Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x25)))[ch];
    d0 = w->scroll[ch];
    d = w->records[ch].count - d0;
    n = 3;
    if (d < 4)
    {
      n = d;
    }
    for (j = 0; j < n; j++)
    {
      i = d0;
      f = 0;
      if (w->activePane != ch)
      {
        f = 1;
      }
      else
      {
        new_var2 = d0;
        if (w->cursors[ch].values[1] != (j + new_var2))
        {
          f = 1;
        }
      }
      new_var = 11;
      st.color = f;
      st.text = Skill_GetNameText(w->records[ch].arr[j + i]);
      m = j + 6;
      Text_OpenDesc(&w->textBoxes[(ch * 3) + m], &st);
      st.pos.hi += new_var;
    }

    Text_SetColor(w->textBoxes[ch + 2], w->activePane != ch);
  }

}

void Menu_SkillListInit(Actor *arg0, int argument) {
    short arg1 = (short)argument;
    ((MenuSkillListWork *)arg0->work)->mode = arg1;
}

void Menu_SkillListTask(Actor *a0) {
    MenuSkillListWork *w = (MenuSkillListWork *)a0->work;
    Halves h;
    TextDesc st;
    int i;
    int k;
    int id;
    int t;
    int j;
    int n;

    switch (a0->stateLevel0) {
    case 0:
    default:
        w->selRecord = Menu_Ctx->selRecord;
        Menu_SkillListBuildTabs(w);
        w->activePane = 0;
        Mem_FillWordsNeg1(w->textBoxes, 0x15);
        Task_NextState0(a0);
        break;
    case 1:
        switch (a0->stateLevel1) {
        case 0:
        default:
            if (Math_RampToOne(a0, &w->ramp) != 0) {
                break;
            }
            Text_PrintIdList(w->textBoxes, Cd_GetFileEntrySubPtr(0x5130024, 0), 1);
            Menu_SkillListOpenNames(w, 1);
            h.lo = 0x13;
            h.hi = 0x32;
            Text_OpenPacked(&w->textBoxes[20], (int)&w->selRecord[0x4C], 1, h);
            Task_NextState1(a0);
            break;
        case 1:
            i = w->activePane;
            k = Menu_GridIndexColMajor(&w->cursors[i].values[0], w->grids[i].gridSize);
            Text_Close(&w->textBoxes[18]);
            Text_Close(&w->textBoxes[19]);
            if (k < w->records[i].count) {
                id = w->records[i].arr[w->cursors[i].values[1]];
                st.pos = Menu_SkillMsgPos;
                st.packedStyle = 0x80;
                st.color = 0;
                st.text = Skill_GetDescText(id);
                Text_OpenDesc(&w->textBoxes[18], &st);
                st.pos.hi = 0xCA;
                st.text = (int)Cd_GetFileEntry(CD_ENTRY(CD_FILE_SYS_MESS, 0x150));
                Text_FormatNumber(w->numBuf, Skill_GetMpCost(id), -4);
                st.strArg0 = (int)w->numBuf;
                Text_OpenDesc(&w->textBoxes[19], &st);
            }
            Task_NextState1(a0);
            break;
        case 2:
            t = Pad_State[0].left;
            if (t > 0 || Pad_State[0].right > 0) {
                n = w->activePane;
                if (t > 0) {
                    n--;
                } else {
                    n++;
                }
                w->activePane = n & 3;
                Snd_PlayById(0xD, 0);
                Menu_SkillListOpenNames(w, 0);
                Task_SetState1(a0, 1);
            } else {
                j = w->activePane;
                if (Menu_MoveGridCursorP1(w->cursors[j].values, w->grids[j].gridSize) != 0) {
                    Menu_ScrollToShow(&w->scroll[j], w->cursors[j].values[1], 3);
                    Menu_SkillListOpenNames(w, 0);
                    Snd_PlayById(0xD, 0);
                    Task_SetState1(a0, 1);
                } else if (Pad_State[0].triangle > 0 || Pad_State[0].circle > 0) {
                    Task_SetState0(a0, 2);
                    if (Pad_State[0].circle > 0) {
                        Menu_Ctx->confirmed = -1;
                        Snd_PlayById(0xE, 0);
                    } else {
                        Menu_Ctx->confirmed = 0;
                        Snd_PlayById(0xB, 0);
                    }
                }
            }
            break;
        }
        break;
    case 2:
        switch (a0->stateLevel1) {
        case 0:
        default:
            Text_CloseArray(w->textBoxes, 0x15);
            Task_NextState1(a0);
            break;
        case 1:
            if (Math_RampToZero(a0, &w->ramp) == 0) {
                Task_SetState0(a0, 3);
            }
            break;
        }
        break;
    }
}

void Menu_SkillListDraw(Actor *actor) {
    MenuSkillListWork *w = (MenuSkillListWork *)actor->work;
    int *p;
    int *list;
    void *obj;
    int i;
    int j;
    int k;
    int m;
    u_short v;
    S16Pair tmp;

    if (w->ramp == 0) {
        return;
    }
    p = (int *)Cd_GetFileEntry(CD_ENTRY(CD_FILE_TBL_STAG, 0x26));
    for (i = 0; p[i] != 0; i++) {
        obj = Cd_GetFileEntry(p[i]);
        switch (i) {
        case 0:
            k = w->activePane;
            v = Menu_SkillPaneMasks[k];
            if (w->records[k].count != 0) {
                tmp = w->cursors[k];
                tmp.values[1] = w->cursors[k].values[1] - w->scroll[k];
                Menu_SetPartsGridPos(obj, 0x4000, tmp.values, &w->grids[k]);
                Gfx_SetPartsPalette(obj, 0x4000, (actor->elapsed >> 2) & 3);
            } else {
                v |= 0x4000;
            }
            Gfx_HidePartsByMask(obj, v);
            break;
        case 1:
            m = 0xFFFFF;
            for (j = 0; j < 4; j++) {
                if (w->scroll[j] != 0) {
                    if (w->activePane == j) {
                        m -= 1 << (j * 4 + 1);
                    } else {
                        m -= 1 << (j * 4 + 2);
                    }
                }
                if (w->grids[j].gridSize[1] - w->scroll[j] >= 4) {
                    if (w->activePane == j) {
                        m -= 1 << (j * 4 + 3);
                    } else {
                        m -= 1 << (j * 4 + 4);
                    }
                }
            }
            Gfx_HidePartsByMask(obj, m);
            break;
        }
        Gfx_SetPartsScale(obj, 0x1000, w->ramp);
        Gfx_DrawParts(obj);
    }
}
