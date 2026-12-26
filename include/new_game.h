#ifndef GUARD_NEW_GAME_H
#define GUARD_NEW_GAME_H

extern u8 gDebugModeEnabled;

void write_word_to_mem(u32 var, u8 *dataPtr);
void copy_word_to_mem(u8 *copyTo, u8 *copyFrom);
void InitPlayerTrainerId(void);
void SetDefaultOptions(void);
void ClearPokedexFlags(void);
void ResetContestAndMuseumWinners(void);
void HandleStateInerId(void);
void WarpToTruck(void);
void ClearSav2(void);
void ResetMenuAndMonGlobals(void);
void NewGameInitData(void);
void sStartMenuDebugData116(bool32 arg0);


#endif // GUARD_NEW_GAME_H
