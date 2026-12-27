#ifndef GUARD_START_MENU_H
#define GUARD_START_MENU_H

#include "task.h"

extern bool8 (*gMenuCallback)(void);

void SetDexPokemonPokenavFlags(void);
void CreateStartMenuTask(TaskFunc followupFunc);
void Task_ShowStartMenu(u8 taskId);
void ShowStartMenu(void);
void SaveGame(void);
void CB2_SetUpSaveAfterLinkBattle(void);
void AppendToList(u8 *list, u8 *pos, u8 newEntry);

#endif // GUARD_START_MENU_H
