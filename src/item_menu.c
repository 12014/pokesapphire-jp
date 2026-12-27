#include "global.h"
#include "item_menu.h"
#include "battle.h"
#include "battle_controllers.h"
#include "berry.h"
#include "berry_blender.h"
#include "berry_tag_screen.h"
#include "data.h"
#include "decompress.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "ewram.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "graphics.h"
#include "item.h"
#include "item_menu_icons.h"
#include "item_use.h"
#include "list_menu.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "map_name_popup.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokemon_storage_system.h"
#include "scanline_effect.h"
#include "script.h"
#include "shop.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "menu_helpers.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Up to 8 item slots can be visible at a time
#define MAX_ITEMS_SHOWN 8

enum {
    ACTION_USE,
    ACTION_TOSS,
    ACTION_CANCEL,
    ACTION_REGISTER,
    ACTION_BATTLE_USE,
    ACTION_BATTLE_CANCEL,
    ACTION_GIVE,
    ACTION_CHECK_TAG,
    ACTION_DUMMY,
    ACTION_CONFIRM,
};

EWRAM_DATA static s8 sCurrentBagPocket = ITEMS_POCKET;
EWRAM_DATA static u8 sPocketSwitchTimer = 0;
EWRAM_DATA s8 gBagVisualAnimRequest = 0;
EWRAM_DATA s8 gBagShakeRequested = 0;
EWRAM_DATA u16 gSpecialVar_ItemId = ITEM_NONE;
EWRAM_DATA u8 gCurSelectedItemSlotIndex = 0;
EWRAM_DATA u8 gPokemonItemUseType = ITEM_USE_SINGLE_MON;
EWRAM_DATA static u8 sContextMenuNumItems = 0;

// bss
BSS_DATA TaskFunc gSavedTaskFuncForLinkRecvQueueSpace;
static u8 sPopupMenuSelection;
static u8 sReturnLocation;
static const u8 *sContextMenuItemsPtr;

// common
TaskFunc gItemUseOnFieldCB;
struct PocketScrollState gBagPocketScrollStates[POCKETS_COUNT];
struct ItemSlot *gCurrentBagPocketItemSlots;  // selected pocket item slots

static void BagMenu_InitBGs(void);
static bool8 LoadBagMenu_Graphics(void);
static void ClampBagScrollPositions(void);
static void LoadBagMenuTextPaletteColors(void);
static void FillBagItemListRows(u16 *tilemap, u8 rows, u8 tile);
static void CopyBagPocketNameTilemap(u16 *, u8);
static void ScrollBagPocketNameTilemap(u16 *, u8, u8, s8);
static void DrawPocketIndicatorDots(u16 *, u8);
static void SortBerriesOrTMHMs(struct BagPocket);
static void UpdatePocketItemLists(void);
static void UpdateBagPocketCursorMax(u8);
static void UpdateAllBagPocketCursorMax(void);
static void RemoveSelectIconFromRegisteredItem(void);
static void PrintBagItemRowsAndScrollArrows(void);
static void ItemListMenu_InitDescription(s16);
static void Task_HandlePocketSwitchWhileAnimating(u8);
static void Task_BagMenu_HandleInput(u8);
static void OnBagClose_Field(u8);
static void Task_ItemContext_Normal(u8);
static void BeginBagMenuCloseWithSound(u8);
static void ItemMenu_UseOutOfBattle(u8);
static void PrintThereIsNoPokemon(u8);
static void Task_CallItemUseOnFieldCallback(u8);
static void ConfirmToss(u8);
static void CancelToss(u8);
static void ItemMenu_Toss(u8);
static void ItemMenu_Cancel(u8);
static void ItemMenu_Register(u8);
static void ItemMenu_Give(u8);
static void ItemMenu_CheckTag(u8);
static void OnBagClose_PkmnList(u8);
static void Task_ItemContext_GiveToParty(u8);
static void OnBagClose_Shop(u8);
static void Task_ItemContext_Sell(u8);
static void CloseSellErrorMessage(u8);
static void InitSellHowManyInput(u8);
static void ConfirmSell(u8);
static void CancelSell(u8);
static void Task_ChooseHowManyToSell(u8);
static void CloseBagSellWindows(u8);
static void PrintBagSalePrice(u16, u16);
static void DisplayCurrentMoneyWindow(void);
static void AddBagSaleMoney(u16, u8);
static void OnBagClose_BerryTree(u8);
static void OnItemSelect_BerryTree(u8);
static void SetBerryBlenderBagContextActions(void);
static void OnBagClose_BerryBlender(u8);
static void HandlePopupMenuAction_Confirm(u8);
static void OnBagClose_PC(u8);
static void Task_ItemContext_Deposit(u8);
static void OnItemSelect_Battle(u8);
static void OnBagClose_Battle(u8);
static void ItemMenu_UseInBattle(u8);
static void ItemMenu_CancelBattle(u8);
static void Task_WallyTutorialBagMenu(u8);

const struct BagPocket gBagPockets[POCKETS_COUNT] =
{
    [ITEMS_POCKET]     = {gSaveBlock1.bagPocket_Items, BAG_ITEMS_COUNT},
    [BALLS_POCKET]     = {gSaveBlock1.bagPocket_PokeBalls, BAG_POKEBALLS_COUNT},
    [TMHM_POCKET]      = {gSaveBlock1.bagPocket_TMHM, BAG_TMHM_COUNT},
    [BERRIES_POCKET]   = {gSaveBlock1.bagPocket_Berries, BAG_BERRIES_COUNT},
    [KEYITEMS_POCKET]  = {gSaveBlock1.bagPocket_KeyItems, BAG_KEYITEMS_COUNT},
};

static const struct MenuAction sItemMenuActions[] = {
    [ACTION_USE]               = {gMenuText_Use,      {ItemMenu_UseOutOfBattle}},
    [ACTION_TOSS]              = {gMenuText_Toss,     {ItemMenu_Toss}},
    [ACTION_CANCEL]            = {gText_Cancel2,      {ItemMenu_Cancel}},
    [ACTION_REGISTER]          = {gMenuText_Register, {ItemMenu_Register}},
    [ACTION_BATTLE_USE]        = {gMenuText_Use,      {ItemMenu_UseInBattle}},
    [ACTION_BATTLE_CANCEL]     = {gText_Cancel2,      {ItemMenu_CancelBattle}},
    [ACTION_GIVE]              = {gMenuText_Give,     {ItemMenu_Give}},
    [ACTION_CHECK_TAG]         = {gMenuText_CheckTag, {ItemMenu_CheckTag}},
    [ACTION_DUMMY]             = {gText_EmptyString, {NULL}},
    [ACTION_CONFIRM]           = {gMenuText_Confirm,  {HandlePopupMenuAction_Confirm}},
};

// Each pocket's actions are listed by column, with three rows for Berries and two otherwise.
// ACTION_DUMMY is used to represent blank spaces
static const u8 sContextMenuItems_ByPocket[][6] =
{
    [ITEMS_POCKET] =
    {
        ACTION_USE,
        ACTION_TOSS,
        ACTION_GIVE,
        ACTION_CANCEL,
    },

    [BALLS_POCKET] =
    {
        ACTION_GIVE,
        ACTION_TOSS,
        ACTION_DUMMY,
        ACTION_CANCEL,
    },

    [TMHM_POCKET] =
    {
        ACTION_USE,
        ACTION_DUMMY,
        ACTION_GIVE,
        ACTION_CANCEL,
    },

    [BERRIES_POCKET] =
    {
        ACTION_CHECK_TAG,
        ACTION_USE,
        ACTION_TOSS,
        ACTION_DUMMY,
        ACTION_GIVE,
        ACTION_CANCEL
    },

    [KEYITEMS_POCKET] =
    {
        ACTION_USE,
        ACTION_DUMMY,
        ACTION_REGISTER,
        ACTION_CANCEL,
    },
};

static const u8 sContextMenuItems_LinkByPocket[][2] =
{
    [ITEMS_POCKET]     = {ACTION_GIVE, ACTION_CANCEL},
    [BALLS_POCKET]     = {ACTION_GIVE, ACTION_CANCEL},
    [TMHM_POCKET]      = {ACTION_GIVE, ACTION_CANCEL},
    [BERRIES_POCKET]   = {ACTION_GIVE, ACTION_CANCEL},
    [KEYITEMS_POCKET]  = {ACTION_CANCEL, 0},
};

static const u8 sContextMenuItems_BerryBlender[] = {
    ACTION_CONFIRM,   ACTION_DUMMY,
    ACTION_CHECK_TAG, ACTION_CANCEL
};

static const struct {TaskFunc onItemSelect; TaskFunc onBagClose;} sItemSelectFuncs[] =
{
    [ITEMMENULOCATION_FIELD]         = {Task_ItemContext_Normal,      OnBagClose_Field},
    [ITEMMENULOCATION_BATTLE]        = {OnItemSelect_Battle,          OnBagClose_Battle},
    [ITEMMENULOCATION_PARTY]         = {Task_ItemContext_GiveToParty, OnBagClose_PkmnList},
    [ITEMMENULOCATION_SHOP]          = {Task_ItemContext_Sell,        OnBagClose_Shop},
    [ITEMMENULOCATION_BERRY_TREE]    = {OnItemSelect_BerryTree,       OnBagClose_BerryTree},
    [ITEMMENULOCATION_BERRY_BLENDER] = {Task_ItemContext_Normal,      OnBagClose_BerryBlender},
    [ITEMMENULOCATION_ITEMPC]        = {Task_ItemContext_Deposit,     OnBagClose_PC},
};

static const struct YesNoFuncTable sYesNoTossFunctions = {ConfirmToss, CancelToss};

static const struct YesNoFuncTable sYesNoSellItemFunctions = {ConfirmSell, CancelSell};

#define tTimer data[15]
#define tUsingRegisteredKeyItem data[2] // See usage in item_use.c
#define tItemCount        data[1]
#define tPocketSwitchDir  data[5]

#define tBagExitCallbackHi         data[8]
#define tBagExitCallbackLo         data[9]
#define tBagHighlightedSlotPlusOne data[10] // Absolute item slot plus one, or zero if not highlighted.
#define tQuantityWindowX           data[2]
#define tQuantityWindowY           data[3]

void CB2_BagMenuRun(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

void VBlankCB_BagMenuRun(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    DmaCopy16Defvars(3, gBGTilemapBuffers[1], BG_SCREEN_ADDR(4), BG_SCREEN_SIZE);
    DmaCopy16Defvars(3, gBGTilemapBuffers[2], BG_SCREEN_ADDR(12), BG_SCREEN_SIZE);
}

static bool8 SetupBagMenu(void)
{
    u32 index;
    u16 savedIme;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        BagMenu_InitBGs();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        FreeAndReserveObjectSpritePalettes();
        gMain.state++;
        break;
    case 3:
        ClearBGTilemapBuffers();
        ewramBagSetupStep = 0;
        gMain.state++;
        break;
    case 4:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 5:
        ResetSpriteData();
        gMain.state++;
        break;
    case 6:
        if (LoadBagMenu_Graphics() == FALSE)
            break;
        gMain.state++;
        break;
    case 7:
        Text_LoadWindowTemplate(11);
        gMain.state++;
        break;
    case 8:
        MultistepInitMenuWindowBegin(11);
        gMain.state++;
        break;
    case 9:
        if (!MultistepInitMenuWindowContinue())
            break;
        gMain.state++;
        break;
    case 10:
        ResetScrollIndicatorState();
        LoadScrollIndicatorPalette();
        CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 172, 12);
        CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 172, 148);
        CreateScrollIndicatorArrow(SCROLL_ARROW_LEFT, 28, 88);
        CreateScrollIndicatorArrow(SCROLL_ARROW_RIGHT, 100, 88);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_UP, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_DOWN, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_LEFT, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_RIGHT, 2);
        if (sReturnLocation == ITEMMENULOCATION_BERRY_TREE || sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
        {
            SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, INVISIBLE);
            SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, INVISIBLE);
        }
        gMain.state++;
        break;
    case 11:
        sPocketSwitchTimer = 18;
        CopyBagPocketNameTilemap(gBGTilemapBuffers[2], sCurrentBagPocket + 1);
        DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
        UpdatePocketItemLists();
        SortBerriesOrTMHMs(gBagPockets[TMHM_POCKET]);
        SortBerriesOrTMHMs(gBagPockets[BERRIES_POCKET]);
        UpdateAllBagPocketCursorMax();
        gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
        ClampBagScrollPositions();
        gMain.state++;
        break;
    case 12:
        PrintBagItemRowsAndScrollArrows();
        index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
        ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
        InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        gBagVisualAnimRequest = sCurrentBagPocket + 1;
        gBagShakeRequested = 0;
        gMain.state++;
        break;
    case 13:
        AddBagVisualSprite();
        AddSwitchPocketRotatingBallSprite(0);
        LoadBagMenuTextPaletteColors();
        gMain.state++;
        break;
    case 14:
        savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 15:
        if (Overworld_IsRecvQueueAtMax() == TRUE)
            break;
        gMain.state++;
        break;
    case 16:
        SetVBlankCallback(VBlankCB_BagMenuRun);
        SetMainCallback2(CB2_BagMenuRun);
        return TRUE;
    }
    return FALSE;
}

static bool8 TrySetupBagMenu(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sPopupMenuSelection = 0;
            ResetTasks();
            return TRUE;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
    return FALSE;
}

static void BagMenu_InitBGs(void)
{
    ResetVramOamAndBgCntRegs();
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(12) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(4)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    REG_BLDCNT = 0;
}

static bool8 LoadBagMenu_Graphics(void)
{
    switch (ewramBagSetupStep)
    {
    case 0:
        LZDecompressVram(gBagScreen_Gfx, (void *)(VRAM + 0x4000));
        ewramBagSetupStep++;
        break;
    case 1:
        LZDecompressWram(gBagScreen_GfxTileMap, gBGTilemapBuffers[2]);
        ewramBagSetupStep++;
        break;
    case 2:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == ITEMMENULOCATION_WALLY)
            LoadCompressedPalette(gBagScreenMale_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
        else
            LoadCompressedPalette(gBagScreenFemale_Pal, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
        ewramBagSetupStep++;
        break;
    case 3:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == ITEMMENULOCATION_WALLY)
            LoadCompressedSpriteSheet(&gBagMaleSpriteSheet);
        else
            LoadCompressedSpriteSheet(&gBagFemaleSpriteSheet);
        ewramBagSetupStep++;
        break;
    case 4:
        LoadCompressedSpritePalette(&gBagPaletteTable);
        ewramBagSetupStep = 0;
        return TRUE;
    }
    return FALSE;
}

static void ClampBagScrollPositions(void)
{
    u8 i;
    for (i = 0; i < POCKETS_COUNT; i++)
    {
        u8 lastSelectableIndex;

        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            lastSelectableIndex = gBagPocketScrollStates[i].numSlots - 1;
        else
            lastSelectableIndex = gBagPocketScrollStates[i].numSlots;

        if (gBagPocketScrollStates[i].scrollPosition != 0)
        {
            if (gBagPocketScrollStates[i].scrollPosition + gBagPocketScrollStates[i].cursorMax > lastSelectableIndex)
                gBagPocketScrollStates[i].scrollPosition = lastSelectableIndex - gBagPocketScrollStates[i].cursorMax;
        }
        else
        {
            if (gBagPocketScrollStates[i].cursorPosition > lastSelectableIndex)
                gBagPocketScrollStates[i].cursorPosition = lastSelectableIndex;
        }
    }
}

void ResetBagScrollPositions(void)
{
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        gBagPocketScrollStates[i].cursorPosition = 0;
        gBagPocketScrollStates[i].scrollPosition = 0;
        gBagPocketScrollStates[i].numSlots = 0;
        gBagPocketScrollStates[i].cursorMax = 0;
    }
    sCurrentBagPocket = ITEMS_POCKET;
}

static void ClearBagTilemapRect(u16 *tilemap, u8 left, u8 top, u8 rightOffset, u8 bottomOffset)
{
    u16 i;
    u16 j;

    for (i = top; i <= top + bottomOffset; i++)
    {
        for (j = left; j <= left + rightOffset; j++)
        {
            u32 index = j + i * 32;

            tilemap[index] = 0;
        }
    }
}

void ClearBag(void)
{
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        ClearItemSlots(gBagPockets[i].itemSlots, gBagPockets[i].capacity);
    }
    ResetBagScrollPositions();
}

static void LoadBagMenuTextPaletteColors(void)
{
    const u16 colors[2] = {RGB(14, 15, 16), RGB_WHITE};

    LoadPalette(&colors[1], BG_PLTT_ID(13) + 1, sizeof(colors[1]));
    LoadPalette(&colors[0], BG_PLTT_ID(13) + 8, sizeof(colors[0]));
}

static void SetFieldBagContextActions(void)
{
    if (sReturnLocation == ITEMMENULOCATION_FIELD)
    {
        sContextMenuItemsPtr = sContextMenuItems_ByPocket[sCurrentBagPocket];
        if (sCurrentBagPocket != BERRIES_POCKET)
            sContextMenuNumItems = 4;
        else
            sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_ByPocket[BERRIES_POCKET]);
    }
}

static void ReturnToItemList(u8 taskId)
{
    gTasks[taskId].func = Task_BagMenu_HandleInput;
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    StartScrollIndicatorArrow(SCROLL_ARROW_LEFT);
    StartScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
}

static void Task_SwitchBagPocket(u8 taskId)
{
    u32 index;

    sPocketSwitchTimer++;
    FillBagItemListRows(gBGTilemapBuffers[2], sPocketSwitchTimer, 0x4F);
    ScrollBagPocketNameTilemap(gBGTilemapBuffers[2], sCurrentBagPocket + 1, sPocketSwitchTimer / 2, gTasks[taskId].tPocketSwitchDir);
    if (sPocketSwitchTimer <= 15)
        return;

    gBagVisualAnimRequest = sCurrentBagPocket + 1;
    sPocketSwitchTimer = 16;
    ReturnToItemList(FindTaskIdByFunc(Task_HandlePocketSwitchWhileAnimating));
    DestroyTask(taskId);
    PrintBagItemRowsAndScrollArrows();
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, VISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, VISIBLE);
}

static void CopyBagScreenTilemap(u16 *tilemap)
{
    LZDecompressWram(gBagScreen_GfxTileMap, tilemap);
}

static void FillBagItemListRows(u16 *tilemap, u8 rows, u8 tile)
{
    u16 row;
    u16 column;

    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < 15; column++)
            tilemap[0x0E + ((2 + row) << 5) + column] = tile;
    }
}

static void CopyBagPocketNameTilemap(u16 *tilemap, u8 pocket)
{
    u16 tileColumn;

    pocket <<= 3;
    for (tileColumn = 0; tileColumn < 8; tileColumn++)
    {
        tilemap[0x144 + tileColumn] = gBagScreenPocketNames_Tilemap[pocket + tileColumn];
        tilemap[0x164 + tileColumn] = gBagScreenPocketNames_Tilemap[pocket + tileColumn] + 0x10;
    }
}

static void ScrollBagPocketNameTilemap(u16 *tilemap, u8 pocket, u8 revealWidth, s8 direction)
{
    u16 tileColumn;
    s16 tileOffset;

    if (pocket == 1 && direction == 1)
        pocket = 6;
    else if (pocket == 6 && direction == -1)
        pocket = 1;

    tileOffset = ((pocket - direction) << 3) + revealWidth * direction;
    for (tileColumn = 0; tileColumn < 8; tileColumn++)
    {
        if (tileOffset + tileColumn >= 8 * 6)
            tileOffset = 8 - tileColumn;
        tilemap[0x144 + tileColumn] = gBagScreenPocketNames_Tilemap[tileOffset + tileColumn];
        tilemap[0x164 + tileColumn] = gBagScreenPocketNames_Tilemap[tileOffset + tileColumn] + 0x10;
    }
}

// Draws dots under the bag sprite, showing which pocket is selected
static void DrawPocketIndicatorDots(u16 *tileMapBuffer, u8 selectedPocket)
{
    u8 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        if (i == selectedPocket)
            tileMapBuffer[0x125 + i] = 0x107D;
        else
            tileMapBuffer[0x125 + i] = 0x107C;
    }
}

static void ChangePocket(u16 *tileMapBuffer, s8 delta)
{
    u8 taskId;

    sCurrentBagPocket += delta;
    // Wrap around
    if (sCurrentBagPocket >= POCKETS_COUNT)
        sCurrentBagPocket = ITEMS_POCKET;
    if (sCurrentBagPocket < 0)
        sCurrentBagPocket = POCKETS_COUNT - 1;

    Menu_EraseWindowRect(14, 0, 30, 18);
    Menu_EraseWindowRect(0, 13, 13, 20);
    gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
    UpdateBagPocketCursorMax(sCurrentBagPocket);
    sPocketSwitchTimer = 0;
    CopyBagScreenTilemap(tileMapBuffer);
    FillBagItemListRows(tileMapBuffer, 16, 3);
    CopyBagPocketNameTilemap(tileMapBuffer, 0);
    gBagVisualAnimRequest = 6;
    taskId = FindTaskIdByFunc(Task_SwitchBagPocket);
    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_SwitchBagPocket, 8);
    gTasks[taskId].tPocketSwitchDir = delta;
}

static void SwapItemSlots(struct ItemSlot *firstSlot, struct ItemSlot *secondSlot)
{
    struct ItemSlot temp;
    SWAP(*firstSlot, *secondSlot, temp);
}

static void CompactItemsInBagPocket(struct BagPocket bagPocket)
{
    u16 i, j;

    for (i = 0; i < bagPocket.capacity - 1; i++)
    {
        for (j = i + 1; j < bagPocket.capacity; j++)
        {
            if (bagPocket.itemSlots[i].quantity == 0)
                SwapItemSlots(&bagPocket.itemSlots[i], &bagPocket.itemSlots[j]);
        }
    }
}

static void SortBerriesOrTMHMs(struct BagPocket bagPocket)
{
    u16 i, j;

    for (i = 0; i < bagPocket.capacity; i++)
    {
        for (j = i + 1; j < bagPocket.capacity; j++)
        {
            if (bagPocket.itemSlots[i].quantity != 0 && bagPocket.itemSlots[j].quantity != 0
             && bagPocket.itemSlots[i].itemId > bagPocket.itemSlots[j].itemId)
                SwapItemSlots(&bagPocket.itemSlots[i], &bagPocket.itemSlots[j]);
        }
    }
}

void UpdatePocketItemList(u8 pocketId)
{
    u16 i;

    gBagPocketScrollStates[pocketId].numSlots = 0;
    for (i = 0; i < gBagPockets[pocketId].capacity; i++)
    {
        if (gBagPockets[pocketId].itemSlots[i].quantity != 0)
            gBagPocketScrollStates[pocketId].numSlots++;
    }
    CompactItemsInBagPocket(gBagPockets[pocketId]);
}

static void UpdatePocketItemLists(void)
{
    u8 i;
    for (i = 0; i < POCKETS_COUNT; i++)
        UpdatePocketItemList(i);
}

static void UpdateBagPocketCursorMax(u8 pocketNum)
{
    if (gBagPocketScrollStates[pocketNum].numSlots >= (MAX_ITEMS_SHOWN - 1))
        gBagPocketScrollStates[pocketNum].cursorMax = MAX_ITEMS_SHOWN - 1;
    else
        gBagPocketScrollStates[pocketNum].cursorMax = gBagPocketScrollStates[pocketNum].numSlots;
}

static void UpdateAllBagPocketCursorMax(void)
{
    u8 i;
    for (i = 0; i < POCKETS_COUNT; i++)
        UpdateBagPocketCursorMax(i);
}

static void RemoveCurrentBagItemQuantity(u8 taskId)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

    gCurrentBagPocketItemSlots[index].quantity -= gTasks[taskId].tItemCount;
    if (gCurrentBagPocketItemSlots[index].quantity == 0)  // item slot will be removed if the quantity is zero
    {
        // Un-register the item if registered
        if (gSaveBlock1.registeredItem == gCurrentBagPocketItemSlots[index].itemId)
        {
            RemoveSelectIconFromRegisteredItem();
            gSaveBlock1.registeredItem = ITEM_NONE;
        }

        gCurrentBagPocketItemSlots[index].itemId = ITEM_NONE;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + (MAX_ITEMS_SHOWN - 1) == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollPosition--;
        UpdatePocketItemList(sCurrentBagPocket);
    }
    UpdateBagPocketCursorMax(sCurrentBagPocket);
}

void RefreshCurrentBagItemSlot(void)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

    if (gCurrentBagPocketItemSlots[index].quantity == 0)
    {
        gCurrentBagPocketItemSlots[index].itemId = ITEM_NONE;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + (MAX_ITEMS_SHOWN - 1) == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollPosition--;
        UpdatePocketItemList(sCurrentBagPocket);
    }
    UpdateBagPocketCursorMax(sCurrentBagPocket);
}

static void ClearItemSwapArrow(void)
{
    u8 i;

    for (i = 0; i < 16; i++)
        gBGTilemapBuffers[2][78 + (i << 5)] = 0x4F;
}

static void SwapBagItemSlotsByIndex(u8 firstSlot, u8 secondSlot)
{
    struct ItemSlot temp = gCurrentBagPocketItemSlots[firstSlot];

    gCurrentBagPocketItemSlots[firstSlot] = gCurrentBagPocketItemSlots[secondSlot];
    gCurrentBagPocketItemSlots[secondSlot] = temp;
}

static void DoItemSwap(u8 taskId)
{
    u32 index;

    PlaySE(SE_SELECT);
    ClearItemSwapArrow();
    SwapBagItemSlotsByIndex(
        gTasks[taskId].tBagHighlightedSlotPlusOne - 1,
        gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + gBagPocketScrollStates[sCurrentBagPocket].scrollPosition);
    PrintBagItemRowsAndScrollArrows();
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
}

static void CancelItemSwap(u8 taskId)
{
    u32 index;

    PlaySE(SE_SELECT);
    ClearItemSwapArrow();
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
}

static void DrawItemSwapArrow(u8 taskId)
{
    s16 pos;

    ClearItemSwapArrow();
    pos = gTasks[taskId].tBagHighlightedSlotPlusOne - gBagPocketScrollStates[sCurrentBagPocket].scrollPosition - 1;
    if (pos >= 0 && pos < 8)
    {
        gBGTilemapBuffers[2][78 + (pos << 6)] = 0x5F;
        gBGTilemapBuffers[2][110 + (pos << 6)] = 0x6F;
    }
}

static void StartItemSwap(u8 taskId)
{
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    Menu_EraseWindowRect(0, 13, 13, 20);
    Menu_PrintText(gText_SwitchWhichItem, 1, 13);
}

void FillTilemapRectFixedWidth(u16 *tilemap, u8 left, u8 top, u8 width, u8 height, u16 tile)
{
    s16 i;
    s16 j;

    for (i = top; i < top + height; i++)
    {
        for (j = left; j < left + width; j++)
        {
            u32 index = j + i * 32;

            tilemap[index] = tile;
        }
    }
}

static void FillBagTilemapRectWithOne(u16 *tilemap, u8 left, u8 top, u8 width, u8 height)
{
    FillTilemapRectFixedWidth(tilemap, left, top, width, height, 1);
}

static void MoveSelectIcon(u8 itemPos)
{
    u16 i;
    u16 j;

    for (i = 0; i < 16; i++)
    {
        for (j = 0; j < 3; j++)
            gBGTilemapBuffers[2][14 + 12 + j + ((2 + i) << 5)] = 0x4F;
    }

    gBGTilemapBuffers[2][14 + 12 + ((2 + (itemPos << 1)) << 5)] = 0x5A;
    gBGTilemapBuffers[2][14 + 13 + ((2 + (itemPos << 1)) << 5)] = 0x5B;
    gBGTilemapBuffers[2][14 + 14 + ((2 + (itemPos << 1)) << 5)] = 0x5C;
    gBGTilemapBuffers[2][14 + 12 + ((3 + (itemPos << 1)) << 5)] = 0x6A;
    gBGTilemapBuffers[2][14 + 13 + ((3 + (itemPos << 1)) << 5)] = 0x6B;
    gBGTilemapBuffers[2][14 + 14 + ((3 + (itemPos << 1)) << 5)] = 0x6C;
}

static void EraseSelectIcon(u8 itemPos)
{
    u8 i;
    u8 j;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 3; j++)
            gBGTilemapBuffers[2][26 + j + ((2 + i + (itemPos << 1)) << 5)] = 0x4F;
    }
}

static void RemoveSelectIconFromRegisteredItem(void)
{
    u8 i;

    for (i = 0; i < MAX_ITEMS_SHOWN; i++)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            break;
        if (gCurrentBagPocketItemSlots[gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i].itemId == gSaveBlock1.registeredItem)
        {
            EraseSelectIcon(i);
            break;
        }
    }
}

static void AddSelectIconToRegisteredItem(void)
{
    RemoveSelectIconFromRegisteredItem();
    MoveSelectIcon(gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
}

void PrintItemQuantityAt(u16 quantity, enum StringConvertMode mode, u8 left, u8 top, u8 digits)
{
    ConvertIntToDecimalStringN(gStringVar1, quantity, mode, digits);
    Menu_PrintText(gText_xVar1, left, top);
}

static void RefreshBagItemList(void)
{
    PrintBagItemRowsAndScrollArrows();
}

static void PrintNumberedBagItem(u16 itemNumber, const u8 *itemName, u8 left, u8 top)
{
    ConvertIntToDecimalStringN(gStringVar1, itemNumber, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(gStringVar1, itemName);
    Menu_PrintText(gStringVar1, left, top);
}

static bool8 TryPrintCloseBagListEntry(u8 itemPos)
{
    u8 y;

    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + itemPos == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            return TRUE;
        y = itemPos * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(gText_CloseBag, 15, y);
        gBGTilemapBuffers[2][((2 + (itemPos << 1)) << 5) + 15] = 0x4F;
        gBGTilemapBuffers[2][((3 + (itemPos << 1)) << 5) + 15] = 0x4F;
        gBGTilemapBuffers[2][((2 + (itemPos << 1)) << 5) + 16] = 0x4F;
        gBGTilemapBuffers[2][((3 + (itemPos << 1)) << 5) + 16] = 0x4F;
        if (itemPos != 7)
            Menu_BlankWindowRect(15, y + 2, 30, 19);
        return TRUE;
    }
    return FALSE;
}

static void PrintStandardBagItemRows(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (TryPrintCloseBagListEntry(i) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(GetItemName(gCurrentBagPocketItemSlots[slot].itemId), 15, y);
        PrintItemQuantityAt(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 26, y, BAG_ITEM_CAPACITY_DIGITS);
    }
}

static void PrintKeyItemRows(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (TryPrintCloseBagListEntry(i) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(GetItemName(gCurrentBagPocketItemSlots[slot].itemId), 15, y);
        if (gCurrentBagPocketItemSlots[slot].itemId == gSaveBlock1.registeredItem)
            MoveSelectIcon(i);
        else
            EraseSelectIcon(i);
    }
}

static void PrintTMHMItemRows(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (TryPrintCloseBagListEntry(i) == TRUE)
            break;

        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);

        if (gCurrentBagPocketItemSlots[slot].itemId < ITEM_HM_CUT)
        {
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x59;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x69;
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 16] = 0x4F;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 16] = 0x4F;
            PrintNumberedBagItem(gCurrentBagPocketItemSlots[slot].itemId - (ITEM_TM_FOCUS_PUNCH - 1),
                        gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)], 16, y);
            PrintItemQuantityAt(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 26, y, BAG_ITEM_CAPACITY_DIGITS);
        }
        else
        {
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x105D;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x106D;
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 16] = 0x105E;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 16] = 0x106E;
            gStringVar1[0] = CHAR_0 + gCurrentBagPocketItemSlots[slot].itemId - (ITEM_HM_CUT - 1);
            gStringVar1[1] = EOS;
            StringAppend(gStringVar1, gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)]);
            Menu_PrintText(gStringVar1, 17, y);
        }
    }
}

static void PrintBerryItemRows(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (TryPrintCloseBagListEntry(i) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x59;
        gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x69;
        CopyItemName(gCurrentBagPocketItemSlots[slot].itemId, gStringVar2);
        Menu_BlankWindowRect(15, y, 30, y + 1);
        PrintNumberedBagItem(gCurrentBagPocketItemSlots[slot].itemId - (ITEM_CHERI_BERRY - 1), gStringVar2, 16, y);
        PrintItemQuantityAt(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 25, y, BERRY_CAPACITY_DIGITS);
    }
}

static void PrintBagItemRowsAndScrollArrows(void)
{
    switch (sCurrentBagPocket)
    {
    case ITEMS_POCKET:
    case BALLS_POCKET:
        PrintStandardBagItemRows();
        break;
    case KEYITEMS_POCKET:
        PrintKeyItemRows();
        break;
    case TMHM_POCKET:
        PrintTMHMItemRows();
        break;
    case BERRIES_POCKET:
        PrintBerryItemRows();
        break;
    }
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, VISIBLE);
    else
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, INVISIBLE);
    if ((sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + MAX_ITEMS_SHOWN < gBagPocketScrollStates[sCurrentBagPocket].numSlots + 1)
     || (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + MAX_ITEMS_SHOWN < gBagPocketScrollStates[sCurrentBagPocket].numSlots))
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, VISIBLE);
    else
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
}

static void ItemListMenu_InitDescription(s16 itemId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        // The seven return labels from gText_TheField through gText_ThePC must remain contiguous, 9 bytes each.
        Menu_PrintText(&gText_TheField[sReturnLocation * 9], 1, 13);
        Menu_PrintText(gText_ReturnTo, 1, 15);
    }
    else
    {
        Menu_PrintText(GetItemDescription(itemId), 1, 13);
    }
}

static void OnBagItemCursorMoved(u8 taskId)
{
    u32 index;

    if (gTasks[taskId].tBagHighlightedSlotPlusOne != 0)
    {
        DrawItemSwapArrow(taskId);
    }
    else
    {
        index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
        ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    }
    PlaySE(SE_SELECT);
    gBagShakeRequested = 1;
}

static UNUSED void ScrollBagItemList(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].scrollPosition += delta;
    Menu_MoveCursor(0);
    PrintBagItemRowsAndScrollArrows();
    OnBagItemCursorMoved(taskId);
}

static UNUSED void MoveBagItemCursor(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].cursorPosition = Menu_MoveCursor(delta);
    OnBagItemCursorMoved(taskId);
}

static const u8 *GetFirstFieldBagContextActionText(u16 itemId)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE))
    {
        if (itemId == ITEM_MACH_BIKE || itemId == ITEM_ACRO_BIKE)
            return gMenuText_Walk;
    }
    if (ItemIsMail(itemId) == TRUE)
        return gMenuText_Check;
    return sItemMenuActions[sContextMenuItemsPtr[0]].text;
}

static void DrawFieldBagContextMenu(u16 *tilemap)
{
    u8 i;

    Menu_EraseWindowRect(0, 13, 13, 20);
    if (sContextMenuNumItems == 4)
    {
        Menu_DrawStdWindowFrame(0, 7, 13, 12);
        FillBagTilemapRectWithOne(tilemap, 1, 8, 12, 4);
        for (i = 0; i < sContextMenuNumItems; i++)
        {
            const u8 *text;

            if (i == 0)
                text = GetFirstFieldBagContextActionText(gSpecialVar_ItemId);
            else
                text = sItemMenuActions[sContextMenuItemsPtr[i]].text;
            Menu_PrintText(text, 2 + (i / 2) * 6, 8 + (i % 2) * 2);
        }
        InitMenu(1, 8, sContextMenuNumItems, 0);
    }
    else
    {
        Menu_DrawStdWindowFrame(0, 5, 13, 12);
        FillBagTilemapRectWithOne(tilemap, 1, 6, 12, 6);
        for (i = 0; i < sContextMenuNumItems; i++)
            Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[i]].text, 2 + (i / 3) * 6, 6 + (i % 3) * 2);
        InitMenu(1, 6, sContextMenuNumItems, 0);
    }
    Menu_PrintText(gText_WhatWouldYouLikeToDo, 1, 13);
}

static void CloseBagContextMenu(u16 *tilemap)
{
    ClearBagTilemapRect(tilemap, 0, 6, 13, 6);
    Menu_EraseWindowRect(0, 5, 13, 12);
    Menu_EraseWindowRect(0, 13, 13, 20);
}

static void DrawBagQuantityWindow(u8 taskId, u8 left, u8 top, u8 width, u8 height, u8 digits)
{
    gTasks[taskId].tItemCount = 1;
    gTasks[taskId].tQuantityWindowX = left + 2;
    gTasks[taskId].tQuantityWindowY = top + 1;
    Menu_DrawStdWindowFrame(left, top, left + width, top + height);
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], left + 1, top + 1, width - 1, height - 1);
    PrintItemQuantityAt(1, STR_CONV_MODE_LEADING_ZEROS, left + 2, top + 1, digits);
}

static void StartBagPocketSwitch(s8 delta, u8 ballRotation)
{
    PlaySE(SE_SELECT);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, INVISIBLE);
    PauseScrollIndicatorArrow(SCROLL_ARROW_UP);
    PauseScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    PauseScrollIndicatorArrow(SCROLL_ARROW_LEFT);
    PauseScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
    ChangePocket(gBGTilemapBuffers[2], delta);
    DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
    SetFieldBagContextActions();
    RemoveSwitchPocketRotatingBallSprite();
    AddSwitchPocketRotatingBallSprite(ballRotation);
}

static bool8 HandleBagPocketSwitchInput(void)
{
    if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER || sReturnLocation == ITEMMENULOCATION_BERRY_TREE)
        return FALSE;
    if (gMain.newKeys == DPAD_RIGHT || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        StartBagPocketSwitch(1, 2);
        return TRUE;
    }
    if (gMain.newKeys == DPAD_LEFT || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        StartBagPocketSwitch(-1, 1);
        return TRUE;
    }
    return FALSE;
}

static void Task_HandlePocketSwitchWhileAnimating(u8 taskId)
{
    HandleBagPocketSwitchInput();
}

void BagMenu_ScrollItemsExternal(s8, u32) asm("ScrollBagItemList");
void BagMenu_MoveCursorExternal(s8, u32) asm("MoveBagItemCursor");

static bool8 HandleBagItemListNavigation(u8 inputTaskId)
{
    register u32 taskId asm("r3") = (u8)inputTaskId;
    u8 taskIndex = taskId;

    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != 0)
            BagMenu_MoveCursorExternal(-1, taskId);
        else if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            BagMenu_ScrollItemsExternal(-1, taskId);
        return TRUE;
    }
    if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                    BagMenu_ScrollItemsExternal(1, taskId);
            }
            else
            {
                BagMenu_MoveCursorExternal(1, taskId);
            }
        }
        else
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots - 1)
                    BagMenu_MoveCursorExternal(1, taskId);
            }
            else
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots - 1)
                    BagMenu_ScrollItemsExternal(1, taskId);
            }
        }
        return TRUE;
    }
    if (gTasks[taskIndex].tBagHighlightedSlotPlusOne == 0 && HandleBagPocketSwitchInput() == TRUE)
    {
        gTasks[taskIndex].func = Task_HandlePocketSwitchWhileAnimating;
        return TRUE;
    }
    return FALSE;
}

static void Task_BagMenu_HandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        if (HandleBagItemListNavigation(taskId) == TRUE)
        {
            return;
        }

        if (JOY_NEW(SELECT_BUTTON)
         && !(sCurrentBagPocket == BERRIES_POCKET || sCurrentBagPocket == TMHM_POCKET)
         && (sReturnLocation == ITEMMENULOCATION_FIELD || sReturnLocation == ITEMMENULOCATION_BATTLE))
        {
            if (tBagHighlightedSlotPlusOne == 0)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    StartItemSwap(taskId);
                }
            }
            else
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    DoItemSwap(taskId);
                }
                else
                {
                    CancelItemSwap(taskId);
                }
            }
            return;
        }

        if (JOY_NEW(A_BUTTON))
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            {
                if (tBagHighlightedSlotPlusOne == 0)
                {
                    gSpecialVar_ItemId = ITEM_NONE;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
                else
                {
                    CancelItemSwap(taskId);
                }
            }
            else
            {
                if (tBagHighlightedSlotPlusOne == 0)
                {
                    PlaySE(SE_SELECT);
                    gCurSelectedItemSlotIndex = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
                    gSpecialVar_ItemId = gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].itemId;
                    sItemSelectFuncs[sReturnLocation].onItemSelect(taskId);
                    StopScrollIndicatorArrow(SCROLL_ARROW_UP);
                    StopScrollIndicatorArrow(SCROLL_ARROW_DOWN);
                    StopScrollIndicatorArrow(SCROLL_ARROW_LEFT);
                    StopScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
                }
                else
                {
                    DoItemSwap(taskId);
                }
            }
            return;
        }

        if (JOY_NEW(B_BUTTON))
        {
            if (tBagHighlightedSlotPlusOne == 0)
            {
                if (sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
                {
                    gSpecialVar_ItemId = ITEM_NONE;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
            }
            else
            {
                CancelItemSwap(taskId);
            }
            return;
        }
    }
}

bool8 AdjustQuantityAccordingToDPadInput(u8 taskId, u16 max)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (tItemCount != max)
            tItemCount++;
        else
            tItemCount = 1;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (tItemCount != 1)
            tItemCount--;
        else
            tItemCount = max;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
    {
        if (tItemCount + 10 < max)
            tItemCount += 10;
        else
            tItemCount = max;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
    {
        if (tItemCount > 10)
            tItemCount -= 10;
        else
            tItemCount = 1;
        return TRUE;
    }

    return FALSE;
}

static bool8 UpdateBagItemQuantityInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput(taskId, gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].quantity) == TRUE)
    {
        // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
            PrintItemQuantityAt(tItemCount, STR_CONV_MODE_LEADING_ZEROS, tQuantityWindowX, tQuantityWindowY, BERRY_CAPACITY_DIGITS);
        else
            PrintItemQuantityAt(tItemCount, STR_CONV_MODE_LEADING_ZEROS, tQuantityWindowX, tQuantityWindowY, BAG_ITEM_CAPACITY_DIGITS);
        return TRUE;
    }
    return FALSE;
}

static void CB2_InitBagMenuFromStartMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
    {
        SetFieldBagContextActions();
        CreateTask(Task_BagMenu_HandleInput, 0);
    }
}

void CB2_BagMenuFromStartMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_FIELD;
    SetMainCallback2(CB2_InitBagMenuFromStartMenu);
}

static void Task_HandleTwoRowBagContextMenu(u8 taskId)
{
    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if ((sPopupMenuSelection & 1) && sContextMenuItemsPtr[sPopupMenuSelection - 1] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if ((!(sPopupMenuSelection & 1)) && sContextMenuItemsPtr[sPopupMenuSelection + 1] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
    {
        if ((sPopupMenuSelection >= 2) && sContextMenuItemsPtr[sPopupMenuSelection - 2] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(-2);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
    {
        if ((sPopupMenuSelection < 2) && sContextMenuItemsPtr[sPopupMenuSelection + 2] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(2);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[3]].func.void_u8(taskId);
    }
}

static void Task_HandleThreeRowBagContextMenu(u8 taskId)
{
    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (sPopupMenuSelection != 0 && sContextMenuItemsPtr[sPopupMenuSelection - 1] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sPopupMenuSelection != sContextMenuNumItems - 1 && sPopupMenuSelection != 2 && sContextMenuItemsPtr[sPopupMenuSelection + 1] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
    {
        if ((sPopupMenuSelection >= 3) && sContextMenuItemsPtr[sPopupMenuSelection - 3] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(-3);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
    {
        if ((sPopupMenuSelection < 3) && sContextMenuItemsPtr[sPopupMenuSelection + 3] != ACTION_DUMMY)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursorInTwoColumns(3);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[5]].func.void_u8(taskId);
    }
}

static void DrawLinkBagContextMenu(void)
{
    u8 topRow;
    u8 i;

    sContextMenuItemsPtr = sContextMenuItems_LinkByPocket[sCurrentBagPocket];
    if (sCurrentBagPocket == KEYITEMS_POCKET)
    {
        sContextMenuNumItems = 1;
        topRow = 9;
    }
    else if (IsHoldingItemAllowed(gSpecialVar_ItemId) == FALSE)
    {
        sContextMenuItemsPtr = sContextMenuItems_LinkByPocket[KEYITEMS_POCKET];
        sContextMenuNumItems = 1;
        topRow = 9;
    }
    else
    {
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_LinkByPocket[sCurrentBagPocket]);
        topRow = 7;
    }
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 7, topRow + 1, 6, sContextMenuNumItems * 2);
    Menu_DrawStdWindowFrame(6, topRow, 13, sContextMenuNumItems * 2 + 1 + topRow);
    for (i = 0; i < sContextMenuNumItems; i++)
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[i]].text, 8, topRow + 1 + i * 2);
    InitMenu(7, topRow + 1, sContextMenuNumItems, 0);
}

static void Task_HandleLinkBagContextMenu(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        if (sPopupMenuSelection != 0)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sPopupMenuSelection != sContextMenuNumItems - 1)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[ACTION_CANCEL].func.void_u8(taskId);
    }
}

static void OnBagClose_Field(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldWithOpenMenu >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldWithOpenMenu;
    gMonMenuSelection = 0;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_Normal(u8 taskId)
{
    sPopupMenuSelection = 0;
    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition * 2 + 2, 13);
    if (MenuHelpers_IsLinkActive() == TRUE && sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
    {
        DrawLinkBagContextMenu();
        gTasks[taskId].func = Task_HandleLinkBagContextMenu;
    }
    else
    {
        DrawFieldBagContextMenu(gBGTilemapBuffers[1]);
        if (sCurrentBagPocket != BERRIES_POCKET || sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            gTasks[taskId].func = Task_HandleTwoRowBagContextMenu;
        else
            gTasks[taskId].func = Task_HandleThreeRowBagContextMenu;
    }
}

void Task_FadeAndCloseBagMenu(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_CloseBagMenu;
}

static void BeginBagMenuCloseWithSound(u8 taskId)
{
    PlaySE(SE_SELECT);
    Task_FadeAndCloseBagMenu(taskId);
}

void Task_CloseBagMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    if (!gPaletteFade.active)
    {
        MainCallback cb = (MainCallback)((u16)tBagExitCallbackHi << 16 | (u16)tBagExitCallbackLo);

        SetMainCallback2(cb);
        FreeAndReserveObjectSpritePalettes();
        DestroyTask(taskId);
    }
}

void CB2_ReturnToBagMenuPocket(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            ResetTasks();
            CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void ItemMenu_UseOutOfBattle(u8 taskId)
{
    if (GetItemFieldFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        if (CalculatePlayerPartyCount() == 0 && GetItemType(gSpecialVar_ItemId) == ITEM_USE_PARTY_MENU)
        {
            PrintThereIsNoPokemon(taskId);
        }
        else
        {
            gTasks[taskId].data[2] = 0;
            if (sCurrentBagPocket != BERRIES_POCKET)
                GetItemFieldFunc(gSpecialVar_ItemId)(taskId);
            else
                ItemUseOutOfBattle_Berry(taskId);
        }
    }
}

static void PrintThereIsNoPokemon(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    DisplayItemMessageOnField(taskId, gText_NoPokemon, CloseItemMessage, 1);
}

static void Task_ReturnToBagAfterItemMessage(u8 taskId)
{
    RefreshBagItemList();
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

void CloseItemMessage(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(7, 7, 13, 12);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterItemMessage;
}

void CleanUpOverworldMessage(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 29, 19);
    DestroyTask(taskId);
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
}

void FieldCB_UseItemOnField(void)
{
    FadeInFromBlack();
    CreateTask(Task_CallItemUseOnFieldCallback, 8);
}

static void Task_CallItemUseOnFieldCallback(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
        gItemUseOnFieldCB(taskId);
}

void CB2_ReturnToBagMenuAfterMail(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void ReturnToBagAfterQuantityAction(u8 taskId)
{
    u32 index;

    gTasks[taskId].tItemCount = 0;
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void DrawBagConfirmYesNoWindow(void)
{
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 8, 8, 5, 4);
    DisplayYesNoMenu(7, 7);
}

static void ShowTossItemConfirmation(u16 itemId, u16 quantity)
{
    CopyItemName(itemId, gStringVar1);
    if (quantity >= 100)
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
    else
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, BAG_ITEM_CAPACITY_DIGITS);
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    Menu_PrintText(gText_ConfirmTossItems, 1, 13);
    DrawBagConfirmYesNoWindow();
}

static void ShowTossedItemMessage(void)
{
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    Menu_EraseWindowRect(7, 6, 11, 13);
    Menu_PrintText(gText_ThrewAwayVar2Var1s, 1, 13);
}

static void Task_WaitForBagItemRemovalMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        RefreshBagItemList();
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void ConfirmToss(u8 taskId)
{
    ShowTossedItemMessage();
    RemoveCurrentBagItemQuantity(taskId);
    gTasks[taskId].func = Task_WaitForBagItemRemovalMessage;
}

static void CancelToss(u8 taskId)
{
    ReturnToBagAfterQuantityAction(taskId);
}

static void Task_ChooseHowManyToToss(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        ShowTossItemConfirmation(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
        DoYesNoFuncWithChoice(taskId, &sYesNoTossFunctions);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void ItemMenu_Toss(u8 taskId)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = Task_ChooseHowManyToToss;
    Menu_PrintText(gText_TossHowMany, 1, 13);
    // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
        DrawBagQuantityWindow(taskId, 6, 9, 7, 3, BERRY_CAPACITY_DIGITS);
    else
        DrawBagQuantityWindow(taskId, 7, 9, 6, 3, BAG_ITEM_CAPACITY_DIGITS);
}

static void ItemMenu_Cancel(u8 taskId)
{
    PlaySE(SE_SELECT);
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void ItemMenu_Register(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (gSaveBlock1.registeredItem == gSpecialVar_ItemId)
    {
        // Un-register the registered item
        RemoveSelectIconFromRegisteredItem();
        gSaveBlock1.registeredItem = ITEM_NONE;
    }
    else
    {
        AddSelectIconToRegisteredItem();
        gSaveBlock1.registeredItem = gSpecialVar_ItemId;
    }
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void Task_ReturnToBagAfterGiveItemError(u8 taskId)
{
    RefreshBagItemList();
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void HandleErrorMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
        Menu_EraseWindowRect(1, 14, 28, 19);
        gTasks[taskId].func = Task_ReturnToBagAfterGiveItemError;
    }
}

static void PrintItemCantBeHeld(u8 taskId)
{
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    StringExpandPlaceholders(gStringVar4, gText_Var1CantBeHeld);
    Menu_EraseWindowRect(0, 13, 13, 20);
    DisplayItemMessageOnField(taskId, gStringVar4, HandleErrorMessage, 1);
}

static void ItemMenu_Give(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (IsWritingMailAllowed(gSpecialVar_ItemId) == FALSE)
    {
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayItemMessageOnField(taskId, gText_CantWriteMail, HandleErrorMessage, 1);
    }
    else if (GetItemImportance(gSpecialVar_ItemId) == 0)
    {
        if (CalculatePlayerPartyCount() == 0)
        {
            PrintThereIsNoPokemon(taskId);
        }
        else
        {
            gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ShowPartyMenuForItemUse >> 16;
            gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ShowPartyMenuForItemUse;
            gTasks[taskId].func = Task_CloseBagMenu;
            gPokemonItemUseType = ITEM_USE_GIVE_ITEM;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
    }
    else
    {
        PrintItemCantBeHeld(taskId);
    }
}

static void ItemMenu_CheckTag(u8 taskId)
{
    BeginBagMenuCloseWithSound(taskId);
    gTasks[taskId].tBagExitCallbackHi = (u32)DoBerryTagScreen >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)DoBerryTagScreen;
}

static void CB2_InitBagMenuFromParty(void)
{
    if (TrySetupBagMenu() == TRUE)
        CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_BagMenuFromParty(void)
{
    sReturnLocation = ITEMMENULOCATION_PARTY;
    SetMainCallback2(CB2_InitBagMenuFromParty);
}

static void OnBagClose_PkmnList(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_GiveHoldItem >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_GiveHoldItem;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_GiveToParty(u8 taskId)
{
    u8 pocket = sCurrentBagPocket + 1;

    if (IsWritingMailAllowed(gSpecialVar_ItemId) == FALSE)
    {
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayItemMessageOnField(taskId, gText_CantWriteMail, HandleErrorMessage, 1);
    }
    else if (IsHoldingItemAllowed(gSpecialVar_ItemId) == FALSE)
    {
        CopyItemName(gSpecialVar_ItemId, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_Var1CantBeHeldHere);
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayItemMessageOnField(taskId, gStringVar4, HandleErrorMessage, 1);
    }
    else if (pocket != POCKET_KEY_ITEMS && GetItemImportance(gSpecialVar_ItemId) == 0)
    {
        gTasks[taskId].tBagExitCallbackHi = (u32)CB2_GiveHoldItem >> 16;
        gTasks[taskId].tBagExitCallbackLo = (u32)CB2_GiveHoldItem;
        Task_FadeAndCloseBagMenu(taskId);
    }
    else
    {
        PrintItemCantBeHeld(taskId);
    }
}

static void CB2_InitSellBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_GoToSellMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_SHOP;
    SetMainCallback2(CB2_InitSellBagMenu);
}

static void OnBagClose_Shop(u8 taskId)
{
    gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToField;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_Sell(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition * 2 + 2, 13);
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    if (GetItemPrice(gSpecialVar_ItemId) == 0)
    {
        StringExpandPlaceholders(gStringVar4, gText_CantBuyKeyItem);
        DisplayItemMessageOnField(taskId, gStringVar4, CloseSellErrorMessage, 1);
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, gText_HowManyToSell);
        DisplayItemMessageOnField(taskId, gStringVar4, InitSellHowManyInput, 1);
    }
}

static void Task_ReturnToBagAfterSellError(u8 taskId)
{
    RefreshBagItemList();
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void CloseSellErrorMessage(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterSellError;
}

static void InitSellHowManyInput(u8 taskId)
{
    gTasks[taskId].func = Task_ChooseHowManyToSell;
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 1, 11, 12, 2);
    Menu_DrawStdWindowFrame(0, 10, 13, 13);
    gTasks[taskId].tItemCount = 1;
    gTasks[taskId].tQuantityWindowX = 1;
    gTasks[taskId].tQuantityWindowY = 11;
    // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
        PrintItemQuantityAt(1, STR_CONV_MODE_LEADING_ZEROS, 1, 11, BERRY_CAPACITY_DIGITS);
    else
        PrintItemQuantityAt(1, STR_CONV_MODE_LEADING_ZEROS, 1, 11, BAG_ITEM_CAPACITY_DIGITS);
    PrintBagSalePrice(gSpecialVar_ItemId, 1);
    DisplayCurrentMoneyWindow();
}

static void WaitAfterItemSell(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagSellWindows(taskId);
    }
}

static void Task_RedrawBagListAfterSell(u8 taskId)
{
    RefreshBagItemList();
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gStringVar4, 4, 15);
    gTasks[taskId].func = WaitAfterItemSell;
}

static void SellItem(u8 taskId)
{
    PlaySE(SE_SHOP);
    AddBagSaleMoney(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
    gTasks[taskId].func = Task_RedrawBagListAfterSell;
}

static void ConfirmSell(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    ClearBagTilemapRect(gBGTilemapBuffers[1], 7, 6, 6, 6);
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_TurnedOverVar1ForVar2);
    DisplayItemMessageOnField(taskId, gStringVar4, SellItem, 1);
    RemoveCurrentBagItemQuantity(taskId);
}

static void CancelSell(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    ClearBagTilemapRect(gBGTilemapBuffers[1], 7, 6, 6, 6);
    CloseBagSellWindows(taskId);
}

static void AskSellItems(u8 taskId)
{
    DrawBagConfirmYesNoWindow();
    DoYesNoFuncWithChoice(taskId, &sYesNoSellItemFunctions);
}

static void Task_ChooseHowManyToSell(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
    {
        Menu_EraseWindowRect(6, 11, 12, 11);
        PrintBagSalePrice(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(0, 10, 13, 13);
        ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 10, 13, 3);
        ConvertIntToDecimalStringN(gStringVar1, GetItemPrice(gSpecialVar_ItemId) / 2 * gTasks[taskId].tItemCount, STR_CONV_MODE_LEFT_ALIGN, 6);
        StringExpandPlaceholders(gStringVar4, gText_ICanPayVar1);
        DisplayItemMessageOnField(taskId, gStringVar4, AskSellItems, 1);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagSellWindows(taskId);
    }
}

static void Task_ReturnToBagAfterSell(u8 taskId)
{
    u32 index;

    RefreshBagItemList();
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ReturnToItemList(taskId);
}

static void CloseBagSellWindows(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    HideMoneyBox(0, 0);
    Menu_EraseWindowRect(0, 4, 13, 13);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterSell;
}

static void PrintBagSalePrice(u16 itemId, u16 quantity)
{
    ConvertIntToDecimalStringN(gStringVar1, GetItemPrice(itemId) / 2 * quantity, STR_CONV_MODE_RIGHT_ALIGN, 6);
    Menu_PrintText(gText_PokedollarVar1, 6, 11);
    ConvertIntToDecimalStringN(gStringVar1, GetItemPrice(itemId) / 2 * quantity, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static void DisplayCurrentMoneyWindow(void)
{
    DrawMoneyBox(gSaveBlock1.money, 0, 0);
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 1, 1, 12, 2);
}

static void AddBagSaleMoney(u16 itemId, u8 quantity)
{
    AddMoney(&gSaveBlock1.money, GetItemPrice(itemId) / 2 * quantity);
    ChangeAmountInMoneyBox(gSaveBlock1.money, 0, 0);
}

static void CB2_InitBerrySelectionBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        CreateTask(Task_BagMenu_HandleInput, 0);
}

// Choosing berry to plant
void CB2_ChooseBerry(void)
{
    sCurrentBagPocket = BERRIES_POCKET;
    sReturnLocation = ITEMMENULOCATION_BERRY_TREE;
    SetMainCallback2(CB2_InitBerrySelectionBagMenu);
}

static void OnBagClose_BerryTree(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldContinueScript;
    BeginBagMenuCloseWithSound(taskId);
}

static void OnItemSelect_BerryTree(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldContinueScript;
    Task_FadeAndCloseBagMenu(taskId);
}

static void CB2_InitBerryBlenderBagMenu(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            CreateTask(Task_BagMenu_HandleInput, 0);
            SetBerryBlenderBagContextActions();
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

// Choosing berry for Berry Blender
void ChooseBerryForMachine(void)
{
    sCurrentBagPocket = BERRIES_POCKET;
    sReturnLocation = ITEMMENULOCATION_BERRY_BLENDER;
    SetMainCallback2(CB2_InitBerryBlenderBagMenu);
}

static void SetBerryBlenderBagContextActions(void)
{
    sContextMenuItemsPtr = sContextMenuItems_BerryBlender;
    sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BerryBlender);
}

static void OnBagClose_BerryBlender(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)StartBlender >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)StartBlender;
    BeginBagMenuCloseWithSound(taskId);
}

static void HandlePopupMenuAction_Confirm(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)StartBlender >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)StartBlender;
    Task_FadeAndCloseBagMenu(taskId);
}

static void CB2_InitItemDepositBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_GoToItemDepositMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_ITEMPC;
    SetMainCallback2(CB2_InitItemDepositBagMenu);
}

static void OnBagClose_PC(u8 taskId)
{
    gFieldCallback = ItemStorage_ReshowAfterBagMenu;
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToField;
    BeginBagMenuCloseWithSound(taskId);
}

static void FinishBagItemDeposit(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    CloseBagContextMenu(gBGTilemapBuffers[1]);
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, tItemCount, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
    Menu_EraseWindowRect(7, 6, 11, 13);
    Menu_PrintText(gText_DepositedVar2Var1s, 1, 13);
    RemoveCurrentBagItemQuantity(taskId);
    gTasks[taskId].func = Task_WaitForBagItemRemovalMessage;
}

static void WaitDepositErrorMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void TryDepositItem(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (GetItemImportance(gSpecialVar_ItemId) == 2)
    {
        // Only items with importance 2 are blocked here.
        gTasks[taskId].func = WaitDepositErrorMessage;
        Menu_EraseWindowRect(1, 13, 13, 20);
        Menu_PrintText(gText_CantStoreSomeoneElsesItem, 1, 13);
    }
    else
    {
        if (AddPCItem(gSpecialVar_ItemId, tItemCount) == TRUE)
        {
            // Successfully deposited
            FinishBagItemDeposit(taskId);
        }
        else
        {
            // No room to deposit
            gTasks[taskId].func = WaitDepositErrorMessage;
            Menu_EraseWindowRect(1, 13, 13, 20);
            Menu_PrintText(gText_NoRoomForItems, 1, 13);
        }
    }
}

static void Task_ChooseHowManyToDeposit(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        TryDepositItem(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void Task_ItemContext_Deposit(u8 taskId)
{
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(1, 13, 13, 20);
    if (sCurrentBagPocket != KEYITEMS_POCKET)
    {
        gTasks[taskId].func = Task_ChooseHowManyToDeposit;
        Menu_PrintText(gText_DepositHowMany, 1, 13);
        // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
            DrawBagQuantityWindow(taskId, 6, 9, 7, 3, BERRY_CAPACITY_DIGITS);
        else
            DrawBagQuantityWindow(taskId, 7, 9, 6, 3, BAG_ITEM_CAPACITY_DIGITS);
    }
    else
    {
        gTasks[taskId].tItemCount = 1;
        TryDepositItem(taskId);
    }
}

bool32 UseRegisteredKeyItemOnField(void)
{
    HideMapNamePopUpWindow();
    if (gSaveBlock1.registeredItem != ITEM_NONE)
    {
        if (CheckBagHasItem(gSaveBlock1.registeredItem, 1) == TRUE)
        {
            u8 taskId;

            LockPlayerFieldControls();
            FreezeObjectEvents();
            PlayerFreeze();
            StopPlayerAvatar();
            gSpecialVar_ItemId = gSaveBlock1.registeredItem;
            taskId = CreateTask(GetItemFieldFunc(gSaveBlock1.registeredItem), 8);
            gTasks[taskId].tUsingRegisteredKeyItem = TRUE;
            return TRUE;
        }
        gSaveBlock1.registeredItem = ITEM_NONE;
    }
    ScriptContext_SetupScript(EventScript_SelectWithoutRegisteredItem);
    return TRUE;
}

static void CB2_InitBagMenuFromBattle(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_BagMenuFromBattle(void)
{
    sPopupMenuSelection = 0;
    sReturnLocation = ITEMMENULOCATION_BATTLE;
    SetMainCallback2(CB2_InitBagMenuFromBattle);
}

static void DrawBattleBagContextMenu(u16 *tilemap)
{
    u8 rowOffset = (sContextMenuNumItems - 1) * 2;

    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition * 2 + 2, 13);
    Menu_EraseWindowRect(0, 13, 13, 20);
    Menu_DrawStdWindowFrame(7, 9 - rowOffset, 13, 12);
    FillBagTilemapRectWithOne(tilemap, 8, 10 - rowOffset, 5, rowOffset + 2);
    if (sContextMenuNumItems == 1)
    {
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[0]].text, 9, 10);
    }
    else
    {
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[0]].text, 9, 8);
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[1]].text, 9, 10);
    }
    InitMenu(8, 10 - rowOffset, sContextMenuNumItems, 0);
    Menu_PrintText(gText_WhatWouldYouLikeToDo, 1, 13);
}

static void Task_HandleBattleBagContextMenu(u8 taskId)
{
    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (sPopupMenuSelection == 1)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sPopupMenuSelection + 1 < sContextMenuNumItems)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[ACTION_BATTLE_CANCEL].func.void_u8(taskId);
    }
}

static const u8 sContextMenuItems_BattleUse[] = {
    ACTION_BATTLE_USE,  ACTION_BATTLE_CANCEL
};

static const u8 sContextMenuItems_Cancel[] = {
    ACTION_BATTLE_CANCEL, 0
};

static void SetBattleBagContextActions(void)
{
    if (GetItemBattleUsage(gSpecialVar_ItemId) != ITEM_B_USE_NONE)
    {
        sContextMenuItemsPtr = sContextMenuItems_BattleUse;
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BattleUse);
    }
    else
    {
        sContextMenuItemsPtr = sContextMenuItems_Cancel;
        sContextMenuNumItems = 1;
    }
}

static void OnItemSelect_Battle(u8 taskId)
{
    sPopupMenuSelection = 0;
    SetBattleBagContextActions();
    DrawBattleBagContextMenu(gBGTilemapBuffers[1]);
    gTasks[taskId].func = Task_HandleBattleBagContextMenu;
}

void CloseBagMenuForBattle(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
    gTasks[taskId].func = Task_CloseBagMenu;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void OnBagClose_Battle(u8 taskId)
{
    PlaySE(SE_SELECT);
    CloseBagMenuForBattle(taskId);
}

static void ItemMenu_UseInBattle(u8 taskId)
{
    if (GetItemBattleFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        GetItemBattleFunc(gSpecialVar_ItemId)(taskId);
    }
}

static void ItemMenu_CancelBattle(u8 taskId)
{
    PlaySE(SE_SELECT);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    ReturnToItemList(taskId);
}

static void CB2_InitWallyTutorialBagMenu(void)
{
    u8 taskId;

    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            taskId = CreateTask(Task_WallyTutorialBagMenu, 0);
            gTasks[taskId].tTimer = 0;
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void DoWallyTutorialBagMenu(void)
{
    u8 i;

    sPopupMenuSelection = 0;
    sCurrentBagPocket = ITEMS_POCKET;
    for (i = 0; i < POCKETS_COUNT; i++)
    {
        gBagPocketScrollStates[i].cursorPosition = 0;
        gBagPocketScrollStates[i].scrollPosition = 0;
    }

    // Save player's items
    memcpy(ewramSavedItemsPocket, gSaveBlock1.bagPocket_Items, sizeof(gSaveBlock1.bagPocket_Items));
    memcpy(ewramSavedPokeballsPocket, gSaveBlock1.bagPocket_PokeBalls, sizeof(gSaveBlock1.bagPocket_PokeBalls));

    // Add Wally's items to the bag
    ClearItemSlots(gSaveBlock1.bagPocket_Items, ARRAY_COUNT(gSaveBlock1.bagPocket_Items));
    ClearItemSlots(gSaveBlock1.bagPocket_PokeBalls, ARRAY_COUNT(gSaveBlock1.bagPocket_PokeBalls));
    AddBagItem(ITEM_POTION, 1);
    AddBagItem(ITEM_POKE_BALL, 1);

    sReturnLocation = ITEMMENULOCATION_WALLY;
    SetMainCallback2(CB2_InitWallyTutorialBagMenu);
}

#define WALLY_BAG_DELAY 102 // The number of frames between each action Wally takes in the bag

static void Task_WallyTutorialBagMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tTimer)
    {
    case WALLY_BAG_DELAY * 1:
        PlaySE(SE_SELECT);
        StartBagPocketSwitch(1, 2);
        break;
    case WALLY_BAG_DELAY * 2:
        PlaySE(SE_SELECT);
        StopScrollIndicatorArrow(SCROLL_ARROW_LEFT);
        StopScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
        gSpecialVar_ItemId = ITEM_POKE_BALL;
        sContextMenuItemsPtr = sContextMenuItems_BattleUse;
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BattleUse);
        DrawBattleBagContextMenu(gBGTilemapBuffers[1]);
        break;
    case WALLY_BAG_DELAY * 3:
        PlaySE(SE_SELECT);
        CloseBagContextMenu(gBGTilemapBuffers[1]);

        // Restore player's items
        memcpy(gSaveBlock1.bagPocket_Items, ewramSavedItemsPocket, sizeof(gSaveBlock1.bagPocket_Items));
        memcpy(gSaveBlock1.bagPocket_PokeBalls, ewramSavedPokeballsPocket, sizeof(gSaveBlock1.bagPocket_PokeBalls));

        tBagExitCallbackHi = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
        tBagExitCallbackLo = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
        gTasks[taskId].func = Task_CloseBagMenu;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        return;
    }
    tTimer++;
}
