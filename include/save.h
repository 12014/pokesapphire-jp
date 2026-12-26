#ifndef GUARD_SAVE_H
#define GUARD_SAVE_H

// Ruby/Sapphire's save data is Flash 128K, which is 32 save sectors.
#define NUM_SECTORS 32 // defined in agb_flash but not in a header

#define SAVE_STATUS_EMPTY 0
#define SAVE_STATUS_OK 1
#define SAVE_STATUS_NO_FLASH 4
#define SAVE_STATUS_ERROR 0xFF

extern u16 gSaveFileStatus;

void Save_EraseAllData(void);
void Save_ResetSaveCounters(void);

enum
{
    SAVE_NORMAL,
    SAVE_LINK,
    SAVE_EREADER,
    SAVE_HALL_OF_FAME,
    SAVE_OVERWRITE_DIFFERENT_FILE,
    SAVE_HALL_OF_FAME_ERASE_BEFORE, // unused
};

u8 Save_WriteDataInternal(u8 saveType);
u8 Save_WriteData(u8 saveType);

u8 TradeSave_Init(void);
bool8 TradeSave_WriteSector(void);
u8 TradeSave_ReplaceLastSector(void);
u8 TradeSave_SetLastSectorSignature(void);
u8 SaveForLink(void);
bool8 SaveForLink_Continue(void);
u8 Save_LoadGameData(u8 a1);
void HandleProgramFlashSectorAnd(void);

void DoSaveFailedScreen(u8);

#endif // GUARD_SAVE_H
