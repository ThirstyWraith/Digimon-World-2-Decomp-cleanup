#ifndef STAG3000_TECHLEARN_H
#define STAG3000_TECHLEARN_H

/* Functions src/stag3000/techlearn.c defines. */
void Stg30_TechLearnInit(Actor *a0, int argument);
void Stg30_TechLearnRefreshList(Actor *a0);
void Stg30_TechLearnRefreshButtons(Actor *a0);
void Stg30_TechLearnCompact(Actor *a0, int row);
void Stg30_TechLearnDraw(Actor *a0);
void Stg30_TechLearnUpdate(Actor *a0);

#endif /* STAG3000_TECHLEARN_H */
