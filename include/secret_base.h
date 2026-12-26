#ifndef GUARD_SECRET_BASE_H
#define GUARD_SECRET_BASE_H

// Maximum number of secret bases the game can store. This include 1 for the player, and up to 19 others from linked players.
#define MAX_SECRET_BASES 20

void ResetSecretBases(void);
void SetCurrentSecretBaseVar(void);
void CheckPlayerHasSecretBase(void);
void SetOpenedSecretBaseMetatile(void);
void SetOccupiedSecretBaseEntranceMetatiles(const struct MapEvents *events);
u8 SecretBase_IsMapReadyForInit(void);
void InitSecretBaseAppearance(u8 flagIn);
void SetCurrentSecretBaseFromPosition(struct MapPosition *, const struct MapEvents *);
void SecretBase_SetCurrentFromMapPosition(struct MapPosition *, const struct MapEvents *);
u8 SecretBase_CheckCurrentFromMapPosition();
u8 *GetSecretBaseMapName(u8 *dest);
void SetPlayerSecretBaseRecordMixingParty();
const u8 *GetSecretBaseTrainerLoseText(void);
void Task_SecretBase_StartBattle(u8 taskId);
void ReceiveSecretBasesData(void *playerRecords, u32 size, u8 c);

#endif // GUARD_SECRET_BASE_H
