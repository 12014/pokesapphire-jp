#ifndef GUARD_CHOOSE_PARTY_H
#define GUARD_CHOOSE_PARTY_H

void ClearPartySelectionInitialize(void);
void ClearPartySelectionUpdate(void);
bool8 SetupBattleTowerPartyMenu(void);
void HandleBattleTowerPartyMenu(u8 taskId);
bool8 SetupLinkMultiBattlePartyMenu(void);
void HandleLinkMultiBattlePartyMenu(u8 taskId);
void HandleDaycarePartyMenu(u8 taskId);
void HandleBeginNormalPaletteFadeUpdate(u8 taskId);

#endif // GUARD_CHOOSE_PARTY_H
