#include "global.h"
#include "constants/decorations.h"
#include "main.h"
#include "constants/event_objects.h"
#include "overworld.h"
#include "sound.h"
#include "constants/songs.h"
#include "string_util.h"
#include "menu.h"
#include "menu_helpers.h"
#include "strings.h"
#include "script.h"
#include "palette.h"
#include "field_player_avatar.h"
#include "field_camera.h"
#include "field_screen_effect.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "event_data.h"
#include "field_weather.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "shop.h"
#include "ewram.h"

EWRAM_DATA u8 *gCurDecorationItems = NULL;
EWRAM_DATA u8 sDecorationActionsCursorPos = 0;
EWRAM_DATA u8 sNumOwnedDecorationsInCurCategory = 0;
EWRAM_DATA u8 sSecretBaseItemsIndicesBuffer[16] = {0};
EWRAM_DATA u8 sPlayerRoomItemsIndicesBuffer[12] = {0};
EWRAM_DATA u8 sDecorationItemsCursorPos = 0;
EWRAM_DATA u8 sDecorationItemsVisibleRows = 0;
EWRAM_DATA u8 sDecorationItemsScrollOffset = 0;
EWRAM_DATA u8 gCurDecorationIndex = 0;
EWRAM_DATA u8 sCurDecorationCategory = 0;
EWRAM_DATA u8 sDecorMenuWindowIds[8] = {0};
EWRAM_DATA struct sDecorationData001 sPlaceDecorationGraphicsDataBuffer = {0};
EWRAM_DATA u16 sCurDecorMapX = 0;
EWRAM_DATA u16 sCurDecorMapY = 0;
EWRAM_DATA u8 sDecor_CameraSpriteObjectIdx1 = 0;
EWRAM_DATA u8 sDecorCameraObjectId = 0;
EWRAM_DATA u8 sDecorationLastDirectionMoved = 0;
EWRAM_DATA struct OamData gDecorationOamData = {0};
EWRAM_DATA struct sDecorationData002 sDecorRearrangementDataBuffer[16] = {0};
EWRAM_DATA u8 sDecorRearrangementCount = 0;

extern const struct OamData gFieldOamData_16x32;
extern const struct SubspriteTable gObjectEventSubspriteTables_16x32[];
extern const union AnimCmd *const gObjectEventImageAnimTable_Inanimate[];

#include "data/decoration/tiles.h"
#include "data/decoration/description.h"
#include "data/decoration/header.h"

const u8 *const gDecorationCategoryNames[] = {
    SecretBaseText_Desk,
    SecretBaseText_Chair,
    SecretBaseText_Plant,
    SecretBaseText_Ornament,
    SecretBaseText_Mat,
    SecretBaseText_Poster,
    SecretBaseText_Doll,
    SecretBaseText_Cushion
};

const struct MenuAction2 gDecorationCategoryActions[] = {
    {SecretBaseText_Decorate, GetNumDecorationsInInventoryInitialize},
    {SecretBaseText_PutAway, HandleFadeScreen},
    {SecretBaseText_Toss, GetNumDecorationsInInventoryUpdate},
    {gOtherText_Exit, gpu_pal_decompress_alloc_tag_and_upload}
};

const u8 *const gDecorationStorageActions[] = {
    SecretBaseText_PutOutDecor,
    SecretBaseText_StoreChosenDecor,
    SecretBaseText_ThrowAwayDecor,
    gMenuText_GoBackToPrev
};

const struct YesNoFuncTable gDecorationYesNoFunctions[] = {
    {DecorationItemsMenuAction_AttemptPlace, DecorationItemsMenuAction_Cancel},
    {DecorationItemsMenuAction_AttemptToss, DecorationItemsMenuAction_Cancel},
    {DecorationItemsMenuAction_AttemptToss, DecorationItemsMenuAction_Cancel},
    {DecorationItemsMenuAction_Trade, DecorationItemsMenuAction_Cancel}
};

const u16 gDecorationPcPalette[] = {
    RGB(24, 24, 24),
    RGB(28, 28, 28),
    RGB(31, 31, 31)
};

ALIGNED(4) const u8 sDecorationTileYIndices126[] = { 0x00, 0x01, 0x02, 0x03 };
const u8 sDecorationTileYIndices126Tail[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x08 };

const u8 sFieldPlayerMovementTable[] = {
    9, 10, 11, 12, 13,
};

const u8 sDecorationTileYIndices127[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F };

const u8 sDecorationTileYIndices128[] = { 0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x0C, 0x0D, 0x10, 0x11, 0x14, 0x15 };

const u8 sDecorationTileYIndices129[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07 };

const u8 sDecorationTileYIndices130[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F };

const u8 sDecorationTileYIndices131[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D };

const u8 sDecorationTileYIndices132[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D };

const u8 sDecorationTileYIndices133[] = { 0x00, 0x00, 0x00, 0x00 };

const u8 sDecorationTileYIndices134[] = { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01 };
const u8 sDecorationTileYIndices134Tail[] = { 0x00 };

const u8 sDecorationPaletteRotation[][2] =
{
    {0, 1},
    {1, 2},
    {2, 0},
};

const u8 sDecorationMenuPayload[] = { 0x00, 0x01, 0x01, 0x02, 0x02 };

const u8 sDecorationTileXIndices136[] = { 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07 };

const u8 sDecorationTileXIndices137[] = { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03 };

const u8 sDecorationTileXIndices138[] = { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01 };

const u8 sDecorationTileXIndices139[] = { 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02 };

const u8 sDecorationTileXIndices140[] = { 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x06, 0x06, 0x07, 0x07 };

const u8 sDecorationTileXIndices141[] = { 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x08, 0x08, 0x06, 0x06, 0x07, 0x07, 0x08, 0x08 };

const u8 sDecorationTileXIndices142[] = { 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05 };

const u8 sDecorationTileXIndices143[] = { 0x04, 0x05, 0x06, 0x07 };

const u8 sDecorationTileXIndices144[] = { 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileXIndices145[] = { 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileXIndices146[] = { 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileXIndices147[] = { 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileXIndices148[] = { 0x04, 0x05, 0x06, 0x07, 0x04, 0x05, 0x06, 0x07 };

const u8 sDecorationTileXIndices149[] = { 0x04, 0x05, 0x06, 0x07, 0x04, 0x05, 0x06, 0x07, 0x04, 0x05, 0x06, 0x07 };

const u8 sDecorationTileIndices150[] = { 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05 };

const u8 sDecorationShapeGraphicsStorage[] = { 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileIndices152[] = { 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07 };

const u8 sDecorationTileIndices153[] = { 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x06, 0x07 };

const struct sDecorationData003 gDecorationShapeGraphics[] =
{
    { sDecorationTileYIndices126,    sDecorationTileYIndices133,    sDecorationTileXIndices143, 4  },
    { sDecorationTileYIndices129,    sDecorationTileYIndices134,    sDecorationTileXIndices144, 8  },
    { sDecorationTileYIndices126Tail, sDecorationTileYIndices134Tail, sDecorationTileXIndices145, 12 },
    { sDecorationTileYIndices130,    sDecorationTileXIndices136,    sDecorationTileXIndices146, 32 },
    { sDecorationTileYIndices127,    sDecorationTileXIndices137,    sDecorationTileXIndices147, 16 },
    { sDecorationTileYIndices129,    sDecorationTileXIndices138,    sDecorationTileXIndices148, 8  },
    { sDecorationTileYIndices128,    sDecorationTileXIndices139,    sDecorationTileXIndices149, 12 },
    { sDecorationTileYIndices130,    sDecorationTileXIndices140,    sDecorationTileIndices150, 32 },
    { sDecorationTileYIndices131,    sDecorationTileXIndices141,    sDecorationTileIndices152, 36 },
    { sDecorationTileYIndices132,    sDecorationTileXIndices142,    sDecorationTileIndices153, 24 },
};

const struct sDecorationsData001 gDecorationShapeInfo[] =
{
    {0, 1, 0x78, 0x4E},
    {1, 2, 0x80, 0x4E},
    {1, 3, 0x90, 0x56},
    {1, 3, 0x90, 0x46},
    {0, 2, 0x80, 0x46},
    {2, 2, 0x78, 0x46},
    {2, 3, 0x80, 0x56},
    {2, 3, 0x80, 0x36},
    {0, 3, 0x90, 0x46},
    {1, 3, 0x90, 0x46},
};

const union AnimCmd sDecorationPlacementCursorAnim[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 0),
    ANIMCMD_END,
};

const union AnimCmd *const sDecorationPlacementCursorAnimTable[] =
{
    sDecorationPlacementCursorAnim,
};

const struct SpriteFrameImage sDecorationPlacementCursorImageTable[] =
{
    {
        .data = sPlaceDecorationGraphicsDataBuffer.image,
        .size = sizeof(sPlaceDecorationGraphicsDataBuffer.image),
    },
};

const struct SpriteTemplate sDecorationPlacementCursorSpriteTemplate =
{
    .tileTag = 0xFFFF,
    .paletteTag = 3000,
    .oam = &gDecorationOamData,
    .anims = sDecorationPlacementCursorAnimTable,
    .images = sDecorationPlacementCursorImageTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = InitializePuttingAwayCursorSprite,
};

const struct SpritePalette gDecorationCameraSpritePalette =
{
    .data = sPlaceDecorationGraphicsDataBuffer.palette,
    .tag = 3000,
};

const struct YesNoFuncTable sPlaceDecorationYesNoFunctions = {
    .yesFunc = PlaceDecoration,
    .noFunc = ContinueDecorating
};

const struct YesNoFuncTable sCancelDecoratingYesNoFunctions = {
    .yesFunc = CancelDecorating,
    .noFunc = ContinueDecorating
};

const struct YesNoFuncTable sPlacePutAwayYesNoFunctions[] = {
    {.yesFunc = AttemptPlaceDecoration, .noFunc = AttemptCancelPlaceDecoration},
    {.yesFunc = AttemptPutAwayDecoration, .noFunc = AttemptCancelPutAwayDecoration}
};

const u8 sDecorationStandElevations[] = {4, 4, 4, 4, 0, 3, 3, 0};
const u8 sDecorationSlideElevation[] = {4, 4, 4, 4, 0, 4, 3, 0};

const u16 sDecorationMalePaletteData[] = INCBIN_U16("graphics/decorations/brendan.gbapal");
const u16 sDecorationFemalePaletteData[] = INCBIN_U16("graphics/decorations/may.gbapal");

const struct YesNoFuncTable sReturnDecorationYesNoFunctions = {
    .yesFunc = PutAwayDecoration,
    .noFunc = ContinuePuttingAwayDecorations
};

const struct YesNoFuncTable sStopPuttingAwayDecorationsYesNoFunctions = {
    .yesFunc = StopPuttingAwayDecorations,
    .noFunc = ContinuePuttingAwayDecorations
};

const u32 sDecorationPutAwayCursorTiles[] = INCBIN_U32("graphics/decorations/put_away_cursor.4bpp");

const struct SpritePalette gDecorationMaleSpritePalette =
{
    .data = sDecorationMalePaletteData,
    .tag = 8,
};

const struct SpritePalette gDecorationFemaleSpritePalette =
{
    .data = sDecorationFemalePaletteData,
    .tag = 8,
};

const struct OamData sDecorationPutAwayCursorOamData =
{
    .size = 1,
    .priority = 1,
};

const union AnimCmd sDecorationPutAwayCursorAnim[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 0),
    ANIMCMD_END,
};

const union AnimCmd *const sDecorationPutAwayCursorAnimTable[] =
{
    sDecorationPutAwayCursorAnim,
};

const struct SpriteFrameImage sDecorationPutAwayCursorImageTable[] =
{
    obj_frame_tiles(sDecorationPutAwayCursorTiles),
};

const struct SpriteTemplate sDecorationPutAwayCursorSpriteTemplate =
{
    .tileTag = 0xFFFF,
    .paletteTag = 8,
    .oam = &sDecorationPutAwayCursorOamData,
    .anims = sDecorationPutAwayCursorAnimTable,
    .images = sDecorationPutAwayCursorImageTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = InitializeCameraSprite1,
};

const struct YesNoFuncTable sTossDecorationYesNoFunctions = {
    .yesFunc = TossDecoration,
    .noFunc = LoadScrollIndicatorPaletteInitialize
};

// text

extern u8 SecretBase_EventScript_PCCancel[];

void AddDecorationActionsWindow(void)
{
    LoadPaletteInitialize();
    Menu_DrawStdWindowFrame(0, 0, 10, 9);
    Menu_PrintItems(2, 1, 4, (const struct MenuAction *)gDecorationCategoryActions);
    InitMenu(1, 1, 4, sDecorationActionsCursorPos);
}

void InitDecorationActionsWindow(void)
{
    sDecorationActionsCursorPos = 0;
    LockPlayerFieldControls();
    AddDecorationActionsWindow();
    PrintCurMainMenuDescription();
}

void DecorationPC(u8 taskId)
{
    InitDecorationActionsWindow();
    gTasks[taskId].func = Task_DecorationPCProcessMenuInput;
}

void Task_SecretBasePC_Decoration(u8 taskId)
{
    DecorationPC(taskId);
    sDecorationContext.items = gSaveBlock1.secretBases[0].decorations;
    sDecorationContext.pos = gSaveBlock1.secretBases[0].decorationPos;
    sDecorationContext.size = sizeof gSaveBlock1.secretBases[0].decorations;
    sDecorationContext.isPlayerRoom = 0;
}

void DoPlayerPCDecoration(u8 taskId)
{
    DecorationPC(taskId);
    sDecorationContext.items = gSaveBlock1.playerRoomDecor;
    sDecorationContext.pos = gSaveBlock1.playerRoomDecorPos;
    sDecorationContext.size = sizeof gSaveBlock1.playerRoomDecor;
    sDecorationContext.isPlayerRoom = 1;
}

void LoadPaletteInitialize(void)
{
    u16 palettes[3];
    memcpy(palettes, gDecorationPcPalette, sizeof(palettes));
    LoadPalette(&palettes[2], 0xdf, 2);
    LoadPalette(&palettes[1], 0xd1, 2);
    LoadPalette(&palettes[0], 0xd8, 2);
}

void Task_DecorationPCProcessMenuInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_NEW(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            sDecorationActionsCursorPos = Menu_MoveCursor(-1);
            PrintCurMainMenuDescription();
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            sDecorationActionsCursorPos = Menu_MoveCursor(1);
            PrintCurMainMenuDescription();
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gDecorationCategoryActions[sDecorationActionsCursorPos].func(taskId);
        } else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gpu_pal_decompress_alloc_tag_and_upload(taskId);
        }
    }
}

void PrintCurMainMenuDescription(void)
{
    Menu_BlankWindowRect(4, 15, 25, 18);
    Menu_PrintText(gDecorationStorageActions[sDecorationActionsCursorPos], 4, 15);
}

void gpu_pal_decompress_alloc_tag_and_upload(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 10, 9);
    Menu_BlankWindowRect(4, 15, 25, 18);
    FreeSpritePaletteByTag(6);
    if (sDecorationContext.isPlayerRoom == 0)
    {
        ScriptContext_SetupScript(SecretBase_EventScript_PCCancel);
        DestroyTask(taskId);
    } else
    {
        ReshowPlayerPC(taskId);
    }
}

void HandleStateTaskIdUpdate(u8 taskId)
{
    ReinitDecorationCategoriesWindow(taskId);
}

void InitDecorationCategoriesWindow(u8 taskId)
{
    PrintCurMainMenuDescription();
    gTasks[taskId].func = Task_DecorationPCProcessMenuInput;
}

void HandleStateTaskIdInput(u8 decoCat, u8 left, u8 top, u8 palIdx) // PrintDecorationCategorySelectionMenuString
{
    PrintStringWithPalette(gDecorationCategoryNames[decoCat], palIdx, left, top);
    PrintNumberWithPalette(GetNumDecorationsInInventoryCategory(decoCat), palIdx, 2, 1, left + 6, top);
    PrintStringWithPalette(gOtherText_Slash, palIdx, left + 8, top);
    PrintNumberWithPalette(gDecorationInventories[decoCat].size, palIdx, 2, 1, left + 9, top);
}

void HandleStatePalIdx(u8 taskId) // PrintDecorationCategorySelectionMenuStrings
{
    u8 decoCat;
    Menu_DrawStdWindowFrame(0, 0, 14, 19);
    for (decoCat=0; decoCat<8; decoCat++)
    {
        if (sDecorationContext.isPlayerRoom == 1 && gTasks[taskId].data[11] == 0 && decoCat != DECORCAT_DOLL && decoCat != DECORCAT_CUSHION)
        {
            HandleStateTaskIdInput(decoCat, 2, 2 * decoCat + 1, 13); // Selectable
        } else
        {
            HandleStateTaskIdInput(decoCat, 2, 2 * decoCat + 1, 255); // Unselectable
        }
    }
    Menu_PrintText(gOtherText_Exit, 2, 17);
}

void ReinitDecorationCategoriesWindow(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    HandleStatePalIdx(taskId);
    InitMenu(1, 1, 9, sCurDecorationCategory);
    gTasks[taskId].func = SelectDecorationCategory;
}

void SelectDecorationCategory(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(-1);
        } else if (JOY_REPT(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(1);
        } else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sCurDecorationCategory = Menu_GetCursorPos();
            if (sCurDecorationCategory != 8)
            {
                sNumOwnedDecorationsInCurCategory = GetNumDecorationsInInventoryCategory(sCurDecorationCategory);
                if (sNumOwnedDecorationsInCurCategory)
                {
                    SortDecorationInventory(sCurDecorationCategory);
                    gCurDecorationItems = gDecorationInventories[sCurDecorationCategory].items;
                    InitDecorationItemsCursorPos(taskId);
                    ClearVerticalScrollIndicatorPalettes();
                    MenuHelpers_InitSpriteIds(sDecorMenuWindowIds, 8);
                    LoadScrollIndicatorPalette();
                    gTasks[taskId].func = SetTaskIdUpdate;
                } else
                {
                    Menu_EraseWindowRect(0, 0, 14, 19);
                    DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecors, HandleStateTaskIdUpdate, 0);
                }
            } else
            {
                ExitDecorationCategoriesMenu(taskId);
            }
        } else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            ExitDecorationCategoriesMenu(taskId);
        }
    }
}

void ExitDecorationCategoriesMenu(u8 taskId)
{
    if (gTasks[taskId].data[11] != 3)
    {
        ReturnToActionsMenuFromCategories(taskId);
    } else
    {
        ExitTraderMenu(taskId);
    }
}

void ReturnToActionsMenuFromCategories(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 14, 19);
    if (gTasks[taskId].data[11] != 2)
    {
        AddDecorationActionsWindow();
        Menu_DisplayDialogueFrame();
        PrintCurMainMenuDescription();
        gTasks[taskId].func = Task_DecorationPCProcessMenuInput;
    } else
    {
        Shop_RunExitSellMenuTask(taskId);
    }
}

void ShowDecorationCategoriesWindow(u8 taskId)
{
    gTasks[taskId].data[11] = 3;
    sCurDecorationCategory = 0;
    ReinitDecorationCategoriesWindow(taskId);
}

void CopyDecorationCategoryName(u8 *dest, u8 decClass)
{
    StringCopy(dest, gDecorationCategoryNames[decClass]);
}

void InitMenuUpdate(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);

    AddDecorationItemsWindow(taskId);
    HandleMenuDrawStdWindowUpdate(sCurDecorationCategory);

    PrintDecorationItemDescription(sDecorationItemsCursorPos + sDecorationItemsScrollOffset);
    InitMenu(1, 2, sDecorationItemsVisibleRows + 1, sDecorationItemsCursorPos);
}

void SetTaskIdUpdate(u8 taskId)
{
    InitMenuUpdate(taskId);
    gTasks[taskId].func = HandleFunc;
}

void InitDecorationItemsMenuLimits(u8 taskId /*r8*/, s8 cursorVector /*r5*/, s8 bgVector /*r7*/)
{
    PlaySE(SE_SELECT);
    if (cursorVector != 0)
    {
        sDecorationItemsCursorPos = Menu_MoveCursor(cursorVector);
    }
    if (bgVector != 0)
    {
        sDecorationItemsScrollOffset += bgVector;
        PrintDecorationItemMenuItems(taskId, 1);
    }
    if (sDecorationItemsCursorPos + sDecorationItemsScrollOffset != sNumOwnedDecorationsInCurCategory)
    {
        PrintDecorationItemDescription(sDecorationItemsCursorPos + sDecorationItemsScrollOffset);
    } else
    {
        Menu_EraseWindowRect(16, 12, 29, 19);
    }
}

void HandleFunc(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPT(DPAD_ANY) == DPAD_UP)
        {
            if (sDecorationItemsCursorPos != 0)
            {
                InitDecorationItemsMenuLimits(taskId, -1, 0);
            } else if (sDecorationItemsScrollOffset != 0)
            {
                InitDecorationItemsMenuLimits(taskId, 0, -1);
            }
        }
        if (JOY_REPT(DPAD_ANY) == DPAD_DOWN)
        {
            if (sDecorationItemsCursorPos != sDecorationItemsVisibleRows)
            {
                InitDecorationItemsMenuLimits(taskId, 1, 0);
            } else if (sDecorationItemsScrollOffset + sDecorationItemsCursorPos != sNumOwnedDecorationsInCurCategory)
            {
                InitDecorationItemsMenuLimits(taskId, 0, 1);
            }
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gCurDecorationIndex = sDecorationItemsCursorPos + sDecorationItemsScrollOffset;
            if (gCurDecorationIndex == sNumOwnedDecorationsInCurCategory)
            {
                gDecorationYesNoFunctions[gTasks[taskId].data[11]].noFunc(taskId);
            } else
            {
                gDecorationYesNoFunctions[gTasks[taskId].data[11]].yesFunc(taskId);
            }
        } else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gDecorationYesNoFunctions[gTasks[taskId].data[11]].noFunc(taskId);
        }
    }
}

void PrintDecorationItemMenuItems(u8 taskId, u8 updateLayout)
{
    u16 i;
    u16 j;

    if (sDecorationItemsScrollOffset != 0 || (DestroyVerticalScrollIndicator(TOP_ARROW), sDecorationItemsScrollOffset != 0))
    {
        CreateVerticalScrollIndicators(TOP_ARROW, 0x3c, 0x08);
    }
    if (sDecorationItemsScrollOffset + 7 == sNumOwnedDecorationsInCurCategory)
    {
        DestroyVerticalScrollIndicator(BOTTOM_ARROW);
    }
    if (sDecorationItemsScrollOffset + 7 < sNumOwnedDecorationsInCurCategory)
    {
        CreateVerticalScrollIndicators(BOTTOM_ARROW, 0x3c, 0x98);
    }
    for (i=sDecorationItemsScrollOffset; i<sDecorationItemsScrollOffset+8; i++)
    {
        u8 *indicatorPtr = sDecorMenuWindowIds;
        u8 *scrollPos = &sDecorationItemsScrollOffset;

        if (indicatorPtr[i - *scrollPos])
        {
            DestroyScrollIndicatorSprite(&indicatorPtr[i - *scrollPos]);
        }
        if (updateLayout == 1)
        {
            Menu_BlankWindowRect(2, 2 * (i - *scrollPos) + 2, 13, 2 * (i - *scrollPos) + 3);
        }
        if (i == sNumOwnedDecorationsInCurCategory)
        {
            Menu_PrintText(gOtherText_Exit, 2, 2 * (i - *scrollPos) + 2);
            break;
        }
        if (gCurDecorationItems[i])
        {
            if (sDecorationContext.isPlayerRoom == 1 && sCurDecorationCategory != DECORCAT_DOLL && sCurDecorationCategory != DECORCAT_CUSHION && gTasks[taskId].data[11] == 0)
            {
                PrintStringWithPalette(gDecorations[gCurDecorationItems[i]].name, 13, 2, 2 * (i - *scrollPos) + 2);
            } else
            {
                Menu_PrintText(gDecorations[gCurDecorationItems[i]].name, 2, 2 * (i - *scrollPos) + 2);
            }
            for (j=0; j<16; j++)
            {
                if (sSecretBaseItemsIndicesBuffer[j] - 1 == i)
                {
                    CreateScrollIndicatorSprite(4, sDecorMenuWindowIds + (i - *scrollPos), 0x6c, (i - *scrollPos) * 16 + 24);
                    break;
                }
            }
            for (j=0; j<12; j++)
            {
                if (sPlayerRoomItemsIndicesBuffer[j] - 1 == i)
                {
                    CreateScrollIndicatorSprite(5, sDecorMenuWindowIds + (i - *scrollPos), 0x6c, (i - *scrollPos) * 16 + 24);
                    break;
                }
            }
        }
    }
}

void AddDecorationItemsWindow(u8 taskId)
{
    Menu_DrawStdWindowFrame(0, 0, 14, 19);
    PrintDecorationItemMenuItems(taskId, 0);
}

void HandleMenuDrawStdWindowUpdate(u8 decoCat)
{
    Menu_DrawStdWindowFrame(17, 0, 29, 3);
    HandleStateTaskIdInput(decoCat, 18, 1, 0xff);
}

void PrintDecorationItemDescription(u8 decoCat)
{
    Menu_DrawStdWindowFrame(16, 12, 29, 19);
    Menu_PrintText(gDecorations[gCurDecorationItems[decoCat]].description, 17, 13);
}

void HandleMenuEraseWindowRectCleanup(void)
{
    Menu_EraseWindowRect(17, 0, 29, 3);
    Menu_EraseWindowRect(16, 12, 29, 19);
}

void LoadScrollIndicatorPaletteInitialize(u8 taskId)
{
    LoadScrollIndicatorPalette();
    gTasks[taskId].func = SetTaskIdUpdate;
}

bool8 IsDecorationIndexInSecretBase(u8 a0)
{
    u8 i;
    for (i=0; i<16; i++)
    {
        if (sSecretBaseItemsIndicesBuffer[i] == a0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

void IdentifyOwnedDecorationsCurrentlyInUseInternal(u8 taskId)
{
    u16 i;
    u16 j;
    u16 k;
    u16 cnt;
    cnt = 0;
    for (i=0; i<16; i++)
    {
        sSecretBaseItemsIndicesBuffer[i] = 0;
        if (i < 12)
        {
            sPlayerRoomItemsIndicesBuffer[i] = 0;
        }
    }
    for (i=0; i<16; i++)
    {
        if (gSaveBlock1.secretBases[0].decorations[i] != 0)
        {
            for (j=0; j<gDecorationInventories[sCurDecorationCategory].size; j++)
            {
                if (gCurDecorationItems[j] == gSaveBlock1.secretBases[0].decorations[i])
                {
                    for (k=0; k<cnt && sSecretBaseItemsIndicesBuffer[k]!=j+1; k++);
                    if (k == cnt)
                    {
                        sSecretBaseItemsIndicesBuffer[cnt] = j+1;
                        cnt++;
                        break;
                    }
                }
            }
        }
    }
    for (i=0; i<12; i++)
    {
        if (gSaveBlock1.playerRoomDecor[i] != 0)
        {
            for (j=0; j<gDecorationInventories[sCurDecorationCategory].size; j++)
            {
                if (gCurDecorationItems[j] == gSaveBlock1.playerRoomDecor[i] && !IsDecorationIndexInSecretBase(j + 1))
                {
                    for (k=0; k<cnt && sPlayerRoomItemsIndicesBuffer[k]!=j+1; k++);
                    if (k == cnt)
                    {
                        sPlayerRoomItemsIndicesBuffer[cnt] = j+1;
                        cnt++;
                        break;
                    }
                }
            }
        }
    }
}

void InitDecorationItemsVisibleRows(void)
{
    if (sNumOwnedDecorationsInCurCategory <= 7)
    {
        sDecorationItemsVisibleRows = sNumOwnedDecorationsInCurCategory;
    } else
    {
        sDecorationItemsVisibleRows = 7;
    }
}

void InitDecorationItemsCursorPos(u8 taskId)
{
    IdentifyOwnedDecorationsCurrentlyInUseInternal(taskId);
    InitDecorationItemsVisibleRows();
    sDecorationItemsCursorPos = 0;
    sDecorationItemsScrollOffset = 0;
}

void DestroyScrollIndicatorSpritesInitialize(void)
{
    DestroyScrollIndicatorSprites(sDecorMenuWindowIds, 8);
    DestroyVerticalScrollIndicator(TOP_ARROW);
    DestroyVerticalScrollIndicator(BOTTOM_ARROW);
    Menu_EraseWindowRect(0, 0, 14, 19);
}

bool8 IsSelectedDecorInThePC(void)
{
    u16 i;
    int v0;
    for (i=0; i<16; i++)
    {
        v0 = sDecorationItemsScrollOffset + sDecorationItemsCursorPos + 1;
        if (sSecretBaseItemsIndicesBuffer[i] == v0 || (i < 12 && sPlayerRoomItemsIndicesBuffer[i] == v0))
        {
            return FALSE;
        }
    }
    return TRUE;
}

void ReturnToDecorationItemsAfterInvalidSelection(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        LoadScrollIndicatorPalette();
        gTasks[taskId].func = SetTaskIdUpdate;
    }
}

void HandleMenuEraseWindowRectUpdate(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 14, 19);
    ReinitDecorationCategoriesWindow(taskId);
}

void DecorationItemsMenuAction_Cancel(u8 taskId)
{
    DestroyScrollIndicatorSprites(sDecorMenuWindowIds, 8);
    DestroyVerticalScrollIndicator(TOP_ARROW);
    DestroyVerticalScrollIndicator(BOTTOM_ARROW);
    BuyMenuFreeMemory();
    gTasks[taskId].func = HandleMenuEraseWindowRectUpdate;
}

void SortDecorationInventoryInitialize(u8 taskId)
{
    sNumOwnedDecorationsInCurCategory--;
    if (sDecorationItemsScrollOffset + 7 > sNumOwnedDecorationsInCurCategory && sDecorationItemsScrollOffset != 0)
    {
        sDecorationItemsScrollOffset--;
    }
    SortDecorationInventory(sCurDecorationCategory);
    IdentifyOwnedDecorationsCurrentlyInUseInternal(taskId);
    InitDecorationItemsVisibleRows();
}

void SetInitialPositions(u8 taskId)
{
    gTasks[taskId].data[3] = gSaveBlock1.pos.x;
    gTasks[taskId].data[4] = gSaveBlock1.pos.y;
    PlayerGetDestCoords(&gTasks[taskId].data[0], &gTasks[taskId].data[1]);
}

void WarpToInitialPosition(u8 taskId)
{
    DrawWholeMapView();
    Overworld_SetWarpDestination(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum, -1, gTasks[taskId].data[3], gTasks[taskId].data[4]);
    WarpIntoMap();
}
void GetNumDecorationsInInventoryInitialize(u8 taskId)
{
    if (!GetNumDecorationsInInventory())
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecors, InitDecorationCategoriesWindow, 0);
    } else
    {
        gTasks[taskId].data[11] = 0;
        sCurDecorationCategory = 0;
        ReinitDecorationCategoriesWindow(taskId);
    }
}

u16 GetDecorationElevation(u8 decoId, u8 a1)
{
    u16 retval;
    retval = 0xffff;

    switch (decoId)
    {
        case DECOR_STAND:
            retval = sDecorationStandElevations[a1] << 12;
            return retval;
        case DECOR_SLIDE:
            retval = sDecorationSlideElevation[a1] << 12;
            return retval;
        default:
            return retval;
    }
}

void ShowDecorationOnMap_(u16 mapX, u16 mapY, u8 decWidth, u8 decHeight, u16 decIdx)
{
    u16 i;
    u16 j;
    u16 behavior;
    u16 collision;
    u16 v0;
    u16 v1;
    s16 x;
    s16 decBottom;

    for (i=0; i<decHeight; i++)
    {
        decBottom = mapY - decHeight + 1 + i;
        for (j=0; j<decWidth; j++)
        {
            x = mapX + j;
            behavior = GetMetatileAttributesById(0x200 + gDecorations[decIdx].tiles[i * decWidth + j]);
            if (MetatileBehavior_IsSecretBaseImpassable(behavior) == TRUE || (gDecorations[decIdx].permission != DECORPERM_PASS_FLOOR && (behavior >> 12) != 0))
                collision = 0xc00; // impassable collision
            else
                collision = 0x000; // passable collision

            if (gDecorations[decIdx].permission != DECORPERM_NA_WALL && MetatileBehavior_IsSecretBaseNorthWall(MapGridGetMetatileBehaviorAt(x, decBottom)) == 1)
                v0 = 1;
            else
                v0 = 0;

            v1 = GetDecorationElevation(gDecorations[decIdx].id, i * decWidth + j);
            if (v1 != 0xffff)
            {
                MapGridSetMetatileEntryAt(x, decBottom, (gDecorations[decIdx].tiles[i * decWidth + j] + (0x200 | v0)) | collision | v1);
            } else
            {
                MapGridSetMetatileIdAt(x, decBottom, (gDecorations[decIdx].tiles[i * decWidth + j] + (0x200 | v0)) | collision);
            }
        }
    }
}

void ShowDecorationOnMap(u16 mapX, u16 mapY, u16 decIdx)
{
    switch (gDecorations[decIdx].shape)
    {
        case DECORSHAPE_1x1:
            ShowDecorationOnMap_(mapX, mapY, 1, 1, decIdx);
            break;
        case DECORSHAPE_2x1:
            ShowDecorationOnMap_(mapX, mapY, 2, 1, decIdx);
            break;
        case DECORSHAPE_3x1: // unused
            ShowDecorationOnMap_(mapX, mapY, 3, 1, decIdx);
            break;
        case DECORSHAPE_4x2:
            ShowDecorationOnMap_(mapX, mapY, 4, 2, decIdx);
            break;
        case DECORSHAPE_2x2:
            ShowDecorationOnMap_(mapX, mapY, 2, 2, decIdx);
            break;
        case DECORSHAPE_1x2:
            ShowDecorationOnMap_(mapX, mapY, 1, 2, decIdx);
            break;
        case DECORSHAPE_1x3: // unused
            ShowDecorationOnMap_(mapX, mapY, 1, 3, decIdx);
            break;
        case DECORSHAPE_2x4:
            ShowDecorationOnMap_(mapX, mapY, 2, 4, decIdx);
            break;
        case DECORSHAPE_3x3:
            ShowDecorationOnMap_(mapX, mapY, 3, 3, decIdx);
            break;
        case DECORSHAPE_3x2:
            ShowDecorationOnMap_(mapX, mapY, 3, 2, decIdx);
            break;
    }
}

void SetDecoration(void)
{
    u8 i;
    u8 j;
    for (i=0; i<14; i++)
    {
        if (FlagGet(i + FLAG_DECORATION_2) == 1)
        {
            FlagClear(i + FLAG_DECORATION_2);
            for (j=0; j<gMapHeader.events->objectEventCount; j++)
            {
                if (gMapHeader.events->objectEvents[j].flagId == i + FLAG_DECORATION_2)
                {
                    break;
                }
            }
            VarSet(0x3f20 + gMapHeader.events->objectEvents[j].graphicsId, sPlaceDecorationGraphicsDataBuffer.decoration->tiles[0]);
            gSpecialVar_0x8005 = gMapHeader.events->objectEvents[j].localId;
            gSpecialVar_0x8006 = sCurDecorMapX;
            gSpecialVar_0x8007 = sCurDecorMapY;
            show_sprite(gSpecialVar_0x8005, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
            TryMoveObjectEventToMapCoords(gSpecialVar_0x8005, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup, gSpecialVar_0x8006, gSpecialVar_0x8007);
            TryOverrideTemplateCoordsForObjectEvent(gSpecialVar_0x8005, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
            break;
        }
    }
}

bool8 HandleStateMapGroup/*IsThereRoomForMoreDecorations*/(void)
{
    u16 i;
    for (i=0; i<sDecorationContext.size; i++)
    {
        if (sDecorationContext.items[i] == 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}

void DecorationItemsMenuAction_AttemptPlace(u8 taskId)
{
    if (sDecorationContext.isPlayerRoom == 1 && sCurDecorationCategory != DECORCAT_DOLL && sCurDecorationCategory != DECORCAT_CUSHION)
    {
        DestroyScrollIndicatorSpritesInitialize();
        HandleMenuEraseWindowRectCleanup();
        DisplayItemMessageOnField(taskId, gSecretBaseText_DecorCantPlace, ReturnToDecorationItemsAfterInvalidSelection, 0);
    } else if (IsSelectedDecorInThePC() == TRUE)
    {
        if (HandleStateMapGroup() == TRUE)
        {
            FadeScreen(1, 0);
            gTasks[taskId].data[2] = 0;
            gTasks[taskId].func = Task_PlaceDecoration;
        } else
        {
            DestroyScrollIndicatorSpritesInitialize();
            HandleMenuEraseWindowRectCleanup();
            ConvertIntToDecimalStringN(gStringVar1, sDecorationContext.size, STR_CONV_MODE_RIGHT_ALIGN, 2);
            if (!sDecorationContext.isPlayerRoom)
            {
                StringExpandPlaceholders(gStringVar4, gSecretBaseText_NoMoreDecor);
            } else
            {
                StringExpandPlaceholders(gStringVar4, gSecretBaseText_NoMoreDecor2);
            }
            DisplayItemMessageOnField(taskId, gStringVar4, ReturnToDecorationItemsAfterInvalidSelection, 0);
        }
    } else
    {
        DestroyScrollIndicatorSpritesInitialize();
        HandleMenuEraseWindowRectCleanup();
        DisplayItemMessageOnField(taskId, gSecretBaseText_InUseAlready, ReturnToDecorationItemsAfterInvalidSelection, 0);
    }
}

void Task_PlaceDecoration(u8 taskId)
{
    switch (gTasks[taskId].data[2])
    {
        case 0:
            if (!gPaletteFade.active)
            {
                SetInitialPositions(taskId);
                DestroyVerticalScrollIndicator(TOP_ARROW);
                DestroyVerticalScrollIndicator(BOTTOM_ARROW);
                DestroyScrollIndicatorSprites(sDecorMenuWindowIds, 8);
                BuyMenuFreeMemory();
                gTasks[taskId].data[2] = 1;
            }
            break;
        case 1:
            gPaletteFade.bufferTransferDisabled = 1;
            AddDecorationIconObjectFromObjectEvent(&sPlaceDecorationGraphicsDataBuffer, gCurDecorationItems[gCurDecorationIndex]);
            SetUpDecorationShape(taskId);
            SetUpPlacingDecorationPlayerAvatar(taskId, &sPlaceDecorationGraphicsDataBuffer);
            pal_fill_black();
            gPaletteFade.bufferTransferDisabled = 0;
            gTasks[taskId].data[2] = 2;
            break;
        case 2:
            if (IsWeatherNotFadingIn() == TRUE)
            {
                gTasks[taskId].data[12] = 0;
                ContinueDecorating(taskId);
            }
            break;
    }
}

void AddDecorationIconObjectFromObjectEvent(struct sDecorationData001 * sDecorationData004, u8 decoIdx)
{
    DestroyScrollIndicatorSpritesInitialize();
    HandleMenuEraseWindowRectCleanup();
    InitTaskIdInitialize(sDecorationData004);
    sDecorationData004->decoration = &gDecorations[decoIdx];
    if (gDecorations[decoIdx].permission != DECORPERM_SOLID_MAT)
    {
        InitDecorationShapeGraphics(sDecorationData004);
        SetDecorationShapeInfo(sDecorationData004->decoration->shape);
        InitTiles(sDecorationData004);
        InitMapHeader(sDecorationData004->palette, ((u16 *)gMapHeader.mapLayout->secondaryTileset->metatiles + 8 * sDecorationData004->decoration->tiles[0])[7] >> 12);
        LoadSpritePalette(&gDecorationCameraSpritePalette);
        sDecor_CameraSpriteObjectIdx1 = gSprites[gFieldCamera.trackedSpriteId].data[0];
        gFieldCamera.trackedSpriteId = CreateSprite(&sDecorationPlacementCursorSpriteTemplate, gDecorationShapeInfo[sDecorationData004->decoration->shape].x,  gDecorationShapeInfo[sDecorationData004->decoration->shape].y, 0);
    } else
    {
        sDecor_CameraSpriteObjectIdx1 = gSprites[gFieldCamera.trackedSpriteId].data[0];
        gFieldCamera.trackedSpriteId = AddPseudoObjectEvent(sDecorationData004->decoration->tiles[0], InitializePuttingAwayCursorSprite, gDecorationShapeInfo[sDecorationData004->decoration->shape].x,  gDecorationShapeInfo[sDecorationData004->decoration->shape].y, 1);
        gSprites[gFieldCamera.trackedSpriteId].oam.priority = 1;
    }
}

void SetUpPlacingDecorationPlayerAvatar(u8 taskId, struct sDecorationData001 *sDecorationData004)
{
    u8 v0;
    v0 = 16 * (u8)gTasks[taskId].data[5] + gDecorationShapeInfo[sDecorationData004->decoration->shape].x - 8 * ((u8)gTasks[taskId].data[5] - 1);
    if (sDecorationData004->decoration->shape == DECORSHAPE_3x1 || sDecorationData004->decoration->shape == DECORSHAPE_3x3 || sDecorationData004->decoration->shape == DECORSHAPE_3x2)
    {
        v0 -= 8;
    }
    if (gSaveBlock2.playerGender == MALE)
    {
        sDecorCameraObjectId = AddPseudoObjectEvent(0xc1, SpriteCallbackDummy, v0, 0x48, 0);
    } else
    {
        sDecorCameraObjectId = AddPseudoObjectEvent(0xc2, SpriteCallbackDummy, v0, 0x48, 0);
    }
    gSprites[sDecorCameraObjectId].oam.priority = 1;
    DestroySprite(&gSprites[sDecor_CameraSpriteObjectIdx1]);
    sDecor_CameraSpriteObjectIdx1 = gFieldCamera.trackedSpriteId;
}

void SetUpDecorationShape(u8 taskId)
{
    switch (gDecorations[gCurDecorationItems[gCurDecorationIndex]].shape)
    {
        case DECORSHAPE_1x1:
            gTasks[taskId].data[5] = 1;
            gTasks[taskId].data[6] = 1;
            break;
        case DECORSHAPE_2x1:
            gTasks[taskId].data[5] = 2;
            gTasks[taskId].data[6] = 1;
            break;
        case DECORSHAPE_3x1:
            gTasks[taskId].data[5] = 3;
            gTasks[taskId].data[6] = 1;
            break;
        case DECORSHAPE_4x2:
            gTasks[taskId].data[5] = 4;
            gTasks[taskId].data[6] = 2;
            break;
        case DECORSHAPE_2x2:
            gTasks[taskId].data[5] = 2;
            gTasks[taskId].data[6] = 2;
            break;
        case DECORSHAPE_1x2:
            gTasks[taskId].data[5] = 1;
            gTasks[taskId].data[6] = 2;
            break;
        case DECORSHAPE_1x3:
            gTasks[taskId].data[5] = 1;
            gTasks[taskId].data[6] = 3;
            gTasks[taskId].data[1]++;
            break;
        case DECORSHAPE_2x4:
            gTasks[taskId].data[5] = 2;
            gTasks[taskId].data[6] = 4;
            break;
        case DECORSHAPE_3x3:
            gTasks[taskId].data[5] = 3;
            gTasks[taskId].data[6] = 3;
            break;
        case DECORSHAPE_3x2:
            gTasks[taskId].data[5] = 3;
            gTasks[taskId].data[6] = 2;
            break;
    }
}

void AttemptPlaceDecoration(u8 taskId)
{
    gTasks[taskId].data[10] = 0;
    gSprites[sDecor_CameraSpriteObjectIdx1].data[7] = 1;
    gSprites[sDecorCameraObjectId].data[7] = 1;
    ResetCursorMovement();
    AttemptPlaceDecoration_(taskId);
}

void AttemptCancelPlaceDecoration(u8 taskId)
{
    gTasks[taskId].data[10] = 0;
    gSprites[sDecor_CameraSpriteObjectIdx1].data[7] = 1;
    gSprites[sDecorCameraObjectId].data[7] = 1;
    ResetCursorMovement();
    DisplayItemMessageOnField(taskId, gSecretBaseText_CancelDecorating, CancelDecoratingPrompt, 0);
}

bool8 IsSecretBaseTrainerSpot(u8 metatileBehavior, u16 layerType)
{
    if (MetatileBehavior_IsBlockDecoration(metatileBehavior) != TRUE || layerType != 0)
    {
        return FALSE;
    }
    return TRUE;
}

bool8 IsntInitialPosition(u8 taskId, s16 x, s16 y, u16 decoId)
{
    if (x == gTasks[taskId].data[3] + 7 && y == gTasks[taskId].data[4] + 7 && decoId != 0)
    {
        return FALSE;
    }
    return TRUE;
}

bool8 IsFloorOrBoardAndHole(u16 metatileBehavior, const struct Decoration *decoration)
{
    if (MetatileBehavior_IsBlockDecoration(metatileBehavior) != TRUE)
    {
        if (decoration->id == DECOR_SOLID_BOARD && MetatileBehavior_IsSecretBaseHole(metatileBehavior) == TRUE)
        {
            return TRUE;
        }
        if (MetatileBehavior_IsNormal(metatileBehavior))
        {
            return TRUE;
        }
    }
    return FALSE;
}

bool8 CanPlaceDecoration(u8 taskId, const struct Decoration *decoration)
{
    u8 i;
    u8 j;
    u8 behaviorAt;
    u16 layerType;
    u8 mapY;
    u8 mapX;
    s16 curY;
    s16 curX;
    mapY = gTasks[taskId].data[6];
    mapX = gTasks[taskId].data[5];
    switch (decoration->permission)
    {
        case DECORPERM_SOLID_FLOOR:
        case DECORPERM_PASS_FLOOR:
            for (i=0; i<mapY; i++)
            {
                curY = gTasks[taskId].data[1] - i;
                for (j=0; j<mapX; j++)
                {
                    curX = gTasks[taskId].data[0] + j;
                    behaviorAt = MapGridGetMetatileBehaviorAt(curX, curY);
                    layerType = GetMetatileAttributesById(0x200 + decoration->tiles[(mapY - 1 - i) * mapX + j]) & 0xf000;
                    if (!IsFloorOrBoardAndHole(behaviorAt, decoration))
                    {
                        return FALSE;
                    }
                    if (!IsntInitialPosition(taskId, curX, curY, layerType))
                    {
                        return FALSE;
                    }
                    behaviorAt = GetObjectEventIdByXYZ(curX, curY, 0);
                    if (behaviorAt != 0 && behaviorAt != 16)
                    {
                        return FALSE;
                    }
                }
            }
            break;
        case DECORPERM_BEHIND_FLOOR:
            for (i=0; i<mapY-1; i++)
            {
                curY = gTasks[taskId].data[1] - i;
                for (j=0; j<mapX; j++)
                {
                    curX = gTasks[taskId].data[0] + j;
                    behaviorAt = MapGridGetMetatileBehaviorAt(curX, curY);
                    layerType = GetMetatileAttributesById(0x200 + decoration->tiles[(mapY - 1 - i) * mapX + j]) & 0xf000;
                    if (!MetatileBehavior_IsNormal(behaviorAt) && !IsSecretBaseTrainerSpot(behaviorAt, layerType))
                    {
                        return FALSE;
                    }
                    if (!IsntInitialPosition(taskId, curX, curY, layerType))
                    {
                        return FALSE;
                    }
                    if (GetObjectEventIdByXYZ(curX, curY, 0) != 16)
                    {
                        return FALSE;
                    }
                }
            }
            curY = gTasks[taskId].data[1] - mapY + 1;
            for (j=0; j<mapX; j++)
            {
                curX = gTasks[taskId].data[0] + j;
                behaviorAt = MapGridGetMetatileBehaviorAt(curX, curY);
                layerType = GetMetatileAttributesById(0x200 + decoration->tiles[j]) & 0xf000;
                if (!MetatileBehavior_IsNormal(behaviorAt) && !MetatileBehavior_IsSecretBaseNorthWall(behaviorAt))
                {
                    return FALSE;
                }
                if (!IsntInitialPosition(taskId, curX, curY, layerType))
                {
                    return FALSE;
                }
                behaviorAt = GetObjectEventIdByXYZ(curX, curY, 0);
                if (behaviorAt != 0 && behaviorAt != 16)
                {
                    return FALSE;
                }
            }
            break;
        case DECORPERM_NA_WALL:
            for (i=0; i<mapY; i++)
            {
                curY = gTasks[taskId].data[1] - i;
                for (j=0; j<mapX; j++)
                {
                    curX = gTasks[taskId].data[0] + j;
                    if (!MetatileBehavior_IsSecretBaseNorthWall(MapGridGetMetatileBehaviorAt(curX, curY)))
                    {
                        return FALSE;
                    }
                }
            }
            break;
        case DECORPERM_SOLID_MAT:
            curY = gTasks[taskId].data[1];
            for (j=0; j<mapX; j++)
            {
                curX = gTasks[taskId].data[0] + j;
                behaviorAt = MapGridGetMetatileBehaviorAt(curX, curY);
                if (decoration->shape == DECORSHAPE_1x2)
                {
                    if (!MetatileBehavior_IsLargeMatCenter(behaviorAt))
                    {
                        return FALSE;
                    }
                }
                else if (!MetatileBehavior_IsSecretBaseLargeMatEdge(behaviorAt))
                {
                    if (!MetatileBehavior_IsLargeMatCenter(behaviorAt))
                    {
                        return FALSE;
                    }
                }
                if (GetObjectEventIdByXYZ(curX, curY, 0) != 16)
                {
                    return FALSE;
                }
            }
            break;
    }
    return TRUE;
}

void AttemptPlaceDecoration_(u8 taskId)
{
    if (CanPlaceDecoration(taskId, &gDecorations[gCurDecorationItems[gCurDecorationIndex]]) == 1)
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_PlaceItHere, PlaceDecorationPrompt, 0);
    } else
    {
        PlaySE(SE_FAILURE);
        DisplayItemMessageOnField(taskId, gSecretBaseText_CantBePlacedHere, CantPlaceDecorationPrompt, 0);
    }
}

void PlaceDecorationPrompt(u8 taskId)
{
    DisplayYesNoMenu(20, 8);
    DoYesNoFuncWithChoice(taskId, &sPlaceDecorationYesNoFunctions);
}

void PlaceDecoration(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    PlaceDecoration_(taskId);
    if (gDecorations[gCurDecorationItems[gCurDecorationIndex]].permission != DECORPERM_SOLID_MAT)
    {
        ShowDecorationOnMap(gTasks[taskId].data[0], gTasks[taskId].data[1], gCurDecorationItems[gCurDecorationIndex]);
    } else
    {
        sCurDecorMapX = gTasks[taskId].data[0] - 7;
        sCurDecorMapY = gTasks[taskId].data[1] - 7;
        ScriptContext_SetupScript(gDecorationData005);
    }
    gSprites[sDecor_CameraSpriteObjectIdx1].y += 2;
    CancelDecorating_(taskId);
}

void PlaceDecoration_(u8 taskId)
{
    u16 i;
    for (i=0; i<sDecorationContext.size; i++)
    {
        if (sDecorationContext.items[i] == 0)
        {
            sDecorationContext.items[i] = gCurDecorationItems[gCurDecorationIndex];
            sDecorationContext.pos[i] = ((gTasks[taskId].data[0] - 7) << 4) + (gTasks[taskId].data[1] - 7);
            break;
        }
    }
    if (!sDecorationContext.isPlayerRoom)
    {
        for (i=0; i<16; i++)
        {
            if (sSecretBaseItemsIndicesBuffer[i] == 0)
            {
                sSecretBaseItemsIndicesBuffer[i] = gCurDecorationIndex + 1;
                break;
            }
        }
    } else
    {
        for (i=0; i<12; i++)
        {
            if (sPlayerRoomItemsIndicesBuffer[i] == 0)
            {
                sPlayerRoomItemsIndicesBuffer[i] = gCurDecorationIndex + 1;
                break;
            }
        }
    }
}

void CancelDecoratingPrompt(u8 taskId)
{
    DisplayYesNoMenu(20, 8);
    DoYesNoFuncWithChoice(taskId, &sCancelDecoratingYesNoFunctions);
}

void CancelDecorating(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    CancelDecorating_(taskId);
}

void CancelDecorating_(u8 taskId)
{
    FadeScreen(1, 0);
    gTasks[taskId].data[2] = 0;
    gTasks[taskId].func = c1_overworld_prev_quest;
}

void c1_overworld_prev_quest(u8 taskId)
{
    switch (gTasks[taskId].data[2])
    {
        case 0:
            LockPlayerFieldControls();
            if (!gPaletteFade.active)
            {
                WarpToInitialPosition(taskId);
                gTasks[taskId].data[2] = 1;
            }
            break;
        case 1:
            FreePlayerSpritePalette();
            FreeSpritePaletteByTag(0xbb8);
            gFieldCallback = &FieldCB_InitDecorationItemsWindow;
            SetMainCallback2(CB2_ReturnToField);
            DestroyTask(taskId);
            break;
    }
}

void Task_InitDecorationItemsWindow(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        gTasks[taskId].func = HandleFunc;
    }
}

void FieldCB_InitDecorationItemsWindow(void)
{
    LockPlayerFieldControls();
    LoadScrollIndicatorPalette();
    pal_fill_black();
    InitMenuUpdate(CreateTask(Task_InitDecorationItemsWindow, 8));
}

bool8 ApplyCursorMovement_IsInvalid(u8 taskId)
{
    s16 *data;
    data = gTasks[taskId].data;
    if (sDecorationLastDirectionMoved == DIR_SOUTH && data[1] - data[6] - 6 < 0)
    {
        data[1]++;
        return FALSE;
    } else if (sDecorationLastDirectionMoved == DIR_NORTH && data[1] - 7 >= gMapHeader.mapLayout->height)
    {
        data[1]--;
        return FALSE;
    } else if (sDecorationLastDirectionMoved == DIR_WEST && data[0] - 7 < 0)
    {
        data[0]++;
        return FALSE;
    } else if (sDecorationLastDirectionMoved == DIR_EAST && data[0] + data[5] - 8 >= gMapHeader.mapLayout->width)
    {
        data[0]--;
        return FALSE;
    }
    return TRUE;
}

bool8 IsHoldingDirection(void)
{
    if (JOY_HELD(DPAD_ANY) != DPAD_UP && JOY_HELD(DPAD_ANY) != DPAD_DOWN && JOY_HELD(DPAD_ANY) != DPAD_LEFT && JOY_HELD(DPAD_ANY) != DPAD_RIGHT)
    {
        return FALSE;
    }
    return TRUE;
}

void ResetCursorMovement(void)
{
    sDecorationLastDirectionMoved = 0;
    gSprites[sDecor_CameraSpriteObjectIdx1].data[2] = 0;
    gSprites[sDecor_CameraSpriteObjectIdx1].data[3] = 0;
}

void Task_SelectLocation(u8 taskId)
{
    if (!gSprites[sDecor_CameraSpriteObjectIdx1].data[4])
    {
        if (gTasks[taskId].data[10] == 1)
        {
            sPlacePutAwayYesNoFunctions[gTasks[taskId].data[12]].yesFunc(taskId);
            return;
        } else if (gTasks[taskId].data[10] == 2)
        {
            sPlacePutAwayYesNoFunctions[gTasks[taskId].data[12]].noFunc(taskId);
            return;
        }
        if (JOY_HELD(DPAD_ANY) == DPAD_UP)
        {
            sDecorationLastDirectionMoved = DIR_SOUTH;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[2] =  0;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[3] = -2;
            gTasks[taskId].data[1]--;
        }
        if (JOY_HELD(DPAD_ANY) == DPAD_DOWN)
        {
            sDecorationLastDirectionMoved = DIR_NORTH;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[2] =  0;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[3] =  2;
            gTasks[taskId].data[1]++;
        }
        if (JOY_HELD(DPAD_ANY) == DPAD_LEFT)
        {
            sDecorationLastDirectionMoved = DIR_WEST;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[2] = -2;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[3] =  0;
            gTasks[taskId].data[0]--;
        }
        if (JOY_HELD(DPAD_ANY) == DPAD_RIGHT)
        {
            sDecorationLastDirectionMoved = DIR_EAST;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[2] =  2;
            gSprites[sDecor_CameraSpriteObjectIdx1].data[3] =  0;
            gTasks[taskId].data[0]++;
        }
        if (!IsHoldingDirection() || !ApplyCursorMovement_IsInvalid(taskId))
        {
            ResetCursorMovement();
        }
    }
    if (sDecorationLastDirectionMoved)
    {
        gSprites[sDecor_CameraSpriteObjectIdx1].data[4]++;
        gSprites[sDecor_CameraSpriteObjectIdx1].data[4] &= 7;
    }
    if (!gTasks[taskId].data[10])
    {
        if (JOY_NEW(A_BUTTON))
        {
            gTasks[taskId].data[10] = A_BUTTON;
        }
        if (JOY_NEW(B_BUTTON))
        {
            gTasks[taskId].data[10] = B_BUTTON;
        }
    }
}

void ContinueDecorating(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    gSprites[sDecor_CameraSpriteObjectIdx1].data[7] = 0;
    gTasks[taskId].data[10] = 0;
    gTasks[taskId].func = Task_SelectLocation;
}

void CantPlaceDecorationPrompt(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        ContinueDecorating(taskId);
    }
}

void InitTaskIdInitialize(struct sDecorationData001 *sDecorationData004)
{
    u16 i;
    for (i=0; i<0x800; i++)
    {
        sDecorationData004->image[i] = 0;
    }
    for (i=0; i<0x40; i++)
    {
        sDecorationData004->tiles[i] = 0;
    }
}

void InitMapHeader(u16 *a0, u16 a1)
{
    u16 i;
    for (i=0; i<16; i++)
    {
        a0[i] = ((u16 *)gMapHeader.mapLayout->primaryTileset->palettes)[16 * a1 + i];
    }
}

void InitMapHeaderInitialize(u8 *dest, u16 flags)
{
    u8 buffer[32];
    u16 mode;
    u16 i;
    mode = flags >> 10;
    if (flags != 0)
    {
        flags &= 0x3ff;
    }
    for (i=0; i<32; i++)
    {
        buffer[i] = ((u8 *)gMapHeader.mapLayout->primaryTileset->tiles)[flags * 32 + i];
    }
    switch (mode)
    {
        case 0:
            for (i=0; i<32; i++)
            {
                dest[i] = buffer[i];
            }
            break;
        case 1:
            for (i=0; i<8; i++)
            {
                dest[4*i] = (buffer[4*(i+1) - 1] >> 4) + ((buffer[4*(i+1) - 1] & 0xf) << 4);
                dest[4*i + 1] = (buffer[4*(i+1) - 2] >> 4) + ((buffer[4*(i+1) - 2] & 0xf) << 4);
                dest[4*i + 2] = (buffer[4*(i+1) - 3] >> 4) + ((buffer[4*(i+1) - 3] & 0xf) << 4);
                dest[4*i + 3] = (buffer[4*(i+1) - 4] >> 4) + ((buffer[4*(i+1) - 4] & 0xf) << 4);
            }
            break;
        case 2:
            for (i=0; i<8; i++)
            {
                dest[4*i] = buffer[4*(7-i)];
                dest[4*i + 1] = buffer[4*(7-i) + 1];
                dest[4*i + 2] = buffer[4*(7-i) + 2];
                dest[4*i + 3] = buffer[4*(7-i) + 3];
            }
            break;
        case 3:
            for (i=0; i<32; i++)
            {
                dest[i] = (buffer[31-i] >> 4) + ((buffer[31-i] & 0xf) << 4);
            }
            break;
    }
}

void InitTiles(struct sDecorationData001 *sDecorationData004)
{
    u16 i;
    for (i=0; i<0x40; i++)
        InitMapHeaderInitialize(&sDecorationData004->image[i * 32], sDecorationData004->tiles[i]);
}

u16 GetMapHeader(u16 a0)
{
    return ((u16 *)gMapHeader.mapLayout->secondaryTileset->metatiles)[a0] & 0xfff;
}

void InitDecorationShapeGraphics(struct sDecorationData001 *sDecorationData004)
{
    u8 i;
    u8 shape;
    shape = sDecorationData004->decoration->shape;
    for (i=0; i<gDecorationShapeGraphics[shape].size; i++)
    {
        sDecorationData004->tiles[gDecorationShapeGraphics[shape].tiles[i]] = GetMapHeader(sDecorationData004->decoration->tiles[gDecorationShapeGraphics[shape].y[i]] * 8 + gDecorationShapeGraphics[shape].x[i]);
    }
}

void SetDecorationShapeInfo(u8 decoShape)
{
    gDecorationOamData.y = 0;
    gDecorationOamData.affineMode = 0;
    gDecorationOamData.objMode = 0;
    gDecorationOamData.mosaic = 0;
    gDecorationOamData.bpp = 0;
    gDecorationOamData.shape = gDecorationShapeInfo[decoShape].shape;
    gDecorationOamData.x = 0;
    gDecorationOamData.matrixNum = 0;
    gDecorationOamData.size = gDecorationShapeInfo[decoShape].size;
    gDecorationOamData.tileNum = 0;
    gDecorationOamData.priority = 1;
    gDecorationOamData.paletteNum = 0;
}

void InitializePuttingAwayCursorSprite(struct Sprite *sprite)
{
    sprite->data[2] = 0;
    sprite->data[3] = 0;
    sprite->data[4] = 0;
    sprite->data[5] = 0;
    sprite->data[6] = 0;
    sprite->data[7] = 0;
    sprite->callback = InitializePuttingAwayCursorSprite2;
}

void InitializePuttingAwayCursorSprite2(struct Sprite *sprite)
{
    if (sprite->data[7] == 0)
    {
        if (sprite->data[6] < 15)
        {
            sprite->invisible = FALSE;
        } else
        {
            sprite->invisible = TRUE;
        }
        sprite->data[6] = (sprite->data[6] + 1) & 0x1f;
    } else
    {
        sprite->invisible = FALSE;
    }
}

void HandleFadeScreen(u8 taskId)
{
    if (HasDecorationsInUse(taskId) == 1)
    {
        FadeScreen(1, 0);
        gTasks[taskId].data[2] = 0;
        gTasks[taskId].func = Task_ContinuePuttingAwayDecorations;
    } else
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecorInUse, InitDecorationCategoriesWindow, 0);
    }
}

void ClearDecorationContextIndex(u8 a0)
{
    sDecorationContext.items[a0] = 0;
    sDecorationContext.pos[a0] = 0;
}

void PutAwayDecorationIteration(void)
{
    u16 i;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_Result = 0;
    if (gSpecialVar_0x8004 == sDecorRearrangementCount)
    {
        gSpecialVar_Result = 1;
    } else if (gDecorations[sDecorationContext.items[sDecorRearrangementDataBuffer[gSpecialVar_0x8004].decorId]].permission == DECORPERM_SOLID_MAT)
    {
        gSpecialVar_0x8005 = sDecorRearrangementDataBuffer[gSpecialVar_0x8004].flagId;
        ClearDecorationContextIndex(sDecorRearrangementDataBuffer[gSpecialVar_0x8004].decorId);
        for (i=0; i<gMapHeader.events->objectEventCount; i++)
        {
            if (gMapHeader.events->objectEvents[i].flagId == gSpecialVar_0x8005)
            {
                gSpecialVar_0x8006 = gMapHeader.events->objectEvents[i].localId;
                break;
            }
        }
    }
}

void GetObjectEventLocalIdByFlag(void)
{
    u8 i;
    for (i=0; i<gMapHeader.events->objectEventCount; i++)
    {
        if (gMapHeader.events->objectEvents[i].flagId == gSpecialVar_0x8004)
        {
            gSpecialVar_0x8005 = gMapHeader.events->objectEvents[i].localId;
            break;
        }
    }
}

void ClearRearrangementNonSprites(void)
{
    u8 i;
    u8 j;
    u8 k;
    u8 x;
    u8 y;
    u8 permission;
    for (i=0; i<sDecorRearrangementCount; i++)
    {
        permission = gDecorations[sDecorationContext.items[sDecorRearrangementDataBuffer[i].decorId]].permission;
        x = sDecorationContext.pos[sDecorRearrangementDataBuffer[i].decorId] >> 4;
        y = sDecorationContext.pos[sDecorRearrangementDataBuffer[i].decorId] & 0xf;
        if (permission != DECORPERM_SOLID_MAT)
        {
            for (j=0; j<sDecorRearrangementDataBuffer[i].height; j++)
            {
                for (k=0; k<sDecorRearrangementDataBuffer[i].width; k++)
                {
                    MapGridSetMetatileEntryAt(x + 7 + k, y + 7 - j, ((u16 *)gMapHeader.mapLayout->map)[(x + k) + gMapHeader.mapLayout->width * (y - j)] | 0x3000);
                }
            }
            ClearDecorationContextIndex(sDecorRearrangementDataBuffer[i].decorId);
        }
    }
}

void Task_PutAwayDecoration(u8 taskId)
{
    switch (gTasks[taskId].data[2])
    {
        case 0:
            ClearRearrangementNonSprites();
            gTasks[taskId].data[2] = 1;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                DrawWholeMapView();
                ScriptContext_SetupScript(gDecorationData006);
                Menu_EraseWindowRect(0, 0, 29, 19);
                gTasks[taskId].data[2] = 2;
            }
            break;
        case 2:
            LockPlayerFieldControls();
            IdentifyOwnedDecorationsCurrentlyInUseInternal(taskId);
            pal_fill_black();
            gTasks[taskId].data[2] = 3;
            break;
        case 3:
            if (IsWeatherNotFadingIn() == TRUE)
            {
                gTasks[taskId].data[13] = -1;
                DisplayItemMessageOnField(taskId, gSecretBaseText_DecorReturned, ContinuePuttingAwayDecorationsPrompt, 0);
            }
            break;
    }
}

bool8 HasDecorationsInUse(u8 taskId)
{
    u16 i;
    for (i=0; i<sDecorationContext.size; i++)
    {
        if (sDecorationContext.items[i] != 0)
        {
            gTasks[taskId].data[13] = i;
            return TRUE;
        }
    }
    return FALSE;
}

void SetUpPuttingAwayDecorationPlayerAvatar(void)
{
    GetPlayerFacingDirection();
    Menu_EraseWindowRect(0, 0, 29, 19);
    sDecor_CameraSpriteObjectIdx1 = gSprites[gFieldCamera.trackedSpriteId].data[0];
    LoadPlayerSpritePalette();
    gFieldCamera.trackedSpriteId = CreateSprite(&sDecorationPutAwayCursorSpriteTemplate, 0x78, 0x50, 0);
    if (gSaveBlock2.playerGender == MALE)
    {
        sDecorCameraObjectId = AddPseudoObjectEvent(0xc1, SpriteCallbackDummy, 0x88, 0x48, 0);
    } else
    {
        sDecorCameraObjectId = AddPseudoObjectEvent(0xc2, SpriteCallbackDummy, 0x88, 0x48, 0);
    }
    gSprites[sDecorCameraObjectId].oam.priority = 1;
    DestroySprite(&gSprites[sDecor_CameraSpriteObjectIdx1]);
    sDecor_CameraSpriteObjectIdx1 = gFieldCamera.trackedSpriteId;
    gSprites[sDecor_CameraSpriteObjectIdx1].oam.priority = 1;
}

void Task_ContinuePuttingAwayDecorations(u8 taskId)
{
    s16 *data;
    data = gTasks[taskId].data;
    switch (data[2])
    {
        case 0:
            if (!gPaletteFade.active)
            {
                SetInitialPositions(taskId);
                data[2] = 1;
                data[6] = 1;
                data[5] = 1;
            }
            break;
        case 1:
            SetUpPuttingAwayDecorationPlayerAvatar();
            pal_fill_black();
            data[2] = 2;
            break;
        case 2:
            if (IsWeatherNotFadingIn() == TRUE)
            {
                data[12] = 1;
                ContinuePuttingAwayDecorations(taskId);
            }
            break;
    }
}

void ContinuePuttingAwayDecorations(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    gSprites[sDecor_CameraSpriteObjectIdx1].data[7] = 0;
    gSprites[sDecor_CameraSpriteObjectIdx1].invisible = FALSE;
    gSprites[sDecor_CameraSpriteObjectIdx1].callback = InitializeCameraSprite1;
    gSprites[sDecorCameraObjectId].x = 0x88;
    gSprites[sDecorCameraObjectId].y = 0x48;
    gTasks[taskId].data[10] = 0;
    gTasks[taskId].func = Task_SelectLocation;
}

void AttemptPutAwayDecoration(u8 taskId)
{
    gTasks[taskId].data[10] = 0;
    ResetCursorMovement();
    AttemptPutAwayDecoration_(taskId);
}

void AttemptCancelPutAwayDecoration(u8 taskId)
{
    gTasks[taskId].data[10] = 0;
    ResetCursorMovement();
    gSprites[sDecor_CameraSpriteObjectIdx1].invisible = FALSE;
    gSprites[sDecor_CameraSpriteObjectIdx1].callback = SpriteCallbackDummy;
    DisplayItemMessageOnField(taskId, gSecretBaseText_StopPuttingAwayDecor, StopPuttingAwayDecorationsPrompt, 0);
}

void AttemptPutAwayDecoration_(u8 taskId)
{
    u8 metatileBehavior;
    s16 *data;
    AttemptMarkDecorUnderCursorForRemoval(taskId);
    if (sDecorRearrangementCount != 0)
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_ReturnDecor, ReturnDecorationPrompt, 0);
    } else
    {
        data = gTasks[taskId].data;
        metatileBehavior = MapGridGetMetatileBehaviorAt(data[0], data[1]);
        if (MetatileBehavior_IsSecretBasePC(metatileBehavior) == TRUE
         || MetatileBehavior_IsPlayerRoomPCOn(metatileBehavior) == TRUE)
        {
            gSprites[sDecor_CameraSpriteObjectIdx1].invisible = FALSE;
            gSprites[sDecor_CameraSpriteObjectIdx1].callback = SpriteCallbackDummy;
            DisplayItemMessageOnField(taskId, gSecretBaseText_StopPuttingAwayDecor, StopPuttingAwayDecorationsPrompt, 0);
        } else
        {
            DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecor, ContinuePuttingAwayDecorationsPrompt, 0);
        }
    }
}

void ContinuePuttingAwayDecorationsPrompt(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        ContinuePuttingAwayDecorations(taskId);
    }
}

void SetDecorRearrangementShape(u8 decorIdx, struct sDecorationData002 *sDecorationData005)
{
    if (gDecorations[decorIdx].shape == DECORSHAPE_1x1)
    {
        sDecorationData005->width = 1;
        sDecorationData005->height = 1;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_2x1)
    {
        sDecorationData005->width = 2;
        sDecorationData005->height = 1;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_3x1)
    {
        sDecorationData005->width = 3;
        sDecorationData005->height = 1;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_4x2)
    {
        sDecorationData005->width = 4;
        sDecorationData005->height = 2;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_2x2)
    {
        sDecorationData005->width = 2;
        sDecorationData005->height = 2;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_1x2)
    {
        sDecorationData005->width = 1;
        sDecorationData005->height = 2;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_1x3)
    {
        sDecorationData005->width = 1;
        sDecorationData005->height = 3;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_2x4)
    {
        sDecorationData005->width = 2;
        sDecorationData005->height = 4;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_3x3)
    {
        sDecorationData005->width = 3;
        sDecorationData005->height = 3;
    } else if (gDecorations[decorIdx].shape == DECORSHAPE_3x2)
    {
        sDecorationData005->width = 3;
        sDecorationData005->height = 2;
    }
}

void SetCameraSpritePosition(u8 x, u8 y)
{
    gSprites[sDecor_CameraSpriteObjectIdx1].invisible = TRUE;
    gSprites[sDecor_CameraSpriteObjectIdx1].callback = SpriteCallbackDummy;
    gSprites[sDecorCameraObjectId].x = 0x88 + x * 16;
    gSprites[sDecorCameraObjectId].y = 0x48 + y * 16;
}

bool8 DecorationIsUnderCursor(u8 taskId, u8 decorIdx, struct sDecorationData002 *sDecorationData005)
{
    u8 x;
    u8 y;
    u8 xOff;
    u8 yOff;
    x = gTasks[taskId].data[0] - 7;
    y = gTasks[taskId].data[1] - 7;
    xOff = sDecorationContext.pos[decorIdx] >> 4;
    yOff = sDecorationContext.pos[decorIdx] & 0xf;
    if (sDecorationContext.items[decorIdx] == DECOR_SAND_ORNAMENT && MapGridGetMetatileIdAt(xOff + 7, yOff + 7) == 0x28c)
    {
        sDecorationData005->height--;
    }
    if (x >= xOff && x < xOff + sDecorationData005->width && y > yOff - sDecorationData005->height && y <= yOff)
    {
        SetCameraSpritePosition(sDecorationData005->width - (x - xOff + 1), yOff - y);
        return TRUE;
    }
    return FALSE;
}

void SetDecorRearrangementFlagIdIfFlagUnset(void)
{
    u8 xOff;
    u8 yOff;
    u16 i;
    xOff = sDecorationContext.pos[sDecorRearrangementDataBuffer[sDecorRearrangementCount].decorId] >> 4;
    yOff = sDecorationContext.pos[sDecorRearrangementDataBuffer[sDecorRearrangementCount].decorId] & 0xf;
    for (i=0; i<0x40; i++)
    {
        if (gSaveBlock1.objectEventTemplates[i].x == xOff && gSaveBlock1.objectEventTemplates[i].y == yOff && !FlagGet(gSaveBlock1.objectEventTemplates[i].flagId))
        {
            sDecorRearrangementDataBuffer[sDecorRearrangementCount].flagId = gSaveBlock1.objectEventTemplates[i].flagId;
            break;
        }
    }
}

bool8 AttemptMarkSpriteDecorUnderCursorForRemoval(u8 taskId)
{
    u16 i;
    for (i=0; i<sDecorationContext.size; i++)
    {
        if (sDecorationContext.items[i] != 0)
        {
            if (gDecorations[sDecorationContext.items[i]].permission == DECORPERM_SOLID_MAT)
            {
                SetDecorRearrangementShape(sDecorationContext.items[i], sDecorRearrangementDataBuffer);
                if (DecorationIsUnderCursor(taskId, i, sDecorRearrangementDataBuffer) == TRUE)
                {
                    sDecorRearrangementDataBuffer->decorId = i;
                    SetDecorRearrangementFlagIdIfFlagUnset();
                    sDecorRearrangementCount = 1;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void MarkSpriteDecorsInBoundsForRemoval(u8 a0, u8 a1, u8 a2, u8 a3)
{
    u8 i;
    u8 xOff;
    u8 yOff;
    u8 decorIdx;
    for (i=0; i<sDecorationContext.size; i++)
    {
        decorIdx = sDecorationContext.items[i];
        xOff = sDecorationContext.pos[i] >> 4;
        yOff = sDecorationContext.pos[i] & 0xf;
        if (decorIdx != 0 && gDecorations[decorIdx].permission == DECORPERM_SOLID_MAT && a0 <= xOff && a1 <= yOff && a2 >= xOff && a3 >= yOff)
        {
            sDecorRearrangementDataBuffer[sDecorRearrangementCount].decorId = i;
            SetDecorRearrangementFlagIdIfFlagUnset();
            sDecorRearrangementCount++;
        }
    }
}

void AttemptMarkDecorUnderCursorForRemoval(u8 taskId)
{
    u8 i;
    u8 xOff;
    u8 yOff;
    u8 var1;
    u32 var2;

    sDecorRearrangementCount = 0;
    if (AttemptMarkSpriteDecorUnderCursorForRemoval(taskId) != TRUE)
    {
        for (i = 0; i < sDecorationContext.size; i++)
        {
            var1 = sDecorationContext.items[i];
            if (var1 != 0)
            {
                SetDecorRearrangementShape(var1, sDecorRearrangementDataBuffer);
                if (DecorationIsUnderCursor(taskId, i, sDecorRearrangementDataBuffer) == TRUE)
                {
                    sDecorRearrangementDataBuffer[0].decorId = i;
                    sDecorRearrangementCount++;
                    break;
                }
            }
        }
        if (sDecorRearrangementCount != 0)
        {
            xOff = sDecorationContext.pos[sDecorRearrangementDataBuffer[0].decorId] >> 4;
            yOff = sDecorationContext.pos[sDecorRearrangementDataBuffer[0].decorId] & 0xf;
            var1 = yOff - sDecorRearrangementDataBuffer[0].height + 1;
            var2 = sDecorRearrangementDataBuffer[0].width + xOff - 1;

            MarkSpriteDecorsInBoundsForRemoval(xOff, var1, var2, yOff);
        }
    }
}

void ReturnDecorationPrompt(u8 taskId)
{
    DisplayYesNoMenu(20, 8);
    DoYesNoFuncWithChoice(taskId, &sReturnDecorationYesNoFunctions);
}

void PutAwayDecoration(u8 taskId)
{
    FadeScreen(1, 0);
    gTasks[taskId].data[2] = 0;
    gTasks[taskId].func = Task_PutAwayDecoration;
}

void StopPuttingAwayDecorationsPrompt(u8 taskId)
{
    DisplayYesNoMenu(20, 8);
    DoYesNoFuncWithChoice(taskId, &sStopPuttingAwayDecorationsYesNoFunctions);
}

void StopPuttingAwayDecorations(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
    StopPuttingAwayDecorations_(taskId);
}

void StopPuttingAwayDecorations_(u8 taskId)
{
    FadeScreen(1, 0);
    gTasks[taskId].data[2] = 0;
    gTasks[taskId].func = Task_StopPuttingAwayDecorations;
}

void Task_StopPuttingAwayDecorations(u8 taskId)
{
    switch (gTasks[taskId].data[2])
    {
        case 0:
            if (!gPaletteFade.active)
            {
                WarpToInitialPosition(taskId);
                gTasks[taskId].data[2] = 1;
            }
            break;
        case 1:
            FreePlayerSpritePalette();
            gFieldCallback = FieldCB_StopPuttingAwayDecorations;
            SetMainCallback2(CB2_ReturnToField);
            DestroyTask(taskId);
            break;
    }
}

void Task_ReinitializeDecorationMenuHandler(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        gTasks[taskId].func = Task_DecorationPCProcessMenuInput;
    }
}

void FieldCB_StopPuttingAwayDecorations(void)
{
    pal_fill_black();
    Menu_DisplayDialogueFrame();
    InitDecorationActionsWindow();
    CreateTask(Task_ReinitializeDecorationMenuHandler, 8);
}

void InitializeCameraSprite1(struct Sprite *sprite)
{
    sprite->data[0] = (sprite->data[0] + 1) & 0x1f;
    if (sprite->data[0] >= 16)
    {
        sprite->invisible = TRUE;
    } else
    {
        sprite->invisible = FALSE;
    }
}

void LoadPlayerSpritePalette(void)
{
    if (gSaveBlock2.playerGender == MALE)
    {
        LoadSpritePalette(&gDecorationMaleSpritePalette);
    } else
    {
        LoadSpritePalette(&gDecorationFemaleSpritePalette);
    }
}

void FreePlayerSpritePalette(void)
{
    FreeSpritePaletteByTag(8);
}

void GetNumDecorationsInInventoryUpdate(u8 taskId)
{
    if (!GetNumDecorationsInInventory())
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecors, InitDecorationCategoriesWindow, 0);
    } else
    {
        gTasks[taskId].data[11] = 1;
        sCurDecorationCategory = 0;
        ReinitDecorationCategoriesWindow(taskId);
    }
}

void GetNumDecorationsInInventoryFinish(u8 taskId)
{
    if (!GetNumDecorationsInInventory())
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_NoDecors, InitDecorationCategoriesWindow, 0);
    } else
    {
        gTasks[taskId].data[11] = 2;
        sCurDecorationCategory = 0;
        ReinitDecorationCategoriesWindow(taskId);
    }
}

void DecorationItemsMenuAction_AttemptToss(u8 taskId)
{
    DestroyScrollIndicatorSpritesInitialize();
    HandleMenuEraseWindowRectCleanup();
    if (IsSelectedDecorInThePC() == TRUE)
    {
        StringCopy(gStringVar1, gDecorations[gCurDecorationItems[gCurDecorationIndex]].name);
        StringExpandPlaceholders(gStringVar4, gSecretBaseText_WillBeDiscarded);
        DisplayItemMessageOnField(taskId, gStringVar4, TossDecorationPrompt, 0);
    } else
    {
        DisplayItemMessageOnField(taskId, gSecretBaseText_DecorInUse, ReturnToDecorationItemsAfterInvalidSelection, 0);
    }
}

void TossDecorationPrompt(u8 taskId)
{
    DisplayYesNoMenu(20, 8);
    DoYesNoFuncWithChoice(taskId, &sTossDecorationYesNoFunctions);
}

void TossDecoration(u8 taskId)
{
    Menu_EraseWindowRect(20, 8, 26, 14);
    HandleVarSet(gCurDecorationItems[gCurDecorationIndex]);
    gCurDecorationItems[gCurDecorationIndex] = DECOR_NONE;
    SortDecorationInventoryInitialize(taskId);
    DisplayItemMessageOnField(taskId, gSecretBaseText_DecorThrownAway, ReturnToDecorationItemsAfterInvalidSelection, 0);
}
