#ifndef GUARD_ITEM_MENU_H
#define GUARD_ITEM_MENU_H

#include "string_util.h"

enum
{
	ITEM_USE_SINGLE_MON,
	ITEM_USE_GIVE_ITEM,
	ITEM_USE_UNUSED,
	ITEM_USE_GIVE_MAIL,
	ITEM_USE_ALL_MONS,
};

struct PocketScrollState
{
    u8 cursorPos;
    u8 scrollTop;
    u8 numSlots;
    u8 cursorMax;
};

struct BagPromptState
{
    u8 taskId;
};

extern struct PocketScrollState gBagPocketScrollStates[];
extern struct ItemSlot *gCurrentBagPocketItemSlots;
extern struct BagPromptState gBagPromptState;

void ResetBagScrollPositions(void);
void ClearBag(void);
void UpdateBagPocketInitialize(void);
void FillBgTilemapBufferRect_FromBuffer(u16 *a, u8 b, u8 c, u8 d, u8 e, u16 f);
void HandleStateStateMALE(u8 *, u16, enum StringConvertMode, u8);
void PrintItemQuantity(u16 a, enum StringConvertMode b, u8 c, u8 d, u8 e);
void CB2_OpenBagMenu(void);
void HandleItemMenuPaletteFade(u8);
void IsValidContextMenuPos(void);
void CleanUpItemMenuMessage(u8);
void CleanUpOverworldMessage(u8);
void ExecuteItemUseFromBlackPalette(void);
void HandleSetupBagMultistep(void);
void ItemMenu_LoadSellMenu(void);
void CB2_ChooseBerry();
void MainCallbackReturnLocationInitialize(void);
bool32 UseRegisteredKeyItem(void);
void MainCallbackPopupMenuSelection(void);
void HandleBeginNormalPaletteFadeFinish(u8);

#endif // GUARD_ITEM_MENU_H
