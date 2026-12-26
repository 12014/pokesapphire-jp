#include "global.h"
#include "item_menu_icons.h"
#include "berry_tag_screen.h"
#include "berry.h"
#include "decompress.h"
#include "event_object_movement.h"
#include "item_menu.h"
#include "constants/items.h"
#include "item_use.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "overworld.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"

#define BERRY_TAG_ITEM_OFFSET (123)
#define BERRY_TAG_WINDOW_TEMPLATE_ID 0x30

struct BerryTagSharedOverlay
{
    /*0x00*/ u8 filler_0[0x1FFFF];
    /*0x1FFFF*/ u8 graphicsStep;
};

extern struct BerryTagSharedOverlay gSharedMem;
extern u16 gBattle_BG1_Y;

static EWRAM_DATA u8 sBerrySpriteId = 0;
static EWRAM_DATA s16 sFlavorSpriteIds[5] = {0};

extern const struct CompressedSpriteSheet gBerryCheckCircleSpriteSheet;
extern const struct CompressedSpritePalette gBerryCheckCircleSpritePalette;

extern u8 gBerryCheck_Gfx[];
extern u8 gBerryCheck_Pal[];
extern u8 gBerryTagTilemap[];
extern u8 gBerryTagTitleTilemap[];

const u8 *const gBerryFirmnessTexts[] =
{
    ContestStatsText_VerySoft,
    ContestStatsText_Soft,
    ContestStatsText_Hard,
    ContestStatsText_VeryHard,
    ContestStatsText_SuperHard,
};

static void BerryTag_MainCallback(void);
static void BerryTag_VBlankCallback(void);
static bool8 BerryTag_InitSequence(void);
static void BerryTag_SetBgRegs(void);
static bool8 BerryTag_LoadGraphicsStep(void);
static void BerryTag_FinishExit(u8 taskId);
static void BerryTag_BeginExit(u8 taskId);
static void BerryTag_InputTask(u8 taskid);
static void BerryTag_DrawBerryInfo(void);
static void BerryTag_CreateFlavorSprites(u8 berry);
static void BerryTag_DestroyFlavorSprites(void);
static void BerryTag_BeginScroll(u8 taskId, s8 direction);
static void BerryTag_ScrollTask(u8 berry);
static void HandleBagCursorPositionChange(s8 berry);
static void RedrawBerryTag(void);

static void BerryTag_MainCallback(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void BerryTag_VBlankCallback(void)
{
    REG_BG0VOFS = gBattle_BG1_Y;
    REG_BG1VOFS = gBattle_BG1_Y;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool8 BerryTag_InitSequence(void)
{
    u8 berry;
    u16 backup;

    switch (gMain.state)
    {
    case 0:
        ClearVideoCallbacks();
        MenuHelpers_ResetVideo();
        BerryTag_SetBgRegs();
        REG_BLDCNT = 0;
        gMain.state += 1;
        break;
    case 1:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = 1;
        gMain.state += 1;
        break;
    case 2:
        ResetSpriteData();
        gMain.state += 1;
        break;
    case 3:
        Text_LoadWindowTemplate(BERRY_TAG_WINDOW_TEMPLATE_ID);
        gMain.state += 1;
        break;
    case 4:
        MultistepInitMenuWindowBegin(BERRY_TAG_WINDOW_TEMPLATE_ID);
        gMain.state += 1;
        break;
    case 5:
        if (!MultistepInitMenuWindowContinue())
            break;
        gSharedMem.graphicsStep = 0;
        gMain.state += 1;
        break;
    case 6:
        if (!BerryTag_LoadGraphicsStep())
            break;
        gSharedMem.graphicsStep = 0;
        gMain.state += 1;
        break;
    case 7:
        BerryTag_DrawBerryInfo();
        gMain.state += 1;
        break;
    case 8:
        berry = gSpecialVar_ItemId + BERRY_TAG_ITEM_OFFSET;
        sBerrySpriteId = CreateBerrySprite(berry, 56, 64);
        gMain.state += 1;
        break;
    case 9:
        BerryTag_CreateFlavorSprites(gSpecialVar_ItemId + BERRY_TAG_ITEM_OFFSET);
        gMain.state += 1;
        break;
    case 10:
        backup = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = backup;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        SetVBlankCallback(BerryTag_VBlankCallback);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
        gMain.state += 1;
        break;
    case 11:
        if (Overworld_IsRecvQueueAtMax() == TRUE)
            break;
        gMain.state += 1;
        break;
    case 12:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gPaletteFade.bufferTransferDisabled = 0;
        SetMainCallback2(BerryTag_MainCallback);
        return TRUE;
    }

    return FALSE;
}

void BerryTag_InitTask(u8 taskId)
{
    do
    {
        if (BerryTag_InitSequence() == TRUE)
        {
            CreateTask(BerryTag_InputTask, 0);
            return;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void BerryTag_SetBgRegs(void)
{
    REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(5) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    gBattle_BG1_Y = 0;
}

bool8 BerryTag_LoadGraphicsStep(void)
{
    u16 i;

    switch (gSharedMem.graphicsStep)
    {
    case 0:
        LZDecompressVram(gBerryCheck_Gfx, (void *)VRAM);
        gSharedMem.graphicsStep += 1;
        break;
    case 1:
        LZDecompressVram(gBerryTagTilemap, (void *)VRAM + 0x2800);
        gSharedMem.graphicsStep += 1;
        break;
    case 2:
        LZDecompressVram(gBerryTagTitleTilemap, (void *)VRAM + 0x3000);
        gSharedMem.graphicsStep += 1;
        break;
    case 3:
        for (i = 0; i < 0x400; i++)
        {
            if (gSaveBlock2.playerGender == MALE)
                gBGTilemapBuffers[2][i] = 0x4042;
            else
                gBGTilemapBuffers[2][i] = 0x5042;
        }
        DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(VRAM + 0x3800), 0x800);
        gSharedMem.graphicsStep += 1;
        break;
    case 4:
        LoadCompressedPalette(gBerryCheck_Pal, 0, 96 * 2);
        gSharedMem.graphicsStep += 1;
        break;
    case 5:
        LoadCompressedObjectPic(&gBerryCheckCircleSpriteSheet);
        gSharedMem.graphicsStep += 1;
        break;
    case 6:
        LoadCompressedObjectPalette(&gBerryCheckCircleSpritePalette);
        gSharedMem.graphicsStep = 0;
        return TRUE;
    }

    return FALSE;
}

static void BerryTag_FinishExit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(IsValidContextMenuPos);
        FreeSpritePaletteByTagInitialize();
        FreeAndReserveObjectSpritePalettes();
        DestroyTask(taskId);
    }
}

static void BerryTag_BeginExit(u8 taskId)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = BerryTag_FinishExit;
}

static void BerryTag_InputTask(u8 taskid)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_ANY) == DPAD_UP)
            BerryTag_BeginScroll(taskid, -1);
        if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
            BerryTag_BeginScroll(taskid, 1);
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
            BerryTag_BeginExit(taskid);
    }
}

static void BerryTag_DrawBerryInfo(void)
{
    const struct Berry *berryInfo;

    berryInfo = GetBerryInfo(gSpecialVar_ItemId + BERRY_TAG_ITEM_OFFSET + 1);

    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_ItemId - FIRST_BERRY_INDEX + 1, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(gStringVar1, 12, 4);

    Menu_PrintText(berryInfo->name, 15, 4);

    Menu_PrintText(berryInfo->description1, 4, 14);
    Menu_PrintText(berryInfo->description2, 4, 16);


    Menu_PrintText(gOtherText_Size, 11, 7);
    if (berryInfo->size != 0)
    {
        ConvertIntToDecimalStringN(gStringVar1, berryInfo->size / 10, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, berryInfo->size % 10, STR_CONV_MODE_LEFT_ALIGN, 2);
        Menu_PrintText(gContestStatsText_Unknown1, 16, 7);
    }
    else
    {
        Menu_PrintText(gOtherText_ThreeQuestions2, 16, 7);
    }

    Menu_PrintText(gOtherText_Firm, 11, 9);
    if (berryInfo->firmness != 0)
        Menu_PrintText(gBerryFirmnessTexts[berryInfo->firmness - 1], 16, 9);
    else
        Menu_PrintText(gOtherText_ThreeQuestions2, 16, 9);
}

static void BerryTag_CreateFlavorSprites(u8 berry)
{
    const struct Berry *berryInfo;
    u16 i;

    berryInfo = GetBerryInfo(berry + 1);
    for (i = 0; i < 5; i++)
        sFlavorSpriteIds[i] = (u16)sFlavorSpriteIds[i] | 0xFFFF;

    // argument is the center of the circle
    if (berryInfo->spicy)
        sFlavorSpriteIds[0] = GetMenuTemplate(60);
    if (berryInfo->dry)
        sFlavorSpriteIds[1] = GetMenuTemplate(92);
    if (berryInfo->sweet)
        sFlavorSpriteIds[2] = GetMenuTemplate(124);
    if (berryInfo->bitter)
        sFlavorSpriteIds[3] = GetMenuTemplate(156);
    if (berryInfo->sour)
        sFlavorSpriteIds[4] = GetMenuTemplate(188);
}

static void BerryTag_DestroyFlavorSprites(void)
{
    u16 i;

    for (i = 0; i < 5; i++)
    {
        if (sFlavorSpriteIds[i] != -1)
        {
            DestroySprite(&gSprites[sFlavorSpriteIds[i]]);
            sFlavorSpriteIds[i] = -1;
        }
    }
}

static void BerryTag_BeginScroll(u8 taskId, s8 direction)
{
    u8 berryPocket = 3;
    s16 *data = gTasks[taskId].data;

    if (gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos == 0
     && direction < 0)
        return;
    if (gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos + 1 == gBagPocketScrollStates[berryPocket].numSlots
     && direction > 0)
        return;

    PlaySE(SE_SELECT);
    if (gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos + direction < 0)
        data[1] = -(gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos);
    else if (gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos + direction >= gBagPocketScrollStates[berryPocket].numSlots)
        data[1] = gBagPocketScrollStates[berryPocket].numSlots - gBagPocketScrollStates[berryPocket].scrollTop - gBagPocketScrollStates[berryPocket].cursorPos - 1;
    else
        data[1] = direction;

    gTasks[taskId].func = BerryTag_ScrollTask;

    if (direction < 0)
        data[0] = -16;
    else
        data[0] = 16;

}

static void BerryTag_ScrollTask(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    gBattle_BG1_Y = (gBattle_BG1_Y + taskData[0]) & 0xFF;
    if ((taskData[0] > 0 && gBattle_BG1_Y == 144)
     || (taskData[0] < 0 && gBattle_BG1_Y == 112))
    {
        HandleBagCursorPositionChange(gTasks[taskId].data[1]);
        RedrawBerryTag();
    }
    if (gBattle_BG1_Y == 0)
    {
        gTasks[taskId].data[0] = gBattle_BG1_Y;
        gTasks[taskId].data[1] = gBattle_BG1_Y;
        gTasks[taskId].func = BerryTag_InputTask;
    }
}

static void HandleBagCursorPositionChange(s8 berry)
{
    u8 berryPocket = 3;

    if (berry > 0)
    {
        if (gBagPocketScrollStates[berryPocket].cursorPos + berry > 7)
        {
            gBagPocketScrollStates[berryPocket].scrollTop += gBagPocketScrollStates[berryPocket].cursorPos - 7 + berry;
            gBagPocketScrollStates[berryPocket].cursorPos = 7;
        }
        else
        {
            gBagPocketScrollStates[berryPocket].cursorPos += berry;
        }
    }
    else
    {
        if (gBagPocketScrollStates[berryPocket].cursorPos + berry < 0)
        {
            gBagPocketScrollStates[berryPocket].scrollTop += gBagPocketScrollStates[berryPocket].cursorPos + berry;
            gBagPocketScrollStates[berryPocket].cursorPos = 0;
        }
        else
        {
            gBagPocketScrollStates[berryPocket].cursorPos += berry;
        }
    }
    gSpecialVar_ItemId = gCurrentBagPocketItemSlots[gBagPocketScrollStates[berryPocket].scrollTop + gBagPocketScrollStates[berryPocket].cursorPos].itemId;
    DestroySprite(&gSprites[sBerrySpriteId]);
    BerryTag_DestroyFlavorSprites();
    FreeSpritePaletteByTagInitialize();
}

static void RedrawBerryTag(void)
{
    Menu_EraseWindowRect(0, 4, 29, 19);
    BerryTag_DrawBerryInfo();

    // center of berry sprite
    sBerrySpriteId = CreateBerrySprite(gSpecialVar_ItemId + BERRY_TAG_ITEM_OFFSET, 56, 64);

    BerryTag_CreateFlavorSprites(gSpecialVar_ItemId + BERRY_TAG_ITEM_OFFSET);
}
