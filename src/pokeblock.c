#include "global.h"
#include "overworld.h"
#include "sprite.h"
#include "script.h"
#include "strings.h"
#include "task.h"
#include "scanline_effect.h"
#include "text.h"
#include "main.h"
#include "menu.h"
#include "field_screen_effect.h"
#include "palette.h"
#include "graphics.h"
#include "decompress.h"
#include "menu_helpers.h"
#include "battle.h"
#include "item_menu.h"
#include "item_use.h"
#include "item.h"
#include "constants/items.h"
#include "sound.h"
#include "constants/songs.h"
#include "safari_zone.h"
#include "event_data.h"
#include "pokeblock.h"
#include "ewram.h"

struct UnkPokeblockStruct
{
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
};

static EWRAM_DATA u8 sPokeblockMenuLocation = 0;
static EWRAM_DATA struct UnkPokeblockStruct sPokeblockMenu = {0};
static EWRAM_DATA u8 sPokeblockMenuCount = 0;

// function declarations

void HandleBeginNormalPaletteFadeInput(u8);
void SetVerticalScrollIndicatorsFinish(u8);
void CloseTossPokeblockWindow(u8);
void PokeblockAction_UseInBattle(u8);
void PokeblockAction_UseOnPokeblockFeeder(u8);

void TossedPokeblockMessage(u8);
void StartVerticalScrollIndicatorsInitialize(u8);

static bool8 LoadPokeblockMenuGfx(void);
static void SetSaveBlockInput(void);
static void SetPokeblockMenu(void);
static void HandleIdGetNameInitialize(void);
static void HandleBasicInitMenuWindowInitialize(void);
static void HandleStateStringVar(u8);

static void Task_HandlePokeblockMenuInput(u8);

static void DrawTilemapPokeblockMenu(bool8);

static void SpriteCB_ShakePokeblockCase(struct Sprite *);

static void Task_HandlePokeblocksSwapInput(u8);
static void HandleBeginNormalPaletteFade(u8);
static void ShowPokeblockActionsWindow(u8);

static void DrawTilemapPokeblockMenuInitialize(u8, u8);
static void UpdatePokeblockSwapMenu(u8);

static void Task_HandlePokeblockActionsInput(u8);

static void HandleDoNoFuncWithInitialize(u8);

static void SetVerticalScrollIndicatorsUpdate(u8);

static const u8 *sPokeblockMenuChoiceIds;

extern void (*const sPokeblockExitCallbacks[])(void);
extern const struct MenuAction2 sPokeblockMenuActions[];
extern const struct YesNoFuncTable sPokeblockYesNoFunctions;
extern const u8 *const gPokeblockNames[];
extern const struct CompressedSpriteSheet gPokeblockDeviceSpriteSheet;
extern const struct CompressedSpritePalette gPokeblockDeviceSpritePalette;
extern const struct SpriteTemplate sPokeblockSpriteTemplate;
extern const u8 sPokeblockMenuItems01[3];
extern const u8 sPokeblockMenuItems02[2];
extern const u8 sPokeblockMenuItems03[2];
extern const union AffineAnimCmd *const gPokeblockSpriteAffineAnimTable001[];

// rodata

#define GFX_TAG_POKEBLOCK_CASE 14800

const s8 gPokeblockFlavorCompatibilityTable[] =
{
    // Cool, Beauty, Cute, Smart, Tough
          0,      0,    0,     0,     0, // Hardy
          1,      0,    0,     0,    -1, // Lonely
          1,      0,   -1,     0,     0, // Brave
          1,     -1,    0,     0,     0, // Adamant
          1,      0,    0,    -1,     0, // Naughty
         -1,      0,    0,     0,     1, // Bold
          0,      0,    0,     0,     0, // Docile
          0,      0,   -1,     0,     1, // Relaxed
          0,     -1,    0,     0,     1, // Impish
          0,      0,    0,    -1,     1, // Lax
         -1,      0,    1,     0,     0, // Timid
          0,      0,    1,     0,    -1, // Hasty
          0,      0,    0,     0,     0, // Serious
          0,     -1,    1,     0,     0, // Jolly
          0,      0,    1,    -1,     0, // Naive
         -1,      1,    0,     0,     0, // Modest
          0,      1,    0,     0,    -1, // Mild
          0,      1,   -1,     0,     0, // Quiet
          0,      0,    0,     0,     0, // Bashful
          0,      1,    0,    -1,     0, // Rash
         -1,      0,    0,     1,     0, // Calm
          0,      0,    0,     1,    -1, // Gentle
          0,      0,   -1,     1,     0, // Sassy
          0,     -1,    0,     1,     0, // Careful
          0,      0,    0,     0,     0  // Quirky
};

void (*const sPokeblockExitCallbacks[])(void) =
{
    IsValidContextMenuPos,
    CB2_ReturnToField,
    CB2_SetUpReshowBattleScreenAfterMenu2,
    CB2_ReturnToField
};

const u8 *const gPokeblockNames[] =
{
    NULL,
    ContestStatsText_RedPokeBlock,
    ContestStatsText_BluePokeBlock,
    ContestStatsText_PinkPokeBlock,
    ContestStatsText_GreenPokeBlock,
    ContestStatsText_YellowPokeBlock,
    ContestStatsText_PurplePokeBlock,
    ContestStatsText_IndigoPokeBlock,
    ContestStatsText_BrownPokeBlock,
    ContestStatsText_LiteBluePokeBlock,
    ContestStatsText_OlivePokeBlock,
    ContestStatsText_GrayPokeBlock,
    ContestStatsText_BlackPokeBlock,
    ContestStatsText_WhitePokeBlock,
    ContestStatsText_GoldPokeBlock
};

const struct MenuAction2 sPokeblockMenuActions[] =
{
    {OtherText_Use, HandleBeginNormalPaletteFadeInput},
    {OtherText_Toss, SetVerticalScrollIndicatorsFinish},
    {gOtherText_CancelNoTerminator, CloseTossPokeblockWindow},
    {OtherText_Use, PokeblockAction_UseInBattle},
    {OtherText_Use, PokeblockAction_UseOnPokeblockFeeder}
};

const u8 sPokeblockMenuItems01[] = {0, 1, 2};
const u8 sPokeblockMenuItems02[] = {3, 2};
const u8 sPokeblockMenuItems03[] = {4, 2};

const struct YesNoFuncTable sPokeblockYesNoFunctions =
{
    TossedPokeblockMessage,
    StartVerticalScrollIndicatorsInitialize
};

const u8 sPokeblockSpriteOamIndices[] = {0x16, 0x17, 0x18, 0x21, 0x2F};

const struct OamData gOamData_AffineOff_ObjNormal_64x64_10 =
{
    .size = 3,
    .priority = 2
};

const union AnimCmd gPokeblockSpriteAnim001[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 0),
    ANIMCMD_END
};

const union AnimCmd *const gPokeblockSpriteAnimTable001[] =
{
    gPokeblockSpriteAnim001
};

const union AffineAnimCmd gPokeblockSpriteAffineAnim001[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -2, 2),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gPokeblockSpriteAffineAnimTable001[] =
{
    gPokeblockSpriteAffineAnim001
};

const struct CompressedSpriteSheet gPokeblockDeviceSpriteSheet =
{
    gMenuPokeblockDevice_Gfx,
    0x800,
    GFX_TAG_POKEBLOCK_CASE
};

const struct CompressedSpritePalette gPokeblockDeviceSpritePalette =
{
    gMenuPokeblockDevice_Pal,
    GFX_TAG_POKEBLOCK_CASE
};

const struct SpriteTemplate sPokeblockSpriteTemplate =
{
    GFX_TAG_POKEBLOCK_CASE,
    GFX_TAG_POKEBLOCK_CASE,
    &gOamData_AffineOff_ObjNormal_64x64_10,
    gPokeblockSpriteAnimTable001,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

const struct Pokeblock sNewGamePokeblocks[] =
{
    { PBLOCK_CLR_RED,      20,  0,  0,  0,  0, 20 },
    { PBLOCK_CLR_BLUE,      0, 20,  0,  0,  0, 20 },
    { PBLOCK_CLR_PINK,      0,  0, 20,  0,  0, 20 },
    { PBLOCK_CLR_GREEN,     0,  0,  0, 20,  0, 20 },
    { PBLOCK_CLR_YELLOW,    0,  0,  0,  0, 20, 20 },
};

// text

static void CB2_PokeblockMenu(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB_PokeblockMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(VRAM + 0x7800), sizeof gBGTilemapBuffers[2]);
}

static bool8 InitPokeblockMenu(void)
{
    u16 ime;
    switch (gMain.state)
    {
        case  0:
            ClearVideoCallbacks();
            MenuHelpers_ResetVideo();
            REG_BG2CNT = BGCNT_SCREENBASE(15) | BGCNT_CHARBASE(3) | BGCNT_PRIORITY(2);
            REG_BLDCNT = 0;
            gMain.state++;
            break;
        case  1:
            ScanlineEffect_Stop();
            gMain.state++;
            break;
        case  2:
            ResetPaletteFade();
            gPaletteFade.bufferTransferDisabled = TRUE;
            gMain.state++;
            break;
        case  3:
            ResetSpriteData();
            gMain.state++;
            break;
        case  4:
            if (sPokeblockMenuLocation != 2)
            {
                ResetTasks();
            }
            gMain.state++;
            break;
        case  5:
            Text_LoadWindowTemplate(41);
            gMain.state++;
            break;
        case  6:
            Text_LoadWindowTemplate(42);
            gMain.state++;
            break;
        case  7:
            MultistepInitMenuWindowBegin(41);
            gMain.state++;
            break;
        case  8:
            if (MultistepInitMenuWindowContinue())
            {
                gMain.state++;
            }
            break;
        case  9:
            MultistepInitMenuWindowBegin(42);
            gMain.state++;
            break;
        case 10:
            if (MultistepInitMenuWindowContinue())
            {
                ePokeblockGfxState = 0;
                gMain.state++;
            }
            break;
        case 11:
            if (LoadPokeblockMenuGfx())
            {
                gMain.state++;
            }
            break;
        case 12:
            ClearVerticalScrollIndicatorPalettes();
            LoadScrollIndicatorPalette();
            CreateVerticalScrollIndicators(TOP_ARROW, 0xb0, 0x08);
            CreateVerticalScrollIndicators(BOTTOM_ARROW, 0xb0, 0x98);
            gMain.state++;
            break;
        case 13:
            ePokeblockCaseSpriteId = CreatePokeblockCaseSprite(0x38, 0x40, 0);
            gMain.state++;
            break;
        case 14:
            SetSaveBlockInput();
            SetPokeblockMenu();
            gMain.state++;
            break;
        case 15:
            HandleIdGetNameInitialize();
            HandleBasicInitMenuWindowInitialize();
            HandleStateStringVar(sPokeblockMenu.unk1);
            gMain.state++;
            break;
        case 16:
            ime = REG_IME;
            REG_IME = 0;
            REG_IE |= INTR_FLAG_VBLANK;
            REG_IME = ime;
            REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
            SetVBlankCallback(VBlankCB_PokeblockMenu);
            REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG2_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP;
            gMain.state++;
            break;
        case 17:
            if (Overworld_IsRecvQueueAtMax() != TRUE)
            {
                gMain.state++;
            }
            break;
        case 18:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gPaletteFade.bufferTransferDisabled = FALSE;
            SetMainCallback2(CB2_PokeblockMenu);
            return TRUE;
    }
    return FALSE;
}

void CB2_InitPokeblockMenu(void)
{
    do {
        if (InitPokeblockMenu() == TRUE)
        {
            CreateTask(Task_HandlePokeblockMenuInput, 0);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static bool8 LoadPokeblockMenuGfx(void)
{
    switch (ePokeblockGfxState)
    {
        case 0:
            LZDecompressVram(gMenuPokeblock_Gfx, BG_CHAR_ADDR(3));
            ePokeblockGfxState++;
            break;
        case 1:
            LZDecompressWram(gMenuPokeblock_Tilemap, gBGTilemapBuffers[2]);
            ePokeblockGfxState++;
            break;
        case 2:
            LoadCompressedPalette(gMenuPokeblock_Pal, 0, 0xc0);
            ePokeblockGfxState++;
            break;
        case 3:
            LoadCompressedObjectPic(&gPokeblockDeviceSpriteSheet);
            ePokeblockGfxState++;
            break;
        case 4:
            LoadCompressedObjectPalette(&gPokeblockDeviceSpritePalette);
            ePokeblockGfxState = 0;
            return TRUE;
    }
    return FALSE;
}

u8 CreatePokeblockCaseSprite(s16 x, s16 y, u8 subpriority)
{
    return CreateSprite(&sPokeblockSpriteTemplate, x, y, subpriority);
}

void InitPokeblockMenuItems(u8 a0)
{
    sPokeblockMenuLocation = a0;
    switch (sPokeblockMenuLocation)
    {
        default:
            sPokeblockMenuChoiceIds = sPokeblockMenuItems01;
            sPokeblockMenuCount = sizeof sPokeblockMenuItems01;
            break;
        case 2:
            sPokeblockMenuChoiceIds = sPokeblockMenuItems02;
            sPokeblockMenuCount = sizeof sPokeblockMenuItems02;
            break;
        case 3:
            sPokeblockMenuChoiceIds = sPokeblockMenuItems03;
            sPokeblockMenuCount = sizeof sPokeblockMenuItems03;
            break;
    }
}

void MainCallbackErBackPic(void)
{
    InitPokeblockMenuItems(2);
    SetMainCallback2(CB2_InitPokeblockMenu);
}

void OpenPokeblockCaseOnFeeder(void)
{
    InitPokeblockMenuItems(3);
    SetMainCallback2(CB2_InitPokeblockMenu);
}


static void HandleIdGetNameInitialize(void)
{
    BasicInitMenuWindow(41);
    Menu_PrintText(ItemId_GetName(ITEM_POKEBLOCK_CASE), 3, 1);
}

static void HandleBasicInitMenuWindowInitialize(void)
{
    BasicInitMenuWindow(41);
    Menu_PrintText(gContestStatsText_Spicy,   2, 13);
    Menu_PrintText(gContestStatsText_Dry,     2, 15);
    Menu_PrintText(gContestStatsText_Sweet,   2, 17);
    Menu_PrintText(gContestStatsText_Bitter,  8, 13);
    Menu_PrintText(gContestStatsText_Sour,    8, 15);
}

static void PutPokeblockListMenuString(u8 a0)
{
    u8 i;
    u8 y;

    BasicInitMenuWindow(41);
    for (i = a0; i <= a0 + 8; i++)
    {
        y = (i - a0) << 1;
        Menu_BlankWindowRect(16, y + 1, 28, y + 2);
        if (i == sPokeblockMenu.unk2)
        {
            Menu_PrintText(gContestStatsText_StowCase, 16, y + 1);
            gBGTilemapBuffers[2][(y + 1) * 32 + 25] = 5;
            gBGTilemapBuffers[2][(y + 2) * 32 + 25] = 5;
            if (i != a0 + 8)
            {
                Menu_BlankWindowRect(16, y + 3, 28, 18);
            }
            break;
        }
        Menu_PrintText(gPokeblockNames[gSaveBlock1.pokeblocks[i].color], 16, y + 1);
        gBGTilemapBuffers[2][(y + 1) * 32 + 25] = 20;
        gBGTilemapBuffers[2][(y + 2) * 32 + 25] = 21;
        ConvertIntToDecimalStringN(gStringVar1, GetHighestPokeblocksFlavorLevel(&gSaveBlock1.pokeblocks[i]), STR_CONV_MODE_LEFT_ALIGN, 3);
        Menu_PrintText(gStringVar1, 26, y + 1);
    }
}

static void HandleStateStringVar(u8 a0)
{
    PutPokeblockListMenuString(a0);
    DrawTilemapPokeblockMenu(FALSE);
}

static void SetSaveBlockInput(void)
{
    u16 i, j;
    struct Pokeblock buf;
    for (i=0; i<39; i++)
    {
        for (j=i+1; j<40; j++)
        {
            if (gSaveBlock1.pokeblocks[i].color == 0)
            {
                buf = gSaveBlock1.pokeblocks[i];
                gSaveBlock1.pokeblocks[i] = gSaveBlock1.pokeblocks[j];
                gSaveBlock1.pokeblocks[j] = buf;
            }
        }
    }
}

static void SetPokeblockMenu(void)
{
    u8 i;
    sPokeblockMenu.unk2 = 0;
    for (i=0; i<40; i++)
    {
        if (gSaveBlock1.pokeblocks[i].color != 0)
            sPokeblockMenu.unk2++;
    }
    if (sPokeblockMenu.unk2 < 8)
    {
        sPokeblockMenu.unk3 = sPokeblockMenu.unk2;
    }
    else
    {
        sPokeblockMenu.unk3 = 8;
    }
    if (sPokeblockMenu.unk1 + 8 > sPokeblockMenu.unk2 && sPokeblockMenu.unk1 != 0)
    {
        sPokeblockMenu.unk1--;
    }
}

static void DrawTilemapPokeblockMenuUpdate(u16 a0, u16 a1)
{
    u8 i;
    int y;
    for (i=0; i<14; i++)
    {
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.unk0 + 1) * 32 + (y = i + 15)] = a0;
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.unk0 + 2) * 32 + y] = a0;
    }
    if (sPokeblockMenu.unk1 + sPokeblockMenu.unk0 != sPokeblockMenu.unk2)
    {
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.unk0 + 1) * 32 + 25] = a1;
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.unk0 + 2) * 32 + 25] = a1 + 1;
    }
}

static void DrawTilemapPokeblockMenu(bool8 flag)
{
    u8 i;
    u16 v0;
    if (!flag)
    {
        DrawTilemapPokeblockMenuUpdate(0x1005, 0x1014);
    }
    else
    {
        DrawTilemapPokeblockMenuUpdate(0x2005, 0x2014);
    }
    if (sPokeblockMenu.unk1)
    {
        SetVerticalScrollIndicators(TOP_ARROW, VISIBLE);
    }
    else
    {
        SetVerticalScrollIndicators(TOP_ARROW, INVISIBLE);
    }
    if (sPokeblockMenu.unk2 > sPokeblockMenu.unk3 && sPokeblockMenu.unk1 + sPokeblockMenu.unk3 != sPokeblockMenu.unk2)
    {
        SetVerticalScrollIndicators(BOTTOM_ARROW, VISIBLE);
    }
    else
    {
        SetVerticalScrollIndicators(BOTTOM_ARROW, INVISIBLE);
    }
    for (i=0; i<5; i++)
    {
        v0 = ((i % 3) << 6) + 0x1a1 + (i / 3) * 6;
        if (sPokeblockMenu.unk0 + sPokeblockMenu.unk1 != sPokeblockMenu.unk2)
        {
            if (GetPokeblockData(&gSaveBlock1.pokeblocks[sPokeblockMenu.unk0 + sPokeblockMenu.unk1], i + 1) > 0)
            {
                gBGTilemapBuffers[2][v0] = (i << 12) + 23;
                gBGTilemapBuffers[2][v0 + 32] = (i << 12) + 24;
            }
            else
            {
                gBGTilemapBuffers[2][v0] = 15;
                gBGTilemapBuffers[2][v0 + 32] = 15;
            }
        }
        else
        {
            gBGTilemapBuffers[2][v0] = 15;
            gBGTilemapBuffers[2][v0 + 32] = 15;
        }
    }
    BasicInitMenuWindow(41);
    if (sPokeblockMenu.unk0 + sPokeblockMenu.unk1 != sPokeblockMenu.unk2)
    {
        ConvertIntToDecimalStringN(gStringVar1, GetPokeblocksFeel(&gSaveBlock1.pokeblocks[sPokeblockMenu.unk0 + sPokeblockMenu.unk1]), STR_CONV_MODE_RIGHT_ALIGN, 2);
        Menu_PrintText(gStringVar1, 11, 17);
    }
    else
    {
        Menu_EraseWindowRect(11, 17, 12, 18);
    }
}

static void MovePokeblockMenuCursor(bool8 flag)
{
    PlaySE(SE_SELECT);
    gSprites[ePokeblockCaseSpriteId].callback = SpriteCB_ShakePokeblockCase;
    DrawTilemapPokeblockMenu(flag);
}

static void Task_HandlePokeblockMenuInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_UP))
        {
            if (sPokeblockMenu.unk0 != 0)
            {
                DrawTilemapPokeblockMenuUpdate(5, 20);
                sPokeblockMenu.unk0--;
                MovePokeblockMenuCursor(FALSE);
            }
            else if (sPokeblockMenu.unk1 != 0)
            {
                sPokeblockMenu.unk1--;
                PutPokeblockListMenuString(sPokeblockMenu.unk1);
                MovePokeblockMenuCursor(FALSE);
            }
        }
        else if (JOY_REPT(DPAD_DOWN))
        {
            if (sPokeblockMenu.unk0 != sPokeblockMenu.unk3)
            {
                DrawTilemapPokeblockMenuUpdate(5, 20);
                sPokeblockMenu.unk0++;
                MovePokeblockMenuCursor(FALSE);
            }
            else if (sPokeblockMenu.unk1 + sPokeblockMenu.unk0 != sPokeblockMenu.unk2)
            {
                sPokeblockMenu.unk1++;
                PutPokeblockListMenuString(sPokeblockMenu.unk1);
                MovePokeblockMenuCursor(FALSE);
            }
        }
        else if (JOY_NEW(SELECT_BUTTON))
        {
            if (sPokeblockMenu.unk1 + sPokeblockMenu.unk0 != sPokeblockMenu.unk2)
            {
                PlaySE(SE_SELECT);
                DrawTilemapPokeblockMenu(TRUE);
                gTasks[taskId].data[0] = sPokeblockMenu.unk1 + sPokeblockMenu.unk0;
                gTasks[taskId].func = Task_HandlePokeblocksSwapInput;
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sPokeblockMenu.unk1 + sPokeblockMenu.unk0 == sPokeblockMenu.unk2)
            {
                gSpecialVar_Result = 0xffff;
                HandleBeginNormalPaletteFade(taskId);
            }
            else
            {
                ShowPokeblockActionsWindow(taskId);
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gSpecialVar_Result = 0xffff;
            HandleBeginNormalPaletteFade(taskId);
        }
    }
}

static void Task_HandlePokeblocksSwapInput(u8 taskId)
{
    if (JOY_REPT(DPAD_UP))
    {
        if (sPokeblockMenu.unk0 != 0)
        {
            DrawTilemapPokeblockMenuUpdate(5, 20);
            sPokeblockMenu.unk0--;
            MovePokeblockMenuCursor(TRUE);
            DrawTilemapPokeblockMenuInitialize(taskId, 1);
        }
        else if (sPokeblockMenu.unk1 != 0)
        {
            DrawTilemapPokeblockMenuInitialize(taskId, 0);
            sPokeblockMenu.unk1--;
            PutPokeblockListMenuString(sPokeblockMenu.unk1);
            MovePokeblockMenuCursor(TRUE);
            DrawTilemapPokeblockMenuInitialize(taskId, 1);
        }
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (sPokeblockMenu.unk0 != sPokeblockMenu.unk3)
        {
            DrawTilemapPokeblockMenuUpdate(5, 20);
            sPokeblockMenu.unk0++;
            MovePokeblockMenuCursor(TRUE);
            DrawTilemapPokeblockMenuInitialize(taskId, 1);
        }
        else if (sPokeblockMenu.unk1 + sPokeblockMenu.unk0 != sPokeblockMenu.unk2)
        {
            DrawTilemapPokeblockMenuInitialize(taskId, 0);
            sPokeblockMenu.unk1++;
            PutPokeblockListMenuString(sPokeblockMenu.unk1);
            MovePokeblockMenuCursor(TRUE);
            DrawTilemapPokeblockMenuInitialize(taskId, 1);
        }
    }
    else if (JOY_NEW(A_BUTTON) || JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawTilemapPokeblockMenuInitialize(taskId, 0);
        UpdatePokeblockSwapMenu(taskId);
        gTasks[taskId].func = Task_HandlePokeblockMenuInput;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawTilemapPokeblockMenuInitialize(taskId, 0);
        DrawTilemapPokeblockMenu(0);
        gTasks[taskId].func = Task_HandlePokeblockMenuInput;
    }
}

static void DrawTilemapPokeblockMenuInitialize(u8 taskId, u8 flag)
{
    u8 i;
    u32 x;
    s16 y;
    u16 tile;
    u16 arrowTile;

    if (!flag)
    {
        tile = 0x0005;
        arrowTile = 0x0014;
    }
    else
    {
        tile = 0x1005;
        arrowTile = 0x1014;
    }

    y = gTasks[taskId].data[0] - sPokeblockMenu.unk1;
    if ((u16)y <= 8 && y != sPokeblockMenu.unk0)
    {
        for (i=0; i<14; i++)
        {
            gBGTilemapBuffers[2][(2 * y + 1) * 32 + (x = i + 15)] = tile;
            gBGTilemapBuffers[2][(2 * y + 2) * 32 + x] = tile;
        }
        gBGTilemapBuffers[2][(2 * y + 1) * 32 + 25] = arrowTile;
        gBGTilemapBuffers[2][(2 * y + 2) * 32 + 25] = arrowTile + 1;
    }
}

static void UpdatePokeblockSwapMenu(u8 taskId)
{
    struct Pokeblock buf;
    u8 selidx = sPokeblockMenu.unk1 + sPokeblockMenu.unk0;
    if (selidx == sPokeblockMenu.unk2)
    {
        DrawTilemapPokeblockMenu(FALSE);
    }
    else
    {
        buf = gSaveBlock1.pokeblocks[selidx];
        gSaveBlock1.pokeblocks[selidx] = gSaveBlock1.pokeblocks[gTasks[taskId].data[0]];
        gSaveBlock1.pokeblocks[gTasks[taskId].data[0]] = buf;
        PutPokeblockListMenuString(sPokeblockMenu.unk1);
        DrawTilemapPokeblockMenu(FALSE);
    }
}

static void HandleBuyMenuFreeMemoryInitialize(void)
{
    DestroyVerticalScrollIndicator(TOP_ARROW);
    DestroyVerticalScrollIndicator(BOTTOM_ARROW);
    BuyMenuFreeMemory();
}

static void Task_FreeDataAndExitPokeblockCase(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sPokeblockMenuLocation == 3)
        {
            gFieldCallback = HandleOverworldPlaySpecialMap;
        }
        HandleBuyMenuFreeMemoryInitialize();
        SetMainCallback2(sPokeblockExitCallbacks[sPokeblockMenuLocation]);
        DestroyTask(taskId);
    }
}

static void HandleBeginNormalPaletteFade(u8 taskId)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    if (sPokeblockMenuLocation > 1)
    {
        gSpecialVar_ItemId = ITEM_NONE;
    }
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

static void ShowPokeblockActionsWindow(u8 taskId)
{
    int v0 = 0;
    if (sPokeblockMenuLocation > 1)
        v0 = 2;
    StopVerticalScrollIndicators(TOP_ARROW);
    StopVerticalScrollIndicators(BOTTOM_ARROW);
    BasicInitMenuWindow(42);
    Menu_DrawStdWindowFrame(7, v0 + 4, 13, 11);
    Menu_PrintItemsReordered(9, v0 + 5, sPokeblockMenuCount, sPokeblockMenuActions, sPokeblockMenuChoiceIds);
    InitMenu(8, v0 + 5, sPokeblockMenuCount, 0);
    gSpecialVar_ItemId = sPokeblockMenu.unk0 + sPokeblockMenu.unk1;
    gTasks[taskId].func = Task_HandlePokeblockActionsInput;
}

static void Task_HandlePokeblockActionsInput(u8 taskId)
{
    if (JOY_REPT(DPAD_UP))
    {
        if (Menu_GetCursorPos())
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (Menu_GetCursorPos() != sPokeblockMenuCount - 1)
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(+1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sPokeblockMenuActions[sPokeblockMenuChoiceIds[Menu_GetCursorPos()]].func(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseTossPokeblockWindow(taskId);
    }
}

static void UsePokeblockOnField(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        HandleBuyMenuFreeMemoryInitialize();
        ChooseMonToGivePokeblock(&gSaveBlock1.pokeblocks[gSpecialVar_ItemId], CB2_InitPokeblockMenu);
        DestroyTask(taskId);
    }
}

void HandleBeginNormalPaletteFadeInput(u8 taskId)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = UsePokeblockOnField;
}

static void PokeblockAction_Toss(u8 taskId)
{
    BasicInitMenuWindow(42);
    Menu_EraseWindowRect(7, 4, 13, 11);
    StringCopy(gStringVar1, gPokeblockNames[gSaveBlock1.pokeblocks[sPokeblockMenu.unk0 + sPokeblockMenu.unk1].color]);
    StringExpandPlaceholders(gStringVar4, gContestStatsText_ThrowAwayPrompt);
    DisplayItemMessageOnField(taskId, gStringVar4, HandleDoNoFuncWithInitialize, 0);
}

void SetVerticalScrollIndicatorsFinish(u8 taskId)
{
    SetVerticalScrollIndicators(BOTTOM_ARROW, INVISIBLE);
    gTasks[taskId].func = PokeblockAction_Toss;
}

static void HandleDoNoFuncWithInitialize(u8 taskId)
{
    DisplayYesNoMenu(7, 6);
    DoYesNoFuncWithChoice(taskId, &sPokeblockYesNoFunctions);
}

void TossedPokeblockMessage(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 11);
    PokeblockClearIfExists((sPokeblockMenu.unk0 + sPokeblockMenu.unk1));
    StringExpandPlaceholders(gStringVar4, gContestStatsText_WasThrownAway);
    DisplayItemMessageOnField(taskId, gStringVar4, SetVerticalScrollIndicatorsUpdate, 0);
    SetSaveBlockInput();
    SetPokeblockMenu();
}

void StartVerticalScrollIndicatorsInitialize(u8 taskId)
{
    StartVerticalScrollIndicators(TOP_ARROW);
    StartVerticalScrollIndicators(BOTTOM_ARROW);
    if (sPokeblockMenu.unk2 > sPokeblockMenu.unk3 && sPokeblockMenu.unk1 + sPokeblockMenu.unk3 != sPokeblockMenu.unk2)
    {
        SetVerticalScrollIndicators(BOTTOM_ARROW, VISIBLE);
    }
    BasicInitMenuWindow(42);
    Menu_EraseWindowRect(7, 6, 13, 11);
    Menu_EraseWindowRect(1, 14, 28, 19);
    gTasks[taskId].func = Task_HandlePokeblockMenuInput;
}

static void TossPokeblock(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        StartVerticalScrollIndicatorsInitialize(taskId);
    }
}

static void SetVerticalScrollIndicatorsUpdate(u8 taskId)
{
    BasicInitMenuWindow(41);
    HandleStateStringVar(sPokeblockMenu.unk1);
    SetVerticalScrollIndicators(BOTTOM_ARROW, INVISIBLE);
    gTasks[taskId].func = TossPokeblock;
}

void CloseTossPokeblockWindow(u8 taskId)
{
    StartVerticalScrollIndicators(TOP_ARROW);
    StartVerticalScrollIndicators(BOTTOM_ARROW);
    Menu_EraseWindowRect(7, 4, 13, 11);
    gTasks[taskId].func = Task_HandlePokeblockMenuInput;
}

void PokeblockAction_UseInBattle(u8 taskId)
{
    s16 v0 = PokeblockGetGain(GetNature(&gEnemyParty[0]), &gSaveBlock1.pokeblocks[gSpecialVar_ItemId]);
    StringCopy(gBattleTextBuff1, gPokeblockNames[gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color]);
    PokeblockClearIfExists(gSpecialVar_ItemId);
    gSpecialVar_ItemId = gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color << 8;
    if (v0 == 0)
    {
        gSpecialVar_ItemId += 1;
    }
    if (v0 > 0)
    {
        gSpecialVar_ItemId += 2;
    }
    if (v0 < 0)
    {
        gSpecialVar_ItemId += 3;
    }
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

void PokeblockAction_UseOnPokeblockFeeder(u8 taskId)
{
    SafariZoneActivatePokeblockFeeder(gSpecialVar_ItemId);
    StringCopy(gStringVar1, gPokeblockNames[gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color]);
    gSpecialVar_Result = gSpecialVar_ItemId;
    PokeblockClearIfExists(gSpecialVar_ItemId);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

static void SpriteCB_ShakePokeblockCase(struct Sprite *sprite)
{
    if (sprite->data[0] > 1)
    {
        sprite->data[0] = 0;
    }
    switch (sprite->data[0])
    {
        case 0:
            sprite->oam.affineMode = 1;
            sprite->affineAnims = gPokeblockSpriteAffineAnimTable001;
            InitSpriteAffineAnim(sprite);
            sprite->data[0] = 1;
            sprite->data[1] = 0;
            break;
        case 1:
            if (++sprite->data[1] > 11)
            {
                sprite->oam.affineMode = 0;
                sprite->data[0] = 0;
                sprite->data[1] = 0;
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->callback = SpriteCallbackDummy;
            }
            break;
    }
}

static void ClearPokeblock(u8 pokeblockIdx)
{
    gSaveBlock1.pokeblocks[pokeblockIdx].color  = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].spicy  = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].dry    = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].sweet  = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].bitter = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].sour   = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].feel   = 0;
}

void ClearPokeblocks(void)
{
    u8 pokeblockIdx;
    for (pokeblockIdx=0; pokeblockIdx<ARRAY_COUNT(gSaveBlock1.pokeblocks); pokeblockIdx++)
    {
        ClearPokeblock(pokeblockIdx);
    }
}

u8 GetHighestPokeblocksFlavorLevel(struct Pokeblock *pokeblock)
{
    u8 contestStat;
    u8 maxRating;
    u8 rating = GetPokeblockData(pokeblock, 1);
    for (contestStat=1; contestStat<5; contestStat++)
    {
        maxRating = GetPokeblockData(pokeblock, contestStat + 1);
        if (rating < maxRating)
        {
            rating = maxRating;
        }
    }
    return rating;
}

u8 GetPokeblocksFeel(struct Pokeblock *pokeblock)
{
    u8 feel = GetPokeblockData(pokeblock, 6);
    if (feel > 99)
        feel = 99;
    return feel;
}

s8 GetFirstFreePokeblockSlot(void)
{
    u8 i;
    for (i=0; i<ARRAY_COUNT(gSaveBlock1.pokeblocks); i++)
    {
        if (gSaveBlock1.pokeblocks[i].color == 0)
        {
            return i;
        }
    }
    return -1;
}

bool8 GivePokeblock(const struct Pokeblock *pokeblock)
{
    s8 idx = GetFirstFreePokeblockSlot();
    if (idx == -1)
    {
        return FALSE;
    }
    gSaveBlock1.pokeblocks[idx] = *pokeblock;
    return TRUE;
}

bool8 PokeblockClearIfExists(u8 pokeblockIdx)
{
    if (gSaveBlock1.pokeblocks[pokeblockIdx].color == 0)
    {
        return FALSE;
    }
    ClearPokeblock(pokeblockIdx);
    return TRUE;
}

s16 GetPokeblockData(const struct Pokeblock *pokeblock, u8 field)
{
    if (field == PBLOCK_COLOR)
        return pokeblock->color;
    if (field == PBLOCK_SPICY)
        return pokeblock->spicy;
    if (field == PBLOCK_DRY)
        return pokeblock->dry;
    if (field == PBLOCK_SWEET)
        return pokeblock->sweet;
    if (field == PBLOCK_BITTER)
        return pokeblock->bitter;
    if (field == PBLOCK_SOUR)
        return pokeblock->sour;
    if (field == PBLOCK_FEEL)
        return pokeblock->feel;
    return 0;
}

s16 PokeblockGetGain(u8 nature, const struct Pokeblock *pokeblock)
{
    u8 flavor;
    s16 curGain;
    s16 totalGain = 0;
    for (flavor=0; flavor<5; flavor++)
    {
        curGain = GetPokeblockData(pokeblock, flavor + 1);
        if (curGain > 0)
        {
            totalGain += curGain * gPokeblockFlavorCompatibilityTable[5 * nature + flavor];
        }
    }
    return totalGain;
}

void PokeblockCopyName(struct Pokeblock *pokeblock, u8 *dest)
{
    u8 color = GetPokeblockData(pokeblock, PBLOCK_COLOR);
    StringCopy(dest, gPokeblockNames[color]);
}

bool8 CopyMonFavoritePokeblockName(u8 nature, u8 *dest)
{
    u8 flavor;
    for (flavor=0; flavor<5; flavor++)
    {
        if (PokeblockGetGain(nature, &sNewGamePokeblocks[flavor]) > 0)
        {
            StringCopy(dest, gPokeblockNames[flavor + 1]);
            return TRUE;
        }
    }
    return FALSE;
}
