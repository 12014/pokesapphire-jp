#include "global.h"
#include "berry.h"
#include "berry_tag_screen.h"
#include "data.h"
#include "decompress.h"
#include "field_effect.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "graphics.h"
#include "item.h"
#include "constants/items.h"
#include "item_menu.h"
#include "item_use.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "map_name_popup.h"
#include "menu.h"
#include "menu_cursor.h"
#include "menu_helpers.h"
#include "money.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokemon_menu.h"
#include "overworld.h"
#include "script.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "scanline_effect.h"
#include "menu_helpers.h"
#include "ewram.h"
#include "berry_blender.h"
#include "field_screen_effect.h"
#include "shop.h"
#include "field_weather.h"
#include "pokemon_storage_system.h"
#include "event_object_lock.h"

extern void HandleStateStateMaleTrainer(u8 taskId);

struct UnknownStruct2
{
    u8 unk0;
    u8 textLine;
    u8 unk2;
};

struct UnknownStruct3
{
    u8 unk0;
    u8 unk1;
    u8 unk2;
};

struct UnknownStruct4
{
    u8 unk0;
    u8 unk1;
    u16 unk2;
    const u8 *unk4;
    TaskFunc unk8;
};

struct UnknownStruct5
{
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
};

struct BagPocketMenuState
{
    u8 cursorPos;
    u8 scrollTop;
    u8 numSlots;
    u8 cursorMax;
};

enum ItemMenuAction
{
    BAG_POCKET_ITEMS,       // 0
    BAG_POCKET_POKE_BALLS,  // 1
    BAG_POCKET_TMs_HMs,     // 2
    BAG_POCKET_BERRIES,     // 3
    BAG_POCKET_KEY_ITEMS,   // 4
};

enum
{
    RETURN_TO_FIELD_0,
    RETURN_TO_BATTLE,
    RETURN_TO_PKMN_LIST,
    RETURN_TO_SHOP,
    RETURN_TO_FIELD_4,
    RETURN_TO_FIELD_5,
    RETURN_TO_PC,
    RETURN_TO_WALLY_BATTLE,
};

enum
{
    ITEM_ACTION_USE_0,      // 0
    ITEM_ACTION_TOSS,       // 1
    ITEM_ACTION_CANCEL_2,   // 2
    ITEM_ACTION_REGISTER,   // 3
    ITEM_ACTION_USE_4,      // 4
    ITEM_ACTION_CANCEL_5,   // 5
    ITEM_ACTION_GIVE,       // 6
    ITEM_ACTION_CHECK_TAG,  // 7
    ITEM_ACTION_NONE,       // 8
    ITEM_ACTION_CONFIRM,    // 9
};

// ewram
EWRAM_DATA const void *gBagSelectedItem = NULL;
EWRAM_DATA struct BagPocketMenuState gBagPocketMenuStates[5] = {0};
EWRAM_DATA u8 gUnknown_02038230 = 0;
EWRAM_DATA u8 gUnknown_02038231 = 0;
EWRAM_DATA u8 gUnknown_02038232 = 0;
EWRAM_DATA u8 gUnknown_02038233 = 0;
EWRAM_DATA u8 gUnknown_02038234 = 0;
EWRAM_DATA u8 gUnknown_02038235 = 0;
EWRAM_DATA u16 gUnknown_02038236 = 0;
EWRAM_DATA u8 gUnknown_02038238 = 0;
EWRAM_DATA u8 gUnknown_02038239 = 0;
EWRAM_DATA u8 gUnknown_0203823A = 0;
EWRAM_DATA struct UnknownStruct2 gBagSelectionState = {0};
EWRAM_DATA struct UnknownStruct3 gBagScrollState = {0};
EWRAM_DATA struct UnknownStruct4 gBagFieldMessageState = {0};
EWRAM_DATA struct UnknownStruct5 gBagPopupMenuState = {0};
EWRAM_DATA struct BagPromptState gBagPromptState = {0};
EWRAM_DATA static s8 sCurrentBagPocket = 0;
EWRAM_DATA static u8 sBagWindowSlideOffset = 0;
EWRAM_DATA static s8 sPocketSwitchSpriteAnim = 0;
EWRAM_DATA static s8 sBagDescriptionUpdated = 0;
EWRAM_DATA u16 gSpecialVar_ItemId = 0;
EWRAM_DATA u8 gCurSelectedItemSlotIndex = 0;
EWRAM_DATA u8 gPokemonItemUseType = 0;
EWRAM_DATA static u8 sContextMenuItemCount = 0;
EWRAM_DATA u8 gBagDescriptionLine = 0;
EWRAM_DATA u8 gBagPendingTaskId = 0;
EWRAM_DATA static u8 sPokeballSpriteId ALIGNED(4) = 0;  // HACK: why is there a space before this variable?

// bss
TaskFunc gSavedPokemonSummaryTaskCallback __attribute__((section(".bss")));
static u8 sPopupMenuSelection;
static u8 sReturnLocation;
static const u8 *sPopupMenuActionList;

// common
void (*gFieldItemUseCallback)(u8);
extern u16 gBattle_BG1_Y;
struct PocketScrollState gBagPocketScrollStates[5];
struct ItemSlot *gCurrentBagPocketItemSlots;  // selected pocket item slots
extern const u8 Event_NoRegisteredItem[];

static const struct CompressedSpriteSheet sMaleBagSpriteSheet;
static const struct CompressedSpriteSheet sFemaleBagSpriteSheet;
static const struct CompressedSpritePalette sBagSpritePalette;

void Task_ItemContext_Sell(u8);
void DrawTilemapBGTilemapBuffersFinish(u8);

void HandlePopupMenuAction_UseOnField(u8);
void HandlePopupMenuAction_Toss(u8);
void Task_RemoveItemFromBag(u8);
void HandlePopupMenuAction_Register(u8);
void HandlePopupMenuAction_UseInBattle(u8);
void HandleListMenuInitDescription(u8);
void HandlePopupMenuAction_Give(u8);
void HandlePopupMenuAction_CheckTag(u8);
void HandlePopupMenuAction_Confirm(u8);

extern const u8 sBerryBlenderPopupMenuActions[];

void OnItemSelect_Field05(u8);
void OnBagClose_Field0(u8);
void OnBagClose_PkmnList(u8);
void OnItemSelect_PkmnList(u8);
void OnBagClose_Shop(u8);
void OnItemSelect_Shop(u8);
void OnBagClose_Field4(u8);
void OnItemSelect_Field4(u8);
void OnBagClose_Field5(u8);
void OnBagClose_PC(u8);
void OnItemSelect_PC(u8);
void OnItemSelect_Battle(u8);
void OnBagClose_Battle(u8);

void CancelToss(u8);
void HandleStateTaskIdFinish(u8);

extern const struct YesNoFuncTable sShopBuyConfirmationFuncs;
extern const struct BagPocket gBagPockets[NUM_BAG_POCKETS];
extern const u8 gBagScreenLabels_Tilemap[];
extern const struct MenuAction2 sItemPopupMenuActions[];
extern const u8 sItemPopupMenuChoicesTable[][6];
extern const u8 sBagPocketPopupActionOffsets[][2];
struct BagActionFuncs
{
    TaskFunc onItemSelect;
    TaskFunc onBagClose;
};

extern const struct BagActionFuncs sItemSelectFuncs[];
extern const struct YesNoFuncTable sTossItemConfirmationFuncs;

void BagMenu_InitBGs(void);
static bool8 LoadBagGraphicsMultistep(void);
static void SetReturnLocation(void);
static void Task_DisplayMainMenu(void);
static void HandleStateAdBagGraphics(u16 *, u8, u8);
static void InitBagScreenLabels(u16 *, u8);
static void InitBagScreenLabelsInitialize(u16 *, u8, u8, s8);
static void DrawPocketIndicatorDots(u16 *, u8);
static void SortItemSlots(struct BagPocket);
static void UpdateAllBagPockets(void);
static void SetBagPocketScrollStates(u8);
static void HandleStateOrtSlots(void);
static void SetVerticalScrollIndicatorsInitialize(void);
static void RemoveSelectIconFromRegisteredItem(void);
static void ItemListMenu_InitDescription(s16);
static void ItemListMenu_ChangeDescription(u8);
static void HandleStateInitialize(u8);
static void Task_HandleSwappingItemsInput(u8);
static void PlayItemMenuEmListMenu(u8);
static void DisplayCannotUseMessage(u8);
static void Task_CallItemUseOnFieldCallback(u8);
static void DrawTilemapBGTilemapBuffersInitialize(u8);
static void DrawTilemapBGTilemapBuffersUpdate(u8);
static void Task_BuyHowManyDialogueHandleInput(u8);
static void BuyMenuPrintItemQuantityAndPrice(u8);
static void BuyMenuDisplayMessage(u16, u16);
static void DrawTilemapBGTilemapBuffersWait(void);
static void UpdateMoneyWindowInitialize(u16, u8);
static void InitBerryBlenderPopupMenu(void);
static void Task_WallyTutorialBagMenu(u8);
#define DisplayCannotUseItemMessage(taskId, text, callback, tile) \
    DisplayItemMessageOnField(taskId, text, callback, tile)
static void InitBagDescriptionUpdated(struct Sprite *);
static void ItemMenu_GiveFavorLady(struct Sprite *);
static void InitSpriteAffineAnimUpdate(struct Sprite *);
static void FreeOamMatrixUpdate(struct Sprite *);
static void CreateBagSprite(void);
static void SetSpriteCallbackDummyInitialize(struct Sprite *);
static void CreateBagPokeballSprite(u8);
static void FreeOamMatrixInitialize(void);

static void CB2_BagMenuRun(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB_BagMenuRun(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    DmaCopy16Defvars(3, gBGTilemapBuffers[1], (void *)(VRAM + 0x2000), 0x800);
    DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(VRAM + 0x6000), 0x800);
}

static bool8 SetupBagMultistep(void)
{
    u32 index;
    u16 savedIme;

    switch (gMain.state)
    {
    case 0:
        ClearVideoCallbacks();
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
        if (LoadBagGraphicsMultistep() == FALSE)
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
        ClearVerticalScrollIndicatorPalettes();
        LoadScrollIndicatorPalette();
        CreateVerticalScrollIndicators(TOP_ARROW, 172, 12);
        CreateVerticalScrollIndicators(BOTTOM_ARROW, 172, 148);
        CreateVerticalScrollIndicators(LEFT_ARROW, 28, 88);
        CreateVerticalScrollIndicators(RIGHT_ARROW, 100, 88);
        SetVerticalScrollIndicatorPriority(TOP_ARROW, 2);
        SetVerticalScrollIndicatorPriority(BOTTOM_ARROW, 2);
        SetVerticalScrollIndicatorPriority(LEFT_ARROW, 2);
        SetVerticalScrollIndicatorPriority(RIGHT_ARROW, 2);
        if (sReturnLocation == RETURN_TO_FIELD_4 || sReturnLocation == RETURN_TO_FIELD_5)
        {
            SetVerticalScrollIndicators(LEFT_ARROW, INVISIBLE);
            SetVerticalScrollIndicators(RIGHT_ARROW, INVISIBLE);
        }
        gMain.state++;
        break;
    case 11:
        sBagWindowSlideOffset = 18;
        InitBagScreenLabels(gBGTilemapBuffers[2], sCurrentBagPocket + 1);
        DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
        UpdateAllBagPockets();
        SortItemSlots(gBagPockets[2]);
        SortItemSlots(gBagPockets[3]);
        HandleStateOrtSlots();
        gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
        SetReturnLocation();
        gMain.state++;
        break;
    case 12:
        SetVerticalScrollIndicatorsInitialize();
        index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
        ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
        InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
        sPocketSwitchSpriteAnim = sCurrentBagPocket + 1;
        sBagDescriptionUpdated = 0;
        gMain.state++;
        break;
    case 13:
        CreateBagSprite();
        CreateBagPokeballSprite(0);
        Task_DisplayMainMenu();
        gMain.state++;
        break;
    case 14:
        savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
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

static bool8 SetupBagMenu(void)
{
    while (1)
    {
        if (SetupBagMultistep() == TRUE)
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

void BagMenu_InitBGs(void)
{
    MenuHelpers_ResetVideo();
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(12) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(4)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    REG_BLDCNT = 0;
}

static bool8 LoadBagGraphicsMultistep(void)
{
    switch (ewramBagSetupStep)
    {
    case 0:
        LZDecompressVram(gBagScreen_Gfx, (void *)(VRAM + 0x4000));
        ewramBagSetupStep++;
        break;
    case 1:
        LZDecompressWram(gBagScreen_Tilemap, gBGTilemapBuffers[2]);
        ewramBagSetupStep++;
        break;
    case 2:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == RETURN_TO_WALLY_BATTLE)
            LoadCompressedPalette(gBagScreenMale_Pal, 0, 64);
        else
            LoadCompressedPalette(gBagScreenFemale_Pal, 0, 64);
        ewramBagSetupStep++;
        break;
    case 3:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == RETURN_TO_WALLY_BATTLE)
            LoadCompressedObjectPic(&sMaleBagSpriteSheet);
        else
            LoadCompressedObjectPic(&sFemaleBagSpriteSheet);
        ewramBagSetupStep++;
        break;
    case 4:
        LoadCompressedObjectPalette(&sBagSpritePalette);
        ewramBagSetupStep = 0;
        return TRUE;
    }
    return FALSE;
}

static void SetReturnLocation(void)
{
    u8 i;

    for (i = 0; i < 5; i++)
    {
        u8 r3;

        if (sReturnLocation == RETURN_TO_FIELD_5)
            r3 = gBagPocketScrollStates[i].numSlots - 1;
        else
            r3 = gBagPocketScrollStates[i].numSlots;

        if (gBagPocketScrollStates[i].scrollTop != 0)
        {
            if (gBagPocketScrollStates[i].scrollTop + gBagPocketScrollStates[i].cursorMax > r3)
                gBagPocketScrollStates[i].scrollTop = r3 - gBagPocketScrollStates[i].cursorMax;
        }
        else
        {
            if (gBagPocketScrollStates[i].cursorPos > r3)
                gBagPocketScrollStates[i].cursorPos = r3;
        }
    }
}

void ResetBagScrollPositions(void)
{
    u16 i;

    for (i = 0; i < NUM_BAG_POCKETS; i++)
    {
        gBagPocketScrollStates[i].cursorPos = 0;
        gBagPocketScrollStates[i].scrollTop = 0;
        gBagPocketScrollStates[i].numSlots = 0;
        gBagPocketScrollStates[i].cursorMax = 0;
    }
    sCurrentBagPocket = 0;
}

static void HandleStateCurrentBagPocket(u16 *a, u8 b, u8 c, u8 d, u8 e)
{
    u16 i;
    u16 j;

    for (i = c; i <= c + e; i++)
    {
        for (j = b; j <= b + d; j++)
        {
            u32 index = j + i * 32;

            a[index] = 0;
        }
    }
}

void ClearBag(void)
{
    u16 i;

    for (i = 0; i < NUM_BAG_POCKETS; i++)
        ClearItemSlots(gBagPockets[i].itemSlots, gBagPockets[i].capacity);
    ResetBagScrollPositions();
}


static void Task_DisplayMainMenu(void)
{
    const u16 colors[2] = {RGB(14, 15, 16), RGB_WHITE};

    LoadPalette(&colors[1], 0xD1, sizeof(colors[1]));
    LoadPalette(&colors[0], 0xD8, sizeof(colors[0]));
}

static void InitPopupMenuChoicesTable(void)
{
    if (sReturnLocation == RETURN_TO_FIELD_0)
    {
        sPopupMenuActionList = sItemPopupMenuChoicesTable[sCurrentBagPocket];
        if (sCurrentBagPocket != BAG_POCKET_BERRIES)
            sContextMenuItemCount = 4;
        else
            sContextMenuItemCount = 6;
    }
}

static void StartVerticalScrollIndicatorsUpdate(u8 taskId)
{
    gTasks[taskId].func = Task_HandleSwappingItemsInput;
    StartVerticalScrollIndicators(TOP_ARROW);
    StartVerticalScrollIndicators(BOTTOM_ARROW);
    StartVerticalScrollIndicators(LEFT_ARROW);
    StartVerticalScrollIndicators(RIGHT_ARROW);
}

static void DrawTilemapBagWindowSlide(u8 taskId)
{
    u32 index;

    sBagWindowSlideOffset++;
    HandleStateAdBagGraphics(gBGTilemapBuffers[2], sBagWindowSlideOffset, 0x4F);
    InitBagScreenLabelsInitialize(gBGTilemapBuffers[2], sCurrentBagPocket + 1, sBagWindowSlideOffset / 2, gTasks[taskId].data[5]);
    if (sBagWindowSlideOffset <= 15)
        return;

    sPocketSwitchSpriteAnim = sCurrentBagPocket + 1;
    sBagWindowSlideOffset = 16;
    StartVerticalScrollIndicatorsUpdate(FindTaskIdByFunc(HandleStateInitialize));
    DestroyTask(taskId);
    SetVerticalScrollIndicatorsInitialize();
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    SetVerticalScrollIndicators(LEFT_ARROW, 0);
    SetVerticalScrollIndicators(RIGHT_ARROW, 0);
}

static void LoadBagMenu_Graphics(u16 *a)
{
    LZDecompressWram(gBagScreen_Tilemap, a);
}

static void HandleStateAdBagGraphics(u16 *tilemap, u8 rows, u8 tile)
{
    u16 row;
    u16 column;

    for (row = 0; row < rows; row++)
    {
        for (column = 0; column < 15; column++)
            tilemap[0x0E + ((2 + row) << 5) + column] = tile;
    }
}

static void InitBagScreenLabels(u16 *a, u8 b)
{
    u16 tileColumn;

    b <<= 3;
    for (tileColumn = 0; tileColumn < 8; tileColumn++)
    {
        a[0x144 + tileColumn] = gBagScreenLabels_Tilemap[b + tileColumn];
        a[0x164 + tileColumn] = gBagScreenLabels_Tilemap[b + tileColumn] + 0x10;
    }
}

static void InitBagScreenLabelsInitialize(u16 *a, u8 b, u8 c, s8 d)
{
    u16 tileColumn;
    s16 tileOffset;

    if (b == 1 && d == 1)
        b = 6;
    else if (b == 6 && d == -1)
        b = 1;

    tileOffset = ((b - d) << 3) + c * d;
    for (tileColumn = 0; tileColumn < 8; tileColumn++)
    {
        if (tileOffset + tileColumn >= 8 * 6)
            tileOffset = 8 - tileColumn;
        a[0x144 + tileColumn] = gBagScreenLabels_Tilemap[tileOffset + tileColumn];
        a[0x164 + tileColumn] = gBagScreenLabels_Tilemap[tileOffset + tileColumn] + 0x10;
    }
}

// Draws dots under the bag sprite, showing which pocket is selected
static void DrawPocketIndicatorDots(u16 *tileMapBuffer, u8 selectedPocket)
{
    u8 i;

    for (i = 0; i < NUM_BAG_POCKETS; i++)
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
    if (sCurrentBagPocket >= NUM_BAG_POCKETS)
        sCurrentBagPocket = 0;
    if (sCurrentBagPocket < 0)
        sCurrentBagPocket = NUM_BAG_POCKETS - 1;

    Menu_EraseWindowRect(14, 0, 30, 18);
    Menu_EraseWindowRect(0, 13, 13, 20);
    gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
    SetBagPocketScrollStates(sCurrentBagPocket);
    sBagWindowSlideOffset = 0;
    LoadBagMenu_Graphics(tileMapBuffer);
    HandleStateAdBagGraphics(tileMapBuffer, 16, 3);
    InitBagScreenLabels(tileMapBuffer, 0);
    sPocketSwitchSpriteAnim = 6;
    taskId = FindTaskIdByFunc(DrawTilemapBagWindowSlide);
    if (taskId == 0xFF)
        taskId = CreateTask(DrawTilemapBagWindowSlide, 8);
    gTasks[taskId].data[5] = delta;
}

static void SwapItemSlots(struct ItemSlot *a, struct ItemSlot *b)
{
    struct ItemSlot temp = *a;

    *a = *b;
    *b = temp;
}

static void RemoveEmptyItemSlots(struct BagPocket pocket)
{
    u16 i;
    u16 j;

    for (i = 0; i < pocket.capacity - 1; i++)
    {
        for (j = i + 1; j < pocket.capacity; j++)
        {
            if (pocket.itemSlots[i].quantity == 0)
                SwapItemSlots(&pocket.itemSlots[i], &pocket.itemSlots[j]);
        }
    }
}

static void SortItemSlots(struct BagPocket pocket)
{
    u16 i;
    u16 j;

    for (i = 0; i < pocket.capacity; i++)
    {
        for (j = i + 1; j < pocket.capacity; j++)
        {
            if (pocket.itemSlots[i].quantity != 0 && pocket.itemSlots[j].quantity != 0
             && pocket.itemSlots[i].itemId > pocket.itemSlots[j].itemId)
                SwapItemSlots(&pocket.itemSlots[i], &pocket.itemSlots[j]);
        }
    }
}

static void UpdateBagPocket(u8 pocketNum)
{
    u16 i;

    gBagPocketScrollStates[pocketNum].numSlots = 0;
    for (i = 0; i < gBagPockets[pocketNum].capacity; i++)
    {
        if (gBagPockets[pocketNum].itemSlots[i].quantity != 0)
            gBagPocketScrollStates[pocketNum].numSlots++;
    }
    RemoveEmptyItemSlots(gBagPockets[pocketNum]);
}

static void UpdateAllBagPockets(void)
{
    u8 i;

    for (i = 0; i < NUM_BAG_POCKETS; i++)
        UpdateBagPocket(i);
}

static void SetBagPocketScrollStates(u8 pocketNum)
{
    if (gBagPocketScrollStates[pocketNum].numSlots >= 7)
        gBagPocketScrollStates[pocketNum].cursorMax = 7;
    else
        gBagPocketScrollStates[pocketNum].cursorMax = gBagPocketScrollStates[pocketNum].numSlots;
}

static void HandleStateOrtSlots(void)
{
    u8 i;

    for (i = 0; i < NUM_BAG_POCKETS; i++)
        SetBagPocketScrollStates(i);
}

static void SetCurrentBagPocketSlots(u8 taskId)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;

    gCurrentBagPocketItemSlots[index].quantity -= gTasks[taskId].data[1];
    if (gCurrentBagPocketItemSlots[index].quantity == 0)  // item slot will be removed if the quantity is zero
    {
        // Un-register the item if registered
        if (gSaveBlock1.registeredItem == gCurrentBagPocketItemSlots[index].itemId)
        {
            RemoveSelectIconFromRegisteredItem();
            gSaveBlock1.registeredItem = ITEM_NONE;
        }

        gCurrentBagPocketItemSlots[index].itemId = ITEM_NONE;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + 7 == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollTop != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollTop--;
        UpdateBagPocket(sCurrentBagPocket);
    }
    SetBagPocketScrollStates(sCurrentBagPocket);
}

void UpdateBagPocketInitialize(void)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;

    if (gCurrentBagPocketItemSlots[index].quantity == 0)
    {
        gCurrentBagPocketItemSlots[index].itemId = 0;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + 7 == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollTop != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollTop--;
        UpdateBagPocket(sCurrentBagPocket);
    }
    SetBagPocketScrollStates(sCurrentBagPocket);
}

static void nullsub_16(void)
{
    u8 i;

    for (i = 0; i < 16; i++)
        gBGTilemapBuffers[2][78 + (i << 5)] = 0x4F;
}

static void InitCurrentBagPocketSlots(u8 a, u8 b)
{
    struct ItemSlot temp = gCurrentBagPocketItemSlots[a];

    gCurrentBagPocketItemSlots[a] = gCurrentBagPocketItemSlots[b];
    gCurrentBagPocketItemSlots[b] = temp;
}

static void SwapItemIntoCurrentSlotAndRefreshBag(u8 taskId)
{
    u32 index;

    PlaySE(SE_SELECT);
    nullsub_16();
    InitCurrentBagPocketSlots(
      gTasks[taskId].data[10] - 1,
      gBagPocketScrollStates[sCurrentBagPocket].cursorPos + gBagPocketScrollStates[sCurrentBagPocket].scrollTop);
    SetVerticalScrollIndicatorsInitialize();
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    gTasks[taskId].data[10] = 0;
}

static void RefreshBagItemDescription(u8 taskId)
{
    u32 index;

    PlaySE(SE_SELECT);
    nullsub_16();
    gTasks[taskId].data[10] = 0;
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
}

UNUSED static void CloseItemMessage(u8 taskId)
{
    s16 pos;

    nullsub_16();
    pos = gTasks[taskId].data[10] - gBagPocketScrollStates[sCurrentBagPocket].scrollTop - 1;
    if (pos >= 0 && pos < 8)
    {
        gBGTilemapBuffers[2][78 + (pos << 6)] = 0x5F;
        gBGTilemapBuffers[2][110 + (pos << 6)] = 0x6F;
    }
}

static void Task_ShowBagSwitchPrompt(u8 taskId)
{
    gTasks[taskId].data[10] = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos + 1;
    Menu_EraseWindowRect(0, 13, 13, 20);
    Menu_PrintText(gOtherText_SwitchWhichItem, 1, 13);
}

void FillBgTilemapBufferRect_FromBuffer(u16 *a, u8 b, u8 c, u8 d, u8 e, u16 f)
{
    s16 i;
    s16 j;

    for (i = c; i < c + e; i++)
    {
        for (j = b; j < b + d; j++)
        {
            u32 index = j + i * 32;

            a[index] = f;
        }
    }
}

static void FillBgTilemapBufferRect(u16 *a, u8 b, u8 c, u8 d, u8 e)
{
    FillBgTilemapBufferRect_FromBuffer(a, b, c, d, e, 1);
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

    for (i = 0; i < 8; i++)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            break;
        if (gCurrentBagPocketItemSlots[gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i].itemId == gSaveBlock1.registeredItem)
        {
            EraseSelectIcon(i);
            break;
        }
    }
}

static void AddSelectIconToRegisteredItem(void)
{
    RemoveSelectIconFromRegisteredItem();
    MoveSelectIcon(gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
}

void PrintItemQuantity(u16 value, enum StringConvertMode mode, u8 c, u8 d, u8 digits)
{
    ConvertIntToDecimalStringN(gStringVar1, value, mode, digits);
    Menu_PrintText(gOtherText_xString1, c, d);
}

UNUSED static void HandleStateOtherTextString(u8 taskId)
{
    SetVerticalScrollIndicatorsInitialize();
}

static void PrintNumberedBagItem(u16 itemNumber, const u8 *itemName, u8 left, u8 top)
{
    ConvertIntToDecimalStringN(gStringVar1, itemNumber, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringAppend(gStringVar1, itemName);
    Menu_PrintText(gStringVar1, left, top);
}

static bool8 DrawTilemapOtherTextClose(u8 itemPos)
{
    u8 y;

    if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + itemPos == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        if (sReturnLocation == RETURN_TO_FIELD_5)
            return TRUE;
        y = itemPos * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(gOtherText_CloseBag, 15, y);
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

static void HandleIdGetName(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (DrawTilemapOtherTextClose(i) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(ItemId_GetName(gCurrentBagPocketItemSlots[slot].itemId), 15, y);
        PrintItemQuantity(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 26, y, 2);
    }
}

static void HandleEraseSelectIcon(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (DrawTilemapOtherTextClose(i) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);
        Menu_PrintText(ItemId_GetName(gCurrentBagPocketItemSlots[slot].itemId), 15, y);
        if (gCurrentBagPocketItemSlots[slot].itemId == gSaveBlock1.registeredItem)
            MoveSelectIcon(i);
        else
            EraseSelectIcon(i);
    }
}

static void DrawTilemapMoveNames(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (DrawTilemapOtherTextClose(i) == TRUE)
            break;

        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i;
        y = i * 2 + 2;
        Menu_BlankWindowRect(15, y, 30, y + 1);

        if (gCurrentBagPocketItemSlots[slot].itemId < ITEM_HM01_CUT)
        {
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x59;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x69;
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 16] = 0x4F;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 16] = 0x4F;
            PrintNumberedBagItem(gCurrentBagPocketItemSlots[slot].itemId - (ITEM_TM01_FOCUS_PUNCH - 1),
                        gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)], 16, y);
            PrintItemQuantity(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 26, y, 2);
        }
        else
        {
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x105D;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x106D;
            gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 16] = 0x105E;
            gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 16] = 0x106E;
            gStringVar1[0] = CHAR_0 + gCurrentBagPocketItemSlots[slot].itemId - (ITEM_HM01_CUT - 1);
            gStringVar1[1] = EOS;
            StringAppend(gStringVar1, gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)]);
            Menu_PrintText(gStringVar1, 17, y);
        }
    }
}

static void DrawTilemapCurrentBagPocketInitialize(void)
{
    u8 i;
    u8 slot;
    u8 y;

    for (i = 0; i < 8; i++)
    {
        if (DrawTilemapOtherTextClose(i) == TRUE)
            break;

        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + i;
        y = i * 2 + 2;
        gBGTilemapBuffers[2][((2 + (i << 1)) << 5) + 15] = 0x59;
        gBGTilemapBuffers[2][((3 + (i << 1)) << 5) + 15] = 0x69;
        CopyItemName(gCurrentBagPocketItemSlots[slot].itemId, gStringVar2);
        Menu_BlankWindowRect(15, y, 30, y + 1);
        PrintNumberedBagItem(gCurrentBagPocketItemSlots[slot].itemId - (ITEM_CHERI_BERRY - 1), gStringVar2, 16, y);
        PrintItemQuantity(gCurrentBagPocketItemSlots[slot].quantity, STR_CONV_MODE_RIGHT_ALIGN, 25, y, 3);
    }
}

static void SetVerticalScrollIndicatorsInitialize(void)
{
    switch (sCurrentBagPocket)
    {
    case BAG_POCKET_ITEMS:
    case BAG_POCKET_POKE_BALLS:
        HandleIdGetName();
        break;
    case BAG_POCKET_KEY_ITEMS:
        HandleEraseSelectIcon();
        break;
    case BAG_POCKET_TMs_HMs:
        DrawTilemapMoveNames();
        break;
    case BAG_POCKET_BERRIES:
        DrawTilemapCurrentBagPocketInitialize();
        break;
    }
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop != 0)
        SetVerticalScrollIndicators(TOP_ARROW, VISIBLE);
    else
        SetVerticalScrollIndicators(TOP_ARROW, INVISIBLE);
    if ((sReturnLocation != RETURN_TO_FIELD_5 && gBagPocketScrollStates[sCurrentBagPocket].scrollTop + 8 < gBagPocketScrollStates[sCurrentBagPocket].numSlots + 1)
     || (sReturnLocation == RETURN_TO_FIELD_5 && gBagPocketScrollStates[sCurrentBagPocket].scrollTop + 8 < gBagPocketScrollStates[sCurrentBagPocket].numSlots))
        SetVerticalScrollIndicators(BOTTOM_ARROW, VISIBLE);
    else
        SetVerticalScrollIndicators(BOTTOM_ARROW, INVISIBLE);
}

static void ItemListMenu_InitDescription(s16 itemId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        Menu_PrintText(&OtherText_TheField3[sReturnLocation * 9], 1, 13);
        Menu_PrintText(gOtherText_ReturnTo, 1, 15);
    }
    else
    {
        Menu_PrintText(ItemId_GetDescription(itemId), 1, 13);
    }
}

static void ItemListMenu_ChangeDescription(u8 taskId)
{
    u32 index;

    if (gTasks[taskId].data[10] != 0)
    {
        CloseItemMessage(taskId);
    }
    else
    {
        index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
        ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    }
    PlaySE(SE_SELECT);
    sBagDescriptionUpdated = 1;
}

UNUSED static void HandleListMenuChangeDescription(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].scrollTop += delta;
    Menu_MoveCursor(0);
    SetVerticalScrollIndicatorsInitialize();
    ItemListMenu_ChangeDescription(taskId);
}

UNUSED static void HandleListMenuChangeDescriptionInitialize(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].cursorPos = Menu_MoveCursor(delta);
    ItemListMenu_ChangeDescription(taskId);
}

static const u8 *OpenContextMenu(u16 itemId)
{
    if (TestPlayerAvatarFlags(6))
    {
        if (itemId == ITEM_MACH_BIKE || itemId == ITEM_ACRO_BIKE)
            return gOtherText_Walk;
    }
    if (ItemIsMail(itemId) == TRUE)
        return gOtherText_Check;
    return sItemPopupMenuActions[sPopupMenuActionList[0]].text;
}

static void InitMenuInitialize(u16 *a)
{
    u8 i;

    Menu_EraseWindowRect(0, 13, 13, 20);
    if (sContextMenuItemCount == 4)
    {
        Menu_DrawStdWindowFrame(0, 7, 13, 12);
        FillBgTilemapBufferRect(a, 1, 8, 12, 4);
        for (i = 0; i < sContextMenuItemCount; i++)
        {
            const u8 *text;

            if (i == 0)
                text = OpenContextMenu(gSpecialVar_ItemId);
            else
                text = sItemPopupMenuActions[sPopupMenuActionList[i]].text;
            Menu_PrintText(text, 2 + (i / 2) * 6, 8 + (i % 2) * 2);
        }
        InitMenu(1, 8, sContextMenuItemCount, 0);
    }
    else
    {
        Menu_DrawStdWindowFrame(0, 5, 13, 12);
        FillBgTilemapBufferRect(a, 1, 6, 12, 6);
        for (i = 0; i < sContextMenuItemCount; i++)
            Menu_PrintText(sItemPopupMenuActions[sPopupMenuActionList[i]].text, 2 + (i / 3) * 6, 6 + (i % 3) * 2);
        InitMenu(1, 6, sContextMenuItemCount, 0);
    }
    Menu_PrintText(gOtherText_WhatWillYouDo2, 1, 13);
}

static void HandleMenuEraseWindowRectFinish(u16 *a)
{
    HandleStateCurrentBagPocket(a, 0, 6, 13, 6);
    Menu_EraseWindowRect(0, 5, 13, 12);
    Menu_EraseWindowRect(0, 13, 13, 20);
}

static void ReturnToItemList(u8 taskId, u8 b, u8 c, u8 d, u8 e, u8 digits)
{
    gTasks[taskId].data[1] = 1;
    gTasks[taskId].data[2] = b + 2;
    gTasks[taskId].data[3] = c + 1;
    Menu_DrawStdWindowFrame(b, c, b + d, c + e);
    FillBgTilemapBufferRect(gBGTilemapBuffers[1], b + 1, c + 1, d - 1, e - 1);
    PrintItemQuantity(1, STR_CONV_MODE_LEADING_ZEROS, b + 2, c + 1, digits);
}

static void DrawTilemapCurrentBagPocket(s8 delta, u8 b)
{
    PlaySE(SE_SELECT);
    SetVerticalScrollIndicators(TOP_ARROW, INVISIBLE);
    SetVerticalScrollIndicators(BOTTOM_ARROW, INVISIBLE);
    SetVerticalScrollIndicators(LEFT_ARROW, INVISIBLE);
    SetVerticalScrollIndicators(RIGHT_ARROW, INVISIBLE);
    PauseVerticalScrollIndicator(TOP_ARROW);
    PauseVerticalScrollIndicator(BOTTOM_ARROW);
    PauseVerticalScrollIndicator(LEFT_ARROW);
    PauseVerticalScrollIndicator(RIGHT_ARROW);
    ChangePocket(gBGTilemapBuffers[2], delta);
    DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
    InitPopupMenuChoicesTable();
    FreeOamMatrixInitialize();
    CreateBagPokeballSprite(b);
}

static bool8 GetSwitchBagPocketDirection(void)
{
    if (sReturnLocation == RETURN_TO_FIELD_5 || sReturnLocation == RETURN_TO_FIELD_4)
        return FALSE;
    if (gMain.newKeys == DPAD_RIGHT || MenuHelpers_GetLRKeysPressed() == 2)
    {
        DrawTilemapCurrentBagPocket(1, 2);
        return TRUE;
    }
    if (gMain.newKeys == DPAD_LEFT || MenuHelpers_GetLRKeysPressed() == 1)
    {
        DrawTilemapCurrentBagPocket(-1, 1);
        return TRUE;
    }
    return FALSE;
}

static void HandleStateInitialize(u8 taskId)
{
    GetSwitchBagPocketDirection();
}

void BagMenu_ScrollItemsExternal(s8, u32) asm("HandleListMenuChangeDescription");
void BagMenu_MoveCursorExternal(s8, u32) asm("HandleListMenuChangeDescriptionInitialize");

static bool8 SwitchBagPocket(u8 a)
{
    register u32 taskId asm("r3") = (u8)a;
    u8 taskIndex = taskId;

    if (JOY_REPT(DPAD_ANY) == DPAD_UP)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].cursorPos != 0)
            BagMenu_MoveCursorExternal(-1, taskId);
        else if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop != 0)
            BagMenu_ScrollItemsExternal(-1, taskId);
        return TRUE;
    }
    if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sReturnLocation != RETURN_TO_FIELD_5)
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].cursorPos == gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                    BagMenu_ScrollItemsExternal(1, taskId);
            }
            else
            {
                BagMenu_MoveCursorExternal(1, taskId);
            }
        }
        else
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].numSlots - 1)
                    BagMenu_MoveCursorExternal(1, taskId);
            }
            else
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].numSlots - 1)
                    BagMenu_ScrollItemsExternal(1, taskId);
            }
        }
        return TRUE;
    }
    if (gTasks[taskIndex].data[10] == 0 && GetSwitchBagPocketDirection() == TRUE)
    {
        gTasks[taskIndex].func = HandleStateInitialize;
        return TRUE;
    }
    return FALSE;
}

static void Task_HandleSwappingItemsInput(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        if (SwitchBagPocket(taskId) == TRUE)
        {
            return;
        }

        if (JOY_NEW(SELECT_BUTTON)
         && !(sCurrentBagPocket == BAG_POCKET_BERRIES || sCurrentBagPocket == BAG_POCKET_TMs_HMs)
         && (sReturnLocation == RETURN_TO_FIELD_0 || sReturnLocation == RETURN_TO_BATTLE))
        {
            if (taskData[10] == 0)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    Task_ShowBagSwitchPrompt(taskId);
                }
            }
            else
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    SwapItemIntoCurrentSlotAndRefreshBag(taskId);
                }
                else
                {
                    RefreshBagItemDescription(taskId);
                }
            }
            return;
        }

        if (JOY_NEW(A_BUTTON))
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            {
                if (taskData[10] == 0)
                {
                    gSpecialVar_ItemId = 0;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
                else
                {
                    RefreshBagItemDescription(taskId);
                }
            }
            else
            {
                if (taskData[10] == 0)
                {
                    PlaySE(SE_SELECT);
                    gCurSelectedItemSlotIndex = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
                    gSpecialVar_ItemId = gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].itemId;
                    sItemSelectFuncs[sReturnLocation].onItemSelect(taskId);
                    StopVerticalScrollIndicators(TOP_ARROW);
                    StopVerticalScrollIndicators(BOTTOM_ARROW);
                    StopVerticalScrollIndicators(LEFT_ARROW);
                    StopVerticalScrollIndicators(RIGHT_ARROW);
                }
                else
                {
                    SwapItemIntoCurrentSlotAndRefreshBag(taskId);
                }
            }
            return;
        }

        if (JOY_NEW(B_BUTTON))
        {
            if (taskData[10] == 0)
            {
                if (sReturnLocation != RETURN_TO_FIELD_5)
                {
                    gSpecialVar_ItemId = 0;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
            }
            else
            {
                RefreshBagItemDescription(taskId);
            }
            return;
        }
    }
}

bool8 SellMenu_QuantityRoller(u8 taskId, u16 b)
{
    s16 *taskData = gTasks[taskId].data;

    if (JOY_REPT(DPAD_ANY) == DPAD_UP)
    {
        if (taskData[1] != b)
            taskData[1]++;
        else
            taskData[1] = 1;
        return TRUE;
    }

    if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
    {
        if (taskData[1] != 1)
            taskData[1]--;
        else
            taskData[1] = b;
        return TRUE;
    }

    if (JOY_REPT(DPAD_ANY) == DPAD_RIGHT)
    {
        if (taskData[1] + 10 < b)
            taskData[1] += 10;
        else
            taskData[1] = b;
        return TRUE;
    }

    if (JOY_REPT(DPAD_ANY) == DPAD_LEFT)
    {
        if (taskData[1] > 10)
            taskData[1] -= 10;
        else
            taskData[1] = 1;
        return TRUE;
    }

    return FALSE;
}

static bool8 CancelItemSwap(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    if (SellMenu_QuantityRoller(taskId, gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].quantity) == TRUE)
    {
        // if (sCurrentBagPocket == BAG_POCKET_BERRIES)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BAG_POCKET_BERRIES + 1)
            PrintItemQuantity(taskData[1], STR_CONV_MODE_LEADING_ZEROS, taskData[2], taskData[3], 3);
        else
            PrintItemQuantity(taskData[1], STR_CONV_MODE_LEADING_ZEROS, taskData[2], taskData[3], 2);
        return TRUE;
    }
    return FALSE;
}

static void CreateTaskWait(void)
{
    if (SetupBagMenu() == TRUE)
    {
        InitPopupMenuChoicesTable();
        CreateTask(Task_HandleSwappingItemsInput, 0);
    }
}

void CB2_OpenBagMenu(void)
{
    sReturnLocation = RETURN_TO_FIELD_0;
    SetMainCallback2(CreateTaskWait);
}

static void Task_ItemContext_SingleRow(u8 taskId)
{
    if (JOY_REPT(DPAD_ANY) == DPAD_UP)
    {
        if ((sPopupMenuSelection & 1) && sPopupMenuActionList[sPopupMenuSelection - 1] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(-1);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
    {
        if ((!(sPopupMenuSelection & 1)) && sPopupMenuActionList[sPopupMenuSelection + 1] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(1);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_LEFT)
    {
        if ((sPopupMenuSelection >= 2) && sPopupMenuActionList[sPopupMenuSelection - 2] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(-2);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_RIGHT)
    {
        if ((sPopupMenuSelection < 2) && sPopupMenuActionList[sPopupMenuSelection + 2] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(2);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[sPopupMenuSelection]].func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[3]].func(taskId);
    }
}

static void Task_ItemContext_MultipleRows(u8 taskId)
{
    if (JOY_REPT(DPAD_ANY) == DPAD_UP)
    {
        if (sPopupMenuSelection != 0 && sPopupMenuActionList[sPopupMenuSelection - 1] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(-1);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sPopupMenuSelection != sContextMenuItemCount - 1 && sPopupMenuSelection != 2 && sPopupMenuActionList[sPopupMenuSelection + 1] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(1);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_LEFT)
    {
        if ((sPopupMenuSelection >= 3) && sPopupMenuActionList[sPopupMenuSelection - 3] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(-3);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_RIGHT)
    {
        if ((sPopupMenuSelection < 3) && sPopupMenuActionList[sPopupMenuSelection + 3] != 8)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = MoveMenuCursor3(3);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[sPopupMenuSelection]].func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[5]].func(taskId);
    }
}

static void DrawTilemapBagPocketPopup(void)
{
    u8 r5;
    u8 i;

    sPopupMenuActionList = sBagPocketPopupActionOffsets[sCurrentBagPocket];
    if (sCurrentBagPocket == BAG_POCKET_KEY_ITEMS)
    {
        sContextMenuItemCount = 1;
        r5 = 9;
    }
    else if (MenuHelpers_CanHoldItem(gSpecialVar_ItemId) == 0)
    {
        sPopupMenuActionList = sBagPocketPopupActionOffsets[4];
        sContextMenuItemCount = 1;
        r5 = 9;
    }
    else
    {
        sContextMenuItemCount = 2;
        r5 = 7;
    }
    FillBgTilemapBufferRect(gBGTilemapBuffers[1], 7, r5 + 1, 6, sContextMenuItemCount * 2);
    Menu_DrawStdWindowFrame(6, r5, 13, sContextMenuItemCount * 2 + 1 + r5);
    for (i = 0; i < sContextMenuItemCount; i++)
        Menu_PrintText(sItemPopupMenuActions[sPopupMenuActionList[i]].text, 8, r5 + 1 + i * 2);
    InitMenu(7, r5 + 1, sContextMenuItemCount, 0);
}

static void DrawTilemapPopupMenuSelection(u8 taskId)
{
    if (JOY_REPT(DPAD_UP))
    {
        if (sPopupMenuSelection != 0)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (sPopupMenuSelection != sContextMenuItemCount - 1)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[sPopupMenuSelection]].func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[2].func(taskId);
    }
}

void OnBagClose_Field0(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)CB2_ReturnToFieldContinueScriptPlayMapMusicCompat >> 16;
    gTasks[taskId].data[9] = (u32)CB2_ReturnToFieldContinueScriptPlayMapMusicCompat;
    gLastFieldPokeMenuOpened = 0;
    PlayItemMenuEmListMenu(taskId);
}

void OnItemSelect_Field05(u8 taskId)
{
    sPopupMenuSelection = 0;
    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPos * 2 + 2, 13);
    if (MenuHelpers_IsLinkActive() == TRUE && sReturnLocation != RETURN_TO_FIELD_5)
    {
        DrawTilemapBagPocketPopup();
        gTasks[taskId].func = DrawTilemapPopupMenuSelection;
    }
    else
    {
        InitMenuInitialize(gBGTilemapBuffers[1]);
        if (sCurrentBagPocket != BAG_POCKET_BERRIES || sReturnLocation == RETURN_TO_FIELD_5)
            gTasks[taskId].func = Task_ItemContext_SingleRow;
        else
            gTasks[taskId].func = Task_ItemContext_MultipleRows;
    }
}

static void HandleBeginNormalPaletteFadePrepare(u8 taskId)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = HandleItemMenuPaletteFade;
}

static void PlayItemMenuEmListMenu(u8 taskId)
{
    PlaySE(SE_SELECT);
    HandleBeginNormalPaletteFadePrepare(taskId);
}

void HandleItemMenuPaletteFade(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        MainCallback cb = (MainCallback)((u16)taskData[8] << 16 | (u16)taskData[9]);

        SetMainCallback2(cb);
        FreeAndReserveObjectSpritePalettes();
        DestroyTask(taskId);
    }
}

void IsValidContextMenuPos(void)
{
    while (1)
    {
        if (SetupBagMultistep() == TRUE)
        {
            ResetTasks();
            CreateTask(Task_HandleSwappingItemsInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void HandlePopupMenuAction_UseOnField(u8 taskId)
{
    if (ItemId_GetFieldFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        if (CalculatePlayerPartyCount() == 0 && ItemId_GetType(gSpecialVar_ItemId) == 1)
        {
            DisplayCannotUseMessage(taskId);
        }
        else
        {
            gTasks[taskId].data[2] = 0;
            if (sCurrentBagPocket != BAG_POCKET_BERRIES)
                ItemId_GetFieldFunc(gSpecialVar_ItemId)(taskId);
            else
                ItemUseOutOfBattle_Berry(taskId);
        }
    }
}

static void DisplayCannotUseMessage(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    DisplayCannotUseItemMessage(taskId, gOtherText_NoPokemon, CleanUpItemMenuMessage, 1);
}

static void ItemMenu_Toss(u8 taskId)
{
    asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

void CleanUpItemMenuMessage(u8 taskId)
{
    HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(7, 7, 13, 12);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = ItemMenu_Toss;
}

void CleanUpOverworldMessage(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 29, 19);
    DestroyTask(taskId);
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
}

void ExecuteItemUseFromBlackPalette(void)
{
    pal_fill_black();
    CreateTask(Task_CallItemUseOnFieldCallback, 8);
}

static void Task_CallItemUseOnFieldCallback(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
        gFieldItemUseCallback(taskId);
}

void HandleSetupBagMultistep(void)
{
    while (1)
    {
        if (SetupBagMultistep() == TRUE)
        {
            CreateTask(Task_HandleSwappingItemsInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void DrawTilemapCurrentBagPocketUpdate(u8 taskId)
{
    u32 index;

    gTasks[taskId].data[1] = 0;
    HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void DrawTilemapBGTilemapBuffersPrepare(void)
{
    FillBgTilemapBufferRect(gBGTilemapBuffers[1], 8, 8, 5, 4);
    DisplayYesNoMenu(7, 7);
}

static void AskTossItems(u16 itemId, u16 quantity)
{
    CopyItemName(itemId, gStringVar1);
    if (quantity >= 100)
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, 3);
    else
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, 2);
    HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
    Menu_PrintText(gOtherText_OkayToThrowAwayPrompt, 1, 13);
    DrawTilemapBGTilemapBuffersPrepare();
}

static void DrawTilemapOtherTextThrew(void)
{
    HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
    Menu_EraseWindowRect(7, 6, 11, 13);
    Menu_PrintText(gOtherText_ThrewAwayItem, 1, 13);
}

static void HandleVolatileUpdate(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
        DrawTilemapCurrentBagPocketUpdate(taskId);
    }
}

void CancelToss(u8 taskId)
{
    DrawTilemapOtherTextThrew();
    SetCurrentBagPocketSlots(taskId);
    gTasks[taskId].func = HandleVolatileUpdate;
}

void HandleStateTaskIdFinish(u8 taskId)
{
    DrawTilemapCurrentBagPocketUpdate(taskId);
}

static void Task_ChooseHowManyToToss(u8 taskId)
{
    if (CancelItemSwap(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        AskTossItems(gSpecialVar_ItemId, gTasks[taskId].data[1]);
        DoYesNoFuncWithChoice(taskId, &sTossItemConfirmationFuncs);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawTilemapCurrentBagPocketUpdate(taskId);
    }
}

void HandlePopupMenuAction_Toss(u8 taskId)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = Task_ChooseHowManyToToss;
    Menu_PrintText(gOtherText_HowManyToToss, 1, 13);
    // if (sCurrentBagPocket == BAG_POCKET_BERRIES)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BAG_POCKET_BERRIES + 1)
        ReturnToItemList(taskId, 6, 9, 7, 3, 3);
    else
        ReturnToItemList(taskId, 7, 9, 6, 3, 2);
}

void Task_RemoveItemFromBag(u8 taskId)
{
    PlaySE(SE_SELECT);
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

void HandlePopupMenuAction_Register(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (gSaveBlock1.registeredItem == gSpecialVar_ItemId)
    {
        // Un-register the registered item
        RemoveSelectIconFromRegisteredItem();
        gSaveBlock1.registeredItem = 0;
    }
    else
    {
        AddSelectIconToRegisteredItem();
        gSaveBlock1.registeredItem = gSpecialVar_ItemId;
    }
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void ItemMenu_Give(u8 taskId)
{
    asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void DrawTilemapBGTilemapBuffers(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 0, 0, 31, 31);
        Menu_EraseWindowRect(1, 14, 28, 19);
        gTasks[taskId].func = ItemMenu_Give;
    }
}

static void DisplayCannotBeHeldMessage(u8 taskId)
{
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    StringExpandPlaceholders(gStringVar4, gOtherText_CantBeHeld);
    Menu_EraseWindowRect(0, 13, 13, 20);
    DisplayCannotUseItemMessage(taskId, gStringVar4, DrawTilemapBGTilemapBuffers, 1);
}

void HandlePopupMenuAction_Give(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (MenuHelpers_CanUseMailInLink(gSpecialVar_ItemId) == 0)
    {
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayCannotUseItemMessage(taskId, gOtherText_CantWriteMail, DrawTilemapBGTilemapBuffers, 1);
    }
    else if (ItemId_GetImportance(gSpecialVar_ItemId) == 0)
    {
        if (CalculatePlayerPartyCount() == 0)
        {
            DisplayCannotUseMessage(taskId);
        }
        else
        {
            gTasks[taskId].data[8] = (u32)MainCallbackPokemonUseTypeInitialize >> 16;
            gTasks[taskId].data[9] = (u32)MainCallbackPokemonUseTypeInitialize;
            gTasks[taskId].func = HandleItemMenuPaletteFade;
            gPokemonItemUseType = ITEM_USE_GIVE_ITEM;
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        }
    }
    else
    {
        DisplayCannotBeHeldMessage(taskId);
    }
}

void HandlePopupMenuAction_CheckTag(u8 taskId)
{
    PlayItemMenuEmListMenu(taskId);
    gTasks[taskId].data[8] = (u32)BerryTag_InitTask >> 16;
    gTasks[taskId].data[9] = (u32)BerryTag_InitTask;
}

static void CreateTaskCleanup(void)
{
    if (SetupBagMenu() == TRUE)
        CreateTask(Task_HandleSwappingItemsInput, 0);
}

void MainCallbackReturnLocationUpdate(void)
{
    sReturnLocation = RETURN_TO_PKMN_LIST;
    SetMainCallback2(CreateTaskCleanup);
}

void OnBagClose_PkmnList(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)MainCallbackLastFieldPokeMenu >> 16;
    gTasks[taskId].data[9] = (u32)MainCallbackLastFieldPokeMenu;
    PlayItemMenuEmListMenu(taskId);
}

void OnItemSelect_PkmnList(u8 taskId)
{
    u8 r6 = sCurrentBagPocket + 1;

    if (MenuHelpers_CanUseMailInLink(gSpecialVar_ItemId) == 0)
    {
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayCannotUseItemMessage(taskId, gOtherText_CantWriteMail, DrawTilemapBGTilemapBuffers, 1);
    }
    else if (MenuHelpers_CanHoldItem(gSpecialVar_ItemId) == 0)
    {
        CopyItemName(gSpecialVar_ItemId, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gOtherText_CantBeHeldHere);
        Menu_EraseWindowRect(0, 13, 13, 20);
        DisplayCannotUseItemMessage(taskId, gStringVar4, DrawTilemapBGTilemapBuffers, 1);
    }
    else if (r6 != 5 && ItemId_GetImportance(gSpecialVar_ItemId) == 0)
    {
        gTasks[taskId].data[8] = (u32)MainCallbackLastFieldPokeMenu >> 16;
        gTasks[taskId].data[9] = (u32)MainCallbackLastFieldPokeMenu;
        HandleBeginNormalPaletteFadePrepare(taskId);
    }
    else
    {
        DisplayCannotBeHeldMessage(taskId);
    }
}

static void CreateTaskInput(void)
{
    if (SetupBagMenu() == TRUE)
        CreateTask(Task_HandleSwappingItemsInput, 0);
}

void ItemMenu_LoadSellMenu(void)
{
    sReturnLocation = RETURN_TO_SHOP;
    SetMainCallback2(CreateTaskInput);
}

void OnBagClose_Shop(u8 taskId)
{
    gFieldCallback = Shop_FadeReturnToMartMenu;
    gTasks[taskId].data[8] = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].data[9] = (u32)CB2_ReturnToField;
    PlayItemMenuEmListMenu(taskId);
}

void OnItemSelect_Shop(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPos * 2 + 2, 13);
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    if (ItemId_GetPrice(gSpecialVar_ItemId) == 0)
    {
        StringExpandPlaceholders(gStringVar4, gOtherText_CantBuyThat);
        DisplayCannotUseItemMessage(taskId, gStringVar4, DrawTilemapBGTilemapBuffersInitialize, 1);
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, gOtherText_HowManyToSell);
        DisplayCannotUseItemMessage(taskId, gStringVar4, DrawTilemapBGTilemapBuffersUpdate, 1);
    }
}

static void Task_ItemContext_GiveToPC(u8 taskId)
{
    asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void DrawTilemapBGTilemapBuffersInitialize(u8 taskId)
{
    HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = Task_ItemContext_GiveToPC;
}

static void DrawTilemapBGTilemapBuffersUpdate(u8 taskId)
{
    gTasks[taskId].func = Task_BuyHowManyDialogueHandleInput;
    FillBgTilemapBufferRect(gBGTilemapBuffers[1], 1, 11, 12, 2);
    Menu_DrawStdWindowFrame(0, 10, 13, 13);
    gTasks[taskId].data[1] = 1;
    gTasks[taskId].data[2] = 1;
    gTasks[taskId].data[3] = 11;
    // if (sCurrentBagPocket == BAG_POCKET_BERRIES)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BAG_POCKET_BERRIES + 1)
        PrintItemQuantity(1, STR_CONV_MODE_LEADING_ZEROS, 1, 11, 3);
    else
        PrintItemQuantity(1, STR_CONV_MODE_LEADING_ZEROS, 1, 11, 2);
    BuyMenuDisplayMessage(gSpecialVar_ItemId, 1);
    DrawTilemapBGTilemapBuffersWait();
}

static void HandleBuyMenuPrintQuantity(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        BuyMenuPrintItemQuantityAndPrice(taskId);
    }
}

static void HandleMenuDisplayDialogueFrame(u8 taskId)
{
    asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gStringVar4, 4, 15);
    gTasks[taskId].func = HandleBuyMenuPrintQuantity;
}

static void UseRegisteredKeyItemOnField(u8 taskId)
{
    PlaySE(SE_SHOP);
    UpdateMoneyWindowInitialize(gSpecialVar_ItemId, gTasks[taskId].data[1]);
    gTasks[taskId].func = HandleMenuDisplayDialogueFrame;
}

void Task_ItemContext_Sell(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 7, 6, 6, 6);
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gOtherText_SoldItem);
    DisplayCannotUseItemMessage(taskId, gStringVar4, UseRegisteredKeyItemOnField, 1);
    SetCurrentBagPocketSlots(taskId);
}

void DrawTilemapBGTilemapBuffersFinish(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 7, 6, 6, 6);
    BuyMenuPrintItemQuantityAndPrice(taskId);
}

static void HandleDoNoFuncWith(u8 taskId)
{
    DrawTilemapBGTilemapBuffersPrepare();
    DoYesNoFuncWithChoice(taskId, &sShopBuyConfirmationFuncs);
}

static void Task_BuyHowManyDialogueHandleInput(u8 taskId)
{
    if (CancelItemSwap(taskId) == TRUE)
    {
        Menu_EraseWindowRect(6, 11, 12, 11);
        BuyMenuDisplayMessage(gSpecialVar_ItemId, gTasks[taskId].data[1]);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(0, 10, 13, 13);
        HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 0, 10, 13, 3);
        ConvertIntToDecimalStringN(gStringVar1, ItemId_GetPrice(gSpecialVar_ItemId) / 2 * gTasks[taskId].data[1], STR_CONV_MODE_LEFT_ALIGN, 6);
        StringExpandPlaceholders(gStringVar4, gOtherText_CanPay);
        DisplayCannotUseItemMessage(taskId, gStringVar4, HandleDoNoFuncWith, 1);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BuyMenuPrintItemQuantityAndPrice(taskId);
    }
}

static void HandleVolatileInitialize(u8 taskId)
{
    u32 index;

    asm volatile("bl HandleStateOtherTextString" : : : "r0", "r1", "r2", "r3", "lr");
    index = gBagPocketScrollStates[sCurrentBagPocket].scrollTop + gBagPocketScrollStates[sCurrentBagPocket].cursorPos;
    ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void BuyMenuPrintItemQuantityAndPrice(u8 taskId)
{
    HandleStateCurrentBagPocket(gBGTilemapBuffers[1], 0, 0, 31, 31);
    CloseMoneyWindow(0, 0);
    Menu_EraseWindowRect(0, 4, 13, 13);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = HandleVolatileInitialize;
}

static void BuyMenuDisplayMessage(u16 itemId, u16 quantity)
{
    ConvertIntToDecimalStringN(gStringVar1, ItemId_GetPrice(itemId) / 2 * quantity, STR_CONV_MODE_RIGHT_ALIGN, 6);
    Menu_PrintText(OtherText_Money, 6, 11);
    ConvertIntToDecimalStringN(gStringVar1, ItemId_GetPrice(itemId) / 2 * quantity, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static void DrawTilemapBGTilemapBuffersWait(void)
{
    OpenMoneyWindow(gSaveBlock1.money, 0, 0);
    FillBgTilemapBufferRect(gBGTilemapBuffers[1], 1, 1, 12, 2);
}

static void UpdateMoneyWindowInitialize(u16 itemId, u8 quantity)
{
    AddMoney(&gSaveBlock1.money, ItemId_GetPrice(itemId) / 2 * quantity);
    UpdateMoneyWindow(gSaveBlock1.money, 0, 0);
}

static void CreateTaskState(void)
{
    if (SetupBagMenu() == TRUE)
        CreateTask(Task_HandleSwappingItemsInput, 0);
}

void CB2_ChooseBerry(void)
{
    sCurrentBagPocket = BAG_POCKET_BERRIES;
    sReturnLocation = RETURN_TO_FIELD_4;
    SetMainCallback2(CreateTaskState);
}

void OnBagClose_Field4(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].data[9] = (u32)CB2_ReturnToFieldContinueScript;
    PlayItemMenuEmListMenu(taskId);
}

void OnItemSelect_Field4(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].data[9] = (u32)CB2_ReturnToFieldContinueScript;
    HandleBeginNormalPaletteFadePrepare(taskId);
}

static void ShowPartyMenu(void)
{
    while (1)
    {
        if (SetupBagMultistep() == TRUE)
        {
            CreateTask(Task_HandleSwappingItemsInput, 0);
            InitBerryBlenderPopupMenu();
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackReturnLocation(void)
{
    sCurrentBagPocket = BAG_POCKET_BERRIES;
    sReturnLocation = RETURN_TO_FIELD_5;
    SetMainCallback2(ShowPartyMenu);
}

static void InitBerryBlenderPopupMenu(void)
{
    sPopupMenuActionList = sBerryBlenderPopupMenuActions;
    sContextMenuItemCount = 4;
}

void OnBagClose_Field5(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)StartBlender >> 16;
    gTasks[taskId].data[9] = (u32)StartBlender;
    PlayItemMenuEmListMenu(taskId);
}

void HandlePopupMenuAction_Confirm(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)StartBlender >> 16;
    gTasks[taskId].data[9] = (u32)StartBlender;
    HandleBeginNormalPaletteFadePrepare(taskId);
}

static void CreateTaskCallback(void)
{
    if (SetupBagMenu() == TRUE)
        CreateTask(Task_HandleSwappingItemsInput, 0);
}

void MainCallbackReturnLocationInitialize(void)
{
    sReturnLocation = RETURN_TO_PC;
    SetMainCallback2(CreateTaskCallback);
}

void OnBagClose_PC(u8 taskId)
{
    gFieldCallback = ItemStorage_ReturnToMenuAfterDeposit;
    gTasks[taskId].data[8] = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].data[9] = (u32)CB2_ReturnToField;
    PlayItemMenuEmListMenu(taskId);
}

static void ConfirmSell(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, taskData[1], STR_CONV_MODE_LEFT_ALIGN, 3);
    Menu_EraseWindowRect(7, 6, 11, 13);
    Menu_PrintText(gOtherText_DepositedItems, 1, 13);
    SetCurrentBagPocketSlots(taskId);
    gTasks[taskId].func = HandleVolatileUpdate;
}

static void WaitAfterItemSell(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawTilemapCurrentBagPocketUpdate(taskId);
    }
}

static void Task_ItemContext_Deposit(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    if (ItemId_GetImportance(gSpecialVar_ItemId) == 2)
    {
        gTasks[taskId].func = WaitAfterItemSell;
        Menu_EraseWindowRect(1, 13, 13, 20);
        Menu_PrintText(gOtherText_CantStoreSomeoneItem, 1, 13);
    }
    else
    {
        if (AddPCItem(gSpecialVar_ItemId, taskData[1]) == TRUE)
        {
            ConfirmSell(taskId);
        }
        else
        {
            gTasks[taskId].func = WaitAfterItemSell;
            Menu_EraseWindowRect(1, 13, 13, 20);
            Menu_PrintText(gOtherText_NoRoomForItems, 1, 13);
        }
    }
}

static void Task_ChooseHowManyToDeposit(u8 taskId)
{
    if (CancelItemSwap(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        Task_ItemContext_Deposit(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawTilemapCurrentBagPocketUpdate(taskId);
    }
}

void OnItemSelect_PC(u8 taskId)
{
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(1, 13, 13, 20);
    if (sCurrentBagPocket != BAG_POCKET_KEY_ITEMS)
    {
        gTasks[taskId].func = Task_ChooseHowManyToDeposit;
        Menu_PrintText(gOtherText_HowManyToDeposit, 1, 13);
        // if (sCurrentBagPocket == BAG_POCKET_BERRIES)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BAG_POCKET_BERRIES + 1)
            ReturnToItemList(taskId, 6, 9, 7, 3, 3);
        else
            ReturnToItemList(taskId, 7, 9, 6, 3, 2);
    }
    else
    {
        gTasks[taskId].data[1] = 1;
        Task_ItemContext_Deposit(taskId);
    }
}

bool32 UseRegisteredKeyItem(void)
{
    HideMapNamePopup();
    if (gSaveBlock1.registeredItem != ITEM_NONE)
    {
        if (CheckBagHasItem(gSaveBlock1.registeredItem, 1) == TRUE)
        {
            u8 taskId;

            LockPlayerFieldControls();
            FreezeObjectEvents();
            PlayerForceFacingDirection();
            StopPlayerAvatar();
            gSpecialVar_ItemId = gSaveBlock1.registeredItem;
            taskId = CreateTask(ItemId_GetFieldFunc(gSaveBlock1.registeredItem), 8);
            gTasks[taskId].data[2] = 1;
            return TRUE;
        }
        gSaveBlock1.registeredItem = 0;
    }
    ScriptContext_SetupScript(Event_NoRegisteredItem);
    return TRUE;
}

static void HandleSetupBagMultistepInitialize(void)
{
    while (1)
    {
        if (SetupBagMultistep() == TRUE)
        {
            CreateTask(Task_HandleSwappingItemsInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackPopupMenuSelection(void)
{
    sPopupMenuSelection = 0;
    sReturnLocation = RETURN_TO_BATTLE;
    SetMainCallback2(HandleSetupBagMultistepInitialize);
}

static void PrintTriangleCursorWithPaletteInitialize(u16 *a)
{
    u8 r6 = (sContextMenuItemCount - 1) * 2;

    PrintTriangleCursorWithPalette(14, gBagPocketScrollStates[sCurrentBagPocket].cursorPos * 2 + 2, 13);
    Menu_EraseWindowRect(0, 13, 13, 20);
    Menu_DrawStdWindowFrame(7, 9 - r6, 13, 12);
    FillBgTilemapBufferRect(a, 8, 10 - r6, 5, r6 + 2);
    if (sContextMenuItemCount == 1)
    {
        Menu_PrintText(sItemPopupMenuActions[sPopupMenuActionList[0]].text, 9, 10);
    }
    else
    {
        Menu_PrintText(sItemPopupMenuActions[sPopupMenuActionList[0]].text, 9, 8);
        Menu_PrintText(sItemPopupMenuActions[sPopupMenuActionList[1]].text, 9, 10);
    }
    InitMenu(8, 10 - r6, sContextMenuItemCount, 0);
    Menu_PrintText(gOtherText_WhatWillYouDo2, 1, 13);
}

static void WaitDepositErrorMessage(u8 taskId)
{
    if (JOY_REPT(DPAD_ANY) == DPAD_UP)
    {
        if (sPopupMenuSelection == 1)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sPopupMenuSelection + 1 < sContextMenuItemCount)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[sPopupMenuActionList[sPopupMenuSelection]].func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);
        sItemPopupMenuActions[5].func(taskId);
    }
}

static const u8 sBattleItemActionsUse[] = {4, 5};
static const u8 sBattleItemActionsCancel[] = {5, 0};

static void HandleIdGetBattleUsage(void)
{
    if (ItemId_GetBattleUsage(gSpecialVar_ItemId) != 0)
    {
        sPopupMenuActionList = sBattleItemActionsUse;
        sContextMenuItemCount = 2;
    }
    else
    {
        sPopupMenuActionList = sBattleItemActionsCancel;
        sContextMenuItemCount = 1;
    }
}

void OnItemSelect_Battle(u8 taskId)
{
    sPopupMenuSelection = 0;
    HandleIdGetBattleUsage();
    PrintTriangleCursorWithPaletteInitialize(gBGTilemapBuffers[1]);
    gTasks[taskId].func = WaitDepositErrorMessage;
}

void HandleBeginNormalPaletteFadeFinish(u8 taskId)
{
    gTasks[taskId].data[8] = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
    gTasks[taskId].data[9] = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
    gTasks[taskId].func = HandleItemMenuPaletteFade;
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
}

void OnBagClose_Battle(u8 taskId)
{
    PlaySE(SE_SELECT);
    HandleBeginNormalPaletteFadeFinish(taskId);
}

void HandlePopupMenuAction_UseInBattle(u8 taskId)
{
    if (ItemId_GetBattleFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        ItemId_GetBattleFunc(gSpecialVar_ItemId)(taskId);
    }
}

void HandleListMenuInitDescription(u8 taskId)
{
    PlaySE(SE_SELECT);
    InitMenu(14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPos);
    ItemListMenu_InitDescription(gSpecialVar_ItemId);
    StartVerticalScrollIndicatorsUpdate(taskId);
}

static void IsWallysBag(void)
{
    u8 taskId;

    while (1)
    {
        if (SetupBagMultistep() == TRUE)
        {
            taskId = CreateTask(Task_WallyTutorialBagMenu, 0);
            gTasks[taskId].data[15] = 0;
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
    sCurrentBagPocket = BAG_POCKET_ITEMS;
    for (i = 0; i < 5; i++)
    {
        gBagPocketScrollStates[i].cursorPos = 0;
        gBagPocketScrollStates[i].scrollTop = 0;
    }

    // Save player's items
    memcpy(ewramSavedItemsPocket, gSaveBlock1.bagPocket_Items, sizeof(gSaveBlock1.bagPocket_Items));
    memcpy(ewramSavedPokeballsPocket, gSaveBlock1.bagPocket_PokeBalls, sizeof(gSaveBlock1.bagPocket_PokeBalls));

    // Add Wally's items to the bag
    ClearItemSlots(gSaveBlock1.bagPocket_Items, ARRAY_COUNT(gSaveBlock1.bagPocket_Items));
    ClearItemSlots(gSaveBlock1.bagPocket_PokeBalls, ARRAY_COUNT(gSaveBlock1.bagPocket_PokeBalls));
    AddBagItem(ITEM_POTION, 1);
    AddBagItem(ITEM_POKE_BALL, 1);

    sReturnLocation = RETURN_TO_WALLY_BATTLE;
    SetMainCallback2(IsWallysBag);
}

static void Task_WallyTutorialBagMenu(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    switch (taskData[15])
    {
    case 102:
        PlaySE(SE_SELECT);
        DrawTilemapCurrentBagPocket(1, 2);
        break;
    case 204:
        PlaySE(SE_SELECT);
        StopVerticalScrollIndicators(LEFT_ARROW);
        StopVerticalScrollIndicators(RIGHT_ARROW);
        gSpecialVar_ItemId = ITEM_POKE_BALL;
        sPopupMenuActionList = sBattleItemActionsUse;
        sContextMenuItemCount = 2;
        PrintTriangleCursorWithPaletteInitialize(gBGTilemapBuffers[1]);
        break;
    case 306:
        PlaySE(SE_SELECT);
        HandleMenuEraseWindowRectFinish(gBGTilemapBuffers[1]);

        // Restore player's items
        memcpy(gSaveBlock1.bagPocket_Items, ewramSavedItemsPocket, sizeof(gSaveBlock1.bagPocket_Items));
        memcpy(gSaveBlock1.bagPocket_PokeBalls, ewramSavedPokeballsPocket, sizeof(gSaveBlock1.bagPocket_PokeBalls));

        taskData[8] = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
        taskData[9] = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
        gTasks[taskId].func = HandleItemMenuPaletteFade;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        return;
    }
    taskData[15]++;
}

static const u16 sPokeballSpritePaletteData[] = INCBIN_U16("graphics/unknown/83C170C.gbapal");
static const u8 gSpriteImage_BagSpinner[] = INCBIN_U8("graphics/interface/bag_spinner.4bpp");

const u8 gSpriteImage_UnusedCherry[] = INCBIN_U8("graphics/unused/cherry.4bpp");
const u16 gSpritePalette_UnusedCherry[] = INCBIN_U16("graphics/unused/cherry.gbapal");

//------------------------------------------------------------------------------
// Bag Sprite
//------------------------------------------------------------------------------

static const struct OamData sBagSpriteOamData =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 7,
    .affineParam = 0,
};

static const union AnimCmd sBagSpriteAnimSeq0[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd sBagSpriteAnimSeq1[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_END,
};

static const union AnimCmd sBagSpriteAnimSeq5[] =
{
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_END,
};

static const union AnimCmd sBagSpriteAnimSeq2[] =
{
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_END,
};

static const union AnimCmd sBagSpriteAnimSeq3[] =
{
    ANIMCMD_FRAME(256, 4),
    ANIMCMD_END,
};

static const union AnimCmd sBagSpriteAnimSeq4[] =
{
    ANIMCMD_FRAME(320, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sBagSpriteAnimTable[] =
{
    sBagSpriteAnimSeq0,
    sBagSpriteAnimSeq1,
    sBagSpriteAnimSeq2,
    sBagSpriteAnimSeq3,
    sBagSpriteAnimSeq4,
    sBagSpriteAnimSeq5,
};

static const union AffineAnimCmd sBagSpriteAffineAnimSeq[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -2, 2),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sBagSpriteAffineAnimTable[] =
{
    sBagSpriteAffineAnimSeq,
};

static const struct CompressedSpriteSheet sMaleBagSpriteSheet = {gBagMaleTiles, 0x3000, 30000};
static const struct CompressedSpriteSheet sFemaleBagSpriteSheet = {gBagFemaleTiles, 0x3000, 30000};
static const struct CompressedSpritePalette sBagSpritePalette = {gBagPalette, 30000};

static void SetSpriteCallbackMenuInitialize(struct Sprite *sprite)
{
    sprite->animNum = 0;
    sprite->data[0] = 0;
    sprite->data[1] = 0;
    sprite->data[2] = 0;
    sprite->data[3] = 0;
    sprite->data[4] = 0;
    sprite->callback = InitBagDescriptionUpdated;
}

static void InitBagDescriptionUpdated(struct Sprite *sprite)
{
    if (sPocketSwitchSpriteAnim != -1)
        ItemMenu_GiveFavorLady(sprite);
    if (sBagDescriptionUpdated != 0)
        InitSpriteAffineAnimUpdate(sprite);
}

static void ItemMenu_GiveFavorLady(struct Sprite *sprite)
{
    switch (sprite->data[3])
    {
    case 0:
        if (sPocketSwitchSpriteAnim != 6)
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = sPocketSwitchSpriteAnim;
            sPocketSwitchSpriteAnim = -1;
        }
        else
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = 0;
            sprite->y -= 4;
            sprite->data[0] = 4;
            sprite->data[3] = 1;
            FreeOamMatrixUpdate(sprite);
        }
        break;
    case 1:
        if (sprite->data[0] != 0)
        {
            if (sprite->data[1] != 0)
            {
                sprite->y++;
                sprite->data[0]--;
            }
            sprite->data[1] = (sprite->data[1] + 1) & 1;
        }
        else
        {
            sPocketSwitchSpriteAnim = -1;
            sprite->data[1] = 0;
            sprite->data[3] = 0;
        }
        break;
    }
}

static void InitSpriteAffineAnimUpdate(struct Sprite *sprite)
{
    switch (sprite->data[4])
    {
    case 0:
        sprite->oam.affineMode = 1;
        sprite->affineAnims = sBagSpriteAffineAnimTable;
        InitSpriteAffineAnim(sprite);
        sprite->data[4] = 1;
        break;
    case 1:
        sprite->data[2]++;
        if (sprite->data[2] == 12)
            FreeOamMatrixUpdate(sprite);
        break;
    }
}

static void FreeOamMatrixUpdate(struct Sprite *sprite)
{
    sBagDescriptionUpdated = 0;
    sprite->oam.affineMode = 0;
    sprite->data[2] = 0;
    sprite->data[4] = 0;
    FreeOamMatrix(sprite->oam.matrixNum);
}

static const struct SpriteTemplate sBagSpriteTemplate =
{
    .tileTag = 30000,
    .paletteTag = 30000,
    .oam = &sBagSpriteOamData,
    .anims = sBagSpriteAnimTable,
    .images = NULL,
    .affineAnims = sBagSpriteAffineAnimTable,
    .callback = SetSpriteCallbackMenuInitialize,
};

static void CreateBagSprite(void)
{
    CreateSprite(&sBagSpriteTemplate, 58, 40, 0);
}

//------------------------------------------------------------------------------
// Pokeball Sprite
//------------------------------------------------------------------------------

static const struct OamData gOamData_AffineOff_ObjNormal_16x16_5 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 4,
    .size = 1,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 8,
    .affineParam = 0,
};

static const union AffineAnimCmd gItemMenuSpriteAffineAnim001[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd gItemMenuSpriteAffineAnim002[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const gItemMenuSpriteAffineAnimTable001[] =
{
    gItemMenuSpriteAffineAnim001,
    gItemMenuSpriteAffineAnim002,
};

static const struct SpriteFrameImage gItemMenuSpriteImageTable001[] =
{
    {gSpriteImage_BagSpinner, sizeof(gSpriteImage_BagSpinner)},
};

static const struct SpritePalette sPokeballSpritePalette = {sPokeballSpritePaletteData, 8};

static void SetSpriteCallbackMenu(struct Sprite *sprite)
{
    sprite->data[3] = 0;
    sprite->data[0] = 0;
    SetSpriteCallbackDummyInitialize(sprite);
    sprite->callback = SetSpriteCallbackDummyInitialize;
}

static void HandleStateCenterToCorner(struct Sprite *sprite)
{
    sprite->centerToCornerVecX = sprite->data[5] - ((sprite->data[0] + 1) & 1);
    sprite->centerToCornerVecY = sprite->data[6] - ((sprite->data[0] + 1) & 1);
}

static void SetSpriteCallbackDummyInitialize(struct Sprite *sprite)
{
    if (sprite->data[7] != 0)
    {
        switch (sprite->data[3])
        {
        case 0:
            sprite->oam.affineMode = 1;
            if (sprite->data[7] == 1)
                sprite->affineAnims = gItemMenuSpriteAffineAnimTable001;
            else
                sprite->affineAnims = gItemMenuSpriteAffineAnimTable001 + 1;
            InitSpriteAffineAnim(sprite);
            sprite->data[3] = 1;
            sprite->data[5] = sprite->centerToCornerVecX;
            sprite->data[6] = sprite->centerToCornerVecY;
            HandleStateCenterToCorner(sprite);
            break;
        case 1:
            sprite->data[0]++;
            HandleStateCenterToCorner(sprite);
            if (sprite->data[0] == 32)
            {
                sprite->data[0] = 0;
                sprite->data[3] = 0;
                sprite->centerToCornerVecX = sprite->data[5];
                sprite->centerToCornerVecY = sprite->data[6];
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->oam.affineMode = 0;
                sprite->callback = SpriteCallbackDummy;
            }
            break;
        }
    }
}

static const struct SpriteTemplate sPokeballSpriteTemplate =
{
    .tileTag = 0xFFFF,
    .paletteTag = 8,
    .oam = &gOamData_AffineOff_ObjNormal_16x16_5,
    .anims = sBagSpriteAnimTable,
    .images = gItemMenuSpriteImageTable001,
    .affineAnims = gItemMenuSpriteAffineAnimTable001,
    .callback = SetSpriteCallbackMenu,
};

static void CreateBagPokeballSprite(u8 a)
{
    LoadSpritePalette(&sPokeballSpritePalette);
    sPokeballSpriteId = CreateSprite(&sPokeballSpriteTemplate, 16, 88, 0);
    gSprites[sPokeballSpriteId].data[7] = a;
}

static void FreeOamMatrixInitialize(void)
{
    FreeSpritePaletteByTag(8);
    FreeOamMatrix(gSprites[sPokeballSpriteId].oam.matrixNum);
    DestroySprite(&gSprites[sPokeballSpriteId]);
}

const struct BagPocket gBagPockets[NUM_BAG_POCKETS] __attribute__((section(".rodata.bagMenu"))) =
{
    {gSaveBlock1.bagPocket_Items, 20},
    {gSaveBlock1.bagPocket_PokeBalls, 16},
    {gSaveBlock1.bagPocket_TMHM, 64},
    {gSaveBlock1.bagPocket_Berries, 46},
    {gSaveBlock1.bagPocket_KeyItems, 20},
};

const u8 gBagScreenLabels_Tilemap[] __attribute__((section(".rodata.bagMenu"))) =
    INCBIN_U8("graphics/interface/bag_screen_labels.bin");

const struct MenuAction2 sItemPopupMenuActions[] __attribute__((section(".rodata.bagMenu"))) =
{
    {OtherText_Use, HandlePopupMenuAction_UseOnField},
    {OtherText_Toss, HandlePopupMenuAction_Toss},
    {gOtherText_CancelNoTerminator, Task_RemoveItemFromBag},
    {OtherText_Register, HandlePopupMenuAction_Register},
    {OtherText_Use, HandlePopupMenuAction_UseInBattle},
    {gOtherText_CancelNoTerminator, HandleListMenuInitDescription},
    {OtherText_Give2, HandlePopupMenuAction_Give},
    {OtherText_CheckTag, HandlePopupMenuAction_CheckTag},
    {gText_EmptyString, NULL},
    {OtherText_Confirm, HandlePopupMenuAction_Confirm},
};

const u8 sItemPopupMenuChoicesTable[][6] __attribute__((section(".rodata.bagMenu"))) =
{
    [BAG_POCKET_ITEMS] =
    {
        ITEM_ACTION_USE_0,
        ITEM_ACTION_TOSS,
        ITEM_ACTION_GIVE,
        ITEM_ACTION_CANCEL_2,
    },
    [BAG_POCKET_POKE_BALLS] =
    {
        ITEM_ACTION_GIVE,
        ITEM_ACTION_TOSS,
        ITEM_ACTION_NONE,
        ITEM_ACTION_CANCEL_2,
    },
    [BAG_POCKET_TMs_HMs] =
    {
        ITEM_ACTION_USE_0,
        ITEM_ACTION_NONE,
        ITEM_ACTION_GIVE,
        ITEM_ACTION_CANCEL_2,
    },
    [BAG_POCKET_BERRIES] =
    {
        ITEM_ACTION_CHECK_TAG,
        ITEM_ACTION_USE_0,
        ITEM_ACTION_TOSS,
        ITEM_ACTION_NONE,
        ITEM_ACTION_GIVE,
        ITEM_ACTION_CANCEL_2
    },
    [BAG_POCKET_KEY_ITEMS] =
    {
        ITEM_ACTION_USE_0,
        ITEM_ACTION_NONE,
        ITEM_ACTION_REGISTER,
        ITEM_ACTION_CANCEL_2,
    },
};

const u8 sBagPocketPopupActionOffsets[][2] __attribute__((section(".rodata.bagMenu"))) =
{
    {6, 2},
    {6, 2},
    {6, 2},
    {6, 2},
    {2, 0},
};

const u8 sBerryBlenderPopupMenuActions[] __attribute__((section(".rodata.bagMenu"))) =
{
    ITEM_ACTION_CONFIRM,
    ITEM_ACTION_NONE,
    ITEM_ACTION_CHECK_TAG,
    ITEM_ACTION_CANCEL_2,
};

const struct BagActionFuncs sItemSelectFuncs[] __attribute__((section(".rodata.bagMenu"))) =
{
    [RETURN_TO_FIELD_0] = {OnItemSelect_Field05, OnBagClose_Field0},
    [RETURN_TO_BATTLE] = {OnItemSelect_Battle, OnBagClose_Battle},
    [RETURN_TO_PKMN_LIST] = {OnItemSelect_PkmnList, OnBagClose_PkmnList},
    [RETURN_TO_SHOP] = {OnItemSelect_Shop, OnBagClose_Shop},
    [RETURN_TO_FIELD_4] = {OnItemSelect_Field4, OnBagClose_Field4},
    [RETURN_TO_FIELD_5] = {OnItemSelect_Field05, OnBagClose_Field5},
    [RETURN_TO_PC] = {OnItemSelect_PC, OnBagClose_PC},
};

const struct YesNoFuncTable sTossItemConfirmationFuncs __attribute__((section(".rodata.bagMenu"))) =
{
    CancelToss,
    HandleStateTaskIdFinish
};

const struct YesNoFuncTable sShopBuyConfirmationFuncs __attribute__((section(".rodata.bagMenu"))) =
{
    Task_ItemContext_Sell,
    DrawTilemapBGTilemapBuffersFinish
};
