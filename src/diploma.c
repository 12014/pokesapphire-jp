#include "global.h"
#include "diploma.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "overworld.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "scanline_effect.h"

static void VBlankCB(void);
static void MainCB2(void);
static void Task_DiplomaFadeIn(u8);
static void Task_DiplomaWaitForKeyPress(u8);
static void Task_DiplomaFadeOut(u8);
static void DisplayDiplomaText(void);

static const u16 gDiplomaPalettes[][16] =
{
    INCBIN_U16("graphics/misc/diploma_national.gbapal"),
    INCBIN_U16("graphics/misc/diploma_hoenn.gbapal"),
};

static const u8 gDiplomaTilemap[] = INCBIN_U8("graphics/misc/diploma_map.bin.lz");
static const u8 gDiplomaTiles[] = INCBIN_U8("graphics/misc/diploma.4bpp.lz");

extern const u8 sDiplomaPlayerLabel[];
extern const u8 sDiplomaHonorificLabel[];
extern const u8 sDiplomaHoennDex[];
extern const u8 sDiplomaNationalDex[];
extern const u8 sDiplomaDexDescription[];
extern const u8 sDiplomaCertification[];
extern const u8 sDiplomaPlayerNameStyle[];

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_ShowDiploma(void)
{
    u32 savedIme;

    SetVBlankCallback(NULL);

    REG_DISPCNT = 0;
    REG_BG3CNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);

    LZ77UnCompVram(gDiplomaTiles, (void *)VRAM);
    LZ77UnCompVram(gDiplomaTilemap, (void *)(VRAM + 0x3000));

    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    LoadPalette(gDiplomaPalettes, 0, 64);
    Text_LoadWindowTemplate(0);
    InitMenuWindow(6);
    DisplayDiplomaText();
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

    SetVBlankCallback(VBlankCB);
    SetMainCallback2(MainCB2);

    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT512x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;

    CreateTask(Task_DiplomaFadeIn, 0);
}

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void Task_DiplomaFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_DiplomaWaitForKeyPress;
}

static void Task_DiplomaWaitForKeyPress(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskId].func = Task_DiplomaFadeOut;
    }
}

static void Task_DiplomaFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
    }
}

static void DisplayDiplomaText(void)
{
    u8 playerName[12];
    u8 i;

    Menu_PrintText(sDiplomaPlayerLabel, 8, 2);
    StringCopy(playerName, sDiplomaPlayerNameStyle);
    for (i = 0; i < 5; i++)
        playerName[i + 6] = gSaveBlock2.playerName[i];
    playerName[i + 6] = EOS;
    Menu_PrintText(playerName, 14, 2);
    Menu_PrintText(sDiplomaHonorificLabel, 19, 2);

    Menu_PrintText(sDiplomaDexDescription, 8, 6);
    if (CompletedNationalPokedex())
    {
        REG_BG3HOFS = DISPLAY_WIDTH + 16;
        Menu_PrintText(sDiplomaNationalDex, 8, 6);
    }
    else
    {
        REG_BG3HOFS = 0;
        Menu_PrintText(sDiplomaHoennDex, 8, 6);
    }
    Menu_PrintText(sDiplomaCertification, 14, 16);
}

const u8 sDiplomaPlayerLabel[] = _("{HIGHLIGHT TRANSPARENT}プレイヤー");
const u8 sDiplomaHonorificLabel[] = _("{HIGHLIGHT TRANSPARENT}さま");
const u8 sDiplomaHoennDex[] = _("{HIGHLIGHT TRANSPARENT}ホウエン");
const u8 sDiplomaNationalDex[] = _("{HIGHLIGHT TRANSPARENT}ぜんこく");
const u8 sDiplomaDexDescription[] =
    _("{HIGHLIGHT TRANSPARENT}　　　　　ポケモンずかんを\n"
      "みごと　かんせい　させた\n"
      "いだいなこうせきを　たたえ\n"
      "ここに　しょうめい　します");
const u8 sDiplomaCertification[] = _("{COLOR RED}{HIGHLIGHT TRANSPARENT}ゲームフリーク");
const u8 sDiplomaPlayerNameStyle[] = _("{COLOR RED}{HIGHLIGHT TRANSPARENT}");
const u8 sDiplomaTrailingSpaces[] = __("　　");
