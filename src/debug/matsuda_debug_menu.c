#include "global.h"
#include "matsuda_debug_menu.h"
#include "battle.h"
#include "contest.h"
#include "contest_link.h"
#include "contest_util.h"
#include "data.h"
#include "ewram.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "text.h"

extern u8 gContestArtistDebugActive;
extern u8 gContestMonPartyIndex;
extern u16 gSpecialVar_ContestCategory;
extern u16 gSpecialVar_ContestRank;

extern u8 (*gMenuCallback)(void);

static bool8 IsMatsudaDebugMenuActions(void);
static void HandleCalculateFinalScores(u8 taskId);
static void HandleContestCreatePlayerMon(u8);
static void SetTaskFuncWithFollowupInitialize(u8);
static void SetTaskFuncWithFollowupUpdate(u8);
static void Task_LinkContest_CalculateRound1Em(u8);
static void SetTaskFuncWithFollowupFinish(u8);
static void CloseMenuUpdate(u8);
static void SetNewId(u8 taskId);
static void OpenLinkInitialize(u8 taskId);
static void IsLinkMasterInitialize(u8);
static void HandleLinkAdvanceStateIf(u8);
static void Task_LinkContest_InitFlags(u8);
static void MainCallbackMatsudaDebugMenuContest(void);
static void HandleTextInitWindowAndInput(u8);
static void HandleCalculateContestantRoundPoints(u8, u8);
static void MainCallbackSharedMem(struct Sprite *, s8);

// unused
const u8 gText_Unused83C9150[] = _("テストです");
const u8 gMatsudaDebugMenu_ActionContestText[] = _("コンテスト");
const u8 gMatsudaDebugMenu_ActionContestResultsText[] = _("コンテストけっか");
// unused
const u8 gMatsudaDebugMenu_ActionChangeParameterText[] = _("パラメータへんこう");
// unused
const u8 gMatsudaDebugMenu_ActionChangeMoveText[] = _("わざ　へんこう"); // "Change move"
const u8 gMatsudaDebugMenu_ActionContestCommText[] = _("コンテストつうしん");
const u8 gMatsudaDebugMenu_ActionCommTestText[] = _("つうしん　しょきか");
const u8 gMatsudaDebugMenu_ActionSetHighScoreText[] = _("こうとくてんデータ　セット");
const u8 gMatsudaDebugMenu_ActionResetHighScoreText[] = _("こうとくてんデータ　リセット");
const u8 gMatsudaDebugMenu_ActionSetAllArtMuseumText[] = _("びじゅつかん　ぜんぶセット");

const struct MenuAction gMatsudaDebugMenuActions[] =
{
    {gMatsudaDebugMenu_ActionContestText, MatsudaDebugMenu_Contest},
    {gMatsudaDebugMenu_ActionContestResultsText, MatsudaDebugMenu_ContestResults},
    {gMatsudaDebugMenu_ActionContestCommText, MatsudaDebugMenu_ContestComm},
    {gMatsudaDebugMenu_ActionCommTestText, MatsudaDebugMenu_CommTest},
    {gMatsudaDebugMenu_ActionSetHighScoreText, MatsudaDebugMenu_SetHighScore},
    {gMatsudaDebugMenu_ActionResetHighScoreText, MatsudaDebugMenu_ResetHighScore},
    {gMatsudaDebugMenu_ActionSetAllArtMuseumText, MatsudaDebugMenu_SetArtMuseumItems},
};

u8 InitMatsudaDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 16, 18);
    Menu_PrintItems(2, 1, 7, gMatsudaDebugMenuActions);
    InitMenu(1, 1, 7, 0);
    gMenuCallback = IsMatsudaDebugMenuActions;
    return 0;
}

static bool8 IsMatsudaDebugMenuActions(void)
{
    s8 choice = Menu_ProcessInput();

    switch (choice)
    {
    case -2:
        return FALSE;
    default:
        gMenuCallback = gMatsudaDebugMenuActions[choice].func;
        return FALSE;
    case -1:
        CloseMenu();
        return TRUE;
    }
}

u8 MatsudaDebugMenu_ContestResults(void)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    CreateTask(HandleCalculateFinalScores, 0xFF);
    return 1;
}

static void HandleCalculateFinalScores(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);

        if (!(gIsLinkContest & 1))
            CalculateFinalScores();

        CB2_StartShowContestResults();
    }
}

u8 MatsudaDebugMenu_Contest(void)
{
    gIsLinkContest = 0;
    MainCallbackMatsudaDebugMenuContest();
    return 0;
}

u8 MatsudaDebugMenu_ContestComm(void)
{
    MainCallbackMatsudaDebugMenuContest();
    return 0;
}

u8 MatsudaDebugMenu_CommTest(void)
{
    u8 newTaskId;
    u8 newTaskId2;

    newTaskId = CreateTask(OpenLinkInitialize, 0);
    SetTaskFuncWithFollowupFunc(newTaskId, OpenLinkInitialize, HandleContestCreatePlayerMon);
    newTaskId2 = CreateTask(SetNewId, 1);
    gTasks[newTaskId2].data[10] = newTaskId;
    gTasks[newTaskId].data[10] = newTaskId2;
    return 1;
}

static void HandleContestCreatePlayerMon(u8 taskId)
{
    Contest_CreatePlayerMon(0);
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_ExchangeMons, SetTaskFuncWithFollowupInitialize);
}

static void SetTaskFuncWithFollowupInitialize(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateRng, SetTaskFuncWithFollowupUpdate);
}

static void SetTaskFuncWithFollowupUpdate(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateLeaderIds, Task_LinkContest_CalculateRound1Em);
}

static void CloseMenuInitialize(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == FALSE)
    {
        DestroyTask(gTasks[taskId].data[10]);
        DestroyTask(taskId);
        CloseMenu();
    }
}

static void SetCloseLinkCallbackUpdate(u8 taskId)
{
    SetCloseLinkCallback();
    gTasks[taskId].func = CloseMenuInitialize;
}

static void Task_LinkContest_CalculateRound1Em(u8 taskId)
{
   int i;
   u8 dest[4];

   for (i = 0; i < 4; i++)
       dest[i] = gTasks[taskId].data[5 + i];

   gContestLinkLeaderIndex = LinkContest_GetLeaderIndex(dest);
   CalculateRound1Points((u8)gSpecialVar_ContestCategory);
   SortContestants(0);
   SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateRound1Points, SetTaskFuncWithFollowupFinish);
}

static void SetTaskFuncWithFollowupFinish(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateTurnOrder, CloseMenuUpdate);
}

static void CloseMenuUpdate(u8 taskId)
{
    DestroyTask(gTasks[taskId].data[10]);
    DestroyTask(taskId);
    CloseMenu();
}

static void SetNewId(u8 taskId)
{
    if (gMain.newKeys == B_BUTTON)
        gTasks[(u8)gTasks[taskId].data[10]].func = SetCloseLinkCallbackUpdate;
}

static void OpenLinkInitialize(u8 taskId)
{
    u8 i;

    OpenLink();

    for (i = 0; i < 4; i++)
        gBlockRecvBuffer[i][0] = 255;

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = IsLinkMasterInitialize;
}

static void IsLinkMasterInitialize(u8 taskId)
{
    TaskFunc func;

    if (gTasks[taskId].data[0] < 10)
        gTasks[taskId].data[0]++;
    else
    {
        if (GetLinkPlayerCount_2() > 3)
        {
            gTasks[taskId].data[0] = 0;

            if (IsLinkMaster())
            {
                func = HandleLinkAdvanceStateIf;
                gTasks[taskId].func = (TaskFunc)func;
            }
            else
            {
                func = Task_LinkContest_InitFlags;
                gTasks[taskId].func = (TaskFunc)func;
            }
        }
    }
}

static void HandleLinkAdvanceStateIf(u8 taskId)
{
    gTasks[taskId].data[0] = gTasks[taskId].data[0] + 1;
    if ((gTasks[taskId].data[0]) == 101)
    {
        Link_AdvanceStateIfMaster();
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_LinkContest_InitFlags;
    }
}

static void Task_LinkContest_InitFlags(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers)
    {
        gContestPlayerMonIndex = GetMultiplayerId();
        if (GetLinkPlayerCount() == 4)
        {
            gIsLinkContest = 1;
            SwitchTaskToFollowupFunc(taskId);
        }
    }
}

static void HandleTextInitWindowWithInitialize(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP;
    REG_DISPCNT |= DISPCNT_OBJ_ON | DISPCNT_BG0_ON;
    Text_LoadWindowTemplate(0);
    Text_InitWindowWithTemplate(&gMenuWindow, 0);
    REG_MOSAIC = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;
}

static void LoadFontDefaultPaletteInitialize(void)
{
    u8 ptr[] = _("{HIGHLIGHT WHITE2}　");
    DmaFill32Large(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
    RenderTextHandleBold((void *)VRAM, ptr);
    LoadFontDefaultPalette(0);
}

//const u8 gMatsudaDebugMenu_UnknownByteArray[] = {0xFC, 0x02, 0x0F, 0x00, 0xFF};
const u8 sDebugMenuState001[] = INCBIN_U8("graphics/unknown/ball.4bpp");
const u16 sDebugMenuState002[] = INCBIN_U16("graphics/unknown/ball.gbapal");

const u8 sMatsudaContestantRowPositions[][2] =
    {
        {2,  0},
        {17, 0},
        {2,  2},
        {17, 2},
    };

const u8 gMatsudaDebugMenuContestTopLeft[][2] =
    {
        {0,   6},
        {15,  6},
        {0,   8},
        {15,  8},
        {0,  10},
        {15, 10},
    };

const u8 sMatsudaContestStatLabelPositions[] =
    {
        // TODO: 2d array?
        7,   6,
        22,  6,
        7,   8,
        22,  8,
        7,  10,
        22, 10,
    };

const u8 sMatsudaMoveNamePositions[][2] =
    {
        {2,  14},
        {17, 14},
        {2,  16},
        {17, 16},
    };

const u8 gMatsudaDebugMenuSpritePositionsX[] = {0x08, 0x80, 0x08, 0x80, 0x10, 0x10, 0x30, 0xA8, 0x30, 0xA8, 0x30, 0xA8, 0x08, 0x80, 0x08, 0x80, 0x10, 0x88};
const u8 gMatsudaDebugMenuSpritePositionsY[] = {0x08, 0x18, 0x28, 0x38, 0x48, 0x58, 0x78, 0x88, 0x98};

const struct SpriteSheet gMatsudaDebugMenuSpriteSheet[] = {sDebugMenuState001, 32, 0x4B0};
const struct SpritePalette gMatsudaDebugMenuSpritePalette[] = {sDebugMenuState002, 0x4B0};

const struct OamData gMatsudaDebugMenuCursorOamData =
    {
        .y = 0,
        .affineMode = 0,
        .objMode = 0,
        .mosaic = 0,
        .bpp = 0,
        .shape = 0,
        .x = 0,
        .matrixNum = 0,
        .size = 0,
        .tileNum = 0,
        .priority = 0,
        .paletteNum = 0,
        .affineParam = 0,
    };

const struct SpriteTemplate sMatsudaDebugMenuSpriteTemplate =
    {
        .tileTag = 1200,
        .paletteTag = 1200,
        .oam = &gMatsudaDebugMenuCursorOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SetMatsudaDebugMenuPositions,
    };

static void (* const sMatsudaSpriteMoveCallbacks[][2])(struct Sprite *, s8) =
    {
        {HandleStateSetHighScore, HandleStateSeumItems},
        {HandleStateDaMoveCallbacks, HandleStateStateWait},
        {HandleContestInitAllPokemonInitialize, HandleContestInitAllPokemonInitialize},
        {SetContestMons, SetContestMonsInitialize},
        {SetContestMonsUpdate, SetContestMonsFinish},
        {SetContestMonsWait, SetContestMonsPrepare},
        {InitContestMonsInitialize, InitContestMonsUpdate},
        {InitContestMonsFinish, InitContestMonsWait},
        {HandleContestInitAllPokemon, MainCallbackContestMonRoundPoints},
    };

static const u8 gMatsudaDebugMenu_StartText[] = _("{COLOR CYAN}{HIGHLIGHT RED}");
static const u8 gMatsudaDebugMenu_StartJapText[] = _("かいし");
static const u8 gMatsudaDebugMenu_GoBackText[] = _("もどる");
static const u8 gMatsudaDebugMenu_BattlePointsText[] = _("{COLOR MAGENTA}BP、");
static const u8 MatsudaDebugMenuText_Cool[] = _("かっこよさ");
static const u8 MatsudaDebugMenuText_Cute[] = _("かわいさ");
static const u8 MatsudaDebugMenuText_Beauty[] = _("うつくしさ");
static const u8 MatsudaDebugMenuText_Smart[] = _("かしこさ");
static const u8 MatsudaDebugMenuText_Tough[] = _("たくましさ");
static const u8 MatsudaDebugMenuText_Sheen[] = _("けづや");

static const u8 *const gMatsudaDebugMenuTextList1[] =
    {
        MatsudaDebugMenuText_Cool,
        MatsudaDebugMenuText_Cute,
        MatsudaDebugMenuText_Beauty,
        MatsudaDebugMenuText_Smart,
        MatsudaDebugMenuText_Tough,
        MatsudaDebugMenuText_Sheen,
    };

static const u8 sMatsudaDebugMenuText_CoolContest[] = _("かっこよさコンテスト");
static const u8 sMatsudaDebugMenuText_BeautyContest[] = _("うつくしさコンテスト");
static const u8 MatsudaDebugMenuText_CuteContest[] = _("かわいさコンテスト　");
static const u8 MatsudaDebugMenuText_SmartContest[] = _("かしこさコンテスト　");
static const u8 MatsudaDebugMenuText_ToughContest[] = _("たくましさコンテスト");

static const u8 *const gMatsudaDebugMenuTextList2[] =
    {
        sMatsudaDebugMenuText_CoolContest,
        sMatsudaDebugMenuText_BeautyContest,
        MatsudaDebugMenuText_CuteContest,
        MatsudaDebugMenuText_SmartContest,
        MatsudaDebugMenuText_ToughContest,
    };

static const u8 MatsudaDebugMenuText_Fallarbor[] = _("ハジツゲ／ノーマル"); // Fallarbor / Normal
static const u8 MatsudaDebugMenuText_Verdanturf[] = _("シダケ／スーパー　"); // Verdanturf / Super
static const u8 MatsudaDebugMenuText_Slateport[] = _("カイナ／ハイパー　"); // Slateport / Hyper
static const u8 MatsudaDebugMenuText_Lilycove[] = _("ミナモ／マスター　"); // Lilycove / Master

static const u8 *const gMatsudaDebugMenuTextList3[] =
    {
        MatsudaDebugMenuText_Fallarbor,
        MatsudaDebugMenuText_Verdanturf,
        MatsudaDebugMenuText_Slateport,
        MatsudaDebugMenuText_Lilycove,
    };

static const struct OamData sMatsudaDebugMenuOamData =
    {
        .y = 0,
        .affineMode = 0,
        .objMode = 0,
        .mosaic = 0,
        .bpp = 0,
        .shape = 1,
        .x = 0,
        .matrixNum = 0,
        .size = 1,
        .tileNum = 1023,
        .priority = 0,
        .paletteNum = 15,
        .affineParam = 0,
    };

static void MainCallbackAffineParam(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
    if (gMain.newKeys == SELECT_BUTTON)
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusicCompat);
}

static void HandleScanlineEffectInitBlankInitialize(void)
{
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void MainCallbackMatsudaDebugMenuContest(void)
{
    u8 i;
    u8 zero;
    u8 spriteId;

    gPaletteFade.bufferTransferDisabled = 1;
    SetVBlankCallback(0);
    HandleTextInitWindowWithInitialize();
    ScanlineEffect_Clear();
    ResetPaletteFade();
    ResetSpriteData();
    ResetTasks();
    FreeAllSpritePalettes();
    LoadFontDefaultPaletteInitialize();
    SetVBlankCallback(HandleScanlineEffectInitBlankInitialize);
    SetMainCallback2(MainCallbackAffineParam);
    gPaletteFade.bufferTransferDisabled = 0;
    gContestMonPartyIndex = 0;

    if (!(gContestMons[0].nickname[0]))
        Contest_InitAllPokemon(0, 0);

    Contest_CreatePlayerMon(gContestMonPartyIndex);

    for (i = 0; i < 6; i++)
    {
        Text_InitWindowAndPrintText(&gMenuWindow, gMatsudaDebugMenuTextList1[i],
            (0xA * i + 0x2A), gMatsudaDebugMenuContestTopLeft[i][0],
            gMatsudaDebugMenuContestTopLeft[i][1]);
    }

    gSpecialVar_ContestCategory = gSpecialVar_ContestRank = 0;
    zero = 0; // it's possible this was some assignment that matsuda used to quickly edit and test things without changing whats passed to the later functions.
    HandleTextInitWindowAndInput(zero);
    HandleTextInitWindowAndCleanup(gSpecialVar_ContestRank);
    Text_InitWindowAndPrintText(&gMenuWindow, gMatsudaDebugMenu_GoBackText, 0xD6, 0x12, 0x12);
    Text_InitWindowAndPrintText(&gMenuWindow, gMatsudaDebugMenu_BattlePointsText, 0xDC, zero, 0xC);
    LoadSpriteSheet(gMatsudaDebugMenuSpriteSheet);
    LoadSpritePalette(gMatsudaDebugMenuSpritePalette);
    HandleStateStateHealthboxNickname(3);
    HandleStateSharedMem(3);
    HandleCalculateContestantRoundPoints(3, zero);
    spriteId = CreateSprite(&sMatsudaDebugMenuSpriteTemplate, gMatsudaDebugMenuSpritePositionsX[3], gMatsudaDebugMenuSpritePositionsY[1], 5);
    gSprites[spriteId].data[0] = 1;
    gSprites[spriteId].data[1] = 1;
    gSprites[spriteId].data[2] = 3;
    gSprites[spriteId].data[3] = zero; // only this assignment of zero is necessary. other replacements of 0 with zero do not change the asm, compiler will treat it the same.
}

void HandleStateStateHealthboxNickname(u8 var) // no?
{
    u8 i;

    Text_FillWindowRectDefPalette(&gMenuWindow, 0, 0, 0, 0x1E, 3);
    StringCopy(gSharedMem, gMatsudaDebugMenu_StartText);
    StringAppend(gSharedMem, gContestMons[var].trainerName);

    for (i = 0; i < 4; i++)
    {
        if (var == i)
            Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 10 * i + 2, sMatsudaContestantRowPositions[i][0], sMatsudaContestantRowPositions[i][1]);
        else
            Text_InitWindowAndPrintText(&gMenuWindow, gContestMons[i].trainerName, 10 * i + 2, sMatsudaContestantRowPositions[i][0], sMatsudaContestantRowPositions[i][1]);
    }
}

static void HandleTextInitWindowAnd(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].cool, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x66, sMatsudaContestStatLabelPositions[0], sMatsudaContestStatLabelPositions[1]);
}

static void HandleTextInitWindowAndInitialize(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].cute, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x6C, sMatsudaContestStatLabelPositions[2], sMatsudaContestStatLabelPositions[3]);
}

static void HandleTextInitWindowAndUpdate(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].beauty, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x72, sMatsudaContestStatLabelPositions[4], sMatsudaContestStatLabelPositions[5]);
}

static void HandleTextInitWindowAndFinish(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].smart, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x78, sMatsudaContestStatLabelPositions[6], sMatsudaContestStatLabelPositions[7]);
}

static void HandleTextInitWindowAndWait(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].tough, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x7E, sMatsudaContestStatLabelPositions[8], sMatsudaContestStatLabelPositions[9]);
}

static void HandleTextInitWindowAndPrepare(u8 var)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[var].sheen, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x84, sMatsudaContestStatLabelPositions[10], sMatsudaContestStatLabelPositions[11]);
}

static void HandleTextFillWindowRect(u8 var1, u8 var2)
{
    Text_FillWindowRectDefPalette(&gMenuWindow, 0, sMatsudaMoveNamePositions[var2][0], sMatsudaMoveNamePositions[var2][1], sMatsudaMoveNamePositions[var2][0] + 7, sMatsudaMoveNamePositions[var2][1] + 1);
    Text_InitWindowAndPrintText(&gMenuWindow, gMoveNames[gContestMons[var1].moves[var2]], 0x8A + var2 * 14, sMatsudaMoveNamePositions[var2][0], sMatsudaMoveNamePositions[var2][1]);
    ConvertIntToDecimalStringN(gStringVar1, gContestMons[var1].moves[var2], STR_CONV_MODE_LEADING_ZEROS, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gStringVar1, 0xFA + var2 * 6, sMatsudaMoveNamePositions[var2][0] + 7, sMatsudaMoveNamePositions[var2][1]);
}

static void HandleTextInitWindowAndInput(u8 var)
{
    Text_InitWindowAndPrintText(&gMenuWindow, gMatsudaDebugMenuTextList2[var], 0xC2, 3, 0x12);
}

void HandleTextInitWindowAndCleanup(u8 var)
{
    Text_InitWindowAndPrintText(&gMenuWindow, gMatsudaDebugMenuTextList3[var], 0xE8, 3, 4);
}

static void HandleCalculateContestantRoundPoints(u8 var1, u8 var2)
{
    u16 var = CalculateContestantRound1Points(var1, var2);

    ConvertIntToDecimalStringN(gSharedMem, var, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0xE2, 3, 0xC);
}

void HandleStateSharedMem(u8 var)
{
    u8 i;

    HandleTextInitWindowAnd(var);
    HandleTextInitWindowAndInitialize(var);
    HandleTextInitWindowAndUpdate(var);
    HandleTextInitWindowAndFinish(var);
    HandleTextInitWindowAndWait(var);
    HandleTextInitWindowAndPrepare(var);

    for (i = 0; i < 4; i++)
        HandleTextFillWindowRect(var, i);
}

void SetDebugMonForContest(void)
{
    SetMonData(&gPlayerParty[0], MON_DATA_COOL, &gContestMons[gContestPlayerMonIndex].cool);
    SetMonData(&gPlayerParty[0], MON_DATA_CUTE, &gContestMons[gContestPlayerMonIndex].cute);
    SetMonData(&gPlayerParty[0], MON_DATA_BEAUTY, &gContestMons[gContestPlayerMonIndex].beauty);
    SetMonData(&gPlayerParty[0], MON_DATA_SMART, &gContestMons[gContestPlayerMonIndex].smart);
    SetMonData(&gPlayerParty[0], MON_DATA_TOUGH, &gContestMons[gContestPlayerMonIndex].tough);
    SetMonData(&gPlayerParty[0], MON_DATA_SHEEN, &gContestMons[gContestPlayerMonIndex].sheen);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &gContestMons[gContestPlayerMonIndex].moves[0]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE2, &gContestMons[gContestPlayerMonIndex].moves[1]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE3, &gContestMons[gContestPlayerMonIndex].moves[2]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE4, &gContestMons[gContestPlayerMonIndex].moves[3]);
}

void SetMatsudaDebugMenuPositions(struct Sprite *sprite)
{
    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_RIGHT:
    case DPAD_LEFT:
        sprite->data[0] ^= 1;
        break;
    case DPAD_UP:
        if (sprite->data[1] == 0)
            sprite->data[1] = 8;
        else
            sprite->data[1]--;
        break;
    case DPAD_DOWN:
        if (sprite->data[1] == 8)
            sprite->data[1] = 0;
        else
            sprite->data[1]++;
        break;
    case A_BUTTON:
        sMatsudaSpriteMoveCallbacks[sprite->data[1]][sprite->data[0]](sprite, 1);
        HandleCalculateContestantRoundPoints(sprite->data[2], sprite->data[3]);
        break;
    case B_BUTTON:
        sMatsudaSpriteMoveCallbacks[sprite->data[1]][sprite->data[0]](sprite, -1);
        HandleCalculateContestantRoundPoints(sprite->data[2], sprite->data[3]);
        break;
    case R_BUTTON:
        sMatsudaSpriteMoveCallbacks[sprite->data[1]][sprite->data[0]](sprite, 10);
        HandleCalculateContestantRoundPoints(sprite->data[2], sprite->data[3]);
        break;
    case L_BUTTON:
        sMatsudaSpriteMoveCallbacks[sprite->data[1]][sprite->data[0]](sprite, -10);
        HandleCalculateContestantRoundPoints(sprite->data[2], sprite->data[3]);
        break;
    case START_BUTTON:
        MainCallbackSharedMem(sprite, 1);
        break;
    }
    sprite->x = gMatsudaDebugMenuSpritePositionsX[sprite->data[0] + sprite->data[1] * 2];
    sprite->y = gMatsudaDebugMenuSpritePositionsY[sprite->data[1]];
}

static void HandleStateMatsudaDebugMenu(struct Sprite *sprite, s8 var1, u8 var2)
{
    if (var1 == 1)
    {
        sprite->data[2] = var2;
        HandleStateStateHealthboxNickname(var2);
        HandleStateSharedMem(sprite->data[2]);
    }
}

void HandleStateSetHighScore(struct Sprite *sprite, s8 var1)
{
    HandleStateMatsudaDebugMenu(sprite, var1, 0);
}

void HandleStateSeumItems(struct Sprite *sprite, s8 var1)
{
    HandleStateMatsudaDebugMenu(sprite, var1, 1);
}

void HandleStateDaMoveCallbacks(struct Sprite *sprite, s8 var1)
{
    HandleStateMatsudaDebugMenu(sprite, var1, 2);
}

void HandleStateStateWait(struct Sprite *sprite, s8 var1)
{
    HandleStateMatsudaDebugMenu(sprite, var1, 3);
}

static u8 HandleStateContestMons(u32 a1, u8 a2, s8 a3) // first param is unused.
{
    s16 val = a2 + a3;

    if (val > 255)
        val = 255;
    else if (val < 0)
        val = 0;

    return val;
}

void SetContestMons(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].cool = HandleStateContestMons(val, gContestMons[sprite->data[2]].cool, var2);
    HandleTextInitWindowAnd(sprite->data[2]);
}

void SetContestMonsInitialize(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].cute = HandleStateContestMons(val, gContestMons[sprite->data[2]].cute, var2);
    HandleTextInitWindowAndInitialize(sprite->data[2]);
}

void SetContestMonsUpdate(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].beauty = HandleStateContestMons(val, gContestMons[sprite->data[2]].beauty, var2);
    HandleTextInitWindowAndUpdate(sprite->data[2]);
}

void SetContestMonsFinish(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].smart = HandleStateContestMons(val, gContestMons[sprite->data[2]].smart, var2);
    HandleTextInitWindowAndFinish(sprite->data[2]);
}

void SetContestMonsWait(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].tough = HandleStateContestMons(val, gContestMons[sprite->data[2]].tough, var2);
    HandleTextInitWindowAndWait(sprite->data[2]);
}

void SetContestMonsPrepare(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].sheen = HandleStateContestMons(val, gContestMons[sprite->data[2]].sheen, var2);
    HandleTextInitWindowAndPrepare(sprite->data[2]);
}

// a similar function is at 0x80AA908, however, it apparently returns the wrong type (u8 vs u16).
static u16 HandleStateContestMonsInitialize(u32 a1, u16 a2, s8 a3) // first param is unused.
{
    s16 val = a2 + a3;

    if (val > 354)
        val = 1;
    else if (val < 0)
        val = 354;

    return val;
}

void InitContestMonsInitialize(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].moves[0] = HandleStateContestMonsInitialize(val, gContestMons[sprite->data[2]].moves[0], var2);
    HandleTextFillWindowRect(sprite->data[2], 0);
}

void InitContestMonsUpdate(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].moves[1] = HandleStateContestMonsInitialize(val, gContestMons[sprite->data[2]].moves[1], var2);
    HandleTextFillWindowRect(sprite->data[2], 1);
}

void InitContestMonsFinish(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].moves[2] = HandleStateContestMonsInitialize(val, gContestMons[sprite->data[2]].moves[2], var2);
    HandleTextFillWindowRect(sprite->data[2], 2);
}

void InitContestMonsWait(struct Sprite *sprite, s8 var2)
{
    u8 val = sprite->data[2];

    gContestMons[sprite->data[2]].moves[3] = HandleStateContestMonsInitialize(val, gContestMons[sprite->data[2]].moves[3], var2);
    HandleTextFillWindowRect(sprite->data[2], 3);
}

void HandleContestInitAllPokemon(struct Sprite *sprite, s8 var2)
{
    s8 a = (var2 > 0) ? 1 : -1;
    s8 r4 = sprite->data[3] + a;

    if (r4 < 0)
        r4 = 0;
    else if (r4 > 4)
        r4 = 4;
    HandleTextInitWindowAndInput(r4);
    sprite->data[3] = r4;
    gSpecialVar_ContestCategory = sprite->data[3];
    Contest_InitAllPokemon(sprite->data[3], gSpecialVar_ContestRank);
    HandleStateStateHealthboxNickname(sprite->data[2]);
    HandleStateSharedMem(sprite->data[2]);
}

void HandleContestInitAllPokemonInitialize(struct Sprite *sprite, s8 var2)
{
    if (var2 > 0)
        gSpecialVar_ContestRank++;
    else if (gSpecialVar_ContestRank != 0)
        gSpecialVar_ContestRank--;
    if (gSpecialVar_ContestRank > 3)
        gSpecialVar_ContestRank = 3;
    HandleTextInitWindowAndCleanup(gSpecialVar_ContestRank);
    Contest_InitAllPokemon(gSpecialVar_ContestCategory, gSpecialVar_ContestRank);
    HandleStateStateHealthboxNickname(sprite->data[2]);
    HandleStateSharedMem(sprite->data[2]);
}

void MainCallbackIsLinkContest(void)
{
    UpdatePaletteFade();
    if (!gPaletteFade.active)
    {
        SetDebugMonForContest();
        if (!(gIsLinkContest & 1))
            CalculateRound1Points(gSharedMem[0]);
        SetMainCallback2(CB2_StartContest);
    }
}

void MainCallbackSharedMem(struct Sprite *sprite, s8 var2)
{
    if (var2 == 1)
    {
        gSharedMem[0] = sprite->data[3];
        SetMainCallback2(MainCallbackIsLinkContest);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    }
}

void MainCallbackContestMonRoundPoints(struct Sprite *sprite, s8 var2)
{
    if (var2 == 1)
    {
        int i;

        SetDebugMonForContest();
        for (i = 0; i < 4; i++)
            gContestMonRound1Points[i] = CalculateContestantRound1Points(i, gSpecialVar_ContestCategory);
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusicCompat);
    }
}

void HandleDmaClear32(u8 *string, u8 b, u8 c, u8 d)
{
    u16 len;
    u8 r7;
    s32 i;
    u8 sp0[32];
    u8 sp20[32];
    u8 str2[2];

    DmaClear32(3, (void *)(VRAM + 0x18000 - (d + 1) * 256), 0x100);

    len = StringLength(string);
    if (len > 8)
        len = 8;

    for (i = 0; i < len; i++)
    {
        str2[0] = string[i];
        str2[1] = EOS;
        RenderTextHandleBold(sp0, str2);
        DmaCopy32Defvars(3, sp20, (void *)(VRAM + 0x18000 - (d + 1) * 256 + i * 32), sizeof(sp0));
    }

    r7 = 124 - d * 2;

    gMain.oamBuffer[r7] = sMatsudaDebugMenuOamData;
    gMain.oamBuffer[r7].tileNum = 1024 - (d + 1) * 8;
    gMain.oamBuffer[r7].x = b;
    gMain.oamBuffer[r7].y = c;

    gMain.oamBuffer[r7 + 1] = sMatsudaDebugMenuOamData;
    gMain.oamBuffer[r7 + 1].tileNum = gMain.oamBuffer[r7].tileNum + 4;
    gMain.oamBuffer[r7 + 1].x = b + 32;
    gMain.oamBuffer[r7 + 1].y = c;
}

void PrintSignedDebugNumber(s32 a, u8 b, u8 c, u8 d)
{
    u8 string[12];
    u8 offset = 0;

    if (a < 0)
    {
        string[0] = 0xAE;
        offset = 1;
    }
    ConvertIntToDecimalStringN(string + offset, (a < 0) ? -a : a, 0, 8);
    HandleDmaClear32(string, b, c, d);
}

void HandleContestSaveWinner(void)
{
    s32 i;

    gContestArtistDebugActive = 1;
    gContestPlayerMonIndex = 3;
    Contest_CreatePlayerMon(0);

    for (i = 3; i > -1; i--)
        gContestFinalStandings[i] = 3 - i;

    for (i = 0; i < 3; i++)
    {
        gContestMonRound1Points[i] = 0;
        gContestMonAppealPointTotals[i] = 0;
        gContestMonTotalPoints[i] = 0;
        gContestMons[i] = gContestMons[3];
    }

    gContestMonRound1Points[3] = 0x12C;
    gContestMonAppealPointTotals[3] = 0x190;
    gContestMonTotalPoints[3] = 0x190;
    Contest_SaveWinner(CONTEST_SAVE_FOR_ARTIST);
}

u8 MatsudaDebugMenu_SetHighScore(void)
{
    HandleContestSaveWinner();
    CloseMenu();
    return 1;
}

u8 MatsudaDebugMenu_ResetHighScore(void)
{
    s32 i;

    gContestArtistDebugActive = 0;
    for (i = 0; i < 4; i++)
    {
        gContestMonRound1Points[i] = 0;
        gContestMonAppealPointTotals[i] = 0;
        gContestMonTotalPoints[i] = 0;
    }
    CloseMenu();
    return 1;
}

u8 MatsudaDebugMenu_SetArtMuseumItems(void)
{
    s32 i;

    gContestPlayerMonIndex = 3;
    Contest_CreatePlayerMon(0);
    for (i = 3; i > -1; i--)
        gContestFinalStandings[i] = 3 - i;
    for (gSpecialVar_ContestCategory = 0; gSpecialVar_ContestCategory < 5; gSpecialVar_ContestCategory++)
        Contest_SaveWinner(0xFF);
    CloseMenu();
    return 1;
}
