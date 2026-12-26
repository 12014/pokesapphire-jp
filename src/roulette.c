#include "global.h"
#include "random.h"
#include "graphics.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "constants/game_stat.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "menu_cursor.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "roulette.h"
#include "palette_util.h"
#include "rtc.h"
#include "constants/songs.h"
#include "sound.h"
#include "script.h"
#include "constants/species.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "scanline_effect.h"

asm(".include \"constants/gba_constants.inc\"");


void CB2_Roulette(void);
void VBlankCB_Roulette(void);
void InitRouletteTableData(void);
void CB2_LoadRoulette(void);
void Task_SpinWheel(u8);
void Task_StartPlaying(u8);
void Task_AskKeepPlaying(u8);
void Task_ContinuePlaying(u8);
void Task_StopPlaying(u8);
void DrawTilemapBGTilemapBuffersCleanup(u8);
void UpdateGridSelection(u8, u8);
void Task_StartHandleBetGridInput(u8);
void HandleRouletteGfxDrawOdds(u8);
u8 HandleStateRoulette(s16 *, u8);
void ProcessBetGridInput(u8);
void Task_PlaceBet(u8);
void HandleSongNumStart(u8);
void Task_SlideGridOffscreen(u8);
u8 HandleStateTasks(u16, u16);
void HandleRandom(u8);
void Task_RollBall(u8);
void Task_PrintMinBet(u8);
void Task_SlideGridOnscreen(u8);
void Task_FlashBallOnWinningSquare(u8);
void Task_TryIncrementWins(u8);
void Task_PrintSpinResult(u8);
void Task_GivePayout(u8);
void Task_PrintPayout(u8);
void Task_EndTurn(u8);
void Task_TryPrintEndTurnMsg(u8);
void dp01t_12_3_battle_menu(u8);
void ExitRoulette(u8);
void HandleStateCtionRoulette(u8);
void Task_WaitForNextTask(u8);
void StartTaskAfterDelayOrInput(u8, TaskFunc, u16, u16);
void ResetBallDataForNewSpin(u8);
void HandleRouletteGfxSetCell(void);
u8 RecordHit(u8, u8);
u8 HandleStateTasksInitialize(u8, u8);
void InitFlashPokeIcons(u8);
void DrawTilemapGridSelections(u8);
u8 GetMultiplier(u8);
void UpdateWheelPosition(void);
void Task_ShowMinBetYesNo(u8);
void Task_FadeToRouletteGame(u8);
void Task_AcceptMinBet(u8);
void Task_DeclineMinBet(u8);
void Task_NotEnoughForMinBet(u8);
void HandleStringExpandPlaceholders(u8);
void Task_Roulette_0(u8);

const u16 gRouletteExtraPalette[] = INCBIN_U16("graphics/roulette/83F86BC.gbapal");
const u8 gRouletteExtraTilemap01[] = INCBIN_U8("graphics/roulette/83F88BC.bin.lz");
const u8 gRouletteWheelTilemap[] = INCBIN_U8("graphics/roulette/wheel_map.bin.lz");

const struct sRouletteData001 sGridSelections[] = {
	{255, 0, 0, 0, 7, 7, 0, 0, 0, 0, 0, 0, 0},
	{12, 4, 1, 0, 17, 7, 0, 0, 0, 2, 0x10842, 0xe000, 0},
	{13, 4, 2, 0, 20, 7, 0, 0, 0, 4, 0x21084, 0xe000, 0},
	{14, 4, 3, 0, 23, 7, 0, 0, 0, 8, 0x42108, 0xe000, 0},
	{15, 4, 4, 0, 26, 7, 0, 0, 0, 16, 0x84210, 0xe000, 0},
	{16, 3, 0, 1, 14, 10, 0, 12, 0, 32, 0x3e0, 0x249, 0},
	{0, 12, 1, 1, 17, 10, 3, 3, 0, 64, 64, 0x2001, 0},
	{9, 12, 2, 1, 20, 10, 3, 3, 0, 128, 128, 0x2200, 0},
	{6, 12, 3, 1, 23, 10, 3, 3, 0, 0x100, 0x100, 0x2040, 0},
	{3, 12, 4, 1, 26, 10, 3, 3, 0, 0x200, 0x200, 0x2008, 0},
	{17, 3, 0, 2, 14, 13, 3, 15, 0, 0x400, 0x7c00, 0x492, 0},
	{4, 12, 1, 2, 17, 13, 6, 6, 0, 0x800, 0x800, 0x2010, 0},
	{1, 12, 2, 2, 20, 13, 6, 6, 0, 0x1000, 0x1000, 0x2002, 0},
	{10, 12, 3, 2, 23, 13, 6, 6, 0, 0x2000, 0x2000, 0x2400, 0},
	{7, 12, 4, 2, 26, 13, 6, 6, 0, 0x4000, 0x4000, 0x2080, 0},
	{18, 3, 0, 3, 14, 16, 6, 18, 0, 0x8000, 0xf8000, 0x924, 0},
	{8, 12, 1, 3, 17, 16, 9, 9, 0, 0x10000, 0x10000, 0x2100, 0},
	{5, 12, 2, 3, 20, 16, 9, 9, 0, 0x20000, 0x20000, 0x2020, 0},
	{2, 12, 3, 3, 23, 16, 9, 9, 0, 0x40000, 0x40000, 0x2004, 0},
	{11, 12, 4, 3, 26, 16, 9, 9, 0, 0x80000, 0x80000, 0x2800, 0},
};

const struct sRouletteData002 sRouletteSlots[] = {
    { 0,  1,  6, 64},
    { 1,  3, 12, 0x1000},
    { 2,  5, 18, 0x40000},
    { 3,  7,  9, 0x200},
    { 4,  9, 11, 0x800},
    { 5, 11, 17, 0x20000},
    { 6, 13,  8, 0x100},
    { 7, 15, 14, 0x4000},
    { 8, 17, 16, 0x10000},
    { 9, 19,  7, 128},
    {10, 21, 13, 0x2000},
    {11, 23, 19, 0x80000}
};

const u8 sTableMinBets[] = {
    1, 3,
    1, 6,
};

const struct sRouletteData003 sRouletteTables[] = {
    {
        .var00 = 1,
        .var01 = 60,
        .var02 = 30,
        .var03 = 1,
        .var04 = 1,
        .var08 = 45,
        .var0A = 30,
        .var0C = 1,
        .var10 = 75,
        .var12 = 27,
        .var14 = 24,
        .var18 = 10,
        .var1A = 360,
        .var1C = -0.5f
    }, {
        .var00 = 3,
        .var01 = 30,
        .var02 = 15,
        .var03 = 1,
        .var04 = 0,
        .var08 = 75,
        .var0A = 60,
        .var0C = 2,
        .var10 = 0,
        .var12 = 54,
        .var14 = 48,
        .var18 = 10,
        .var1A = 270,
        .var1C = -1.0f
    }
};

const struct UnkStruct1 sFlashData_Colors[] = {
	{
        .var00 = 0x8000,
        .var02 = 5,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 10,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 21,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 85,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 90,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 101,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 117,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 122,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 133,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 149,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 154,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x8000,
        .var02 = 165,
        .var04 = 1,
        .var05 = 1,
        .var06 = 255,
        .var07_0 = 8,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x77d6,
        .var02 = 40,
        .var04 = 2,
        .var05 = 10,
        .var06 = 255,
        .var07_0 = 14,
        .var07_5 = 2,
        .var07_7 = FALSE
    }
};

const struct UnkStruct1 sFlashData_PokeIcons[] = {
    {
        .var00 = 0x53ff,
        .var02 = 0x101,
        .var04 = 5,
        .var05 = 30,
        .var06 = 255,
        .var07_0 = 14,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x7ffb,
        .var02 = 0x106,
        .var04 = 5,
        .var05 = 30,
        .var06 = 255,
        .var07_0 = 14,
        .var07_5 = 2,
        .var07_7 = FALSE
    }, {
        .var00 = 0x7f7f,
        .var02 = 0x10b,
        .var04 = 5,
        .var05 = 30,
        .var06 = 255,
        .var07_0 = 14,
        .var07_5 = 2,
        .var07_7 = FALSE
    }
};

const u8 gOtherText_Coins[] = _("{STR_VAR_1}まい");

const struct YesNoFuncTable sYesNoTable_AcceptMinBet = {
    Task_AcceptMinBet,
    Task_DeclineMinBet
};

const struct YesNoFuncTable sYesNoTable_KeepPlaying = {
    Task_ContinuePlaying,
    Task_StopPlaying
};

extern u8 gRouletteData022[];
extern u16 gSpecialVar_0x8004;
extern u16 gPlttBufferFaded[];
extern u16 gPlttBufferUnfaded[];
extern const u8 gRouletteData002[];
extern const u8 gRouletteData028;
extern const u16 gRouletteData038;
const extern u8 gRouletteData037[];
const extern u8 gRouletteData025;
const extern u8 gRouletteData024;
const extern u8 gRouletteData026;
const extern u8 gRouletteTextData006;
const extern u8 gRouletteData029;
const extern u8 gRouletteData030;
const extern u8 gRouletteData027;
extern const u32 gRouletteData039[];
extern const u32 gRouletteData040[];
extern const u8 gRouletteData041[];
extern const u8 gRouletteTextData004;
extern const u8 gRouletteData023;
extern const u8 gRouletteTextData005;

void CB2_Roulette(void)
{
	RunTasks();
	AnimateSprites();
	BuildOamBuffer();
	if (eRoulette->varB8.var00)
	   task_tutorial_controls_fadein(&eRoulette->varB8);
}

void VBlankCB_Roulette(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateWheelPosition();
    REG_BG1HOFS = 0x200 - eRoulette->var26;
    if (eRoulette->var01)
        REG_BLDALPHA = eRoulette->var34;
    if (eRoulette->var2A != 0)
    {
        DmaCopy16(3, &gBGTilemapBuffers[1][224], (void *)(VRAM + 0x21c0), 0x340);
        eRoulette->var2A = 0;
    }
    switch (eRoulette->var28)
    {
    case 1:
        REG_BG0CNT = (32 * 248);
        DmaCopy16(3, &gBGTilemapBuffers[2][224], (void *)(VRAM + 0xf9c0), 0x340);
        eRoulette->var28 = 2;
    break;
    case 2:
        DmaCopy16(3, &gBGTilemapBuffers[2][224], (void *)(VRAM + 0xf9c0), 0x340);
    break;
    case 255:
        REG_BG0CNT = 0x1f08;
        DmaFill16(3, 0, (void *)(VRAM + 0xf9c0), 0x340);
        eRoulette->var28 = 0;
    case 0:
        break;
    }
}

void InitRouletteTableData(void)
{
    u8 i;
    u32 temp;
    const struct sRouletteData003 *s0;
    u16 arr[] = {RGB(24, 4, 10), RGB(10, 19, 6), RGB(24, 4, 10)};
    memset(eRoulette, 0, sizeof(*eRoulette));
    eRoulette->var04_0 = (gSpecialVar_0x8004 & 1);
    if (gSpecialVar_0x8004 & 0x80)
        eRoulette->var04_7 = 1;
    s0 = sRouletteTables;
    eRoulette->var22   = s0[eRoulette->var04_0].var03;
    eRoulette->var23   = s0[eRoulette->var04_0].var04;
    eRoulette->var19 = temp = sTableMinBets[eRoulette->var04_0 + eRoulette->var04_7 * 2];
    eRoulette->var1A_4 = 1;
    if (temp == 1)
        gPlttBufferUnfaded[0] = gPlttBufferUnfaded[81] = gPlttBufferFaded[0] = gPlttBufferFaded[81] = arr[0];
    else
        gPlttBufferUnfaded[0] = gPlttBufferUnfaded[81] = gPlttBufferFaded[0] = gPlttBufferFaded[81] = arr[1];
    HandleStatePlttBufferUnfaded((&eRoulette->varB8));
    for (i = 0; i < 13; i++)
        HandleStateVar075((&eRoulette->varB8), i, &sFlashData_Colors[i]);
    for (i = 0; i < 6; i++)
    {
        switch (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2))
        {
        case SPECIES_SHROOMISH:
            eRoulette->var02 |= 1;
            break;
        case SPECIES_TAILLOW:
            eRoulette->var02 |= 2;
            break;
        }
    }
    RtcCalcLocalTime();
}

void CB2_LoadRoulette(void)
{
    u32 temp_IME;
    u8 taskid;


    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ScanlineEffect_Stop();
        ClearVideoCallbacks();
        MenuHelpers_ResetVideo();
        REG_BG2CNT   = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_256COLOR | BGCNT_SCREENBASE(6) | BGCNT_TXT512x256;
        REG_BG1CNT   = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(4) | BGCNT_TXT512x256;
        REG_BLDCNT   = BLDCNT_EFFECT_NONE | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BD;
        REG_BLDALPHA = BLDALPHA_BLEND(10, 6);
        LZ77UnCompVram(gUiExtraGfx01, (void *)VRAM);
        LZ77UnCompVram(gRouletteWheelTiles, (void *)(VRAM + 0x4000));
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        gMain.state++;
        break;
    case 2:
        Text_LoadWindowTemplate(0);
        InitMenuWindow(6);
        LoadPalette(gRouletteExtraPalette, 0, 0x1c0);
        gMain.state++;
        break;
    case 3:
        InitRouletteTableData();
        ClearBGTilemapBuffers();
        LZ77UnCompWram(gRouletteExtraTilemap01, (void *)(ewram18800));
        LZ77UnCompVram(gRouletteWheelTilemap, (void *)(VRAM + 0x3000));
        gMain.state++;
        break;
    case 4:
        RouletteGfx_LoadPalettes(0);
        RouletteGfx_CreateBallSprites();
        RouletteGfx_CreateBallHole();
        RouletteGfx_CreateTableSprites();
        RouletteGfx_CreatePokeWinSprites();
        RouletteGfx_CreateCellSprites();
        RouletteGfx_CreateRotatingPokeSprites();
        gMain.state++;
        break;
    case 5:
        AnimateSprites();
        BuildOamBuffer();
        RouletteGfx_DrawCoinCount(gSaveBlock1.coins);
        RouletteGfx_DrawRemainingBalls(6);
        RouletteGfx_DrawOdds(0);
        DrawTilemapGridSelections(0);
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(gRouletteData002, 2, 15);
        gSpriteCoordOffsetX = -60;
        gSpriteCoordOffsetY = 0;
        gMain.state++;
        break;
    case 6:
        REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        gMain.state++;
        break;
    case 7:
        temp_IME      = REG_IME;
        REG_IME       = 0;
        REG_IE       |= INTR_FLAG_VBLANK;
        REG_IME       = temp_IME;
        REG_DISPSTAT |= 8;
        SetVBlankCallback(VBlankCB_Roulette);
        BeginHardwarePaletteFade(255, 0, 16, 0 , 1);
        taskid = eRoulette->varA4 = CreateTask(Task_StartPlaying, 0);
        gTasks[taskid].data[6] = 6;
        gTasks[taskid].data[13] = gSaveBlock1.coins;
        eRoulette->varA5 = CreateTask(Task_SpinWheel, 1);
        SetMainCallback2(CB2_Roulette);
        break;
    }
}

void Task_SpinWheel(u8 taskId)
{
    s16 sin;
    s16 cos;
    s32 cos32;

    if (eRoulette->var21++ == eRoulette->var23)
    {
        eRoulette->var21 = 0;
        if ((eRoulette->var24 -= eRoulette->var22) < 0)
            eRoulette->var24 = 360 - eRoulette->var22;
    }
    sin = Sin2(eRoulette->var24);
    cos = Cos2(eRoulette->var24);
    sin = sin / 16;
    cos32 = cos / 16;
    eRoulette->var2C.d =  cos32;
    eRoulette->var2C.a =  cos32;
    eRoulette->var2C.b =  sin;
    eRoulette->var2C.c = -sin;
}

void Task_StartPlaying(u8 taskid)
{
    if (UpdatePaletteFade() == 0)
    {
        REG_BLDCNT   |= BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BD;
        REG_BLDALPHA  = BLDALPHA_BLEND(8, 8);
        gTasks[taskid].data[6] = 0;
        ResetBallDataForNewSpin(taskid);
        HandleRouletteGfxSetCell();
        RouletteGfx_ClearBallSprites();
        DrawTilemapGridSelections(0);
        RouletteGfx_DrawRemainingBalls(6);
        StartTaskAfterDelayOrInput(taskid, HandleRouletteGfxDrawOdds, 0xffff, 3);
    }
}

void Task_AskKeepPlaying(u8 taskid)
{
    ((void (*)(u8, u8))DisplayYesNoMenu)(20, 8);
    Menu_DrawStdWindowFrame(0, 14, 29, 19);
    Menu_PrintText(&gRouletteData028, 2, 15);
    DoYesNoFuncWithChoice(taskid, &sYesNoTable_KeepPlaying);
}

void Task_ContinuePlaying(u8 taskid)
{
    Menu_EraseWindowRect(20, 8, 26, 13);
    gTasks[taskid].func = HandleRouletteGfxDrawOdds;
}

void Task_StopPlaying(u8 taskid)
{
    DestroyTask(eRoulette->varA5);
    ExitRoulette(taskid);
}

void DrawTilemapBGTilemapBuffersCleanup(u8 r0)
{
    u8 temp0, temp1;
    switch (r0)
    {
    case 0:
        HandleStateStateBattleBuffer(&gBGTilemapBuffers[2][0], 0, 14, 7, 16, 13);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        temp0 = (r0 * 3 + 14);
        HandleStateStateBattleBuffer(&gBGTilemapBuffers[2][0], 0, 14, 7, 16, 13);
        HandleStateStateTRAINER(&gBGTilemapBuffers[2][0], ewram18800 + 0x119, temp0, 7, 3, 13);
        break;
    case 5:
    case 10:
    case 15:
        temp1 = ((r0 - 1) / 5 * 3 + 10);
        HandleStateStateBattleBuffer(&gBGTilemapBuffers[2][0], 0, 14, 7, 16, 13);
        HandleStateStateTRAINER(&gBGTilemapBuffers[2][0], ewram18800 + 0x140, 14, temp1, 16, 3);
        break;
    default:
        temp0 = ((r0 % 5) * 3 + 14);
        temp1 = ((r0 - 1) / 5 * 3 + 7);
        HandleStateStateBattleBuffer(&gBGTilemapBuffers[2][0], 0, 14, 7, 16, 13);
        HandleStateStateTRAINER(&gBGTilemapBuffers[2][0], ewram18800 + 0x110, temp0, temp1, 3, 3);
        break;
    }
}

void UpdateGridSelection(u8 taskid, u8 r1)
{
    if (!r1)
        RouletteGfx_DrawOdds(gTasks[taskid].data[4]);
    else
        RouletteGfx_DrawOdds(eRoulette->var1B[eRoulette->var1A_0]);
    DrawTilemapBGTilemapBuffersCleanup(gTasks[taskid].data[4]);
}

void Task_StartHandleBetGridInput(u8 taskid)
{
    eRoulette->var28 = 1;
    DrawTilemapBGTilemapBuffersCleanup(gTasks[taskid].data[4]);
    eRoulette->var23 = 2;
    eRoulette->var21 = 0;
    gTasks[taskid].func = HandleSongNumStart;
}

void HandleRouletteGfxDrawOdds(u8 taskid)
{
    s16 i;

    if (eRoulette->var08 & 0x20)
    {
        for (i = 11; (i < 14); i++)
            if ((eRoulette->var08 & sGridSelections[i].var08) == 0)
                break;
    }
    else
    {
        for (i = 6; (i < 10); i++)
            if ((eRoulette->var08 & sGridSelections[i].var08) == 0)
                break;
    }
    gTasks[taskid].data[4] = i;
    ResetBallDataForNewSpin(taskid);
    DrawTilemapGridSelections(gTasks[taskid].data[4]);
    RouletteGfx_DrawOdds(gTasks[taskid].data[4]);
    InitFlashPokeIcons(gTasks[taskid].data[4]);
    gTasks[taskid].data[1] = 0;
    gTasks[taskid].func = Task_StartHandleBetGridInput;
}

u8 HandleStateRoulette(s16 *r0, u8 r1)
{
    s8 temp1 = 0;
    s8 temp = 0;
    s8 arr[4] = {-5, 5, -1, 1};
    s8 t;
    t = (u8)*r0;
    switch (r1)
    {
    case 0:
    case 1:
        temp1 = (*r0 % 5);
        temp = temp1 + 15;
        if (temp1 == 0)
            temp1 = 5;
        break;
    case 2:
    case 3:
        temp1 = (s16)(*r0 / 5) * 5;
        temp = temp1 + 4;
        if (temp1 == 0)
            temp1 = 1;
        break;
    }
    *r0 += arr[r1];
    if (*r0 < temp1)
        *r0 = temp;
    if (*r0 > temp)
        *r0 = temp1;
    if (*r0 != t)
        return TRUE;
    return FALSE;
}

void ProcessBetGridInput(u8 r0)
{
    u8 z = 0;
    bool8 var0 = FALSE;
    if (JOY_NEW(DPAD_UP))
    {
        var0 = TRUE;
        if (!HandleStateRoulette(&gTasks[r0].data[4], 0))
            return;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        var0 = TRUE;
        if (!HandleStateRoulette(&gTasks[r0].data[4], 1))
            return;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        var0 = TRUE;
        if (!HandleStateRoulette(&gTasks[r0].data[4], 2))
            return;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        var0 = TRUE;
        if (!HandleStateRoulette(&gTasks[r0].data[4], 3))
            return;
    }
    if (var0)
    {
        u8 i;
        DrawTilemapGridSelections(gTasks[r0].data[4]);
        UpdateGridSelection(r0, FALSE);
        gTasks[r0].data[1] = z;
        PlaySE(SE_SELECT);
        SetPlttBufferFaded((&eRoulette->varB8), 0xffff);
        eRoulette->varB8.var04[15].var00_7 = 0;
        eRoulette->varB8.var04[14].var00_7 = 0;
        eRoulette->varB8.var04[13].var00_7 = 0;
        InitFlashPokeIcons(gTasks[r0].data[4]);
        for (i = 0; i < 4; i++)
        {
            gSprites[eRoulette->var3C[i + 41]].oam.tileNum =
            gSprites[eRoulette->var3C[i + 41]].sheetTileStart
            + (*gSprites[eRoulette->var3C[i + 41]].anims)->type;
        }
        if ((u16)(gTasks[r0].data[4] - 1) < 4 && !(eRoulette->var08 & sGridSelections[gTasks[r0].data[4]].var08) )
        {
            z = gTasks[r0].data[4] - 1;
            gSprites[eRoulette->var3C[z + 41]].oam.tileNum =
            gSprites[eRoulette->var3C[z + 41]].sheetTileStart
            + (*gSprites[eRoulette->var3C[z + 41]].anims + 1)->type;
        }
    }
}

void Task_StartSpin(u8 r0)
{
    eRoulette->var28 = 255;
    if (eRoulette->var19 == 1)
        eRoulette->var23 = 1;
    else
        eRoulette->var23 = 0;
    eRoulette->var21 = 0;
    gTasks[r0].data[1] = 32;
    gTasks[r0].func = Task_SlideGridOffscreen;
}

void Task_PlaceBet(u8 taskid)
{
    eRoulette->var1B[eRoulette->var1A_0] = gTasks[taskid].data[4];
    gTasks[taskid].data[2] = GetMultiplier(eRoulette->var1B[eRoulette->var1A_0]);
    RouletteGfx_DrawOdds(eRoulette->var1B[eRoulette->var1A_0]);
    if ((gTasks[taskid].data[13] -= eRoulette->var19) < 0)
        gTasks[taskid].data[13] = 0;
    RouletteGfx_DrawCoinCount(gTasks[taskid].data[13]);
    gTasks[taskid].func = Task_StartSpin;
}

void HandleSongNumStart(u8 taskid)
{
    ProcessBetGridInput(taskid);
    switch (gTasks[taskid].data[1])
    {
    case 0:
        DrawTilemapBGTilemapBuffersCleanup(gTasks[taskid].data[4]);
        gTasks[taskid].data[1]+= 1;
    break;
    case 30:
        DrawTilemapBGTilemapBuffersCleanup(0);
        gTasks[taskid].data[1]+= 1;
    break;
    case 59:
        gTasks[taskid].data[1] = 0;
    break;
    default:
        gTasks[taskid].data[1]++;
    }
    if (JOY_NEW(A_BUTTON))
    {
        if ((eRoulette->var08 & sGridSelections[gTasks[taskid].data[4]].var08))
            PlaySE(SE_BOO);
        else
        {
            m4aSongNumStart(SE_SHOP);
            gTasks[taskid].func = Task_PlaceBet;
        }
    }
}

void Task_SlideGridOffscreen(u8 taskid)
{
    if (gTasks[taskid].data[1]-- > 0)
    {
        if (gTasks[taskid].data[1] > 2)
            gSpriteCoordOffsetX += 2;
        if ((eRoulette->var26 += 4) == 104)
            gSprites[eRoulette->var3C[25]].callback = &SpriteCallbackDummy;
    }
    else
    {
        RouletteGfx_SetPokeWinVisibility(1, 255);
        RouletteGfx_SetCellVisibility(1, 255);
        gTasks[taskid].func = HandleRandom;
        gTasks[taskid].data[1] = 0;
    }
}

u8 HandleStateTasks(u16 r0, u16 r1)
{
    u8 timeh;
    switch (eRoulette->var02)
    {
    case 1: // SHROOMISH
    case 2: // TAILLOW
        // one of the two is in party
        timeh = gLocalTime.hours - 4;
        if (!(timeh > 5))
        {
            if (!(r0 < 12 || (r1 & 1)))
                return 1;
            else
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02 / 2;
            }
        }
        else if (!(r1 & 3))
        {
            const struct sRouletteData003 *p = sRouletteTables;
            return p[eRoulette->var04_0].var02 / 2;
        }
        else
        {
            const struct sRouletteData003 *p = sRouletteTables;
            return p[eRoulette->var04_0].var02;
        }
        break;
    case 3:
        // both are in party
        timeh = gLocalTime.hours - 4;
        if (!(timeh > 6))
        {
            if (r0 < 6 || (r1 & 1))
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02 / 2;
            }
            else
            {
                return 1;
            }
        }
        else if ((r1 & 1) && !(r0 < 7))
        {
            const struct sRouletteData003 *p = sRouletteTables;
            return p[eRoulette->var04_0].var02 / 4;
        }
        else
        {
            const struct sRouletteData003 *p = sRouletteTables;
            return p[eRoulette->var04_0].var02 / 2;
        }
        break;
    case 0:
    default:
        // neither is in party
        timeh = gLocalTime.hours - 4;
        if (!(timeh > 5))
        {
            if (!(r1 & 3))
            {
                return 1;
            }
            else
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02 / 2;
            }
        }
        else if (!(r1 & 3))
        {
            if (!(r0 < 13))
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02 / 2;
            }
            else
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02;
            }
        }
        else if (r1 & (128 << 8))
        {
            if (!(r0 < 13))
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var02;
            }
            else
            {
                const struct sRouletteData003 *p = sRouletteTables;
                return p[eRoulette->var04_0].var01;
            }
        }
        else
        {
            const struct sRouletteData003 *p = sRouletteTables;
            return p[eRoulette->var04_0].var01 * 2;
        }
    }
}

void HandleRandom(u8 taskid)
{
    u8 randf;
    s8 randfinal;
    s8 r5;
    u16 g = 0;
    u16 rand;
    u16 randmod;
    u16 angles[] = {0, 180, 90, 270};
    rand = Random();
    randmod = rand % 100;
    eRoulette->var7C = gTasks[taskid].data[6];
    eRoulette->var7F = g;
    eRoulette->var7E = g;
    eRoulette->var7D = g;
    randf = HandleStateTasks(gTasks[taskid].data[8], rand);
    randfinal = (rand % randf) - (randf / 2);
    if (gLocalTime.hours < 13)
        r5 = 0;
    else
        r5 = 1;
    if (randmod < 80)
        r5 *= 2;
    else
        r5 = (1 - r5) * 2;
    eRoulette->var80 = g = sRouletteTables[eRoulette->var04_0].var1A + randfinal;
    //
    g = S16TOPOSFLOAT(g) / 5.0f;
    eRoulette->var82 = g * 3;
    eRoulette->var84 = g;
    eRoulette->var86 = g;
    //
    eRoulette->var88 = S16TOPOSFLOAT(angles[(rand & 1) + r5]);
    eRoulette->var8C = S16TOPOSFLOAT(sRouletteTables[eRoulette->var04_0].var18);
    eRoulette->var90 = ((eRoulette->var8C * 0.5f) - eRoulette->var8C) / S16TOPOSFLOAT(g * 3);
    eRoulette->var94 = 68.0f;
    eRoulette->var9C = 0.0f;
    eRoulette->var98 = -(8.0f / S16TOPOSFLOAT(g * 3));
    eRoulette->varA0 = 36.0f;
    gTasks[taskid].func = Task_RollBall;
}

void Task_RollBall(u8 taskid)
{
    u8 index;
    eRoulette->var03_7 = 1;
    index = eRoulette->var3C[eRoulette->var7C];
    eRoulette->var38 = &gSprites[index];
    eRoulette->var38->callback = SpriteCallback_BallStart;
    gTasks[taskid].data[6]++;
    gTasks[taskid].data[8]++;
    RouletteGfx_DrawRemainingBalls(6 - gTasks[taskid].data[6]);
    m4aSongNumStart(SE_ROULETTE_BALL);
    gTasks[taskid].func = Task_PrintMinBet;
}

void Task_PrintMinBet(u8 taskid)
{
    if (eRoulette->var7D)
    {
        if (eRoulette->var03_5)
        {
            if (eRoulette->var03_6)
            {
                eRoulette->var03_6 = FALSE;
                eRoulette->var03_5 = FALSE;
            }
        }
        else
        {
            if (!gTasks[taskid].data[1])
            {
                u8 temp = HandleStateTasksInitialize(RecordHit(taskid, eRoulette->var7E), eRoulette->var1B[eRoulette->var1A_0]);
                gTasks[taskid].data[5] = temp;
                if (temp == 1)
                    HandleStateVar000((&eRoulette->varB8), 0x1000);
            }
            if (gTasks[taskid].data[1] < 61)
            {
                if (JOY_NEW(A_BUTTON))
                    gTasks[taskid].data[1] = 60;
                gTasks[taskid].data[1]++;
            }
            else
            {
                DrawTilemapGridSelections(eRoulette->var1B[eRoulette->var1A_0]);
                RouletteGfx_SetPokeWinVisibility(0, (u8)gTasks[taskid].data[12]);
                RouletteGfx_SetCellVisibility(0, (u8)gTasks[taskid].data[6] - 1);
                gTasks[taskid].data[1] = 32;
                gTasks[taskid].func = Task_SlideGridOnscreen;
            }
        }
    }
}

void Task_SlideGridOnscreen(u8 taskid)
{
    if (gTasks[taskid].data[1]-- > 0)
    {
        if (gTasks[taskid].data[1] > 2)
            gSpriteCoordOffsetX -= 2;
        if ((eRoulette->var26 -= 4) == 104)
            gSprites[eRoulette->var3C[25]].callback = SpriteCallback_RouletteBgScroll;
    }
    else
    {
        RouletteGfx_SetFrameVisibility(gTasks[taskid].data[12]);
        if (gTasks[taskid].data[5] == 1)
            gTasks[taskid].data[1] = 121;
        else
            gTasks[taskid].data[1] = 61;
        gTasks[taskid].func = Task_FlashBallOnWinningSquare;
    }
}

void Task_FlashBallOnWinningSquare(u8 taskid)
{
    if (gTasks[taskid].data[1]-- > 1)
    {
        switch (gTasks[taskid].data[1] % 16)
        {
        case 8:
            RouletteGfx_SetPokeWinVisibility(0, 255);
            RouletteGfx_SetCellVisibility(0, 255);
            break;
        case 0:
            RouletteGfx_SetPokeWinVisibility(0, (u8)gTasks[taskid].data[12]);
            RouletteGfx_SetCellVisibility(0, (u8)gTasks[taskid].data[6] - 1);
            break;
        }
    }
    else
    {
        StartTaskAfterDelayOrInput(taskid, Task_PrintSpinResult, 30, 0);
    }
}

void Task_TryIncrementWins(u8 taskid)
{
    switch (gTasks[taskid].data[5])
    {
    case 1:
    case 2:
        if (IsFanfareTaskInactive())
        {
            u32 wins = GetGameStat(GAME_STAT_CONSECUTIVE_ROULETTE_WINS);
            if (wins < ++gTasks[taskid].data[11])
                SetGameStat(GAME_STAT_CONSECUTIVE_ROULETTE_WINS, gTasks[taskid].data[11]);
            StartTaskAfterDelayOrInput(taskid, Task_PrintPayout, 0xffff, 3);
        }
        break;
    case 0:
    default:
        if (!IsSEPlaying())
        {
            gTasks[taskid].data[11] = FALSE;
            StartTaskAfterDelayOrInput(taskid, Task_EndTurn, 0xffff, 3);
        }
    }
}

void Task_PrintSpinResult(u8 taskid)
{
    switch (gTasks[taskid].data[5])
    {
    case 1:
    case 2:
        if (gTasks[taskid].data[2] == 12)
        {
            PlayFanfare(MUS_SLOTS_JACKPOT);
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(&gRouletteData025, 2, 15);
        }
        else
        {
            PlayFanfare(MUS_SLOTS_WIN);
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(&gRouletteData024, 2, 15);
        }
        break;
    case 0:
    default:
        m4aSongNumStart(SE_FAILURE);
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(&gRouletteData026, 2, 15);
    }
    gTasks[taskid].data[1] = 0;
    gTasks[taskid].func = Task_TryIncrementWins;
}

void Task_GivePayout(u8 taskid)
{
    s32 r0 = gTasks[taskid].data[7];
    switch (r0)
    {
    case 0:
        gTasks[taskid].data[13]++;
        m4aSongNumStart(SE_PIN);
        RouletteGfx_DrawCoinCount(gTasks[taskid].data[13]);
        if (gTasks[taskid].data[13] > 0x270e)
        {
            gTasks[taskid].data[1] = r0;
        }
        else
        {
            gTasks[taskid].data[1]--;
            gTasks[taskid].data[7]++;
        }
        break;
    case 3:
        m4aSongNumStop(SE_PIN);
        gTasks[taskid].data[7] = 0;
        break;
    default:
        gTasks[taskid].data[7]++;
    }
    if (gTasks[taskid].data[1] == 0)
        StartTaskAfterDelayOrInput(taskid, Task_EndTurn, 0xffff, 3);
}

void Task_PrintPayout(u8 taskid)
{
    ConvertIntToDecimalStringN((u8 *)&gStringVar1, (eRoulette->var19 * gTasks[taskid].data[2]), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders((u8 *)&gStringVar4, &gRouletteTextData006);
    Menu_DrawStdWindowFrame(0, 14, 29, 19);
    Menu_PrintText((u8 *)&gStringVar4, 2, 15);
    gTasks[taskid].data[1] = (eRoulette->var19 * gTasks[taskid].data[2]);
    gTasks[taskid].data[7] = 0;
    gTasks[taskid].func = Task_GivePayout;
}

void Task_EndTurn(u8 taskid)
{
    SetPlttBufferFaded((&eRoulette->varB8), 0xffff);
    eRoulette->varB8.var04[15].var00_7 = 0;
    eRoulette->varB8.var04[14].var00_7 = 0;
    eRoulette->varB8.var04[13].var00_7 = 0;
    gSprites[eRoulette->var3C[7 + sGridSelections[gTasks[taskid].data[12]].var00]].invisible = TRUE;
    gTasks[taskid].func = Task_TryPrintEndTurnMsg;
}

void Task_TryPrintEndTurnMsg(u8 taskid)
{
    u8 i = 0;
    gTasks[taskid].data[4] = i;
    eRoulette->var1B[eRoulette->var1A_0] = 0;
    DrawTilemapGridSelections(0);
    gSprites[eRoulette->var3C[48]].invisible = TRUE;
    for (i = 0; i < 4; i++)
    {
        gSprites[eRoulette->var3C[i + 41]].oam.tileNum =
        gSprites[eRoulette->var3C[i + 41]].sheetTileStart
        + (*gSprites[eRoulette->var3C[i + 41]].anims)->type;
    }
    if (!(gTasks[taskid].data[13] < eRoulette->var19))
    {
        if (gTasks[taskid].data[6] == 6)
        {
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(&gRouletteData029, 2, 15);
            StartTaskAfterDelayOrInput(taskid, &dp01t_12_3_battle_menu, 0xffff, 3);
        }
        else if (gTasks[taskid].data[13] == 0x270f)
        {
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(&gRouletteData030, 2, 15);
            StartTaskAfterDelayOrInput(taskid, Task_AskKeepPlaying, 0xffff, 3);
        }
        else
        {
            gTasks[taskid].func = Task_AskKeepPlaying;
        }
    }
    else
    {
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(&gRouletteData027, 2, 15);
        StartTaskAfterDelayOrInput(taskid, Task_StopPlaying, 60, 3);
    }
}

void dp01t_12_3_battle_menu(u8 taskid)
{
    u8 i = 0;
    gTasks[taskid].data[6] = 0;
    ResetBallDataForNewSpin(taskid);
    HandleRouletteGfxSetCell();
    RouletteGfx_ClearBallSprites();
    DrawTilemapGridSelections(0);
    RouletteGfx_DrawRemainingBalls(6);
    for (i = 0; i < 12; i++)
        gSprites[eRoulette->var3C[i + 7]].invisible = FALSE;
    if (gTasks[taskid].data[13] == 0x270f)
    {
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(&gRouletteData030, 2, 15);
        StartTaskAfterDelayOrInput(taskid, Task_AskKeepPlaying, 0xffff, 3);
    }
    else
    {
        gTasks[taskid].func = Task_AskKeepPlaying;
    }
}

void ExitRoulette(u8 taskid)
{
    SetPlttBufferFaded((&eRoulette->varB8), 0xffff);
    HandleStatePlttBufferUnfaded((&eRoulette->varB8));
    gSaveBlock1.coins = gTasks[taskid].data[13];
    if (gSaveBlock1.coins < eRoulette->var19)
        gSpecialVar_0x8004 = TRUE;
    else
        gSpecialVar_0x8004 = FALSE;
    BeginHardwarePaletteFade(255, 0, 0, 16, 0);
    gTasks[taskid].func = HandleStateCtionRoulette;
}

void HandleStateCtionRoulette(u8 taskId) // end roulette ?
{
    if (UpdatePaletteFade() == 0)
    {
        SetVBlankCallback(NULL);
        memset(eRoulette, 0, 0x17c);
        gSpriteCoordOffsetX = gSpriteCoordOffsetY = 0;
        MenuHelpers_ResetVideo();
        FreeAllSpritePalettes();
        ResetPaletteFade();
        ResetSpriteData();
        ClearBGTilemapBuffers();
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        REG_BLDY = 0;
        gFieldCallback = HandleOverworldPlaySpecialMap;
        SetMainCallback2(&CB2_ReturnToField);
        DestroyTask(taskId);
    }
}

void Task_WaitForNextTask(u8 taskid)
{
    if (eRoulette->varA8 == 0 || JOY_NEW(eRoulette->varAA))
    {
        gTasks[taskid].func = eRoulette->varAC;
        if (eRoulette->varAA > 0)
            PlaySE(SE_SELECT);
        eRoulette->varAC = NULL;
        eRoulette->varAA = 0;
        eRoulette->varA8 = 0;
    }
    if (eRoulette->varA8 != 0xffff)
        eRoulette->varA8--;
}

void StartTaskAfterDelayOrInput(u8 taskid, TaskFunc r1, u16 r2, u16 r3)
{
    eRoulette->varB4 = gTasks[taskid].func;
    if (r1 == NULL)
        r1 = eRoulette->varB4;
    eRoulette->varAC = r1;
    eRoulette->varA8 = r2;
    if (r2 == 0xffff && r3 == 0)
        eRoulette->varAA = 0xffff;
    else
        eRoulette->varAA = r3;
    gTasks[taskid].func = Task_WaitForNextTask;
}

void ResetBallDataForNewSpin(u8 taskid)
{
    u8 i = 0;
    eRoulette->var00 = i;
    eRoulette->var03_0 = 0;
    eRoulette->var03_5 = 0;
    eRoulette->var03_6 = 0;
    eRoulette->var03_7 = 0;
    for (i = 0; i < 6; i++)
        eRoulette->var1B[i] = 0;
    eRoulette->var1A_0 = 0;
    gTasks[taskid].data[1] = 0;
}

void HandleRouletteGfxSetCell(void)
{
    u8 i;
    eRoulette->var08 = 0;
    for (i = 0; i < 6; i++)
        eRoulette->var0C[i] = 0;
    for (i = 0; i < 4; i++)
        eRoulette->var12[i] = 0;
    for (i = 0; i < 3; i++)
        eRoulette->var16[i] = 0;
    RouletteGfx_SetCellVisibility(1, 255);
}

u8 RecordHit(u8 taskid, u8 r1)
{
    u32 t0[] = {67650, 135300, 270600, 541200};
    u32 t1[] = {0x3e0, 0x7c00, 0xf8000};
    if (r1 > 11)
    {
        return 0;
    }
    else
    {
        u8 i;
        u8 z;
        eRoulette->var0C[gTasks[taskid].data[6] - 1] = sRouletteSlots[r1].var02;
        gTasks[taskid].data[12] = sRouletteSlots[r1].var02;
        eRoulette->var08 |= sRouletteSlots[r1].var04;
        for (i = 0; i < 4; i++)
        {
            if (sRouletteSlots[r1].var04 & t0[i])
                eRoulette->var12[i]++;
            if (eRoulette->var12[i] > 2)
                eRoulette->var08 |= t0[i];
        }
        for (z = 0; z < 3; z++)
        {
            if (sRouletteSlots[r1].var04 & t1[z])
                eRoulette->var16[z]++;
            if (eRoulette->var16[z] > 3)
                eRoulette->var08 |= t1[z];
        }
        return sRouletteSlots[r1].var02;
    }
}

u8 HandleStateTasksInitialize(u8 r0, u8 r1)
{
    u8 t = r0;
    if (--r0 < 19)
    {
        switch (r1)
        {
        case 0:
            return 3;
            break;
        case 1 ... 4:
            if (t == r1 + 5 || t == r1 + 10 || t == r1 + 15)
                return 1;
            break;
        case 5:
        case 10:
        case 15:
            if (!(t < r1 + 1) && !(t > r1 + 4))
                return 1;
            break;
        default:
            if (t == r1)
                return 1;
        }
    }
    return 0;
}

void InitFlashPokeIcons(u8 r0)
{

    u16 var0 = 0;
    u8 var2;
    u16 var3;
    u8 i;
    switch (r0)
    {
    case 5:
    case 10:
    case 15:
        for (i = (r0 + 1); i < (r0 + 5); i++)
            if (!(eRoulette->var08 & sGridSelections[i].var08))
                var0 |= sGridSelections[i].var10;
        HandleStateVar000(&eRoulette->varB8, var0 &= 0xdfff);
        break;
    default:
    {
        struct UnkStruct1 var1[3];
        memcpy(var1, sFlashData_PokeIcons, sizeof var1);
        if (r0 > 0 && r0 < 5)
            var2 = 3;
        else
            var2 = 1;
        var3 = r0 / 5 - 1;
        switch (r0 % 5)
        {
            case 1:
                var3 = gSprites[eRoulette->var3C[7 + 0]].oam.paletteNum * 16;
                break;
            case 2:
                var3 = gSprites[eRoulette->var3C[7 + 1]].oam.paletteNum * 16;
                break;
            case 3:
                var3 = gSprites[eRoulette->var3C[7 + 2]].oam.paletteNum * 16;
                break;
            case 4:
                var3 = gSprites[eRoulette->var3C[7 + 3]].oam.paletteNum * 16;
                break;
        }
        if (var2 == 1)
        {
            if (!(eRoulette->var08 & sGridSelections[r0].var08))
            {
                var1[r0 / 5 - 1].var02 += var3;
                HandleStateVar075(&eRoulette->varB8, 13, &var1[r0 / 5 - 1]);
            }
            else
                return;
        }
        else
        {
            for (i = 0; i < 3; i++)
            {
                u8 var4 = i * 5 + r0 + 5;
                if (!(eRoulette->var08 & sGridSelections[var4].var08))
                {
                    var1[var4 / 5 - 1].var02 += var3;
                    HandleStateVar075(&eRoulette->varB8, i + 13, &var1[var4 / 5 - 1]);
                    if (var2 == 3)
                        var0 = sGridSelections[var4].var10;
                    var2--;
                }
            }
            if (var2 != 2)
                var0 = 0;
        }
        HandleStateVar000(&eRoulette->varB8, var0 |= sGridSelections[r0].var10);
        break;
    }
    }
}

void DrawTilemapGridSelections(u8 r0)
{
    vu8 i;
    vu8 z;
    vu16 var1;
    vu16 var2;
    vu8 var0;
    u8 v[5];
    u8 l;
    eRoulette->var2A = 1;
    RouletteGfx_SetPokeWinVisibility(0, 0);
    HandleStateStateTRAINER(gBGTilemapBuffers[1], (u16 *)ewram18800, 14, 7, 16, 13);
    switch (r0)
    {
    case 0:
        return;
    case 1 ... 4:
        l = 4;
        for (i = 0; i < l; i++)
            v[i] = i * 5 + r0;
        break;
    case 5:
    case 10:
    case 15:
        l = 5;
        for (i = 0; i < l; i++)
            v[i] = i + r0;
        break;
    default:
        l = 1;
        v[0] = r0;
    }
    for (i = 0; i < l; i++)
    {
        var0 = sGridSelections[v[i]].var06;
        var1 = sGridSelections[v[i]].var03;
        for (z = 0; z < 3; z++)
        {
            var2 = (sGridSelections[v[i]].var04 + z) * 32;
            gBGTilemapBuffers[1][var1 + var2 + 0] = ewram18800[0xD0 + (var0 + z) * 3 + 0];
            gBGTilemapBuffers[1][var1 + var2 + 1] = ewram18800[0xD0 + (var0 + z) * 3 + 1];
            gBGTilemapBuffers[1][var1 + var2 + 2] = ewram18800[0xD0 + (var0 + z) * 3 + 2];
        }
    }
}

u8 GetMultiplier(u8 r0)
{
    u8 var0[] = {0, 3, 4, 6, 12};
    if (r0 > 19)
        r0 = 0;
    switch (sGridSelections[r0].var01_0)
    {
    case 3:
        r0 = r0 / 5 - 1;
        if (eRoulette->var16[r0] > 3)
            return 0;
        return var0[eRoulette->var16[r0] + 1];
    case 4:
        r0--;
        if (eRoulette->var12[r0] > 2)
            return 0;
        return var0[eRoulette->var12[r0] + 2];
    case 12:
        if (eRoulette->var08 & sGridSelections[r0].var08)
            return 0;
        return var0[4];
    }
    return 0;
}

void UpdateWheelPosition(void)
{
    s32 x1;
    s32 x2;
    REG_BG2PA = eRoulette->var2C.a;
    REG_BG2PB = eRoulette->var2C.b;
    REG_BG2PC = eRoulette->var2C.c;
    REG_BG2PD = eRoulette->var2C.d;
    x1 = 0x7400 - eRoulette->var2C.a * (gSpriteCoordOffsetX + 116)
                - eRoulette->var2C.b * (gSpriteCoordOffsetY + 80);
    x2 = 0x5400 - eRoulette->var2C.c * (gSpriteCoordOffsetX + 116)
                - eRoulette->var2C.d * (gSpriteCoordOffsetY + 80);
    REG_BG2X_L = x1;
    REG_BG2X_H = (x1 & 0xfff0000) >> 16;
    REG_BG2Y_L = x2;
    REG_BG2Y_H = (x2 & 0xfff0000) >> 16;
}

s16 FixedPointMultiply(s16 r0, s16 r1)
{
    s32 t = r0 * r1;
    t /= 0x100;
    return t;
}

s16 FixedPointDivide(s16 r0)
{
    s32 t = 0x10000;
    return t / r0;
}

void Task_ShowMinBetYesNo(u8 r0)
{
    ((void (*)(u8, u8))DisplayYesNoMenu)(20, 8);
    DoYesNoFuncWithChoice(r0, &sYesNoTable_AcceptMinBet);
}

void Task_FadeToRouletteGame(u8 taskid)
{
    if (!gPaletteFade.active)
    {
        SetVBlankCallback(NULL);
        SetMainCallback2(CB2_LoadRoulette);
        DestroyTask(taskid);
    }
}

void Task_AcceptMinBet(u8 taskid)
{
    Menu_EraseWindowRect(20, 8, 26, 13);
    Menu_EraseScreen();
    BeginNormalPaletteFade(0xffffffff, 0, 0, 16, RGB(0, 0, 0));
    gPaletteFade.delayCounter = gPaletteFade.multipurpose2;
    UpdatePaletteFade();
    gTasks[taskid].func = Task_FadeToRouletteGame;
}

void Task_DeclineMinBet(u8 taskid)
{
    Menu_EraseScreen();
    UnlockPlayerFieldControls();
    DestroyTask(taskid);
}

void Task_NotEnoughForMinBet(u8 taskid)
{
    gTasks[taskid].data[0]++;
    if (!JOY_NEW(A_BUTTON | B_BUTTON) && gTasks[taskid].data[0] < 61)
        return;
    gSpecialVar_0x8004 = 1;
    Menu_EraseScreen();
    UnlockPlayerFieldControls();
    DestroyTask(taskid);
}

void HandleStringExpandPlaceholders(u8 taskid)
{
    u32 temp = sTableMinBets[(gSpecialVar_0x8004 & 1) + (gSpecialVar_0x8004 >> 7 << 1)];
    ConvertIntToDecimalStringN(gStringVar1, temp, 2, 1);
    StringExpandPlaceholders(gStringVar4, &gRouletteTextData004);
    Menu_DrawStdWindowFrame(0, 14, 29, 19);
    Menu_PrintText(gStringVar4, 2, 15);
    gTasks[taskid].func = Task_ShowMinBetYesNo;
}

void Task_Roulette_0(u8 taskid)
{
    s32 temp;
    ConvertIntToDecimalStringN(gStringVar1, gTasks[taskid].data[13], 1, 4);
    StringExpandPlaceholders(gStringVar4, gOtherText_Coins);
    Menu_DrawStdWindowFrame(0, 0, 9, 3);
    Menu_PrintText(gStringVar4, 2, 1);
    temp = sTableMinBets[(gSpecialVar_0x8004 & 1) + (gSpecialVar_0x8004 >> 7 << 1)];
    ConvertIntToDecimalStringN(gStringVar1, temp, 2, 1);
    if (gTasks[taskid].data[13] >= temp)
    {
        if ((gSpecialVar_0x8004 & 0x80) && (gSpecialVar_0x8004 & 1))
        {
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(&gRouletteData023, 2, 15);
            StartTaskAfterDelayOrInput(taskid , HandleStringExpandPlaceholders, 0xffff, 3);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, &gRouletteTextData004);
            Menu_DrawStdWindowFrame(0, 14, 29, 19);
            Menu_PrintText(gStringVar4, 2, 15);
            gTasks[taskid].func = Task_ShowMinBetYesNo;
        }
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, &gRouletteTextData005);
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(gStringVar4, 2, 15);
        gTasks[taskid].func = Task_NotEnoughForMinBet;
        gTasks[taskid].data[13] = 0;
        gTasks[taskid].data[0] = 0;
    }
}


void PlayRoulette(void)
{
    u8 taskid;

    LockPlayerFieldControls();
    taskid = CreateTask(Task_Roulette_0, 0);
    gTasks[taskid].data[13] = gSaveBlock1.coins;
}

ALIGNED(4) const u16 RouletteSpritePalette_01[] = INCBIN_U16("graphics/roulette/shadow.gbapal");
const u16 RouletteSpritePalette_02[] = INCBIN_U16("graphics/roulette/ball.gbapal");
const u16 RouletteSpritePalette_03[] = INCBIN_U16("graphics/roulette/ball_counter.gbapal");
const u16 RouletteSpritePalette_04[] = INCBIN_U16("graphics/roulette/cursor.gbapal");
const u16 RouletteSpritePalette_05[] = INCBIN_U16("graphics/roulette/credit.gbapal");
const u16 RouletteSpritePalette_06[] = INCBIN_U16("graphics/roulette/shroomish.gbapal");
const u16 RouletteSpritePalette_07[] = INCBIN_U16("graphics/roulette/tailow.gbapal");

asm(".include \"constants/gba_constants.inc\"");

s16 RouletteGfx_GetBallRotationDelta(struct Sprite *);
u8 RouletteGfx_GetBallSlot(struct Sprite *);
s16 RouletteGfx_GetBallSyncOffset(struct Sprite *);
void SpriteCallback_RotateBall(struct Sprite *);
void SpriteCallback_SetBallPosition(struct Sprite *);
void SpriteCallback_BallBounce(struct Sprite *);
void SpriteCallback_BallMoveToStop(struct Sprite *);
void SpriteCallback_BallFall(struct Sprite *);
void SpriteCallback_BallDrop(struct Sprite *);
void SpriteCallback_BallDropAtSide(struct Sprite *);
void SpriteCallback_BallLanding(struct Sprite *);
void SpriteCallback_BallKick(struct Sprite *);
void SpriteCallback_BallBounceStart(struct Sprite *);
void SpriteCallback_BallDecelerate(struct Sprite *);
void SpriteCallback_BallSlowDown(struct Sprite *);
void SpriteCallback_BallApproach(struct Sprite *);
void RouletteGfx_CreateBallDropSprites(struct Sprite *);
void RouletteGfx_CreateBallArcSprites(struct Sprite *);
void RouletteGfx_SelectBallTarget(struct Sprite *);
void SpriteCallback_BallShadowSlide(struct Sprite *);
void SpriteCallback_BallSparkleBounce(struct Sprite *);
void SpriteCallback_BallSparkleFall(struct Sprite *);
void SpriteCallback_BallLandingSparkle(struct Sprite *);
void SpriteCallback_ToggleVisibility(struct Sprite *);
void SpriteCallback_BirdFlyAway(struct Sprite *);
void SpriteCallback_BirdFlyDown(struct Sprite *);
void SpriteCallback_BirdSlide(struct Sprite *);
void SpriteCallback_BirdBlink(struct Sprite *);
void SpriteCallback_BirdReact(struct Sprite *);


extern const u16 RouletteSpritePalette_01[];
extern const u16 RouletteSpritePalette_02[];
extern const u16 RouletteSpritePalette_03[];
extern const u16 RouletteSpritePalette_04[];
extern const u16 RouletteSpritePalette_05[];
extern const u16 RouletteSpritePalette_06[];
extern const u16 RouletteSpritePalette_07[];
extern const union AnimCmd *const gRouletteGfxSpriteAnimTable029[];
extern const u16 sRouletteBallTargetBlendTable[];
extern const struct SpriteTemplate gRouletteGfxSpriteTemplate014[];
extern const struct SpriteTemplate gRouletteGfxSpriteTemplate015;
extern const struct SpriteTemplate gRouletteGfxSpriteTemplate013;
const u16 RouletteSpritePalette_08[] = INCBIN_U16("graphics/roulette/poke_icons.gbapal");
const u16 RouletteSpritePalette_09[] = INCBIN_U16("graphics/roulette/wynaut.gbapal");
const u16 RouletteSpritePalette_10[] = INCBIN_U16("graphics/roulette/azurill.gbapal");
const u16 RouletteSpritePalette_11[] = INCBIN_U16("graphics/roulette/skitty.gbapal");
const u16 RouletteSpritePalette_12[] = INCBIN_U16("graphics/roulette/makuhita.gbapal");
const u16 RouletteSpritePalette_13[] = INCBIN_U16("graphics/roulette/83F907C.gbapal");
const u16 RouletteSpritePalette_14[] = INCBIN_U16("graphics/roulette/83F909C.gbapal");
const u16 RouletteSpritePalette_15[] = INCBIN_U16("graphics/roulette/83F90BC.gbapal");
const u16 RouletteSpritePalette_16[] = INCBIN_U16("graphics/roulette/83F90DC.gbapal");

const u8 gRouletteBallGfx[] = INCBIN_U8("graphics/roulette/ball.4bpp.lz");
const u8 RouletteBallCounterTiles[] = INCBIN_U8("graphics/roulette/ball_counter.4bpp.lz");
const u8 gRouletteTiltGfx[] = INCBIN_U8("graphics/roulette/roulette_tilt.4bpp.lz");
const u8 RoulettePokeIconsTiles[] = INCBIN_U8("graphics/roulette/poke_icons.4bpp.lz");
const u8 RoulettePokeIcons2Tiles[] = INCBIN_U8("graphics/roulette/poke_icons2.4bpp.lz");
const u8 gRouletteShadowGfx[] = INCBIN_U8("graphics/roulette/shadow.4bpp.lz");
const u8 RouletteCursorTiles[] = INCBIN_U8("graphics/roulette/cursor.4bpp.lz");

const struct SpritePalette gRouletteSpritePalettes[] = {
    {RouletteSpritePalette_01, 1 },
    {RouletteSpritePalette_02, 2 },
    {RouletteSpritePalette_03, 3 },
    {RouletteSpritePalette_04, 4 },
    {RouletteSpritePalette_05, 5 },
    {RouletteSpritePalette_06, 6 },
    {RouletteSpritePalette_07, 7 },
    {RouletteSpritePalette_08, 8 },
    {RouletteSpritePalette_09, 9 },
    {RouletteSpritePalette_10, 10},
    {RouletteSpritePalette_11, 11},
    {RouletteSpritePalette_12, 12},
    {RouletteSpritePalette_13, 13},
    {RouletteSpritePalette_14, 14},
    {RouletteSpritePalette_15, 15},
    {RouletteSpritePalette_16, 16},
    {}
};

const struct OamData gOamData_AffineOff_ObjNormal_32x32_8 = {
    .shape = ST_OAM_SQUARE,
    .size = 2,
    .priority = 1
};

const struct OamData gOamData_AffineOff_ObjNormal_16x16_16 = {
    .shape = ST_OAM_SQUARE,
    .size = 1,
    .priority = 1
};

const struct OamData gOamData_AffineDouble_ObjNormal_16x32_2 = {
    .y = 60,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .shape = ST_OAM_V_RECTANGLE,
    .size = 2,
    .priority = 2
};

const union AnimCmd gRouletteGfxSpriteAnim001[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable001[] = {
    gRouletteGfxSpriteAnim001
};

const union AffineAnimCmd gRouletteGfxSpriteAffineAnim001[] = {
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gRouletteGfxSpriteAffineAnimTable001[] = {
    gRouletteGfxSpriteAffineAnim001
};

const struct CompressedSpriteSheet gRoulettePokemonIconSpriteSheet = {
    RoulettePokeIcons2Tiles,
    0xc00,
    0
};

const union AnimCmd gRouletteGfxSpriteAnim002[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(32, 0),
    ANIMCMD_FRAME(64, 0),
    ANIMCMD_FRAME(72, 0),
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_FRAME(40, 0),
    ANIMCMD_FRAME(48, 0),
    ANIMCMD_FRAME(80, 0),
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_FRAME(24, 0),
    ANIMCMD_FRAME(56, 0),
    ANIMCMD_FRAME(88, 0),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable002[] = {
    gRouletteGfxSpriteAnim002 +  0
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable003[] = {
    gRouletteGfxSpriteAnim002 +  1
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable004[] = {
    gRouletteGfxSpriteAnim002 +  2
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable005[] = {
    gRouletteGfxSpriteAnim002 +  3
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable006[] = {
    gRouletteGfxSpriteAnim002 +  4
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable007[] = {
    gRouletteGfxSpriteAnim002 +  5
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable008[] = {
    gRouletteGfxSpriteAnim002 +  6
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable009[] = {
    gRouletteGfxSpriteAnim002 +  7
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable010[] = {
    gRouletteGfxSpriteAnim002 +  8
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable011[] = {
    gRouletteGfxSpriteAnim002 +  9
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable012[] = {
    gRouletteGfxSpriteAnim002 + 10
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable013[] = {
    gRouletteGfxSpriteAnim002 + 11
};

const struct CompressedSpriteSheet gRouletteHeaderSpriteSheet = {
    gRouletteHeadersTiles,
    0x1600,
    4
};

const struct CompressedSpriteSheet gRoulettePokemonIconSmallSpriteSheet = {
    RoulettePokeIconsTiles,
    0x400,
    5
};

const union AnimCmd gRouletteGfxSpriteAnim003[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_FRAME(32, 0),
    ANIMCMD_FRAME(48, 0),
    ANIMCMD_FRAME(64, 0),
    ANIMCMD_FRAME(80, 0),
    ANIMCMD_FRAME(96, 0),
    ANIMCMD_FRAME(112, 0),
    ANIMCMD_FRAME(128, 0),
    ANIMCMD_FRAME(144, 0),
    ANIMCMD_FRAME(160, 0),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim004[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_FRAME(12, 0),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable014[] = {
    gRouletteGfxSpriteAnim003 +  0
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable015[] = {
    gRouletteGfxSpriteAnim003 +  2
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable016[] = {
    gRouletteGfxSpriteAnim003 +  4
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable017[] = {
    gRouletteGfxSpriteAnim003 +  6
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable018[] = {
    gRouletteGfxSpriteAnim003 +  8
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable019[] = {
    gRouletteGfxSpriteAnim003 +  9
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable020[] = {
    gRouletteGfxSpriteAnim003 + 10
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable021[] = {
    gRouletteGfxSpriteAnim004 + 0
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable022[] = {
    gRouletteGfxSpriteAnim004 + 1
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable023[] = {
    gRouletteGfxSpriteAnim004 + 2
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable024[] = {
    gRouletteGfxSpriteAnim004 + 3
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate001[] = {
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable014, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable015, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable016, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable017, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll}
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate002[] = {
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable018, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable019, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {4, 8, &gOamData_AffineOff_ObjNormal_32x32_8, gRouletteGfxSpriteAnimTable020, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll}
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate003[] ={
    {5, 8, &gOamData_AffineOff_ObjNormal_16x16_16, gRouletteGfxSpriteAnimTable021, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {5, 8, &gOamData_AffineOff_ObjNormal_16x16_16, gRouletteGfxSpriteAnimTable022, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {5, 8, &gOamData_AffineOff_ObjNormal_16x16_16, gRouletteGfxSpriteAnimTable023, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll},
    {5, 8, &gOamData_AffineOff_ObjNormal_16x16_16, gRouletteGfxSpriteAnimTable024, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll}
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate004[] = {
    {0, 9, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable002, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 10, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable003, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 11, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable004, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 12, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable005, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 9, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable006, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 10, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable007, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 11, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable008, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 12, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable009, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 9, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable010, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 10, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable011, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 11, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable012, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke},
    {0, 12, &gOamData_AffineDouble_ObjNormal_16x32_2, gRouletteGfxSpriteAnimTable013, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotatePoke}
};

const struct OamData gOamData_AffineOff_ObjNormal_64x32_11 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 1
};

const struct OamData gOamData_AffineOff_ObjNormal_8x16_7 = {
    .shape = ST_OAM_V_RECTANGLE,
    .size = 0,
    .priority = 1
};

const struct OamData gOamData_AffineOff_ObjNormal_32x16_11 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 2,
    .priority = 1
};

const struct OamData gOamData_AffineOff_ObjNormal_16x8_7 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 0,
    .priority = 1
};

const struct SpriteSheet gRouletteHudSpriteSheets[] = {
    {gRouletteCreditTiles, 0x400, 7},
    {gRouletteNumbersTiles, 0x280, 8},
    {gRouletteMultiplierTiles, 0x500, 9},
    {RouletteBallCounterTiles, 0x140, 10},
    {RouletteCursorTiles, 0x200, 11},
    {}
};

const union AnimCmd gRouletteGfxSpriteAnim005[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(2, 0),
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_FRAME(6, 0),
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_FRAME(10, 0),
    ANIMCMD_FRAME(12, 0),
    ANIMCMD_FRAME(14, 0),
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_FRAME(18, 0),
    // ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable025[] = {
    gRouletteGfxSpriteAnim005
};

const union AnimCmd gRouletteGfxSpriteAnim006[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_FRAME(24, 0),
    ANIMCMD_FRAME(32, 0),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable026[] = {
    gRouletteGfxSpriteAnim006
};

const union AnimCmd gRouletteGfxSpriteAnim007[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_FRAME(2, 0),
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_FRAME(6, 0),
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable027[] = {
    gRouletteGfxSpriteAnim007
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate005 = {7, 5, &gOamData_AffineOff_ObjNormal_64x32_11, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteTemplate gRouletteGfxSpriteTemplate006 = {8, 5, &gOamData_AffineOff_ObjNormal_8x16_7, gRouletteGfxSpriteAnimTable025, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteTemplate gRouletteGfxSpriteTemplate007 = {9, 5, &gOamData_AffineOff_ObjNormal_32x16_11, gRouletteGfxSpriteAnimTable026, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RouletteBgScroll};

const struct SpriteTemplate gRouletteGfxSpriteTemplate008 = {10, 3, &gOamData_AffineOff_ObjNormal_16x8_7, gRouletteGfxSpriteAnimTable027, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteTemplate gRouletteGfxSpriteTemplate009 = {11, 5, &gOamData_AffineOff_ObjNormal_32x32_8, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct OamData gOamData_AffineOff_ObjNormal_16x16_17 = {
    .shape = ST_OAM_SQUARE,
    .size = 1,
    .priority = 2
};

const struct SpriteFrameImage gRouletteGfxSpriteImageTable001[] = {
    {(void *)ewram17E00 + 0, 128},
    {(void *)ewram17E00 + 128, 128},
    {(void *)ewram17E00 + 0x100, 128},
    {(void *)ewram17E00 + 0x180, 128}
};

const union AnimCmd gRouletteGfxSpriteAnim008[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim009[] = {
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(2, 10),
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim010[] = {
    ANIMCMD_FRAME(0, 15),
    ANIMCMD_FRAME(1, 15),
    ANIMCMD_FRAME(2, 15),
    ANIMCMD_FRAME(1, 15),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim011[] = {
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim012[] = {
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim013[] = {
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim014[] = {
    ANIMCMD_FRAME(3, 0),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim015[] = {
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_END
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable028[] = {
    gRouletteGfxSpriteAnim008,
    gRouletteGfxSpriteAnim009,
    gRouletteGfxSpriteAnim010,
    gRouletteGfxSpriteAnim011,
    gRouletteGfxSpriteAnim015,
    gRouletteGfxSpriteAnim012,
    gRouletteGfxSpriteAnim013,
    gRouletteGfxSpriteAnim013,
    gRouletteGfxSpriteAnim014
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate010 = {0xffff, 2, &gOamData_AffineOff_ObjNormal_16x16_17, gRouletteGfxSpriteAnimTable028, gRouletteGfxSpriteImageTable001, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct OamData gOamData_AffineDouble_ObjNormal_64x64_5 = {
    .y = 81,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .shape = ST_OAM_SQUARE,
    .size = 3,
    .priority = 2
};

const struct CompressedSpriteSheet gRouletteCenterSpriteSheet = {
    gRouletteCenter_Gfx,
    0x800,
    6
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate011 = {6, 2, &gOamData_AffineDouble_ObjNormal_64x64_5, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallback_RotateTable};

const struct OamData gOamData_AffineOff_ObjNormal_32x32_9 = {
    .shape = ST_OAM_SQUARE,
    .size = 2,
    .priority = 2
};

const struct OamData gOamData_AffineOff_ObjNormal_32x32_10 = {
    .shape = ST_OAM_SQUARE,
    .size = 2,
    .priority = 2
};

const struct SpriteFrameImage gRouletteGfxSpriteImageTable002[] = {
    {(void *)ewram17000 + 0, 0x200},
    {(void *)ewram17000 + 0x200, 0x200},
    {(void *)ewram17000 + 0x400, 0x200},
    {(void *)ewram17000 + 0x600, 0x200},
    {(void *)ewram17000 + 0x800, 0x200},
    {(void *)ewram17000 + 0xa00, 0x200},
    {(void *)ewram17000 + 0xc00, 0x200}
};

const union AnimCmd gRouletteGfxSpriteAnim016[] = {
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    // jump here
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_JUMP(2)
};

const union AnimCmd gRouletteGfxSpriteAnim017[] = {
    ANIMCMD_FRAME(5, 10),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim018[] = {
    ANIMCMD_FRAME(5, 10, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd gRouletteGfxSpriteAnim019[] = {
    ANIMCMD_FRAME(5, 20),
    ANIMCMD_FRAME(6, 20),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim020[] = {
    ANIMCMD_FRAME(5, 20, .hFlip = TRUE),
    ANIMCMD_FRAME(6, 20, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim021[] = {
    ANIMCMD_FRAME(5, 10),
    ANIMCMD_FRAME(6, 10),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gRouletteGfxSpriteAnim022[] = {
    ANIMCMD_FRAME(5, 10, .hFlip = TRUE),
    ANIMCMD_FRAME(6, 10, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

extern const struct OamData gOamData_AffineOff_ObjNormal_32x16_12;
extern const struct OamData gOamData_AffineNormal_ObjNormal_32x16_2;
extern const struct SpriteFrameImage gRouletteGfxSpriteImageTable004[];

const union AnimCmd *const gRouletteGfxSpriteAnimTable029[] = {
    gRouletteGfxSpriteAnim016
};

const union AnimCmd *const gRouletteGfxSpriteAnimTable030[] = {
    gRouletteGfxSpriteAnim017,
    gRouletteGfxSpriteAnim018,
    gRouletteGfxSpriteAnim019,
    gRouletteGfxSpriteAnim020,
    gRouletteGfxSpriteAnim021,
    gRouletteGfxSpriteAnim022
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate012 = {0xffff, 6, &gOamData_AffineOff_ObjNormal_32x32_9, gRouletteGfxSpriteAnimTable029, gRouletteGfxSpriteImageTable002, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteTemplate gRouletteGfxSpriteTemplate013 = {
    0xffff,
    7,
    &gOamData_AffineOff_ObjNormal_32x32_10,
    gRouletteGfxSpriteAnimTable030,
    gRouletteGfxSpriteImageTable002,
    gDummySpriteAffineAnimTable,
    SpriteCallback_BirdReact
};

const struct OamData gOamData_AffineOff_ObjNormal_16x16_18 = {
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = ST_OAM_SQUARE,
    .size = 1,
    .priority = 2
};

const struct OamData gOamData_AffineOff_ObjNormal_32x16_12 = {
    .affineMode = ST_OAM_AFFINE_OFF,
    .shape = ST_OAM_H_RECTANGLE,
    .size = 2,
    .priority = 2
};

const struct OamData gOamData_AffineNormal_ObjNormal_32x16_2 = {
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .shape = ST_OAM_H_RECTANGLE,
    .size = 2,
    .priority = 2
};

const struct SpriteFrameImage gRouletteGfxSpriteImageTable003[] = {
    {(void *)ewram18000 + 0, 128}
};

const struct SpriteFrameImage gRouletteGfxSpriteImageTable004[] = {
    {(void *)ewram18000 + 128, 0x100}
};

const union AffineAnimCmd gRouletteGfxSpriteAffineAnim002[] = {
    AFFINEANIMCMD_FRAME(128, 128, 0,  0),
    AFFINEANIMCMD_FRAME(  2,   2, 0, 60),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd gRouletteGfxSpriteAffineAnim003[] = {
    AFFINEANIMCMD_FRAME(256, 256, 0,  0),
    AFFINEANIMCMD_FRAME( -2,   0, 0, 15),
    AFFINEANIMCMD_FRAME( -1,  -2, 0, 15),
    AFFINEANIMCMD_FRAME( -1,  -5, 0, 24),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gRouletteGfxSpriteAffineAnimTable002[] = {
    gRouletteGfxSpriteAffineAnim002
};

const union AffineAnimCmd *const gRouletteGfxSpriteAffineAnimTable003[] = {
    gRouletteGfxSpriteAffineAnim003
};

const union AffineAnimCmd gRouletteGfxSpriteAffineAnim004[] = {
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gRouletteGfxSpriteAffineAnimTable004[] = {
    gRouletteGfxSpriteAffineAnim004
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate014[] = {
    {0xffff, 1, &gOamData_AffineOff_ObjNormal_16x16_18, gRouletteGfxSpriteAnimTable001, gRouletteGfxSpriteImageTable003, gDummySpriteAffineAnimTable, SpriteCallbackDummy},
    {0xffff, 1, &gOamData_AffineOff_ObjNormal_32x16_12, gRouletteGfxSpriteAnimTable001, gRouletteGfxSpriteImageTable004, gDummySpriteAffineAnimTable, SpriteCallback_BallLandingSparkle}
};

const struct SpriteTemplate gRouletteGfxSpriteTemplate015 = {
    0xffff,
    1,
    &gOamData_AffineNormal_ObjNormal_32x16_2,
    gRouletteGfxSpriteAnimTable001,
    gRouletteGfxSpriteImageTable004,
    gRouletteGfxSpriteAffineAnimTable003,
    SpriteCallback_BirdReact
};

void RouletteGfx_LoadPalettes(u8 r0)
{
    if (!r0)
    {
        FreeAllSpritePalettes();
        LoadSpritePalettes(gRouletteSpritePalettes);
        LZ77UnCompWram(gRouletteTiltGfx, ewram17000);
        LZ77UnCompWram(gRouletteBallGfx, ewram17E00);
        LZ77UnCompWram(gRouletteShadowGfx, ewram18000);
    }
    else
    {
        FreeAllSpritePalettes();
    }
}

u8 RouletteGfx_CreateRotatingSprite(const struct SpriteTemplate *r0, u8 r1, u16 *r2)
{
    u16 temp;
    u8 spriteid = CreateSprite(r0, 116, 80, r0->oam->y);
    gSprites[spriteid].data[0]            = *r2;
    gSprites[spriteid].data[1]            = r1;
    gSprites[spriteid].coordOffsetEnabled = TRUE;
    gSprites[spriteid].animPaused         = TRUE;
    gSprites[spriteid].affineAnimPaused   = TRUE;
    temp = *r2;
    *r2 += 30;
    if (*r2 >= 360)
        *r2 = temp - 330;
    return spriteid;
}

void RouletteGfx_CreatePokeWinSprites(void)
{
    u8 i, j;
    u8 spriteid;
    struct SpriteSheet s;
    LZ77UnCompWram(gRouletteHeaderSpriteSheet.data, gSharedMem);
    s.data = gSharedMem;
    s.size = gRouletteHeaderSpriteSheet.size;
    s.tag  = gRouletteHeaderSpriteSheet.tag;
    LoadSpriteSheet(&s);
    LZ77UnCompWram(gRoulettePokemonIconSmallSpriteSheet.data, gSharedMem);
    s.data = gSharedMem;
    s.size = gRoulettePokemonIconSmallSpriteSheet.size;
    s.tag  = gRoulettePokemonIconSmallSpriteSheet.tag;
    LoadSpriteSheet(&s);
    for (i = 0; i < 3; i++)
    {
        u8 o = i * 24;
        for (j = 0; j < 4; j++)
        {
            spriteid = eRoulette->var3C[29 + i * 4 + j] =
                CreateSprite(&gRouletteGfxSpriteTemplate003[j], j * 24 + 148, o + 92, 30);
            gSprites[spriteid].animPaused = TRUE;
            o += 24;
            if (o > 71)
                o = 0;
        }
    }
    for (i = 0; i < 4; i++)
    {
        spriteid = eRoulette->var3C[41 + i] =
            CreateSprite(&gRouletteGfxSpriteTemplate001[i], (s16)(i * 24 + 148), 70, 30);
        gSprites[spriteid].animPaused = TRUE;
    }
    for (i = 0; i < 3; i++)
    {
        spriteid = eRoulette->var3C[45 + i] =
            CreateSprite(&gRouletteGfxSpriteTemplate002[i], 126, (s16)(i * 24 + 92), 30);
        gSprites[spriteid].animPaused = TRUE;
    }
}

void RouletteGfx_DestroyPokeWinSprites(void) //destroy all sprites at 29
{
    u8 i;
    for (i = 0; i < 12; i++)
        DestroySprite(&gSprites[eRoulette->var3C[29 + i]]);
}

void RouletteGfx_SetPokeWinVisibility(u8 r0, u8 r1)
{
    u8 i;
    switch (r0)
    {
    case 1:
        for (i = 0; i < 19; i++)
            gSprites[eRoulette->var3C[29 + i]].invisible = TRUE;
        break;
    case 0:
        for (i = 0; i < 12; i++)
        {
            if (!(eRoulette->var08 & sRouletteSlots[i].var04))
                gSprites[eRoulette->var3C[29 + i]].invisible = FALSE;
            else if(!(sRouletteSlots[i].var02 == r1))
                gSprites[eRoulette->var3C[29 + i]].invisible = TRUE;
            else
                gSprites[eRoulette->var3C[29 + i]].invisible = FALSE;
        }
        for (; i < 19; i++)
            gSprites[eRoulette->var3C[29 + i]].invisible = FALSE;
        break;
    }
}

void RouletteGfx_CreateCellSprites(void)
{
    u8 i;
    for (i = 0; i < 6; i++)
    {
        eRoulette->var3C[49 + i] = CreateSprite(&gRouletteGfxSpriteTemplate010, 116, 20, 10);
        gSprites[eRoulette->var3C[49 + i]].invisible    = TRUE;
        gSprites[eRoulette->var3C[49 + i]].data[0]      = 1;
        gSprites[eRoulette->var3C[49 + i]].callback     = SpriteCallback_RouletteBgScroll;
        gSprites[eRoulette->var3C[49 + i]].oam.priority = 1;
        StartSpriteAnim(&gSprites[eRoulette->var3C[49 + i]], 8);
    }
}

void RouletteGfx_SetCellVisibility(u8 r0, u8 r1)
{
    u8 i = 0;
    if (r0)
    {
        for ( ; i < 6; i++)
            gSprites[eRoulette->var3C[49 + i]].invisible = TRUE;
    }
    else
    {
        for ( ; i < 6; i++)
        {
            if (!(eRoulette->var0C[i]) || (i == r1))
            {
                gSprites[eRoulette->var3C[49 + i]].invisible = TRUE;
            }
            else
            {
                gSprites[eRoulette->var3C[49 + i]].invisible = FALSE;
                gSprites[eRoulette->var3C[49 + i]].x         = (sGridSelections[eRoulette->var0C[i]].var03 + 1) * 8 + 4;
                gSprites[eRoulette->var3C[49 + i]].y         = (sGridSelections[eRoulette->var0C[i]].var04 + 1) * 8 + 3;
            }
        }
    }
}

void RouletteGfx_SetFrameVisibility(u8 r0)
{
    if (!r0)
    {
        gSprites[eRoulette->var3C[48]].invisible = TRUE;
    }
    else
    {
        gSprites[eRoulette->var3C[48]].invisible = FALSE;
        gSprites[eRoulette->var3C[48]].x    = (sGridSelections[r0].var03 + 2) * 8;
        gSprites[eRoulette->var3C[48]].y    = (sGridSelections[r0].var04 + 2) * 8;
    }
}

void RouletteGfx_CreateRotatingPokeSprites(void)
{
    u8 i, j;
    u16 k;
    struct SpriteSheet s;
    LZ77UnCompWram(gRoulettePokemonIconSpriteSheet.data, gSharedMem);
    s.data = gSharedMem;
    s.size = gRoulettePokemonIconSpriteSheet.size;
    s.tag  = gRoulettePokemonIconSpriteSheet.tag;
    LoadSpriteSheet(&s);
    k = 15;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 4; j++)
        {
            u8 spriteid;
            spriteid =
                eRoulette->var3C[7 + i * 4 + j] = RouletteGfx_CreateRotatingSprite(&gRouletteGfxSpriteTemplate004[i * 4 + j], 40, &k);
            gSprites[spriteid].animPaused       = TRUE;
            gSprites[spriteid].affineAnimPaused = TRUE;
        }
    }
}

void SpriteCallback_RotatePoke(struct Sprite *sprite)
{
    s16 cos;
    s16 sin;
    u32 matrixNum;
    s16 angle = eRoulette->var24 + sprite->data[0];
    if (angle >= 360)
        angle -= 360;
    sin = Sin2(angle);
    cos = Cos2(angle);
    sprite->x2 =  sin * sprite->data[1] >> 12;
    sprite->y2 = -cos * sprite->data[1] >> 12;
    matrixNum = sprite->oam.matrixNum;
    sin /= 16;
    gOamMatrices[matrixNum].d = cos /= 16;
    gOamMatrices[matrixNum].a = cos;
    gOamMatrices[matrixNum].b = sin;
    gOamMatrices[matrixNum].c = -sin;
}

void RouletteGfx_CreateTableSprites(void)
{
    u8 i;
    for (i = 0; i < 5; i++)
    {
        struct SpriteSheet s;
        LZ77UnCompWram(gRouletteHudSpriteSheets[i].data, gSharedMem);
        s.data = gSharedMem;
        s.size = gRouletteHudSpriteSheets[i].size;
        s.tag  = gRouletteHudSpriteSheets[i].tag;
        LoadSpriteSheet(&s);
    }
    eRoulette->var3C[20] = CreateSprite(&gRouletteGfxSpriteTemplate005, 208, 16, 4);
    gSprites[eRoulette->var3C[20]].animPaused = TRUE;
    for (i = 0; i < 4; i++)
    {
        eRoulette->var3C[21 + i] = CreateSprite(&gRouletteGfxSpriteTemplate006, (s16)(i * 8 + 196), 24, 0);
        gSprites[eRoulette->var3C[21 + i]].invisible = TRUE;
        gSprites[eRoulette->var3C[21 + i]].animPaused = TRUE;
    }
    eRoulette->var3C[25] = CreateSprite(&gRouletteGfxSpriteTemplate007, 120, 68, 4);
    gSprites[eRoulette->var3C[25]].animPaused = TRUE;
    for (i = 0; i < 3; i++)
    {
        eRoulette->var3C[26 + i] = CreateSprite(&gRouletteGfxSpriteTemplate008, (s16)(i * 16 + 192), 36, 4);
        gSprites[eRoulette->var3C[26 + i]].invisible = TRUE;
        gSprites[eRoulette->var3C[26 + i]].animPaused = TRUE;
    }
    eRoulette->var3C[48] = CreateSprite(&gRouletteGfxSpriteTemplate009, 152, 96, 9);
    gSprites[eRoulette->var3C[48]].oam.priority = 1;
    gSprites[eRoulette->var3C[48]].animPaused = TRUE;
    gSprites[eRoulette->var3C[48]].invisible = TRUE;
}

void RouletteGfx_DrawCoinCount(u16 r0)
{
    u8 i;
    u16 d = 1000;
    bool8 v = FALSE;
    for (i = 0; i < 4; i++)
    {
        u8 t = r0 / d;
        gSprites[eRoulette->var3C[21 + i]].invisible = TRUE;
        if (t > 0 || v || i == 3)
        {
            gSprites[eRoulette->var3C[21 + i]].invisible = FALSE;
            gSprites[eRoulette->var3C[21 + i]].oam.tileNum =
                gSprites[eRoulette->var3C[21 + i]].sheetTileStart
                + (*gSprites[eRoulette->var3C[21 + i]].anims + t)->type;
            v = TRUE;
        }
        r0 = r0 % d;
        d = d / 10;
    }
}

u8 RouletteGfx_GetOddsTile(u8 r0)
{
    u8 t[] = {0, 1, 2, 3, 4};
    if (r0 >= 20)
        r0 = 0;
    switch (sGridSelections[r0].var01_0)
    {
    case 3:
        r0 = r0 / 5 - 1;
        if (eRoulette->var16[r0] < 4)
            return t[((vu8 *)eRoulette->var16)[r0] + 1]; // couldn't recreate redundant loads
        break;
    case 4:
        r0--;
        if (eRoulette->var12[r0] < 3)
            return t[((vu8 *)eRoulette->var12)[r0] + 2];
        break;
    case 12:
        if (!(eRoulette->var08 & sGridSelections[r0].var08))
            return t[4];
        break;
    }
    return 0;
}

void RouletteGfx_DrawOdds(u8 r0)
{
    struct Sprite *s = &gSprites[eRoulette->var3C[25]];
    s->animCmdIndex  = RouletteGfx_GetOddsTile(r0);
    s->oam.tileNum   =
        s->sheetTileStart
        + (*s->anims + s->animCmdIndex)->type;
}

void RouletteGfx_DrawRemainingBalls(u8 r0)
{
    u8 i;
    u8 t = 0;
    if (eRoulette->var19 == 1)
        t = 2;
    switch (r0)
    {
    case 6:
        for (i = 0; i < 3; i++)
        {
            gSprites[eRoulette->var3C[26 + i]].invisible = FALSE;
            gSprites[eRoulette->var3C[26 + i]].oam.tileNum =
                gSprites[eRoulette->var3C[26 + i]].sheetTileStart
                + (*gSprites[eRoulette->var3C[26 + i]].anims)->type;
        }
        break;
    case 5:
        gSprites[eRoulette->var3C[28]].oam.tileNum =
            gSprites[eRoulette->var3C[28]].sheetTileStart
            + (*gSprites[eRoulette->var3C[28]].anims + t + 1)->type;
        break;
    case 4:
        gSprites[eRoulette->var3C[28]].oam.tileNum =
            gSprites[eRoulette->var3C[28]].sheetTileStart
            + (*gSprites[eRoulette->var3C[28]].anims + t + 2)->type;
        break;
    case 3:
        gSprites[eRoulette->var3C[27]].oam.tileNum =
            gSprites[eRoulette->var3C[27]].sheetTileStart
            + (*gSprites[eRoulette->var3C[27]].anims + t + 1)->type;
        break;
    case 2:
        gSprites[eRoulette->var3C[27]].oam.tileNum =
            gSprites[eRoulette->var3C[27]].sheetTileStart
            + (*gSprites[eRoulette->var3C[27]].anims + t + 2)->type;
        break;
    case 1:
        gSprites[eRoulette->var3C[26]].oam.tileNum =
            gSprites[eRoulette->var3C[26]].sheetTileStart
            + (*gSprites[eRoulette->var3C[26]].anims + t + 1)->type;
        break;
    case 0:
    default:
        for (i = 0; i < 3; i++)
        {
            gSprites[eRoulette->var3C[26 + i]].oam.tileNum =
                gSprites[eRoulette->var3C[26 + i]].sheetTileStart
                + (*gSprites[eRoulette->var3C[26 + i]].anims + t + 2)->type;
        }
    }
}

void SpriteCallback_RouletteBgScroll(struct Sprite *sprite)
{
    sprite->x2 = eRoulette->var26;
}

void RouletteGfx_CreateBallHole(void)
{
    u8 spriteid;
    struct SpriteSheet s;
    LZ77UnCompWram(gRouletteCenterSpriteSheet.data, gSharedMem);
    s.data = gSharedMem;
    s.size = gRouletteCenterSpriteSheet.size;
    s.tag  = gRouletteCenterSpriteSheet.tag;
    LoadSpriteSheet(&s);
    spriteid = CreateSprite(&gRouletteGfxSpriteTemplate011, 116, 80, 81);
    gSprites[spriteid].data[0]            = eRoulette->var24;
    gSprites[spriteid].data[1]            = 0;
    gSprites[spriteid].animPaused         = TRUE;
    gSprites[spriteid].affineAnimPaused   = TRUE;
    gSprites[spriteid].coordOffsetEnabled = TRUE;
}

void SpriteCallback_RotateTable(struct Sprite *sprite)
{
    u32 t = sprite->oam.matrixNum;
    struct OamMatrix *m = gOamMatrices;
    m[t].d = eRoulette->var2C.a;
    m[t].a = eRoulette->var2C.a;
    m[t].b = eRoulette->var2C.b;
    m[t].c = eRoulette->var2C.c;
}

void RouletteGfx_CreateBallSprites(void)
{
    u8 i;
    for (i = 0; i < 6; i++)
    {
        u8 spriteid =
            eRoulette->var3C[i] = CreateSprite(&gRouletteGfxSpriteTemplate010, 116, 80, 57 - i);
        if (spriteid != 64)
        {
            gSprites[eRoulette->var3C[i]].invisible          = TRUE;
            gSprites[eRoulette->var3C[i]].coordOffsetEnabled = TRUE;
        }
    }
}

void RouletteGfx_ClearBallSprites(void)
{
    u8 t = eRoulette->var3C[0];
    u8 i;
    for (i = 0; i < 6; i++)
    {
        u8 j;
        gSprites[t].invisible = TRUE;
        gSprites[t].callback = &SpriteCallbackDummy;
        StartSpriteAnim(&gSprites[t], 0);
        for (j = 0; j < 8; j++)
            gSprites[t].data[j] = 0;
        t++;
    }
}

s16 RouletteGfx_GetBallRotationDelta(struct Sprite *sprite)
{
    if (eRoulette->var24 > sprite->data[3])
    {
        sprite->data[6] = 360 - eRoulette->var24 + sprite->data[3];
        if (sprite->data[6] >= 360)
            sprite->data[6] -= 360;
    }
    else
        sprite->data[6] = sprite->data[3] - eRoulette->var24;
    return sprite->data[6];
}

u8 RouletteGfx_GetBallSlot(struct Sprite *sprite)
{
    eRoulette->var7E = (u8)(((float)(s16)RouletteGfx_GetBallRotationDelta(sprite)) / 30.0f);
    return eRoulette->var7E;
}

s16 RouletteGfx_GetBallSyncOffset(struct Sprite *sprite)
{
    s16 t = RouletteGfx_GetBallRotationDelta(sprite) % 30;
    u16 z;
    if (t == 14)
    {
        z = 0;
        return sprite->data[2] = z;
    }
    else if (t > 13)
    {
        z = (u16)(43 - t);
        return sprite->data[2] = z;
    }
    else
    {
        z = (u16)(14 - t);
        return sprite->data[2] = z;
    }
}

void SpriteCallback_RotateBall(struct Sprite *sprite)
{
    s16 sin, cos;
    eRoulette->var8C += eRoulette->var90;
    eRoulette->var88 += eRoulette->var8C;
    if (eRoulette->var88 >= 360)
        eRoulette->var88 -= 360.0f;
    else if (eRoulette->var88 < 0.0f)
        eRoulette->var88 += 360.0f;
    sprite->data[3] = eRoulette->var88;
    eRoulette->var98 += eRoulette->var9C;
    eRoulette->var94 += eRoulette->var98;
    sprite->data[4] = eRoulette->var94;
    sin = Sin2(sprite->data[3]);
    cos = Cos2(sprite->data[3]);
    sprite->x2 =  sin * sprite->data[4] >> 12;
    sprite->y2 = -cos * sprite->data[4] >> 12;
    if (IsSEPlaying())
    {
        m4aMPlayPanpotControl(&gMPlayInfo_SE1, 0xffff, sprite->x2);
        m4aMPlayPanpotControl(&gMPlayInfo_SE2, 0xffff, sprite->x2);
    }
}

void SpriteCallback_SetBallPosition(struct Sprite *sprite)
{
    s16 sin, cos;
    sprite->data[3] = eRoulette->var24 + sprite->data[6];
    if (sprite->data[3] >= 360)
        sprite->data[3] -= 360;
    sin = Sin2(sprite->data[3]);
    cos = Cos2(sprite->data[3]);
    sprite->x2 =  sin * sprite->data[4] >> 12;
    sprite->y2 = -cos * sprite->data[4] >> 12;
    sprite->y2 += gSpriteCoordOffsetY;
}

void SpriteCallback_BallBounce(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    sprite->data[2]++;
    if ((u16)(sprite->data[4] + 132) > 212)
        sprite->invisible = TRUE;
    else
        sprite->invisible = FALSE;
    if (!(sprite->data[2] < 30))
    {
        if (!sprite->data[0])
        {
            if (eRoulette->var94 <= eRoulette->varA0 - 2.0f)
            {
                eRoulette->var7D = 255;
                eRoulette->var03_7 = 0;
                StartSpriteAnim(sprite, sprite->animCmdIndex + 3);
                RouletteGfx_GetBallSlot(sprite);
                sprite->data[4] = 30;
                RouletteGfx_GetBallRotationDelta(sprite);
                sprite->data[6] = (sprite->data[6] / 30) * 30 + 15;
                sprite->callback = SpriteCallback_SetBallPosition;
                m4aSongNumStartOrChange(SE_BRIDGE_WALK);
                eRoulette->var9C = eRoulette->var98 = 0.0f;
                eRoulette->var8C = -1.0f;
            }
        }
        else
        {
            if (eRoulette->var94 >= eRoulette->varA0 - 2.0f)
            {
                eRoulette->var7D = 255;
                eRoulette->var03_7 = 0;
                StartSpriteAnim(sprite, sprite->animCmdIndex + 3);
                RouletteGfx_GetBallSlot(sprite);
                sprite->data[4] = 30;
                RouletteGfx_GetBallRotationDelta(sprite);
                sprite->data[6] = (sprite->data[6] / 30) * 30 + 15;
                sprite->callback = SpriteCallback_SetBallPosition;
                m4aSongNumStartOrChange(SE_BRIDGE_WALK);
                eRoulette->var9C = eRoulette->var98 = 0.0f;
                eRoulette->var8C = -1.0f;
            }
        }
    }
}

void SpriteCallback_BallMoveToStop(struct Sprite *sprite)
{
    float f0, f1, f2;
    const struct sRouletteData003 *p;
    SpriteCallback_RotateBall(sprite);
    switch (sprite->data[3])
    {
    case 0:
        if (sprite->data[0] != 1)
        {
            f0 = ((float)sprite->data[7]);
            p = sRouletteTables;
            f1 = (f0 * ((float)(s32)p[eRoulette->var04_0].var01) + (float)((s32)p[eRoulette->var04_0].var02 - 1));
            f2 = (f0 / ((float)(s32)p[eRoulette->var04_0].var0C));
        }
        else
        {
            return;
        }
        break;
    case 180:
        if (sprite->data[0] != 0)
        {
            f0 = ((float)sprite->data[7]);
            p = sRouletteTables;
            f1 = (f0 * ((float)(s32)p[eRoulette->var04_0].var01) + (float)((s32)p[eRoulette->var04_0].var02 - 1));
            f2 = -(f0 / ((float)(s32)p[eRoulette->var04_0].var0C));
        }
        else
        {
            return;
        }
        break;
        default: return;
    }
    eRoulette->varA0 = eRoulette->var94;
    eRoulette->var98 = f2;
    eRoulette->var9C = -((f2 + f2) / f1 + (2.0f / (f1 * f1)));
    eRoulette->var8C = 0.0f;
    sprite->animPaused    = FALSE;
    sprite->animNum       = 0;
    sprite->animBeginning = TRUE;
    sprite->animEnded     = FALSE;
    sprite->callback      = SpriteCallback_BallBounce;
    sprite->data[2]       = 0;
}

void SpriteCallback_BallFall(struct Sprite *sprite)
{
    sprite->y2 = (s32)(((float)sprite->data[2]) * 0.05f * ((float)sprite->data[2])) - 45;
    sprite->data[2]++;
    if (sprite->data[2] > 29 && sprite->y2 >= 0)
    {
        eRoulette->var7D   = 255;
        eRoulette->var03_7 = FALSE;
        StartSpriteAnim(sprite, sprite->animCmdIndex + 3);
        RouletteGfx_GetBallSlot(sprite);
        sprite->data[4] = 30;
        RouletteGfx_GetBallRotationDelta(sprite);
        sprite->data[6] = (sprite->data[6] / 30) * 30 + 15;
        sprite->callback  = SpriteCallback_SetBallPosition;
        m4aSongNumStartOrChange(SE_BRIDGE_WALK);
        eRoulette->var03_6 = TRUE;
    }
}

void SpriteCallback_BallDrop(struct Sprite *sprite)
{
    if (sprite->data[2]++ < 45)
    {
        sprite->y2--;
        if (sprite->data[2] == 45)
        {
            if (gSprites[eRoulette->var3C[55]].animCmdIndex == 1)
                sprite->y2++;
        }
    }
    else
    {
        if (sprite->data[2] < sprite->data[7])
        {
            if (gSprites[eRoulette->var3C[55]].animDelayCounter == 0)
            {
                if (gSprites[eRoulette->var3C[55]].animCmdIndex == 1)
                    sprite->y2++;
                else
                    sprite->y2--;
            }
        }
        else
        {
            sprite->animPaused    = FALSE;
            sprite->animNum       = 1;
            sprite->animBeginning = TRUE;
            sprite->animEnded     = FALSE;
            sprite->data[2]       = 0;
            sprite->callback      = SpriteCallback_BallFall;
            m4aSongNumStart(SE_BALL_THROW);
        }
    }
}

void SpriteCallback_BallDropAtSide(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    switch (sprite->data[3])
    {
    case 90:
        if (sprite->data[0] != 1)
        {
            sprite->callback  = SpriteCallback_BallDrop;
            sprite->data[2] = 0;
        }
        break;
    case 270:
        if (sprite->data[0] != 0)
        {
            sprite->callback  = SpriteCallback_BallDrop;
            sprite->data[2] = 0;
        }
        break;
    }
}

void SpriteCallback_BallLanding(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    switch (eRoulette->var03_0)
    {
    default:
    case 0:
        RouletteGfx_CreateBallDropSprites(sprite);
        sprite->callback = SpriteCallback_BallMoveToStop;
        break;
    case 1:
        RouletteGfx_CreateBallArcSprites(sprite);
        sprite->callback = SpriteCallback_BallDropAtSide;
        break;
    }
}

void SpriteCallback_BallKick(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    if (sprite->data[2]-- == 16)
        eRoulette->var98 *= -1.0f;
    if (sprite->data[2] == 0)
    {
        if (!sprite->data[0])
        {
            eRoulette->var7D   = 255;
            eRoulette->var03_7 = 0;
            StartSpriteAnim(sprite, sprite->animCmdIndex + 3);
            RouletteGfx_GetBallSlot(sprite);
            sprite->data[4] = 30;
            RouletteGfx_GetBallRotationDelta(sprite);
            sprite->data[6] = (sprite->data[6] / 30) * 30 + 15;
            sprite->callback  = SpriteCallback_SetBallPosition;
            m4aSongNumStartOrChange(SE_BRIDGE_WALK);
        }
        else
        {
            sprite->animPaused = TRUE;
            m4aSongNumStart(SE_BALL_BOUNCE_1);
            RouletteGfx_SelectBallTarget(sprite);
        }
    }
}


void SpriteCallback_BallBounceStart(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    sprite->data[2] = 0;
    RouletteGfx_GetBallSlot(sprite);
    if (!(sRouletteSlots[eRoulette->var7E].var04 & eRoulette->var08))
    {
        eRoulette->var7D   = 255;
        eRoulette->var03_7 = 0;
        StartSpriteAnim(sprite, sprite->animCmdIndex + 3);
        RouletteGfx_GetBallSlot(sprite);
        sprite->data[4] = 30;
        RouletteGfx_GetBallRotationDelta(sprite);
        sprite->data[6] = (sprite->data[6] / 30) * 30 + 15;
        sprite->callback  = SpriteCallback_SetBallPosition;
        m4aSongNumStartOrChange(SE_BRIDGE_WALK);
    }
    else
    {
        u8 t;
        u32 z;
        m4aSongNumStart(SE_BALL_BOUNCE_1);
        if ((z = (Random() & 1)))
        {
            u32 o;
            eRoulette->var8C = 0.0f;
            o = (eRoulette->var7E + 1) % 12;
            t = o;
            eRoulette->var7F = o;
        }
        else
        {
            eRoulette->var8C = ({
                float f = sRouletteTables[eRoulette->var04_0].var1C;
                f * 2;
            }); // couldn't replicate loads
            t = (eRoulette->var7E + 11) % 12;
            eRoulette->var7F = eRoulette->var7E;
        }
        if (sRouletteSlots[t].var04 & eRoulette->var08)
        {
            sprite->data[0] = 1;
            sprite->data[2] = sRouletteTables[eRoulette->var04_0].var02;
        }
        else
        {
            sprite->data[0] = sRouletteSlots[t].var04 & eRoulette->var08;
            if (eRoulette->var04_0)
            {
                sprite->data[2] = sRouletteTables[eRoulette->var04_0].var01;
            }
            else
            {
                sprite->data[2] = sRouletteTables[eRoulette->var04_0].var02;
                if (z)
                {
                    eRoulette->var8C = 0.5f;
                }
                else
                {
                    eRoulette->var8C = -1.5f;
                }
            }
        }
        eRoulette->var98 = 0.085f;
        sprite->callback = SpriteCallback_BallKick;
        sprite->data[1] = 5;
    }
}

void SpriteCallback_BallDecelerate(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    if (!(eRoulette->var8C > 0.5f))
    {
        RouletteGfx_GetBallSlot(sprite);
        if (!RouletteGfx_GetBallSyncOffset(sprite))
        {
            const struct sRouletteData003 *p;
            eRoulette->var90 = 0.0f;
            p = sRouletteTables;
            eRoulette->var8C -= ((float)(p[eRoulette->var04_0].var03))
                / ((float)(s16)(p[eRoulette->var04_0].var04 + 1));
            sprite->data[1] = 4;
                sprite->callback = SpriteCallback_BallBounceStart;
        }
        else
        {
            if (eRoulette->var90 != 0.0f)
            {
                if (eRoulette->var8C < 0.0f)
                {
                    eRoulette->var90 = 0.0f;
                    eRoulette->var8C = 0.0f;
                    eRoulette->var98 /= 1.2;
                }
            }
        }
    }
}

void SpriteCallback_BallSlowDown(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    if (!(eRoulette->var94 > 40.f))
    {
        eRoulette->var98 = - (        4.0f / (float)((u16)eRoulette->var86));
        eRoulette->var90 = - (eRoulette->var8C / (float)((u16)eRoulette->var86));
        sprite->animNum       = 2;
        sprite->animBeginning = TRUE;
        sprite->animEnded     = FALSE;
        sprite->data[1]     = 3;
        sprite->callback      = SpriteCallback_BallDecelerate;
    }
}

void SpriteCallback_BallApproach(struct Sprite *sprite)
{
    SpriteCallback_RotateBall(sprite);
    if (!(eRoulette->var94 > 60.0f))
    {
        m4aSongNumStartOrChange(SE_ROULETTE_BALL2);
        eRoulette->var98 = - (                20.0f / (float)((u16)eRoulette->var84));
        eRoulette->var90 =   ((1.0f - eRoulette->var8C) / (float)((u16)eRoulette->var84));
        sprite->animNum       = 1;
        sprite->animBeginning = TRUE;
        sprite->animEnded     = FALSE;
        sprite->data[1]     = 2;
        sprite->callback      = SpriteCallback_BallSlowDown;
    }
}

void SpriteCallback_BallStart(struct Sprite *sprite)
{
    sprite->data[1] = 1;
    sprite->data[2] = 0;
    SpriteCallback_RotateBall(sprite);
    sprite->invisible = FALSE;
    sprite->callback  = SpriteCallback_BallApproach;
}

void RouletteGfx_CreateBallDropSprites(struct Sprite *sprite)
{
    u16 t;
    u8 i;
    s16 s[2][2] = {
        {116, 44},
        {116, 112}
    };
    struct Roulette *p;
    t = sprite->data[7] - 2;
    p = eRoulette;
    p->var3C[55] = CreateSprite(&gRouletteGfxSpriteTemplate012, 36, -12, 50);
    p->var3C[56] = CreateSprite(gRouletteGfxSpriteTemplate014, s[sprite->data[0]][0], s[sprite->data[0]][1], 59);
    p->var3C[57] = CreateSprite(&gRouletteGfxSpriteTemplate014[1], 36, 140, 51);
    gSprites[eRoulette->var3C[57]].oam.objMode = 1;
    for (i = 0; i < 3; i++)
    {
        gSprites[eRoulette->var3C[55 + i]].coordOffsetEnabled = FALSE;
        gSprites[eRoulette->var3C[55 + i]].invisible          = TRUE;
        gSprites[eRoulette->var3C[55 + i]].animPaused         = TRUE;
        gSprites[eRoulette->var3C[55 + i]].affineAnimPaused   = TRUE;
        gSprites[eRoulette->var3C[55 + i]].data[4]          = eRoulette->var3C[55];
        gSprites[eRoulette->var3C[55 + i]].data[5]          = eRoulette->var3C[56];
        gSprites[eRoulette->var3C[55 + i]].data[6]          = eRoulette->var3C[57];
        gSprites[eRoulette->var3C[55 + i]].data[2]          = t;
        gSprites[eRoulette->var3C[55 + i]].data[3]          = (sprite->data[7] * sRouletteTables[eRoulette->var04_0].var01) +
                                                                (sRouletteTables[eRoulette->var04_0].var02 + 0xffff);
    }
    gSprites[eRoulette->var3C[56]].coordOffsetEnabled = TRUE;
    eRoulette->var38 = sprite;
}

void RouletteGfx_CreateBallArcSprites(struct Sprite *sprite)
{
    u8 i = 0;
    s16 t;
    s16 s[2][2] = {
        {256, 84},
        {-16, 84}
    };
    const struct sRouletteData003 *p;
    t = sprite->data[7] - 2;
    eRoulette->var3C[55] = CreateSprite(&gRouletteGfxSpriteTemplate013, s[sprite->data[0]][0], s[sprite->data[0]][1], 50);
    StartSpriteAnim(&gSprites[eRoulette->var3C[55]], sprite->data[0]);
    eRoulette->var3C[56] = CreateSprite(&gRouletteGfxSpriteTemplate015, s[sprite->data[0]][0], s[sprite->data[0]][1], 51);
    gSprites[eRoulette->var3C[56]].affineAnimPaused = TRUE;
    gSprites[eRoulette->var3C[56]].animPaused       = TRUE;
    sprite->data[7] = (t * (p = sRouletteTables)[eRoulette->var04_0].var01) + (p[eRoulette->var04_0].var10 + 45);
    for (; i < 2; i++)
    {
        gSprites[eRoulette->var3C[55 + i]].data[4] = eRoulette->var3C[55];
        gSprites[eRoulette->var3C[55 + i]].data[5] = eRoulette->var3C[56];
        gSprites[eRoulette->var3C[55 + i]].data[6] = eRoulette->var3C[56];
        gSprites[eRoulette->var3C[55 + i]].data[2] = t;
        gSprites[eRoulette->var3C[55 + i]].data[3] = sprite->data[7] - 45;
    }
    eRoulette->var38 = sprite;
}

const u16 sRouletteBallTargetBlendTable[] = {
    BLDALPHA_BLEND( 7, 9),
    BLDALPHA_BLEND( 8, 8),
    BLDALPHA_BLEND( 9, 7),
    BLDALPHA_BLEND(10, 6),
    BLDALPHA_BLEND(11, 5),
    BLDALPHA_BLEND(12, 4),
    BLDALPHA_BLEND(13, 3),
    BLDALPHA_BLEND(14, 2),
    BLDALPHA_BLEND(15, 1),
    BLDALPHA_BLEND(16, 0),
};

void RouletteGfx_SelectBallTarget(struct Sprite *sprite)
{
    u8 z;
    u16 o;
    u8 h = 0;
    u8 j = 5;
    u8 p = 0;
    u8 i = 0;
    u8 val;
    u8 s[10] = {};
    u16 rand = Random();

    eRoulette->var7D = 1;
    eRoulette->var03_5 = TRUE;
    eRoulette->var03_6 = FALSE;
    eRoulette->var7E = 0xFF;
    eRoulette->var88 = sprite->data[3];
    eRoulette->var98 = 0.0f;
    eRoulette->var8C = sRouletteTables[eRoulette->var04_0].var1C;

    o = (eRoulette->var04_0 * 30 + 33) + (0x1 - eRoulette->var03_0) * 15;
    for (i = 0; i < 4; i++)
    {
        if (o < sprite->data[3] && sprite->data[3] <= o + 90)
        {
            sprite->data[0] = i / 2;
            eRoulette->var03_0 = i % 2;
            break;
        }
        if (i == 3)
        {
            sprite->data[0] = 1;
            eRoulette->var03_0 = 1;
            break;
        }
        o += 90;
    }

    if (eRoulette->var03_0)
    {
        if (sprite->data[0])
            PlayCry_Normal(SPECIES_TAILLOW, -63);
        else
            PlayCry_Normal(SPECIES_TAILLOW, 63);
    }
    else
    {
        PlayCry_Normal(SPECIES_SHROOMISH, -63);
    }

    val = 2;
    z = (eRoulette->var7F + 2) % 12;

    if (eRoulette->var03_0 == 1 && eRoulette->var04_0 == 1)
        j += 6;
    else
        j += val;

    for (i = val; i < j; i++)
    {
        if (!(eRoulette->var08 & sRouletteSlots[z].var04))
        {
            s[h++] = i;
            if (p == 0 && (sRouletteSlots[z].var04 & sGridSelections[eRoulette->var1B[eRoulette->var1A_0]].var0C))
                p = i;
        }
        z = (z + 1) % 0xC;
    }

    if ((eRoulette->var03_0 + 1) & eRoulette->var02)
    {
        if (p && (rand & 0xFF) < 0xc0)
            sprite->data[7] = p;
        else
            sprite->data[7] = s[rand % h];
    }
    else
    {
        sprite->data[7] = s[rand % h];
    }

    sprite->callback = SpriteCallback_BallLanding;
}

void SpriteCallback_BallShadowSlide(struct Sprite *sprite)
{
    if (sprite->data[1]++ >= sprite->data[3])
    {
        sprite->x -= 2;
        if (sprite->x < -16)
        {
            if (!eRoulette->var03_6)
                eRoulette->var03_6 = TRUE;
            DestroySprite(sprite);
            eRoulette->var01 = 0;
            eRoulette->var34 = sRouletteBallTargetBlendTable[0];
        }
    }
}

void SpriteCallback_BallSparkleBounce(struct Sprite *sprite)
{
    s16 t[3][4] = {
        {-1, 0, 1, 0},
        {-2, 0, 2, 0},
        {-3, 0, 3, 0}
    };
    s32 p, z;

    if (sprite->data[1]++ < sprite->data[3])
    {
        if (sprite->data[1] & 1)
        {
            gSpriteCoordOffsetY = t[sprite->data[2] / 2][sprite->data[7]];
            p = z = sprite->data[7] + 1;
            if (z < 0)
                p += 3;
            sprite->data[7] = z - ((p >> 2) * 4);
        }
        sprite->invisible ^= 1;
    }
    else
    {
        gSpriteCoordOffsetY = 0;
        gSprites[eRoulette->var3C[55]].animPaused = FALSE;
        DestroySprite(sprite);
    }
}

void SpriteCallback_BallSparkleFall(struct Sprite *sprite)
{
    float t;
    sprite->data[1]++;
    t = sprite->data[1];
    sprite->y2 = t * 0.039f * t;
    eRoulette->var34 = sRouletteBallTargetBlendTable[(eRoulette->var01 - 1) / 2];
    if (eRoulette->var01 < 19)
        eRoulette->var01++;
    if (sprite->data[1] > 60)
    {
        sprite->data[1] = 0;
        sprite->callback = SpriteCallback_BallShadowSlide;
        gSprites[sprite->data[6]].callback  = SpriteCallback_BallShadowSlide;
        gSprites[sprite->data[6]].data[1] = -2;
        gSprites[sprite->data[5]].invisible = FALSE;
        gSprites[sprite->data[5]].callback  = SpriteCallback_BallSparkleBounce;
        m4aSongNumStart(SE_M_STRENGTH);
    }
}

void SpriteCallback_BallLandingSparkle(struct Sprite *sprite)
{
    if (sprite->data[7] == 0)
    {
        register u32 t asm("r2");
        u32 z ;
        if (eRoulette->var38->data[0] == 0)
        {
            t = eRoulette->var38->data[3];
            z = sRouletteTables[eRoulette->var04_0].var08;
        }
        else
        {
            t = eRoulette->var38->data[3];
            z = sRouletteTables[eRoulette->var04_0].var08;
            z += 180;
        }
        if (t == z)
        {
            sprite->invisible = FALSE;
            sprite->data[7]++;
            m4aSongNumStart(SE_FALL);
            eRoulette->var01 = 1;
            eRoulette->var34 = sRouletteBallTargetBlendTable[0];
        }
    }
    else
    {
        u32 t, z;
        eRoulette->var34 = sRouletteBallTargetBlendTable[(eRoulette->var01 - 1) / 2];
        if (eRoulette->var01 < 19)
            eRoulette->var01++;
        if (eRoulette->var38->data[0] == 0)
        {
            t = eRoulette->var38->data[3];
            z = sRouletteTables[eRoulette->var04_0].var0A;
        }
        else
        {
            t = eRoulette->var38->data[3];
            z = sRouletteTables[eRoulette->var04_0].var0A ;
            z += 180;
        }
        if (t == z)
        {
            gSprites[sprite->data[4]].callback  = SpriteCallback_BallSparkleFall;
            gSprites[sprite->data[4]].invisible = FALSE;
            sprite->callback  = &SpriteCallbackDummy;
            sprite->data[7] = 0;
        }
    }
}

void SpriteCallback_ToggleVisibility(struct Sprite *sprite)
{
    sprite->invisible ^= 1;
}

void SpriteCallback_BirdFlyAway(struct Sprite *sprite)
{
    if (sprite->y > -16)
    {
        sprite->y--;
    }
    else
    {
        sprite->callback   = &SpriteCallbackDummy;
        sprite->invisible  = TRUE;
        sprite->animPaused = TRUE;
        m4aSongNumStop(SE_TAILLOW_WING_FLAP);
        DestroySprite(sprite);
        FreeOamMatrix(gSprites[eRoulette->var3C[56]].oam.matrixNum);
        DestroySprite(&gSprites[eRoulette->var3C[56]]);
    }
}

void SpriteCallback_BirdFlyDown(struct Sprite *sprite)
{
    if (sprite->data[1] >= 0)
    {
        sprite->data[1]--;
        sprite->y--;
        if (sprite->data[1] == 0 && sprite->animCmdIndex == 1)
            sprite->y2++;
    }
    else
    {
        if (sprite->data[3] >= 0)
        {
            sprite->data[3]--;
            if (sprite->animDelayCounter == 0)
            {
                if (sprite->animCmdIndex == 1)
                    sprite->y2++;
                else
                    sprite->y2--;
            }
        }
        else
        {
            m4aSongNumStart(SE_FALL);
            StartSpriteAnim(sprite, eRoulette->var38->data[0] + 4);
            sprite->callback = SpriteCallback_BirdFlyAway;
            gSprites[sprite->data[6]].affineAnimPaused = FALSE;
        }
    }
}

void SpriteCallback_BirdSlide(struct Sprite *sprite)
{
    s8 t[2] = {-1, 1}; //sign
    s8 z[8][2] = {
        {2,  0},
        {2,  0},
        {2, -1},
        {2, -1},
        {2, -1},
        {2, -1},
        {2, -2},
        {2, -2}
    };
    if (sprite->data[1]-- > 7)
    {
        sprite->x += t[eRoulette->var38->data[0]] * 2;
        if (IsSEPlaying())
        {
            s8 u =  -((116 - sprite->x) / 2);
            m4aMPlayPanpotControl(&gMPlayInfo_SE1, 0xffff, u);
            m4aMPlayPanpotControl(&gMPlayInfo_SE2, 0xffff, u);
        }
    }
    else
    {
        if (sprite->data[1] >= 0)
        {
            sprite->x += t[eRoulette->var38->data[0]] * z[7 - sprite->data[1]][0];
            sprite->y += z[7 - sprite->data[1]][1];
        }
        else
        {
            m4aSongNumStartOrChange(SE_TAILLOW_WING_FLAP);
            if (eRoulette->var38->data[0] == 0)
                PlayCry_Normal(SPECIES_TAILLOW, 63);
            else
                PlayCry_Normal(SPECIES_TAILLOW, -63);
            StartSpriteAnim(sprite, eRoulette->var38->data[0] + 2);
            sprite->data[1] = 45;
            sprite->callback = SpriteCallback_BirdFlyDown;
        }
    }
}

void SpriteCallback_BirdBlink(struct Sprite *sprite)
{
    s8 t[2] = {-1, 1}; //sign
    if (sprite->data[1]-- >= 0)
    {
        sprite->x += t[eRoulette->var38->data[0]] * 2;
        gSprites[sprite->data[6]].invisible ^= 1;
    }
    else
    {
        sprite->callback = SpriteCallback_ToggleVisibility;
    }
}

void SpriteCallback_BirdReact(struct Sprite *sprite)
{
    if (eRoulette->var38->data[0] == 0)
    {
        if (eRoulette->var38->data[3] == sRouletteTables[eRoulette->var04_0].var12 + 90)
        {
            gSprites[sprite->data[6]].data[1] = 52;
            gSprites[sprite->data[4]].data[1] = 52;
        }
        else
        {
            return;
        }
    }
    else
    {
        if (eRoulette->var38->data[3] == sRouletteTables[eRoulette->var04_0].var14 + 270)
        {
            gSprites[sprite->data[6]].data[1] = 46;
            gSprites[sprite->data[4]].data[1] = 46;
        }
        else
        {
            return;
        }
    }
    gSprites[sprite->data[6]].callback = SpriteCallback_BirdBlink;
    gSprites[sprite->data[4]].callback = SpriteCallback_BirdSlide;
    m4aSongNumStart(SE_FALL);
}
