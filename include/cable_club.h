#ifndef GUARD_CABLE_CLUB_H
#define GUARD_CABLE_CLUB_H

#include "task.h"

void TryBattleLinkup(u8 arg0);
void TryTradeLinkup(void);
void TryRecordMixLinkup(void);
void TryBerryBlenderLinkup(void);
void TryContestGModeLinkup(void);
u8 CreateTask_ReestablishCableClubLink(void);
void CableClubSaveGame(void);
void CleanupLinkRoomState(void);
void HandleStateCableClub(void);
void CreateTask_EnterCableClubSeat(TaskFunc followupFunc);
void PlayerEnteredTradeSeat(void);
void CreateTaskStartWiredTrade(void);
void ColosseumPlayerSpotTriggered(void);
void Script_ShowLinkTrainerCard(void);
bool32 GetLinkTrainerCardColor(u8 linkPlayerIndex);
void Task_WaitForTradePartner(u8 taskId);

#endif // GUARD_CABLE_CLUB_H
