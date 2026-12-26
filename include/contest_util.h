#ifndef GUARD_CONTEST_UTIL_H
#define GUARD_CONTEST_UTIL_H

void CB2_StartShowContestResults(void);
void Contest_GetTrainerNameI_StringVar1(void);
void Contest_GetNicknameI_StringVar1(void);
void HandleLockPlayerFieldControls(void);
void Contest_GetSpeciesNameI_StringVar1(void);
void HandleLockPlayerFieldControlsInitialize(void);
void ContestLinkTransfer(u8 category);
u8 LinkContest_GetLeaderIndex(u8 *a0);
void Contest_CopyAndConvertTrainerName_Intl(u8 *, const u8 *);
void Contest_CopyAndConvertNicknameI_Intl(u8 *, u8);
void Task_ShowContestEntryMonPic(u8);
u8 CountPlayerMuseumPaintings(void);
void ShowContestWinner(void);

#endif // GUARD_CONTEST_UTIL_H
