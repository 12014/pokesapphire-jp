#include "global.h"
#include "mori_debug_menu.h"
#include "data.h"
#include "daycare.h"
#include "move_relearner.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "pokeblock.h"
#include "sound.h"
#include "start_menu.h"
#include "string_util.h"
#include "constants/songs.h"

COMMON_DATA u8 sLinkHeldButtonsText[0x20] = {0};

const u8 sLinkHeldButtonLabels[][3] ALIGNED(4) =
{
	_("　A"),
	_("　B"),
	_("SL"),
	_("ST"),
	_("RK"),
	_("LK"),
	_("UK"),
	_("DK"),
	_("RT"),
	_("LT"),
};

const u8 sMoriDebugTextNoData[] = _("ND");

const u8 sMoriDebugTextChildOf[] = _("の　こどもは\n");
const u8 sMoriDebugTextSpace[] = _("　");
const u8 sMoriDebugTestLongName[] = _("ながいなまえぽけもん"); // "long name pokemon" (used as test name)
const u8 gText_MoriDebugSearchChild[] = _("こをサーチ　");
const u8 gText_MoriDebugEgg[] = _("タマゴ　　　");
const u8 gText_MoriDebugMaleEgg[] = _("オスタマゴ　");
const u8 gText_MoriDebug1000Steps[] = _("1000ぽ　");
const u8 gText_MoriDebug10000Steps[] = _("10000ぽ　");
const u8 gText_MoriDebugMoveTutor[] = _("おしえマニア　");
const u8 gText_MoriDebugBreedEgg[] = _("タマゴうまれ");
const u8 gText_MoriDebugLongName[] = _("ロングネーム");
const u8 gText_MoriDebugDeletePokeblocks[] = _("ポロックけす");

const struct MenuAction gMoriDebugMenuActions[] =
{
    {gText_MoriDebugSearchChild, {.u8_void = (u8 (*) (void))MoriDebugMenu_SearchChild}}, // SearchChild takes three arguments, but this menu calls it without arguments.
    {gText_MoriDebugEgg, {.u8_void = MoriDebugMenu_Egg}},
    {gText_MoriDebugMaleEgg, {.u8_void = MoriDebugMenu_MaleEgg}},
    {gText_MoriDebug1000Steps, {.u8_void = MoriDebugMenu_1000Steps}},
    {gText_MoriDebug10000Steps, {.u8_void = MoriDebugMenu_10000Steps}},
    {gText_MoriDebugMoveTutor, {.u8_void = MoriDebugMenu_MoveRelearner}},
    {gText_MoriDebugBreedEgg, {.u8_void = MoriDebugMenu_PreparePartyEggsToHatch}},
    {gText_MoriDebugLongName, {.u8_void = MoriDebugMenu_LongName}},
    {gText_MoriDebugDeletePokeblocks, {.u8_void = MoriDebugMenu_ClearPokeblocks}},
};

void MoriDebugMenu_BuildLinkPartnerKeysText(void)
{
    int i;
    int localLinkPlayerId = SIO_MULTI_CNT->id;
    sLinkHeldButtonsText[0] = EOS;
    StringAppend(sLinkHeldButtonsText, sMoriDebugTextNoData);
    for (i = 0; i < 10; i++)
        if ((gLinkPartnersHeldKeys[localLinkPlayerId ^ 1] >> i) & 1)
            StringAppend(sLinkHeldButtonsText, sLinkHeldButtonLabels[i]);
}

void Task_MoriDebugMenu_LinkFailed(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == TRUE && IsLinkPlayerDataExchangeComplete() == TRUE)
    {
        PlaySE(SE_BOO);
        StartSendingKeysToLink();
        DestroyTask(taskId);
    }
}

void Task_MoriDebugMenu_LinkSucceeded(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == TRUE && IsLinkPlayerDataExchangeComplete() == TRUE)
    {
        PlaySE(SE_PIN);
        StartSendingKeysToLink();
        DestroyTask(taskId);
    }
}

void Task_MoriDebugMenu_LinkCheckPlayers(u8 taskId)
{
    if ((s8)GetSavedPlayerCount() == (s8)GetLinkPlayerCount_2())
    {
        CheckShouldAdvanceLinkState();
        gTasks[taskId].func = Task_MoriDebugMenu_LinkSucceeded;
    }
}

void Task_MoriDebugMenu_LinkSelectWait(u8 taskId)
{
    if (IsLinkMaster() == TRUE)
        gTasks[taskId].func = Task_MoriDebugMenu_LinkCheckPlayers;
    else
        gTasks[taskId].func = Task_MoriDebugMenu_LinkFailed;
}

bool8 MoriDebugMenu_WaitForSearchChildDismissal(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    else
        return FALSE;
}

u8 MoriDebugMenu_SearchChild(u8 unused1, u8 unused2, u8 *monDataBuffer)
{
    u8 text[52];
    u16 parentSpecies;
    u16 eggSpecies;

    parentSpecies = GetMonData3(gPlayerParty, MON_DATA_SPECIES, monDataBuffer);
    eggSpecies = GetEggSpecies(parentSpecies);
    StringCopy(text, gSpeciesNames[parentSpecies]);
    StringAppend(text, sMoriDebugTextChildOf);
    StringAppend(text, gSpeciesNames[eggSpecies]);
    StringAppend(text, sMoriDebugTextSpace);
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 14, 30, 19);
    Menu_PrintText(text, 1, 15);
    gMenuCallback = MoriDebugMenu_WaitForSearchChildDismissal;
    return FALSE;
}

u8 MoriDebugMenu_Egg(void)
{
    if (CountPokemonInDaycare(&gSaveBlock1.daycare) == DAYCARE_MON_COUNT && GetDaycareCompatibilityScoreFromSave() )
        TriggerPendingDaycareEgg();
    CloseMenu();

    return TRUE;
}

u8 MoriDebugMenu_MaleEgg(void)
{
    if (CountPokemonInDaycare(&gSaveBlock1.daycare) == DAYCARE_MON_COUNT && GetDaycareCompatibilityScoreFromSave() )
        TriggerPendingDaycareMaleEgg();
    CloseMenu();

    return TRUE;
}

u8 MoriDebugMenu_1000Steps(void)
{
    Debug_AddDaycareSteps(1000);
    CloseMenu();
    return TRUE;
}

u8 MoriDebugMenu_10000Steps(void)
{
    Debug_AddDaycareSteps(10000);
    CloseMenu();
    return TRUE;
}

u8 MoriDebugMenu_MoveRelearner(void)
{
    TeachMoveRelearnerMove();
    CloseMenu();
    return TRUE;
}

u8 MoriDebugMenu_PreparePartyEggsToHatch(void)
{
    u8 loopCounter;

    for (loopCounter = 0; loopCounter < PARTY_SIZE; loopCounter++)
    {
        // UB: Without UBFIX, the two-argument GetMonData2 aliases the three-argument GetMonData3.
        if ( GetMonData(&gPlayerParty[loopCounter], MON_DATA_IS_EGG) )
        {
            u8 friendship = 0;
            SetMonData(&gPlayerParty[loopCounter], MON_DATA_FRIENDSHIP, &friendship);
        }
    }
    gSaveBlock1.daycare.misc.progress.stepCounter = -3;
    CloseMenu();
    return TRUE;
}

u8 MoriDebugMenu_LongName(void)
{
    SetMonData(gPlayerParty, MON_DATA_NICKNAME, sMoriDebugTestLongName);
    CloseMenu();
    return TRUE;
}

u8 MoriDebugMenu_ClearPokeblocks(void)
{
    s32 loopCounter;

    for (loopCounter = 0; loopCounter < POKEBLOCKS_COUNT; loopCounter++)
        TryClearPokeblock(loopCounter);

    CloseMenu();
    return TRUE;
}

bool8 MoriDebugMenuProcessInput(void)
{
    s8 choice = Menu_ProcessInput();

    switch (choice)
    {
    default:
        gMenuCallback = gMoriDebugMenuActions[choice].func.u8_void;
        return FALSE;
    case MENU_NOTHING_CHOSEN:
        return FALSE;
    case MENU_B_PRESSED:
        CloseMenu();
        return TRUE;
    }
}

s8 InitMoriDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 9, 19);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(gMoriDebugMenuActions), gMoriDebugMenuActions);
    InitMenu(1, 1, ARRAY_COUNT(gMoriDebugMenuActions), 0);
    gMenuCallback = MoriDebugMenuProcessInput;
    return FALSE;
}
