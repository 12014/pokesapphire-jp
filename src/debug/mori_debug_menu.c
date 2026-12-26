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

#define SIO_MULTI_CNT ((struct SioMultiCnt *)REG_ADDR_SIOCNT)

extern u8 (*gMenuCallback)(void);

u8 sLinkHeldButtonsText[0x20];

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
const u8 Text_39B262[] = _("こをサーチ　");
const u8 Text_39B271[] = _("タマゴ　　　");
const u8 Text_39B275[] = _("オスタマゴ　");
const u8 Text_39B280[] = _("1000ぽ　");
const u8 Text_39B28B[] = _("10000ぽ　");
const u8 Text_39B297[] = _("おしえマニア　");
const u8 Text_39B2A2[] = _("タマゴうまれ");
const u8 Text_39B2AF[] = _("ロングネーム");
const u8 Text_39B2B9[] = _("ポロックけす");

const struct MenuAction gMoriDebugMenuActions[] =
{
    {Text_39B262, (u8 (*) (void))MoriDebugMenu_SearchChild},
    {Text_39B271, MoriDebugMenu_Egg},
    {Text_39B275, MoriDebugMenu_MaleEgg},
    {Text_39B280, MoriDebugMenu_1000Steps},
    {Text_39B28B, MoriDebugMenu_10000Steps},
    {Text_39B297, MoriDebugMenu_MoveTutor},
    {Text_39B2A2, MoriDebugMenu_BreedEgg},
    {Text_39B2AF, MoriDebugMenu_LongName},
    {Text_39B2B9, MoriDebugMenu_PokeblockCase},
};

void MoriDebugMenu_BuildHeldButtons(void)
{
    int i;
    int id = SIO_MULTI_CNT->id;
    sLinkHeldButtonsText[0] = EOS;
    StringAppend(sLinkHeldButtonsText, sMoriDebugTextNoData);
    for (i = 0; i < 10; i++)
        if ((sPlayerKeyInterceptData[id ^ 1] >> i) & 1)
            StringAppend(sLinkHeldButtonsText, sLinkHeldButtonLabels[i]);
}

void Task_MoriDebugMenu_LinkFailed(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == TRUE && IsLinkPlayerDataExchangeComplete() == TRUE)
    {
        PlaySE(SE_BOO);
        Link_SetCancelCallback();
        DestroyTask(taskId);
    }
}

void Task_MoriDebugMenu_LinkSucceeded(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == TRUE && IsLinkPlayerDataExchangeComplete() == TRUE)
    {
        PlaySE(SE_PIN);
        Link_SetCancelCallback();
        DestroyTask(taskId);
    }
}

void Task_MoriDebugMenu_LinkCheckPlayers(u8 taskId)
{
    if ((s8)Link_GetSavedPlayerCount() == (s8)GetLinkPlayerCount_2())
    {
        Link_AdvanceStateIfMaster();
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

bool8 MoriDebugMenu_WaitButtonPress(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    else
        return FALSE;
}

u8 MoriDebugMenu_SearchChild(u8 a1, u8 a2, u8 *ptr)
{
    u8 localPtr[52];
    u16 monData;
    u16 eggSpecies;

    monData = GetMonData(gPlayerParty, MON_DATA_SPECIES, ptr);
    eggSpecies = GetEggSpecies(monData);
    StringCopy(localPtr, gSpeciesNames[monData]);
    StringAppend(localPtr, sMoriDebugTextChildOf);
    StringAppend(localPtr, gSpeciesNames[eggSpecies]);
    StringAppend(localPtr, sMoriDebugTextSpace);
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 14, 30, 19);
    Menu_PrintText(localPtr, 1, 15);
    gMenuCallback = MoriDebugMenu_WaitButtonPress;
    return 0;
}

u8 MoriDebugMenu_Egg(void)
{
    if (CountPokemonInDaycare(&gSaveBlock1.daycare) == 2 && GetDaycareCompatibilityScoreFromSave() )
        TriggerPendingDaycareEgg();
    CloseMenu();

    return 1;
}

u8 MoriDebugMenu_MaleEgg(void)
{
    if (CountPokemonInDaycare(&gSaveBlock1.daycare) == 2 && GetDaycareCompatibilityScoreFromSave() )
        TriggerPendingDaycareMaleEgg();
    CloseMenu();

    return 1;
}

u8 MoriDebugMenu_1000Steps(void)
{
    Debug_AddDaycareSteps(1000);
    CloseMenu();
    return 1;
}

u8 MoriDebugMenu_10000Steps(void)
{
    Debug_AddDaycareSteps(10000);
    CloseMenu();
    return 1;
}

u8 MoriDebugMenu_MoveTutor(void)
{
    DisplayMoveTutorMenu();
    CloseMenu();
    return 1;
}

u8 MoriDebugMenu_BreedEgg(void)
{
    u8 loopCounter;

    for (loopCounter = 0; loopCounter <= 5; loopCounter++)
    {
        //UB: Too few arguments for function 'GetMonData'
        if ( GetMonData(&gPlayerParty[loopCounter], MON_DATA_IS_EGG) )
        {
            u8 friendship = 0;
            SetMonData(&gPlayerParty[loopCounter], MON_DATA_FRIENDSHIP, &friendship);
        }
    }
    gSaveBlock1.daycare.misc.countersEtc.eggCycleStepsRemaining = -3;
    CloseMenu();
    return 1;
}

u8 MoriDebugMenu_LongName(void)
{
    SetMonData(gPlayerParty, MON_DATA_NICKNAME, sMoriDebugTestLongName);
    CloseMenu();
    return 1;
}

u8 MoriDebugMenu_PokeblockCase(void)
{
    s32 loopCounter;

    for (loopCounter = 0; loopCounter <= 39; loopCounter++)
        PokeblockClearIfExists(loopCounter);

    CloseMenu();
    return 1;
}

bool8 MoriDebugMenuProcessInput(void)
{
    s8 choice = Menu_ProcessInput();

    switch (choice)
    {
    default:
        gMenuCallback = gMoriDebugMenuActions[choice].func;
        return FALSE;
    case -2:
        return FALSE;
    case -1:
        CloseMenu();
        return TRUE;
    }
}

s8 InitMoriDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 9, 19);
    Menu_PrintItems(2, 1, 9, gMoriDebugMenuActions);
    ((void (*)(u8, u8, u8, u8))InitMenu)(1, 1, 9, 0);
    gMenuCallback = MoriDebugMenuProcessInput;
    return 0;
}
