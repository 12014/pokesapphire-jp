#include "global.h"
#include "party_menu.h"
#include "battle.h"
#include "item_menu.h"
#include "item_use.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "battle_anim_internal.h"
#include "constants/songs.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "ewram.h"

EWRAM_DATA u8 gBattlePartyCurrentOrder[3] = {};
EWRAM_DATA u8 sBattlePartyMenuAction = 0;

extern u8 CreateInvisibleSpriteWithCallbackInitialize(u8, u8);
extern void PartyMenuPrintMonsLevelOrStatus(void);
extern void CB2_SetUpReshowBattleScreenAfterMenu(void);
extern void MainCallbackPopupMenuSelection(void);
extern u8 *GetMultiplayerIdInitialize();
extern void SetMonPreventsSwitchingString(void);
extern void ReshowBattleScreenDummy();
extern u8 IsLinkPlayers(void);

extern u8 gPlayerPartyCount;
extern u8 gBattlersCount;
extern u16 gBattlerPartyIndexes[];
extern u8 gBattlerInMenuId;
extern u8 gPartyMenuActionState;
extern u8 gSelectedMonPartyId;
extern u8 gPartyMenuMessage_IsPrinting;
extern u8 gLastViewedMonIndex;
extern void (*gPokemonItemUseCallback)();  //don't know types yet
extern struct PokemonStorage gPokemonStorage;
extern void ReshowBattleScreenDummy();

void HandleStatePokemonStorage(u8, u8);
u8 pokemon_order_func(u8);

static void IsLinkDoubleBattleUpdate(u8[3], u8);
static void IsLinkDoubleBattleInitialize(u8[3], u8, u32);
static void InitPlayerParty(void);
static void Task_FadeOutBattlePartyMenu(u8);
static void Task_ReturnToBattleAfterPartyMenu(u8);
static void Task_CloseBattlePartyMenuAfterAction(u8);
static void Task_CloseBattlePartyMenu(u8);
static void CB2_InitBattlePartyMenu(void);
static void Task_HandlePopupMenuInput(u8);
static void Task_BattlePartyMenuSummary(u8 taskId);
static void Task_BattlePartyMenuShift(u8 taskId);
static void Task_BattlePartyMenuCancel(u8 taskId);

static const struct MenuAction2 sBattlePartyMenuActions[] =
{
    {OtherText_Summary,             Task_BattlePartyMenuSummary},
    {gOtherText_CancelNoTerminator, Task_BattlePartyMenuCancel},
    {OtherText_Shift,               Task_BattlePartyMenuShift},
    {OtherText_SendOut,             Task_BattlePartyMenuShift},
};
static const u8 sBattlePartyMenuState001[] = {2, 0, 1};  //SHIFT, SUMMARY, CANCEL
static const u8 sBattlePartyMenuState002[] = {3, 0, 1};  //SEND OUT, SUMMARY, CANCEL
static const u8 sBattlePartyMenuState003[] = {0, 1};     //SUMMARY, CANCEL
static const struct PartyPopupMenu sBattlePartyPopupMenus[] =
{
    {ARRAY_COUNT(sBattlePartyMenuState001), 9, sBattlePartyMenuState001},
    {ARRAY_COUNT(sBattlePartyMenuState002), 9, sBattlePartyMenuState002},
    {ARRAY_COUNT(sBattlePartyMenuState003), 9, sBattlePartyMenuState003},
};

void BattlePartyMenu_LoadPokemonStorage(struct PokemonStorage *dest)
{
    *dest = gPokemonStorage;
}

void BattlePartyMenu_SavePokemonStorage(struct PokemonStorage *src)
{
    gPokemonStorage = *src;
}

void HandleBattlePartyCurrentOrder(void)
{
    IsLinkDoubleBattleUpdate(gBattlePartyCurrentOrder, IsLinkPlayers());
}

void HandleBattleStruct(u8 arg1, u8 arg2)
{
    IsLinkDoubleBattleInitialize(gBattleStruct->unk1606C[arg1], arg2, arg1);
}

static void IsLinkDoubleBattleUpdate(u8 arg[3], u8 player_number)
{
    int i;
    u32 pos;
    u8 temp[6];
    if (IsLinkDoubleBattle() == TRUE)
    {
        if (player_number)
        {
            *arg = 0x30;
            arg[1] = 0x45;
            arg[2] = 0x12;
        }
        else
        {
            *arg = 0x03;
            arg[1] = 0x12;
            arg[2] = 0x45;
        }
    }
    else
    {
        if (!IsDoubleBattle())
        {
            pos = 1;
            *temp = gBattlerPartyIndexes[GetBattlerAtPosition(0)];
            for (i = 0; i <= 5; i++)
                if (i != *temp)
                    temp[pos++] = i;
        }
        else
        {
            pos = 2;
            *temp = gBattlerPartyIndexes[GetBattlerAtPosition(0)];
            temp[1] = gBattlerPartyIndexes[GetBattlerAtPosition(2)];
            for (i = 0; i <= 5; i++)
                if ((i != *temp) && (i != temp[1]))
                    temp[pos++] = i;
        }
        for (i = 0; i <= 2; i++)
            arg[i] = (temp[i << 1] << 4) | temp[(i << 1) + 1];
    }
}

static void IsLinkDoubleBattleInitialize(u8 arg[3], u8 player_number, u32 arg3)
{
    int i, j;
    u8 temp[6];
    if (!GetBattlerSide(arg3))
    {
        i = GetBattlerAtPosition(0);
        j = GetBattlerAtPosition(2);
    }
    else
    {
        i = GetBattlerAtPosition(1);
        j = GetBattlerAtPosition(3);
    }
    if (IsLinkDoubleBattle() == TRUE)
    {
        if (player_number)
        {
            *arg = 0x30;
            arg[1] = 0x45;
            arg[2] = 0x12;
        }
        else
        {
            *arg = 0x03;
            arg[1] = 0x12;
            arg[2] = 0x45;
        }
    }
    else
    {
        if (!IsDoubleBattle())
        {
            int pos = 1;
            *temp = gBattlerPartyIndexes[i];
            for (i = 0; i <= 5; i++)
                if (i != *temp)
                    temp[pos++] = i;
        }
        else
        {
            int pos = 2;
            *temp = gBattlerPartyIndexes[i];
            temp[1] = gBattlerPartyIndexes[j];
            for (i = 0; i <= 5; i++)
                if ((i != *temp) && (i != temp[1]))
                    temp[pos++] = i;
        }
        for (i = 0; i <= 2; i++)
            arg[i] = (temp[i << 1] << 4) | temp[(i << 1) + 1];
    }
}

void IsLinkDoubleBattleFinish(u8 a, u8 b, u8 c)
{
    s32 i;
    s32 j;
    u8 temp[6];
    u8 r3;
    u8 r7 = 0;

    if (IsLinkDoubleBattle())
    {
        u8 *arr = gBattleStruct->unk1606C[a];

        for (i = 0, j = 0; i < 3; i++)
        {
            temp[j++] = arr[i] >> 4;
            temp[j++] = arr[i] & 0xF;
        }
        r3 = temp[c];
        for (i = 0; i < 6; i++)
        {
            if (temp[i] == b)
            {
                r7 = temp[i];
                temp[i] = r3;
                break;
            }
        }
        if (i != 6)
        {
            temp[c] = r7;

            arr[0] = (temp[0] << 4) | temp[1];
            arr[1] = (temp[2] << 4) | temp[3];
            arr[2] = (temp[4] << 4) | temp[5];
        }
    }
}

u8 InitBattlePartyCurrentOrder(u8 monIndex)
{
    u8 retVal;
    u8 val = monIndex & 1;

    monIndex /= 2;
    if (val)
        retVal = gBattlePartyCurrentOrder[monIndex] & 0xF;
    else
        retVal = gBattlePartyCurrentOrder[monIndex] >> 4;
    return retVal;
}

void InitBattlePartyCurrentOrderInitialize(u8 a, u8 b)
{
    u8 val = a & 1;

    a /= 2;
    if (val)
        gBattlePartyCurrentOrder[a] = (gBattlePartyCurrentOrder[a] & 0xF0) | b;
    else
        gBattlePartyCurrentOrder[a] = (gBattlePartyCurrentOrder[a] & 0xF) | (b << 4);
}

void HandleStatePokemonStorage(u8 a, u8 b)
{
    u8 r4 = InitBattlePartyCurrentOrder(a);
    u8 r1 = InitBattlePartyCurrentOrder(b);

    InitBattlePartyCurrentOrderInitialize(a, r1);
    InitBattlePartyCurrentOrderInitialize(b, r4);
}

u8 pokemon_order_func(u8 a)
{
    u8 i;
    u8 r2;

    for (i = 0, r2 = 0; i < 3; i++)
    {
        if ((gBattlePartyCurrentOrder[i] >> 4) == a)
            return r2;
        r2++;
        if ((gBattlePartyCurrentOrder[i] & 0xF) == a)
            return r2;
        r2++;
    }
    return 0;
}

void pokemon_change_order(void)
{
    u8 i;

    memcpy(ePartyMenu2.unk0, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < 6; i++)
    {
        u8 n = pokemon_order_func(i);

        memcpy(&gPlayerParty[n], &ePartyMenu2.unk0[i], sizeof(struct Pokemon));
    }
}

static void InitPlayerParty(void)
{
    struct Pokemon temp[6];
    u8 i;

    memcpy(temp, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < 6; i++)
    {
        u8 n = InitBattlePartyCurrentOrder(i);

        memcpy(&gPlayerParty[n], &temp[i], sizeof(struct Pokemon));
    }
}

void BattlePartyMenu_SelectFirstHealthyMon(void)
{
    u8 i;
    u8 r4;

    for (i = 1; i < 6; i++)
    {
        u8 n = InitBattlePartyCurrentOrder(i);

        if (GetMonData(&gPlayerParty[n], MON_DATA_SPECIES) != 0
         && GetMonData(&gPlayerParty[n], MON_DATA_HP) != 0)
        {
            r4 = InitBattlePartyCurrentOrder(0);
            HandleStatePokemonStorage(0, i);
            SwapPokemon(&gPlayerParty[r4], &gPlayerParty[n]);
            break;
        }
    }
}

void HandleReshowBattleScreenDummy(u8 a)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    sBattlePartyMenuAction = a;
    ReshowBattleScreenDummy();
    pokemon_change_order();
    OpenPartyMenu(PARTY_MENU_TYPE_BATTLE, 0xFF);
}

void HandleStateStateCallback(void)
{
    HandleReshowBattleScreenDummy(3);
}

bool8 SetUpBattlePartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    //switch (ePartyMenu2.unk264[0])
    {
    case 0:
        //TODO: try to get rid of this duplicate code
        if (IsLinkDoubleBattle() == TRUE)
        {
            if (ePartyMenu2.pmMonIndex != 6)
            {
                TryCreatePartyMenuMonIcon(ePartyMenu2.menuHandlerTaskId,
                    ePartyMenu2.pmMonIndex, &gPlayerParty[ePartyMenu2.pmMonIndex]);
                ePartyMenu2.pmMonIndex++;
            }
            else
            {
                ePartyMenu2.pmMonIndex = 0;
                ePartyMenu2.pmSetupState++;
            }
        }
        else
        {
            if (ePartyMenu2.pmMonIndex < 6)
            {
                TryCreatePartyMenuMonIcon(ePartyMenu2.menuHandlerTaskId,
                    ePartyMenu2.pmMonIndex, &gPlayerParty[ePartyMenu2.pmMonIndex]);
                ePartyMenu2.pmMonIndex++;
            }
            else
            {
                ePartyMenu2.pmMonIndex = 0;
                ePartyMenu2.pmSetupState++;
            }
        }
        break;
    case 1:
        LoadHeldItemIconGraphics();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        CreateHeldItemIconsForParty(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        if (CreateInvisibleSpriteWithCallbackInitialize(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) == 1)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        else
            ePartyMenu2.pmMonIndex++;
        break;
    case 4:
        PartyMenuPrintMonsLevelOrStatus();
        ePartyMenu2.pmSetupState++;
        break;
    case 5:
        PrintPartyMenuMonNicknames();
        ePartyMenu2.pmSetupState++;
        break;
    case 6:
        PartyMenuTryPrintMonsHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        PartyMenuPrintMonsMaxHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 8:
        PartyMenuDrawHPBars();
        ePartyMenu2.pmSetupState++;
        break;
    case 9:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == 1)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        else
            ePartyMenu2.pmMonIndex++;
        break;
    case 10:
        if (sBattlePartyMenuAction == 3)
        {
            if (GetItemEffectType(gSpecialVar_ItemId) == 10)
                ePartyMenu2.promptTextId = 0xFF;
            else
                ePartyMenu2.promptTextId = 3;
        }
        return TRUE;
    }
    return FALSE;
}

static void ShowPartyPopupMenuInitialize(u8 a, u8 b)
{
    if (!GetMonData(&gPlayerParty[b], MON_DATA_IS_EGG))
    {
        if (sBattlePartyMenuAction == 1)
        {
            gTasks[ePartyMenu2.menuHandlerTaskId].data[4] = 1;
            gTasks[ePartyMenu2.menuHandlerTaskId].data[5] = 1;
        }
        else
        {
            gTasks[ePartyMenu2.menuHandlerTaskId].data[4] = 0;
            gTasks[ePartyMenu2.menuHandlerTaskId].data[5] = 0;
        }
    }
    else
    {
        gTasks[ePartyMenu2.menuHandlerTaskId].data[4] = 2;
        gTasks[ePartyMenu2.menuHandlerTaskId].data[5] = 2;
    }

    ShowPartyPopupMenu(gTasks[a].data[4], sBattlePartyPopupMenus, sBattlePartyMenuActions, 0);
}

void HandleBattlePartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sBattlePartyMenuAction == 3 && GetItemEffectType(gSpecialVar_ItemId) == 10)
        {
            gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_CloseBattlePartyMenuAfterAction);
            return;
        }

        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            if (sBattlePartyMenuAction == 3)
            {
                if (GetMonData(&gPlayerParty[InitLastFieldPokeMenu(taskId)], MON_DATA_IS_EGG))
                    PlaySE(SE_FAILURE);
                else
                {
                    PartyMenuEraseMsgBoxAndFrame();
                    gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_CloseBattlePartyMenuAfterAction);
                }
            }
            else
            {
                PlaySE(SE_SELECT);
                GetMonNickname(&gPlayerParty[InitLastFieldPokeMenu(taskId)], gStringVar1);
                ShowPartyPopupMenuInitialize(taskId, InitLastFieldPokeMenu(taskId));
                SetTaskFuncWithFollowupFunc(taskId, Task_HandlePopupMenuInput, HandleBattlePartyMenu);
            }
            break;
        case B_BUTTON:
            if (sBattlePartyMenuAction == 1)
                PlaySE(SE_FAILURE);
            else
            {
                PlaySE(SE_SELECT);
                if (sBattlePartyMenuAction == 3)
                {
                    gPartyMenuActionState = 0;
                    gTasks[taskId].func = Task_CloseBattlePartyMenuAfterAction;
                }
                else
                {
                    gPartyMenuActionState = 0;
                    gTasks[taskId].func = Task_FadeOutBattlePartyMenu;
                }
            }
            break;
        }
    }
}

static void Task_FadeOutBattlePartyMenu(u8 taskId)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = Task_ReturnToBattleAfterPartyMenu;
}

static void Task_ReturnToBattleAfterPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        InitPlayerParty();
        DestroyTask(taskId);
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
    }
}

static void Task_CloseBattlePartyMenuAfterAction(u8 taskId)
{
    if (gPartyMenuActionState != 0)
        Task_FadeOutBattlePartyMenu(taskId);
    else
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskId].func = Task_CloseBattlePartyMenu;
    }
}

static void Task_CloseBattlePartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        InitPlayerParty();
        DestroyTask(taskId);
        MainCallbackPopupMenuSelection();
    }
}

static void CB2_ReturnToBattlePartyMenuAfterSummary(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_BATTLE, 0xFF, HandleBattlePartyMenu, 5);
    SetMainCallback2(CB2_InitBattlePartyMenu);
}

static void CB2_InitBattlePartyMenu(void)
{
    do
    {
        if (InitPartyMenu() == TRUE)
        {
            InitMenuIndex(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            ShowPartyPopupMenuInitialize(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            SetTaskFuncWithFollowupFunc(
                ePartyMenu2.menuHandlerTaskId, Task_HandlePopupMenuInput, HandleBattlePartyMenu);
            SetMainCallback2(CB2_PartyMenuMain);
            return;
        }
    } while (MenuHelpers_IsLinkActive() != 1);
}

static void Task_HandlePopupMenuInput(u8 taskId)
{
    TaskFunc func;

    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(-1);
            return;
        }
        if (JOY_REPT(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(1);
            return;
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            func = PartyMenuGetPopupMenuFunc(gTasks[taskId].data[4],
                               sBattlePartyPopupMenus,
                               sBattlePartyMenuActions,
                               Menu_GetCursorPos());
            func(taskId);
            return;
        }
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Task_BattlePartyMenuCancel(taskId);
            return;
        }
    }
}

static void Task_CancelBattlePartyMenuAfterMessage(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
        Task_BattlePartyMenuCancel(taskId);
}

static void Task_ShowSummaryScreen(u8 taskId)
{
    u8 partySelection = InitLastFieldPokeMenu(taskId);

    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, partySelection, gPlayerPartyCount - 1, CB2_ReturnToBattlePartyMenuAfterSummary, PSS_MODE_NO_MOVE_ORDER_EDIT);
    }
}

static void Task_BattlePartyMenuSummary(u8 taskId)
{
    InitLastFieldPokeMenu(taskId);  //an unused variable was probably set with this.
    gTasks[taskId].func = Task_ShowSummaryScreen;
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
}

static void Task_BattlePartyMenuShift(u8 taskId)
{
    u8 partySelection;
    u8 i;
    u8 r4;

    ClosePartyPopupMenu(gTasks[taskId].data[4], sBattlePartyPopupMenus);
    partySelection = InitLastFieldPokeMenu(taskId);
    if (IsLinkDoubleBattle() == TRUE && (partySelection == 1 || partySelection == 4 || partySelection == 5))
    {
        PartyMenuEraseMsgBoxAndFrame();
        StringCopy(gStringVar1, GetMultiplayerIdInitialize());
        StringExpandPlaceholders(gStringVar4, gOtherText_CantSwitchPokeWithYours);
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    if (GetMonData(&gPlayerParty[partySelection], MON_DATA_HP) == 0)
    {
        PartyMenuEraseMsgBoxAndFrame();
        GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gOtherText_NoEnergyLeft);
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    for (i = 0; i < gBattlersCount; i++)
    {
        if (GetBattlerSide(i) == 0
         && InitBattlePartyCurrentOrder(partySelection) == gBattlerPartyIndexes[i])
        {
            PartyMenuEraseMsgBoxAndFrame();
            GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
            StringExpandPlaceholders(gStringVar4, gOtherText_AlreadyBattle);
            DisplayPartyMenuMessage(gStringVar4, 0);
            gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
            return;
        }
    }
    if (GetMonData(&gPlayerParty[partySelection], MON_DATA_IS_EGG))
    {
        PartyMenuEraseMsgBoxAndFrame();
        StringExpandPlaceholders(gStringVar4, gOtherText_EGGCantBattle);
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    if (InitBattlePartyCurrentOrder(partySelection) == gBattleStruct->prevSelectedPartySlot)
    {
        PartyMenuEraseMsgBoxAndFrame();
        GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gOtherText_AlreadySelected);
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    if (sBattlePartyMenuAction == 4)
    {
        PartyMenuEraseMsgBoxAndFrame();
        SetMonPreventsSwitchingString();
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    if (sBattlePartyMenuAction == 2)
    {
        u8 r0;
        u8 r4 = gBattlerInMenuId;

        PartyMenuEraseMsgBoxAndFrame();
        r0 = pokemon_order_func(gBattlerPartyIndexes[r4]);
        GetMonNickname(&gPlayerParty[r0], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gOtherText_CantBeSwitched);
        DisplayPartyMenuMessage(gStringVar4, 0);
        gTasks[taskId].func = Task_CancelBattlePartyMenuAfterMessage;
        return;
    }
    gSelectedMonPartyId = InitBattlePartyCurrentOrder(partySelection);
    gPartyMenuActionState = 1;
    r4 = pokemon_order_func(gBattlerPartyIndexes[gBattlerInMenuId]);
    HandleStatePokemonStorage(r4, partySelection);
    SwapPokemon(&gPlayerParty[r4], &gPlayerParty[partySelection]);
    gTasks[taskId].func = Task_FadeOutBattlePartyMenu;
}

static void Task_BattlePartyMenuCancel(u8 taskId)
{
    ClosePartyPopupMenu(gTasks[taskId].data[4], sBattlePartyPopupMenus);
    gTasks[taskId].data[4] = gTasks[taskId].data[5];
    PrintPartyMenuPromptText(0, 0);
    SwitchTaskToFollowupFunc(taskId);
}
