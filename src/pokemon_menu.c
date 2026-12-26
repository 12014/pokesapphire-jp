#include "global.h"
#include "easy_chat.h"
#include "pokemon.h"
#include "pokemon_menu.h"
#include "party_menu.h"
#include "palette.h"
#include "menu.h"
#include "mail.h"
#include "sound.h"
#include "main.h"
#include "overworld.h"
#include "menu_helpers.h"
#include "pokemon_summary_screen.h"
#include "data.h"
#include "strings.h"
#include "item_use.h"
#include "item.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fldeff_misc.h"
#include "braille_puzzles.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "field_effect.h"
#include "field_control_avatar.h"
#include "metatile_behavior.h"
#include "fieldmap.h"
#include "item_menu.h"
#include "player_pc.h"
#include "ewram.h"
#include "script.h"
#include "constants/field_effects.h"
#include "constants/moves.h"
#include "constants/songs.h"

/*
Pokemon menu:
    The menu that appears when you
    click on a pokemon in
    overworld 'pokemon' menu
*/

struct PokeMenuFieldMoveFunc
{
    bool8 (*func)(void);
    u8 field_1;
};

extern u8 gDebugModeEnabled;
extern u8 gLastViewedMonIndex;
extern u8 gPartyMenuActionState;
extern u8 gSelectedMonPartyId;
extern bool8 gPartyMenuMessage_IsPrinting;
extern u8 gPokemonItemUseType;
extern u16 gPartyMenuUnusedWork;
extern void (*gPokemonItemUseCallback)(u8 taskID, u16 itemID, TaskFunc func);
extern TaskFunc gSavedPokemonSummaryTaskCallback;

void MainCallbackSpecialVarInitialize(void);
void MainCallbackReturnLocationUpdate(void);
void CB2_InitFlyRegionMap(void);
bool8 SetUpFieldMove_Cut(void);
bool8 SetUpFieldMove_Flash(void);
bool8 SetUpFieldMove_RockSmash(void);
bool8 SetUpFieldMove_Strength(void);
bool8 SetUpFieldMove_Teleport(void);
bool8 SetUpFieldMove_Dig(void);
bool8 SetUpFieldMove_SecretPower(void);
bool8 SetUpFieldMove_SoftBoiled(void);
bool8 SetUpFieldMove_SoftBoiled(void);
bool8 SetUpFieldMove_SweetScent(void);

#define sFieldMovesTerminator 0xFF // note: should be changed to 0xFFFF, because currently it makes it impossible to add a field move with 0xFF index

// this file's functions
static void SetLastViewedMonIndex(void);
static void MainCallbackSpecialVar(void);
static void ProcessMenuInput_other(u8 taskID);
static void MainCallbackLastFieldPokeMenuCleanup(u8 taskID);
static void DisplayGiveHeldMessage(u8 taskID);
static void PrintPartyMenuPromptTextUpdate(u8 taskID);
static void ClosePartyPopupMenuInitialize(u8 taskID);
static void HandleReadMailInitialize(u8 taskID);
static void HandlePokemonMenuCancel(u8 taskID);
static void HandlePokemonMenuCancelInitialize(u8 taskID);
static void MainCallbackPaletteFade(u8 taskID);
static void FieldCallback_AfterFadeInFromMenu(u8 taskID);
static void HandleBeginNormalPaletteFadeState(u8 taskID);
static void HandleBeginNormalPaletteFadeInitialize(u8 taskID);
static void HandleBeginNormalPaletteFadeCallback(u8 taskID);
static void MainCallbackPaletteFadeLastMoves(u8 taskID);
static void HandlePokemonUseCallback(u8 taskID);
static void HandleEasyChatStart(u8 taskID);
static void DisplayGiveHeldMessageInitialize(u8 taskID);
static void InitPartyMenuMessageIs(u8 taskID);
static void PokemonMenu_Summary(u8 taskID);
static void PokemonMenu_Switch(u8 taskID);
static void ShowPartyPopupMenuFinish(u8 taskID);
static void PokemonMenu_Cancel(u8 taskID);
static void PokemonMenu_GiveItem(u8 taskID);
static void PokemonMenu_TakeItem(u8 taskID);
static void PokemonMenu_TakeMail(u8 taskID);
static void PokemonMenu_Mail(u8 taskID);
static void PokemonMenu_ReadMail(u8 taskID);
static void PokemonMenu_CancelSubmenu(u8 taskID);
static void PokemonMenu_FieldMove(u8 taskID);
static bool8 SetUpFieldMove_Waterfall(void);
static bool8 SetUpFieldMove_Surf(void);
static bool8 SetUpFieldMove_Fly(void);
static bool8 SetUpFieldMove_Dive(void);

// ewram data

EWRAM_DATA static u8 sPokeMenuCursorPos = 0;
EWRAM_DATA static u8 sPokeMenuOptionsNo = 0;
EWRAM_DATA static u8 sPokeMenuOptionsOrder[8] = {0}; // 4 possible field moves and 4 default options

// iwram common
u8 gLastFieldPokeMenuOpened;
void (*gPostMenuFieldCallback)(void);

// const data

const struct MenuAction2 sPokemonMenuActions[] =
{
    {OtherText_Summary,             PokemonMenu_Summary},
    {OtherText_Switch2,             PokemonMenu_Switch},
    {OtherText_Item,                ShowPartyPopupMenuFinish},
    {gOtherText_CancelNoTerminator, PokemonMenu_Cancel},
    {OtherText_Give2,               PokemonMenu_GiveItem},
    {OtherText_Take2,               PokemonMenu_TakeItem},
    {OtherText_Take,                PokemonMenu_TakeMail},
    {OtherText_Mail,                PokemonMenu_Mail},
    {OtherText_Read2,               PokemonMenu_ReadMail},
    {gOtherText_CancelNoTerminator, PokemonMenu_CancelSubmenu},
    {gMoveNames[MOVE_CUT],          PokemonMenu_FieldMove},
    {gMoveNames[MOVE_FLASH],        PokemonMenu_FieldMove},
    {gMoveNames[MOVE_ROCK_SMASH],   PokemonMenu_FieldMove},
    {gMoveNames[MOVE_STRENGTH],     PokemonMenu_FieldMove},
    {gMoveNames[MOVE_SURF],         PokemonMenu_FieldMove},
    {gMoveNames[MOVE_FLY],          PokemonMenu_FieldMove},
    {gMoveNames[MOVE_DIVE],         PokemonMenu_FieldMove},
    {gMoveNames[MOVE_WATERFALL],    PokemonMenu_FieldMove},
    {gMoveNames[MOVE_TELEPORT],     PokemonMenu_FieldMove},
    {gMoveNames[MOVE_DIG],          PokemonMenu_FieldMove},
    {gMoveNames[MOVE_SECRET_POWER], PokemonMenu_FieldMove},
    {gMoveNames[MOVE_MILK_DRINK],   PokemonMenu_FieldMove},
    {gMoveNames[MOVE_SOFT_BOILED],  PokemonMenu_FieldMove},
    {gMoveNames[MOVE_SWEET_SCENT],  PokemonMenu_FieldMove},
};

const u16 sPokeMenuFieldMoves[] =
{
    MOVE_CUT, MOVE_FLASH, MOVE_ROCK_SMASH, MOVE_STRENGTH,
    MOVE_SURF, MOVE_FLY, MOVE_DIVE, MOVE_WATERFALL,
    MOVE_TELEPORT, MOVE_DIG, MOVE_SECRET_POWER, MOVE_MILK_DRINK,
    MOVE_SOFT_BOILED, MOVE_SWEET_SCENT, sFieldMovesTerminator,
};

static const u8 sPartyMonActionMenuChoices[] = {4, 5, 9, 0};
const struct PartyPopupMenu sPartyMonActionMenu = {3, 6, sPartyMonActionMenuChoices};

static const u8 sPartyMonMoveMenuChoices[] = {8, 6, 9, 0};
const struct PartyPopupMenu sPartyMonMoveMenu = {3, 9, sPartyMonMoveMenuChoices};

const struct PokeMenuFieldMoveFunc sFieldMoveFuncs[] =
{
    {SetUpFieldMove_Cut,            0x6},
    {SetUpFieldMove_Flash,          0x9},
    {SetUpFieldMove_RockSmash,      0x9},
    {SetUpFieldMove_Strength,       0x9},
    {SetUpFieldMove_Surf,           0x7},
    {SetUpFieldMove_Fly,            0x9},
    {SetUpFieldMove_Dive,           0x9},
    {SetUpFieldMove_Waterfall,      0x9},
    {SetUpFieldMove_Teleport,       0x9},
    {SetUpFieldMove_Dig,            0x9},
    {SetUpFieldMove_SecretPower,    0x9},
    {SetUpFieldMove_SoftBoiled,     0x10},
    {SetUpFieldMove_SoftBoiled,     0x10},
    {SetUpFieldMove_SweetScent,     0x9},
};

void CB2_OpenPartyMenu(void)
{
    gPaletteFade.bufferTransferDisabled = 1;
    OpenPartyMenu(PARTY_MENU_TYPE_STANDARD, 0);
}

static void InitPokeMenuOptionsNo(void)
{
    sPokeMenuOptionsNo = 0;
    // if checking pokemon is an egg, we can't give it an item and it doesn't know any move
    if (GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_IS_EGG))
    {
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_SUMMARY);
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_SWITCH);
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_CANCEL);
    }
    else
    {
        u16 moveID, tableID;
        for (moveID = 0; moveID < 4; moveID++) // 4, max number of possible field moves
        {
            for (tableID = 0; sPokeMenuFieldMoves[tableID] != sFieldMovesTerminator; tableID++)
            {
                if (GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_MOVE1 + moveID) == sPokeMenuFieldMoves[tableID])
                {
                    u8 fieldID = tableID + POKEMENU_FIRST_FIELD_MOVE_ID;
                    AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, fieldID);
                    break;
                }
            }
        }
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_SUMMARY);

        // can't switch a pokemon if it's the only one in the party
        if (GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) != 0)
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_SWITCH);

        if (ItemIsMail(GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HELD_ITEM)))
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_MAIL);
        else
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_ITEM);

        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, POKEMENU_CANCEL);
    }
}

void PokemonMenu_DrawActionWindow(u8 left, u8 top, u8 width, u8 noOfOptions, const struct MenuAction2 *menuActions, const u8 *order)
{
    PrintPartyMenuPromptText(5, 1);
    Menu_DrawStdWindowFrame(left, top, left + width, (noOfOptions * 2) + top + 1);
    Menu_PrintItemsReordered(left + 2, top + 1, noOfOptions, menuActions, order);
}

static void PokemonMenu_InitActionMenu(u8 taskId)
{
    u32 r4 = (u8)(18 - (sPokeMenuOptionsNo << 1));

    PokemonMenu_DrawActionWindow(20, r4, 9, sPokeMenuOptionsNo, sPokemonMenuActions, sPokeMenuOptionsOrder);
    r4 |= 1;
    InitMenu(21, r4, sPokeMenuOptionsNo, taskId);
}

void HandleDefaultPartyMenu(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskID))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gLastFieldPokeMenuOpened = InitLastFieldPokeMenu(taskID);
            GetMonNickname(&gPlayerParty[gLastFieldPokeMenuOpened], gStringVar1);
            InitPokeMenuOptionsNo();
            sPokeMenuCursorPos = 0;
            PokemonMenu_InitActionMenu(0);
            gTasks[taskID].func = ProcessMenuInput_other;
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTasks[taskID].func = MainCallbackLastFieldPokeMenuCleanup;
            break;
        }
    }
}

static void ProcessMenuInput_other(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_ANY) == DPAD_UP)
        {
            PlaySE(SE_SELECT);
            sPokeMenuCursorPos = Menu_MoveCursor(-1);
        }
        else if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
        {
            PlaySE(SE_SELECT);
            sPokeMenuCursorPos = Menu_MoveCursor(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sPokemonMenuActions[sPokeMenuOptionsOrder[sPokeMenuCursorPos]].func(taskID);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PokemonMenu_Cancel(taskID);
        }
    }
}

static void MainCallbackLastFieldPokeMenuCleanup(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        gLastFieldPokeMenuOpened = 0;
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusicCompat);
        DestroyTask(taskID);
    }
}

static void HandlePokemonMenuInitAction(void)
{
    GetMonNickname(&gPlayerParty[gLastFieldPokeMenuOpened], gStringVar1);
    InitPokeMenuOptionsNo();
    sPokeMenuCursorPos = 0;
    PokemonMenu_InitActionMenu(0);
}

static void MainCallbackLastViewedMonIndexUpdate(void)
{
    do
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            gLastFieldPokeMenuOpened = gLastViewedMonIndex;
            HandlePokemonMenuInitAction();
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void MainCallbackPaletteFadeCleanup(void)
{
    gPaletteFade.bufferTransferDisabled = 1;
    SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, ProcessMenuInput_other, 5);
    SetMainCallback2(MainCallbackLastViewedMonIndexUpdate);
}

static void ShowPokemonSummaryScreenUpdate(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        u8 spriteID = gSprites[gTasks[taskID].data[3] >> 8].data[0];
        DestroyTask(taskID);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, spriteID, gPlayerPartyCount - 1, MainCallbackPaletteFadeCleanup, PSS_MODE_NORMAL);
    }
}

static void PokemonMenu_Summary(u8 taskID)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = ShowPokemonSummaryScreenUpdate;
}

void DoPokemonMenu_Switch(u8 taskID)
{
    SetTaskFuncWithFollowupFunc(taskID, SetupDefaultPartyMenuSwitchPokemon, HandleDefaultPartyMenu);
    Menu_EraseWindowRect(20, 0, 29, 19);
}

static void PokemonMenu_Switch(u8 taskID)
{
    ePartyMenu.unkC = CreateHeldItemSpriteForTrade;
    ePartyMenu.array[53553] = 1;
    DoPokemonMenu_Switch(taskID);
}

static void HandlePokemonMenuCancelSubmenu(u8 taskID)
{
    if (gMain.newKeys == DPAD_UP && sPokeMenuCursorPos != 0)
    {
        sPokeMenuCursorPos = Menu_MoveCursor(-1);
        PlaySE(SE_SELECT);
    }
    if (gMain.newKeys == DPAD_DOWN && sPokeMenuCursorPos != 2)
    {
        sPokeMenuCursorPos = Menu_MoveCursor(1);
        PlaySE(SE_SELECT);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        PartyMenuGetPopupMenuFunc(0, &sPartyMonActionMenu, sPokemonMenuActions, sPokeMenuCursorPos)(taskID);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ClosePartyPopupMenu(0, &sPartyMonActionMenu);
        PokemonMenu_CancelSubmenu(taskID);
    }
}

static void ShowPartyPopupMenuFinish(u8 taskID)
{
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(20, 0, 29, 19);
    ShowPartyPopupMenu(0, &sPartyMonActionMenu, (void*)(sPokemonMenuActions), 0);
    PrintPartyMenuPromptText(0xD, 2);
    gTasks[taskID].func = HandlePokemonMenuCancelSubmenu;
}

static void HandleEasyChatStartInitialize(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        u8 mail = GetMonData(&gPlayerParty[InitLastFieldPokeMenu(taskID)], MON_DATA_MAIL);
        DestroyTask(taskID);
        EasyChat_Start(4, gSaveBlock1.mail[mail].words, MainCallbackSpecialVarInitialize, 3);
    }
}

static void SetHeldIconVisibility(u8 taskID)
{
    if (gPartyMenuMessage_IsPrinting != 1)
    {
        SetHeldItemIconVisibility(taskID, InitLastFieldPokeMenu(taskID));
        PrintPartyMenuPromptText(0, 0);
        gTasks[taskID].func = HandleDefaultPartyMenu;
    }
}

static void HandleIsMailInitialize(u8 taskID)
{
    if (ItemIsMail(gSpecialVar_ItemId) && gPartyMenuActionState != 0)
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskID].func = HandleEasyChatStartInitialize;
    }
    else
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        PrintPartyMenuPromptText(0, 0);
        gTasks[taskID].func = HandleDefaultPartyMenu;
    }
}

static void HandlePartyMenuTryGive(u8 taskID)
{
    if (!gPaletteFade.active)
        PartyMenuTryGiveMonHeldItem(taskID, gSpecialVar_ItemId, HandleIsMailInitialize);
}

static void HandleEasyChatStartUpdate(u8 taskID)
{
    u8 mail = GetMonData(&gPlayerParty[InitLastFieldPokeMenu(taskID)], MON_DATA_MAIL);
    DestroyTask(taskID);
    EasyChat_Start(4, gSaveBlock1.mail[mail].words, MainCallbackSpecialVarInitialize, 3);
}

static void HandlePartyMenuTryGiveInitialize(u8 taskID)
{
    PartyMenuTryGiveMonHeldItem(taskID, gSpecialVar_ItemId, HandleEasyChatStartUpdate);
}

static void HandleRunTasksUpdate(void)
{
    RunTasks();
}

static void MainCallbackLastFieldPokeMenuUpdate(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void MainCallbackLastFieldPokeMenuInitialize(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            ePartyMenu2.unk262 = 3;
            HandlePokemonMenuInitAction();
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackLastFieldPokeMenu(void)
{
    if (ItemIsMail(gSpecialVar_ItemId))
    {
        u8 taskID = CreateTask(HandlePartyMenuTryGiveInitialize, 0);
        gPaletteFade.bufferTransferDisabled = 1;
        CreateInvisibleSpriteWithCallbackInitialize(taskID, 0);
        InitMenuIndex(taskID, gLastFieldPokeMenuOpened);
        ChangePartyMenuSelection(taskID, 0);
        if (!(bool8)(GetMonData(&gPlayerParty[InitLastFieldPokeMenu(taskID)], MON_DATA_HELD_ITEM)))
        {
            SetMainCallback2(HandleRunTasksUpdate);
            return;
        }
        else
            DestroyTask(taskID);
    }
    gPaletteFade.bufferTransferDisabled = 1;
    if (gSpecialVar_ItemId)
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, HandlePartyMenuTryGive, 0xFF);
        SetMainCallback2(MainCallbackLastFieldPokeMenuUpdate);
    }
    else
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, ProcessMenuInput_other, 5);
        SetMainCallback2(MainCallbackLastFieldPokeMenuInitialize);
    }
}

static void MainCallbackLastFieldPokeMenuFinish(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackSpecialVarInitialize(void)
{
    u16 heldItem;

    gPaletteFade.bufferTransferDisabled = 1;
    if (gSpecialVar_Result == 0)
    {
        heldItem = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HELD_ITEM);
        AddBagItem(heldItem, 1);
        heldItem = 0;
        SetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HELD_ITEM, &heldItem);
        TakeMailFromMon(&gPlayerParty[gLastFieldPokeMenuOpened]);
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, HandleDefaultPartyMenu, 0);
    }
    else
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, DisplayGiveHeldMessage, 0xFF);
    SetMainCallback2(MainCallbackLastFieldPokeMenuFinish);
}

static void DisplayGiveHeldMessage(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        DisplayGiveHeldItemMessage(gLastFieldPokeMenuOpened, gSpecialVar_ItemId, 0);
        gTasks[taskID].func = SetHeldIconVisibility;
    }
}

static void MainCallbackPaletteFadeMain(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(MainCallbackReturnLocationUpdate);
        DestroyTask(taskID);
    }
}

static void PokemonMenu_GiveItem(u8 taskID)
{
    gSelectedMonPartyId = InitLastFieldPokeMenu(taskID);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = MainCallbackPaletteFadeMain;
}

static void HandleStateTaskIDInitialize(u8 taskID)
{
    PrintPartyMenuPromptTextUpdate(taskID);
}

static void PokemonMenu_TakeItem(u8 taskID)
{
    Menu_EraseWindowRect(20, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    Task_GiveMailToMon(taskID, HandleStateTaskIDInitialize);
}

static void PokemonMenu_TakeMail(u8 taskID)
{
    Menu_EraseWindowRect(20, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    DoTakeMail(taskID, HandleStateTaskIDInitialize);
}

static void PokemonMenu_Mail(u8 taskID)
{
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(20, 0, 29, 19);
    ShowPartyPopupMenu(0, &sPartyMonMoveMenu, (void*) sPokemonMenuActions, 0);
    gTasks[taskID].func = ClosePartyPopupMenuInitialize;
}

static void ClosePartyPopupMenuInitialize(u8 taskID)
{
    if (gMain.newAndRepeatedKeys == DPAD_UP)
    {
        PlaySE(SE_SELECT);
        if (sPokeMenuCursorPos == 0)
            sPokeMenuCursorPos = Menu_MoveCursor(sPartyMonMoveMenu.numChoices - 1);
        else
            sPokeMenuCursorPos = Menu_MoveCursor(-1);
    }
    if (gMain.newAndRepeatedKeys == DPAD_DOWN)
    {
        PlaySE(SE_SELECT);
        if (sPokeMenuCursorPos == sPartyMonMoveMenu.numChoices - 1)
            sPokeMenuCursorPos = Menu_MoveCursor(1 - sPartyMonMoveMenu.numChoices);
        else
            sPokeMenuCursorPos = Menu_MoveCursor(1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        PartyMenuGetPopupMenuFunc(0, &sPartyMonMoveMenu, sPokemonMenuActions, sPokeMenuCursorPos)(taskID);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ClosePartyPopupMenu(0, &sPartyMonMoveMenu);
        PokemonMenu_Cancel(taskID);
    }
}

static void PokemonMenu_ReadMail(u8 taskID)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = HandleReadMailInitialize;
}

static void HandleReadMailInitialize(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        u8 mail = GetMonData(&gPlayerParty[InitLastFieldPokeMenu(taskID)], MON_DATA_MAIL);
        DestroyTask(taskID);
        HandleReadMail(&gSaveBlock1.mail[mail], SetLastViewedMonIndex, 1);
    }
}

static void SetLastViewedMonIndex(void)
{
    gLastViewedMonIndex = gLastFieldPokeMenuOpened;
    ePartyMenu2.unk262 = 4;
    MainCallbackPaletteFadeCleanup();
}

static void PrintPartyMenuPromptTextUpdate(u8 taskID)
{
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(20, 0, 29, 19);
    PrintPartyMenuPromptText(0, 0);
    gTasks[taskID].func = HandleDefaultPartyMenu;
}

static void PokemonMenu_Cancel(u8 taskID)
{
    PlaySE(SE_SELECT);
    PrintPartyMenuPromptTextUpdate(taskID);
}

static void PokemonMenu_CancelSubmenu(u8 taskID)
{
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(20, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    PokemonMenu_InitActionMenu(sPokeMenuCursorPos);
    gTasks[taskID].func = ProcessMenuInput_other;
}

#define IS_SOFTBOILED_MILKDRINK(ID)((ID == (POKEMENU_MILK_DRINK - POKEMENU_FIRST_FIELD_MOVE_ID) || ID == (POKEMENU_SOFT_BOILED - POKEMENU_FIRST_FIELD_MOVE_ID)))
#define IS_SURF(ID)((ID == (POKEMENU_SURF - POKEMENU_FIRST_FIELD_MOVE_ID)))
#define IS_FLY(ID)((ID == (POKEMENU_FLY - POKEMENU_FIRST_FIELD_MOVE_ID)))

#define tFieldMoveId data[11]

static void PokemonMenu_FieldMove(u8 taskID)
{
    s16* data = gTasks[taskID].data;

    tFieldMoveId = sPokeMenuOptionsOrder[sPokeMenuCursorPos] - POKEMENU_FIRST_FIELD_MOVE_ID;
    if (MenuHelpers_IsLinkActive() == TRUE)
    {
        Menu_EraseWindowRect(20, 0, 29, 19);
        if (IS_SOFTBOILED_MILKDRINK(tFieldMoveId))
            PrintPartyMenuPromptText(9, 0);
        else
            PrintPartyMenuPromptText(sFieldMoveFuncs[tFieldMoveId].field_1, 0);
        gTasks[taskID].func = HandlePokemonMenuCancelInitialize;
    }
    else if (tFieldMoveId <= 7 && FlagGet(FLAG_BADGE01_GET + tFieldMoveId) != TRUE)
    {
        // can't use a field HM move without a proper badge
        Menu_EraseWindowRect(20, 0, 29, 19);
        PartyMenuEraseMsgBoxAndFrame();
        DisplayPartyMenuMessage(gOtherText_CantBeUsedBadge, 1);
        gTasks[taskID].func = HandlePokemonMenuCancel;
    }
    else
    {
        if (sFieldMoveFuncs[tFieldMoveId].func() == TRUE)
        {
            sPokeMenuCursorPos = 0;
            if (!IS_SOFTBOILED_MILKDRINK(tFieldMoveId))
            {
                gTasks[taskID].func = MainCallbackPaletteFade;
                BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            }
            else
                HandleDoPokemonMenuSwitch(taskID);
        }
        else
        {
            Menu_EraseWindowRect(20, 0, 29, 19);
            if (IS_SURF(tFieldMoveId) && TestPlayerAvatarFlags(8))
                PrintPartyMenuPromptText(8, 0);
            else
                PrintPartyMenuPromptText(sFieldMoveFuncs[tFieldMoveId].field_1, 0);
            gTasks[taskID].func = HandlePokemonMenuCancelInitialize;
        }
    }
}

static void HandlePokemonMenuCancel(u8 taskID)
{
    if (gPartyMenuMessage_IsPrinting != 1 && (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON)))
    {
        Menu_EraseWindowRect(0, 14, 29, 19);
        PokemonMenu_Cancel(taskID);
    }
}

static void MainCallbackPaletteFade(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        if (!IS_FLY(gTasks[taskID].tFieldMoveId) || ShouldDoBrailleFlyEffect())
            SetMainCallback2(CB2_ReturnToField);
        else
            SetMainCallback2(CB2_InitFlyRegionMap);
        DestroyTask(taskID);
    }
}

#undef tFieldMoveId

void FieldCallback_PrepareFadeInFromMenu(void)
{
    pal_fill_black();
    CreateTask(FieldCallback_AfterFadeInFromMenu, 8);
}

static void FieldCallback_AfterFadeInFromMenu(u8 taskID)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        gFieldEffectArguments[0] = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_SPECIES);
        gPostMenuFieldCallback();
        DestroyTask(taskID);
    }
}

static void HandlePokemonMenuCancelInitialize(u8 taskID)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(1, 17, 28, 18);
        PokemonMenu_Cancel(taskID);
    }
}

static void FieldCallback_Surf(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    FieldEffectStart(FLDEFF_USE_SURF);
}

static bool8 SetUpFieldMove_Surf(void)
{
    if (PartyHasMonWithSurf() == TRUE && IsPlayerFacingSurfableFishableWater() == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Surf;
        return TRUE;
    }
    else
        return FALSE;
}

static void HandleFieldEffectStartInitialize(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    FieldEffectStart(FLDEFF_USE_FLY);
}

static bool8 SetUpFieldMove_Fly(void)
{
    if (ShouldDoBrailleFlyEffect())
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = DoBrailleFlyEffect;
        return TRUE;
    }
    if (Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType) == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = HandleFieldEffectStartInitialize;
        return TRUE;
    }
    return FALSE;
}

static void MainCallbackLastFieldPokeMenuWait(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackPaletteFadeWait(void)
{
    gPaletteFade.bufferTransferDisabled = 1;
    SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0xFF, HandleDefaultPartyMenu, 0);
    SetMainCallback2(MainCallbackLastFieldPokeMenuWait);
}

u16 GetLastViewedMonSpecies(void)
{
    return GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_SPECIES);
}

static void FieldCallback_Dive(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    FieldEffectStart(FLDEFF_USE_DIVE);
}

static bool8 SetUpFieldMove_Dive(void)
{
    gFieldEffectArguments[1] = TrySetDiveWarp();
    if (gFieldEffectArguments[1])
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Dive;
        return TRUE;
    }
    else
        return FALSE;
}

static void FieldCallback_Waterfall(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    FieldEffectStart(FLDEFF_USE_WATERFALL);
}

static bool8 SetUpFieldMove_Waterfall(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) == TRUE
     && IsPlayerSurfingNorth() == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Waterfall;
        return TRUE;
    }
    else
        return FALSE;
}


static void CanMonLearnTMTutor(void)
{
    u8 i;
    u8 arg = gSpecialVar_ItemId - 33;
    for (i = 0; i < 6; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            HandleTextEraseWindowRect(i);
            if (
             (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) || !CanMonLearnTMHM(&gPlayerParty[i], arg)))
                DrawMonDescriptorStatus(i, 0x9A);
            else if (pokemon_has_move(&gPlayerParty[i], ItemIdToBattleMoveId(gSpecialVar_ItemId)))
                DrawMonDescriptorStatus(i, 0xA8);
            else
                DrawMonDescriptorStatus(i, 0x8C);
        }
    }
}

static void DisplayPartyPokemonDataForMoveTutorOrEvolutionItem(void)
{
    u8 i;
    for (i = 0; i < 6; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) || !GetEvolutionTargetSpecies(&gPlayerParty[i], 3, gSpecialVar_ItemId))
            {
                HandleTextEraseWindowRect(i);
                DrawMonDescriptorStatus(i, 0);
            }
        }
    }
}

static void MainCallbackPokemonUseType(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            if (gPokemonItemUseType == ITEM_USE_SINGLE_MON)
            {
                switch (CheckIfItemIsTMHMOrEvolutionStone(gSpecialVar_ItemId))
                {
                case 1:
                    CanMonLearnTMTutor();
                    break;
                case 2:
                    DisplayPartyPokemonDataForMoveTutorOrEvolutionItem();
                    break;
                }
            }
            if (gLastFieldPokeMenuOpened > 5 || !GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_SPECIES))
                gLastFieldPokeMenuOpened = 0;
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackPokemonUseTypeInitialize(void)
{
    gPaletteFade.bufferTransferDisabled = 1;
    switch (gPokemonItemUseType)
    {
    case ITEM_USE_SINGLE_MON:
        if (CheckIfItemIsTMHMOrEvolutionStone(gSpecialVar_ItemId) == 1)
            SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, HandlePartyMenuEraseMsg, 20);
        else
            SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, HandlePartyMenuEraseMsg, 3);
        break;
    case ITEM_USE_ALL_MONS:
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, HandlePokemonUseCallback, 0xFF);
        break;
    case ITEM_USE_GIVE_ITEM:
    case ITEM_USE_GIVE_MAIL:
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, HandlePartyMenuEraseMsg, 4);
        break;
    }
    SetMainCallback2(MainCallbackPokemonUseType);
}

void HandlePartyMenuEraseMsg(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskID))
        {
        case A_BUTTON:
            gLastFieldPokeMenuOpened = InitLastFieldPokeMenu(taskID);
            if (GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_IS_EGG))
                PlaySE(SE_FAILURE);
            else
            {
                PartyMenuEraseMsgBoxAndFrame();
                if (gPokemonItemUseType == ITEM_USE_SINGLE_MON)
                    gPokemonItemUseCallback(taskID, gSpecialVar_ItemId, HandleBeginNormalPaletteFadeState);
                if (gPokemonItemUseType == ITEM_USE_GIVE_ITEM)
                {
                    PlaySE(SE_SELECT);
                    PartyMenuTryGiveMonHeldItem(taskID, gSpecialVar_ItemId, HandleBeginNormalPaletteFadeInitialize);
                }
                if (gPokemonItemUseType == ITEM_USE_GIVE_MAIL)
                {
                    PlaySE(SE_SELECT);
                    PartyMenuTryGiveMonMail(taskID, HandleBeginNormalPaletteFadeCallback);
                }
            }
            break;
        case B_BUTTON:
            gLastFieldPokeMenuOpened = InitLastFieldPokeMenu(taskID);
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            if (gPokemonItemUseType == ITEM_USE_SINGLE_MON || gPokemonItemUseType == ITEM_USE_GIVE_ITEM)
                gTasks[taskID].func = MainCallbackPaletteFadeLastMoves;
            if (gPokemonItemUseType == ITEM_USE_GIVE_MAIL)
                gTasks[taskID].func = HandleBeginNormalPaletteFadeCallback;
            break;
        }
    }
}

static void HandlePokemonUseCallback(u8 taskID)
{
    if (!gPaletteFade.active)
        gPokemonItemUseCallback(taskID, gSpecialVar_ItemId, HandleBeginNormalPaletteFadeState);
}

static void HandleBeginNormalPaletteFadeState(u8 taskID)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = MainCallbackPaletteFadeLastMoves;
}

static void MainCallbackPaletteFadeLastMoves(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(IsValidContextMenuPos);
        DestroyTask(taskID);
    }
}

static void MainCallbackPaletteFadeHISTORY(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(Mailbox_ReturnToMailListAfterDeposit);
        DestroyTask(taskID);
    }
}

static void HandleBeginNormalPaletteFadeCallback(u8 taskID)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = MainCallbackPaletteFadeHISTORY;
}

static void HandleBeginNormalPaletteFadeInitialize(u8 taskID)
{
    if (gPartyMenuActionState == 2)
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskID].func = HandleEasyChatStart;
    }
    else
        HandleBeginNormalPaletteFadeState(taskID);
}

static void HandleEasyChatStart(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        u8 mail;

        gLastFieldPokeMenuOpened = InitLastFieldPokeMenu(taskID);
        mail = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_MAIL);
        DestroyTask(taskID);
        EasyChat_Start(4, gSaveBlock1.mail[mail].words, MainCallbackSpecialVar, 3);
    }
}

static void MainCallbackLastFieldPokeMenuPrepare(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastFieldPokeMenuOpened);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void MainCallbackSpecialVar(void)
{
    u16 heldItem;

    gPaletteFade.bufferTransferDisabled = 1;
    if (gSpecialVar_Result != 0)
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, DisplayGiveHeldMessageInitialize, 0xFF);
        SetMainCallback2(MainCallbackLastFieldPokeMenuPrepare);
    }
    else
    {
        heldItem = GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HELD_ITEM);
        AddBagItem(heldItem, 1);
        heldItem = 0;
        SetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_HELD_ITEM, &heldItem);
        TakeMailFromMon(&gPlayerParty[gLastFieldPokeMenuOpened]);
        CreateTask(MainCallbackPaletteFadeLastMoves, 5);
        gPaletteFade.bufferTransferDisabled = 0;
        SetMainCallback2(CB2_PartyMenuMain);
    }
}

static void DisplayGiveHeldMessageInitialize(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        DisplayGiveHeldItemMessage(gLastFieldPokeMenuOpened, gSpecialVar_ItemId, 1);
        gTasks[taskID].func = InitPartyMenuMessageIs;
    }
}

static void InitPartyMenuMessageIs(u8 taskID)
{
    if (gPartyMenuMessage_IsPrinting != 1)
        HandleBeginNormalPaletteFadeState(taskID);
}

void HandleStateTaskID(u8 taskID)
{
    HandleBeginNormalPaletteFadeState(taskID);
}

static void MainCallbackLastViewedMonIndexFinish(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_PartyMenuMain);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void MainCallbackPaletteFadeInitialize(void)
{
    gPaletteFade.bufferTransferDisabled = 1;
    if (GetMoveIndex() != 4)
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, TaughtMove, 0xFF);
    else
        SetPartyMenuSettings(PARTY_MENU_TYPE_STANDARD, 0, Task_HandleTMMoveLearnResult, 0xFF);
    SetMainCallback2(MainCallbackLastViewedMonIndexFinish);
}

