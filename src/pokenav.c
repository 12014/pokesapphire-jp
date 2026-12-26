
// Includes
#include "global.h"

/* Japanese reference UI graphics. */
extern const u16 gPokenavConditionMenu2_Pal[];

extern const u16 gPokenavConditionInterface_Pal[];

extern const u16 gPokenavConditionOverlay_Pal[];

extern const u8 gPokenavMainMenu_Gfx[];

extern const u8 gPokenavMenuOptions_Gfx[];

extern const u16 gPokenavMenuOptions1_Pal[];

extern const u16 gPokenavMenuOptions2_Pal[];

extern const u16 gPokenavMenuOptions3_Pal[];

extern const u8 gPokenavHoennMapHeader_Gfx[];

extern const u8 gPokenavHoennMapMisc_Gfx[];

extern const u8 gPokenavHoennMapSquares_Gfx[];

extern const u16 gPokenavHoennMap1_Pal[];

extern const u8 gPokenavConditionView_Gfx[];

extern const u8 gPokenavConditionMenuOptions_Gfx[];

extern const u8 gPokenavConditionMenuCancel_Gfx[];

extern const u8 gPokenavConditionMenuOptions2_Gfx[];

extern const u8 gPokenavConditionMenuMisc_Gfx[];

extern const u8 gPokenavConditionSearch_Gfx[];

#include "ewram.h"
#include "main.h"
#include "palette.h"
#include "decompress.h"
#include "trig.h"
#include "data.h"
#include "scanline_effect.h"
#include "pokemon_storage_system.h"
#include "text.h"
#include "menu.h"
#include "landmark.h"
#include "strings.h"
#include "string_util.h"
#include "event_data.h"
#include "pokeblock.h"
#include "overworld.h"
#include "pokemon_summary_screen.h"
#include "link.h"
#include "sound.h"
#include "battle_setup.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "constants/species.h"
#include "pokenav.h"
#include "constants/rgb.h"

// The Japanese tilemap copier takes a source row pitch. The window helpers
// select a template by ID instead of by pointer.
extern void StorageSystem_DrawFontCells(const u8 *, u8 *, u8, u8, u8 *);
extern u8 *PokenavCopyStringPadded(u8 *, const u8 *, s16);
extern u8 *Pokenav_CopyMonDataString(u8 *, u16, u8);
extern u32 Pokenav_GetMonData(u16, u16, int, u8 *);

#define PokenavBlitRect UnusedWriteRectCpu

#define POKENAV_WINDOW_TEMPLATE_ID 8
#define POKENAV_CONDITION_WINDOW_TEMPLATE_ID 36
#define POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID 47
#define POKENAV_MAP_NAME_WINDOW_TEMPLATE_ID 37
#define POKENAV_RIBBON_VIEW_WINDOW_TEMPLATE_ID 38

// The Japanese species name table uses a six-byte row stride.
#define gJapaneseSpeciesNames ((const u8 (*)[POKEMON_NAME_DISP_LENGTH + 1])gSpeciesNames)

// Static type declarations

// Static RAM declarations

EWRAM_DATA u16 sPokenavRibbonId = 0;

extern const u8 gPokenavExtraPalette08[];
extern const u16 gUiExtraPalette04[];
extern const u16 gPokenavExtraPalette06[];
extern const u8 gUiExtraTilemap22[];
extern const u8 gPokenavExtraGfx03[];
extern const u8 gUiExtraTilemap24[];
extern const u8 gUiExtraTilemap25[];
extern const u8 gUiExtraTilemap23[];
extern const u16 gPokenavConditionSearch2_Pal[];
extern const u8 gPokenavExtraPalette09[];
extern const u16 gPokenavExtraPalette07[];
extern const u8 gPokenavConditionSearch2_Gfx[];
extern const u8 gPokenavExtraPalette05[];
extern const u8 gUiExtraTilemap26[];
extern const u8 gPokenavExtraTilemap04[];
extern const u8 gPokenavConditionScreenTilemap[];
extern const u8 gUiExtraTilemap17[];
extern const u8 gUiExtraTilemap18[];
extern const u32 *const gPokenavCityMaps[][2];
extern const u8 gPokenavHoennMapSquares_Pal[];
extern const u16 gPokenavExtraPalette02[];
extern const u8 *const gPokenavMainMenuTextPointers[];
extern const u8 *const gPokenavPartyMenuTextPointers[];
extern const u8 *const gPokenavConditionMenuTextPointers[];
extern const u8 *const gPokenavTileBufferPtr;
extern const u8 gPokenavExtraGfx01[];
extern const u8 gPokenavExtraGfx02[];
extern const u8 gPokenavExtraTilemap02[];
extern const u8 gPokenavOutlineTilemap[];
extern const u8 gPokenavOutlineTiles[];
extern const u8 gPokenavOutlinePalette[];
extern const u8 gPokenavExtraPalette01[];
extern const u8 gPokenavExtraTilemap01[];
extern const u8 gUiExtraTilemap13[];
extern const u8 sPokenavHoennMapData[];
#define gUiExtraTilemap13 sPokenavHoennMapData
extern const u8 gPokenavBottomToolbarTilemapTop[];
extern const u8 gPokenavBottomToolbarPanelATilemap[];
extern const u8 gPokenavBottomToolbarPanelBTilemap[];
extern const u8 gPokenavBottomToolbarPanelCTilemap[];
extern const u8 gPokenavBottomToolbarPanelDTilemap[];
extern const u8 gPokenavBottomToolbarPanelETilemap[];
extern const u8 gPokenavBottomToolbarPanelFTilemap[];
extern const u8 gPokenavBottomToolbarPanelGTilemap[];
extern const u8 gPokenavBottomToolbarPanelHTilemap[];
extern const u8 gPokenavBottomToolbarPanelITilemap[];
extern const u8 gPokenavConditionPaletteA[];
extern void (*const gPokenavMenuActionFunctions[])(u16, u16);
extern const u8 sPokenavSmallBlitSource[][4];
extern const u8 sPokenavLargeBlitSource[][8];
extern const u8 sPokenavSummaryTilemap[];
extern const u8 *const gTrainerEyeDescriptions[];
extern const u8 gUiExtraTilemap21[];
extern const u8 gPokenavRibbonView_Gfx[];
extern const u8 gPokenavRibbonsHalfGfx[];
extern const u16 gPokenavRibbonView_Pal[];
extern const u8 gPokenavExtraPalette10[];
extern const u16 gPokenavRibbonPaletteTail[];
extern const u16 gPokenavRibbonNameTilemap[];
extern const u16 gPokenavRibbonPalettes[][16];
extern const u16 gPokenavRibbonsIconGfx[][2];
extern const u8 *const gRibbonDescriptions[][2];
extern const u8 *const gGiftRibbonDescriptions[][2];
extern const u8 gUiExtraTilemap27[];
extern const u8 gPokenavRibbonPokeView_Gfx[];
extern const u16 gPokenavExtraPalette03[];
extern const u16 gPokenavExtraPalette04[];
extern const u8 gPokenavConditionMenu_Gfx[];
extern const struct SpriteTemplate sPokenavSpinningSpriteTemplate;
extern const union AffineAnimCmd *const sPokenavSpinningAffineAnimTable[];
extern const u16 gPokenavWindowBlendAlphaTable[];
extern const u16 gPokenavConditionMenu_Pal[];
extern const u16 gPokenavCondition6_Pal[];
extern const u16 gPokenavCondition7_Pal[];
extern const u16 gPokenavConditionSearch_Pal[];
extern const u16 gPokenavRibbonInterface_Pal[];
extern const struct SpriteSheet gSpriteSheet_PokenavBlueLight;
extern const struct SpritePalette gSpritePalette_PokenavBlueLight;
extern const struct SpriteTemplate sPokenavMainMenuNavSpriteTemplate;
extern const u8 gPokenavConditionMenuHeader_Gfx[];
extern const u8 gPokenavRibbonsHeader_Gfx[];
extern const u8 gPokenavTrainersEyesHeader_Gfx[];
extern const struct SpritePalette gPokenavMenuOptionsSpritePalettes[];
extern const struct SpriteTemplate sPokenavConditionTabSpriteTemplate;
extern const struct SpriteTemplate sPokenavConditionTabAltSpriteTemplate;
extern const struct SpriteTemplate sPokenavMenuOptionSpriteTemplate;
extern const struct SpriteTemplate sPokenavMenuOptionAltSpriteTemplate;
extern const struct SpriteSheet gPokenavScrollIndicatorSpriteSheet;
extern const struct SpriteTemplate sPokenavScrollIndicatorSpriteTemplate;
extern const struct SpritePalette gPokenavScrollIndicatorSpritePalette;
extern const struct SpriteSheet gPokenavArrowSpriteSheets[3];
extern const struct SpritePalette gPokenavArrowSpritePalette;
extern const u16 gUiExtraPalette03[];
extern const u16 sPokenavArrowsAlternatePalette[];
extern const struct SpriteTemplate sPokenavSmallArrowSpriteTemplate;
extern const struct SpriteTemplate sPokenavUpDownArrowSpriteTemplate;
extern const struct SpriteSheet gPokenavConditionSpriteSheets[4];
extern const struct SpritePalette gPokenavConditionSpritePalettes[3];
extern const struct SpriteTemplate sPokenavConditionBallSpriteTemplate;
extern const u16 gPokenavExtraPalette11[];
extern const u8 gPokenavRibbonsFullGfx[];
extern const struct SpriteTemplate sPokenavRibbonSparkleSpriteTemplate;
extern const struct SpriteSheet gPokenavSparkleSpriteSheet;
extern const struct SpritePalette gPokenavSparkleSpritePalette;
extern const struct SpriteTemplate sPokenavConditionSparkleSpriteTemplate;
extern const s16 gPokenavConditionSparkleOffsets[][2];
extern const u8 gPokenavIconGfx[];
extern const struct SpritePalette gPokenavIconSpritePalette;
extern const struct SpriteTemplate sPokenavMonIconSpriteTemplate;
extern const struct SpritePalette gPokenavTrainerEyesSpritePalette;
extern const struct SpriteTemplate sPokenavTrainerEyesSpriteTemplate;

// Static ROM declarations

u8 Pokenav_ScrollUp(void);
u8 Pokenav_ScrollDown(void);
u8 Pokenav_ScrollPageUp(void);
u8 Pokenav_ScrollPageDown(void);

// .rodata

extern const u8 gPokenavRadarPointRadii[];

// .text

void Pokenav_ResetBackgroundPositions(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
}

void Pokenav_StateFunc001(void)
{
    gPokenavStructPtr->unkD160 = 0;
}

void Pokenav_StateFunc002(void)
{
    gPokenavStructPtr->unkD160 = 0;
    if (!gPokenavStructPtr->unk6DAC)
    {
        while (Pokenav_StateFunc003())
            ;
    }
}

bool8 Pokenav_StateFunc003(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        LZ77UnCompVram(gPokenavHoennMapMisc_Gfx, (void *)VRAM + 0xC000);
        break;
    case 1:
        LZ77UnCompVram(gUiExtraTilemap13, (void *)VRAM + 0xD800);
        break;
    case 2:
        LoadPalette(gPokenavHoennMap1_Pal, 0x10, 0x20);
        break;
    case 3:
        Pokenav_StateFunc004(0);
        Pokenav_StateFunc004(1);
        Pokenav_StateFunc004(2);
        break;
    case 4:
        gPokenavStructPtr->unk030C = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG1CNT = 0x1B0C;
        gPokenavStructPtr->unkD160++;
    default:
        return FALSE;
    }
    gPokenavStructPtr->unkD160++;
    return TRUE;
}

bool8 Pokenav_StateFunc005(void)
{
    bool8 retVal = TRUE;

    if (gPokenavStructPtr->unk030C == 32)
        return FALSE;

    gPokenavStructPtr->unk030C += 2;
    if (gPokenavStructPtr->unk030C > 31)
    {
        gPokenavStructPtr->unk030C = 32;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavStructPtr->unk030C;
    return retVal;
}

bool8 Pokenav_StateFunc006(void)
{
    bool8 retVal = TRUE;

    if (gPokenavStructPtr->unk030C == 0)
        return FALSE;

    gPokenavStructPtr->unk030C -= 2;
    if (gPokenavStructPtr->unk030C <= 0)
    {
        gPokenavStructPtr->unk030C = 0;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavStructPtr->unk030C;
    return retVal;
}

void Pokenav_StateFunc007(u8 a)
{
    u8 var1;

    PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarTilemapTop, 0, 0, 17, 2, 17);

    switch (a)
    {
    case 0:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelATilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 12, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 5:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelGTilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 9, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 11:
        PokenavBlitRect((void *)VRAM + 0xD800, 9, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 2:
        var1 = gPokenavStructPtr->unk6DAC;
        if (!var1)
        {
            PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelCTilemap, var1, var1, 12, 2, 12);
            PokenavBlitRect((void *)VRAM + 0xD800, 12, 22, gPokenavBottomToolbarPanelHTilemap, var1, var1, 5, 2, 5);
        }
        else
        {
            PokenavBlitRect((void *)VRAM + 0xD800, 12, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        }
        break;
    case 3:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelDTilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 12, 22, gPokenavBottomToolbarPanelITilemap, 0, 0, 5, 2, 5);
        break;
    case 4:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelBTilemap, 0, 0, 8, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 9, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 7:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelFTilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 7, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 8:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelETilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 7, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 9:
        PokenavBlitRect((void *)VRAM + 0xD800, 0, 22, gPokenavBottomToolbarPanelGTilemap, 0, 0, 12, 2, 12);
        PokenavBlitRect((void *)VRAM + 0xD800, 8, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    case 10:
        PokenavBlitRect((void *)VRAM + 0xD800, 8, 22, gPokenavBottomToolbarPanelHTilemap, 0, 0, 5, 2, 5);
        break;
    }
}

void Pokenav_StateFunc008(u8 a)
{
    gPokenavStructPtr->unkD160 = 0;

    if (!gPokenavStructPtr->unk6DAC)
    {
        while (Pokenav_StateFunc009(a))
            ;
    }
}

bool8 Pokenav_StateFunc009(u8 a)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();
        break;
    case 1:
        Text_LoadWindowTemplate(POKENAV_WINDOW_TEMPLATE_ID);
        break;
    case 2:
        MultistepInitMenuWindowBegin(POKENAV_WINDOW_TEMPLATE_ID);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
    DmaCopy16Defvars(3, gPokenavExtraGfx01, (void *)VRAM + 0x5000, 0xA0);
        break;
    case 5:
        LZ77UnCompVram(gPokenavExtraTilemap01, (void *)VRAM + 0xF800);
        break;
    case 6:
    DmaCopy16Defvars(3, gPokenavExtraGfx02, (void *)VRAM + 0x8000, 0x20);
        break;
    case 7:
        LZ77UnCompVram(gPokenavExtraTilemap02, (void *)VRAM + 0xE000);
        break;
    case 8:
        LZ77UnCompVram(gPokenavOutlineTilemap, (void *)VRAM + 0xE800);
        break;
    case 9:
        LZ77UnCompVram(gPokenavOutlineTiles, (void *)VRAM + 0x8020);
        break;
    case 10:
        Pokenav_StateFunc010(a);
        LoadPalette(gPokenavExtraPalette01, 0xF0, 0x20);
        LoadPalette(gPokenavOutlinePalette, 0x40, 0x20);
        Pokenav_StateFunc011();
        break;
    case 11:
        REG_BG0CNT = 0x1F01;
        REG_BG2CNT = 0x1D0A;
        REG_BG3CNT = 0x1C0B;
        REG_BLDCNT = 0;

        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void Pokenav_StateFunc012(u8 a, u8 b)
{
    const u8 *pcText = 0;

    switch (a)
    {
    case 0:
        pcText = gPokenavMainMenuTextPointers[b];
        break;
    case 1:
        pcText = gPokenavPartyMenuTextPointers[b];
        break;
    case 2:
        pcText = gPokenavConditionMenuTextPointers[b];
        break;
    }

    Menu_PrintText(pcText, 4, 17);
}

void Pokenav_StateFunc013(u8 a)
{
    u16 var1, var2;

    if (a == 2)
        a = 1;

    gPokenavScroll->unkCE4E = a * 30;
    var1 = gPokenavScroll->unkCE4C;
    var2 = a * 30;
    if (var1 < var2)
        gPokenavScroll->unkCE50 = 2;
    else if (var1 > var2)
        gPokenavScroll->unkCE50 = -2;
    else
        gPokenavScroll->unkCE50 = 0;
}

bool8 Pokenav_StateFunc014(void)
{
    u16 *palettes;

    if (gPokenavScroll->unkCE4C == gPokenavScroll->unkCE4E)
    {
        return FALSE;
    }
    else
    {
        gPokenavScroll->unkCE4C += gPokenavScroll->unkCE50;

        palettes = gPokenavScroll->palettesCE52;
        LoadPalette(&palettes[gPokenavScroll->unkCE4C], 0x31, 4);
        return TRUE;
    }

}

void Pokenav_StateFunc010(u8 a)
{
    if (a == 2)
        a = 1;

    gPokenavScroll->unkCE4C = a * 30;
    LoadPalette(&gPokenavScroll->palettesCE52[gPokenavScroll->unkCE4C], 0x31, 4);
}

void Pokenav_StateFunc004(u8 a)
{
    u16 i;
    u16 * palettes;
    const u16 *var1;

    switch (a)
    {
    case 0:
        for (i = 0; i < 62; i++)
            gPokenavScroll->palettesCE52[i] = 0;
        break;
    case 1:
        palettes = gPokenavScroll->palettesCE52;
        var1 = gPokenavExtraPalette02;
        Pokenav_StateFunc015(&var1[1], &var1[3], 16, 2, palettes);
        break;
    case 2:
        palettes = gPokenavScroll->palettesCE8E;
        var1 = gPokenavExtraPalette02;
        Pokenav_StateFunc015(&var1[3], &var1[7], 16, 2, palettes);
        break;
    }
}

void Pokenav_StateFunc015(const u16 *a, const u16 *b, u8 c, u8 d, u16 *palettes)
{
    u16 i;
    u16 j;
    u16 * r3;

    for (i = 0; i < d; i++)
    {
        s32 r1 = Q_24_8(GET_R(*a));
        s32 g1 = Q_24_8(GET_G(*a));
        s32 b1 = Q_24_8(GET_B(*a));
        s32 r2 = Q_24_8(GET_R(*b));
        s32 g2 = Q_24_8(GET_G(*b));
        s32 b2 = Q_24_8(GET_B(*b));
        s32 dr = (r2 - r1) / c;
        s32 dg = (g2 - g1) / c;
        s32 db = (b2 - b1) / c;
        u16 rf, gf, bf;

        r3 = palettes;
        for (j = 0; j < c - 1; j++)
        {
            rf = Q_24_8_TO_INT(r1);
            gf = Q_24_8_TO_INT(g1);
            bf = Q_24_8_TO_INT(b1);
            *r3 = RGB2(rf, gf, bf);
            r3 += d;
            r1 += dr;
            g1 += dg;
            b1 += db;
        }
        rf = Q_24_8_TO_INT(r2);
        gf = Q_24_8_TO_INT(g2);
        bf = Q_24_8_TO_INT(b2);
        *r3 = RGB2(rf, gf, bf);
        a++;
        b++;
        palettes++;
    }
}

void Pokenav_StateFunc016(void)
{
    gPokenavStructPtr->unk6DA0 = (gPokenavStructPtr->unk6DA0 + 1) & 1;
    if (gPokenavStructPtr->unk6DA0)
        gPokenavStructPtr->unk6DA2++;

    REG_BG3HOFS = gPokenavStructPtr->unk6DA2;
}

void Pokenav_StateFunc017(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0 || (gPokenavStructPtr->unk6DA2 & 0x7) != 0)
    {
        Pokenav_StateFunc016();
    }
    else
    {
        u16 value = gPokenavStructPtr->unk6DA2 & 0x7;
        gPokenavStructPtr->unk6DA2 = value;
        gPokenavStructPtr->unk6DA0 = value;
        REG_BG3HOFS = value;
    }
}

void Pokenav_StateFunc011(void)
{
    gPokenavStructPtr->unk6DA2 = 0;
    gPokenavStructPtr->unk6DA0 = 0;
    gPokenavStructPtr->taskId6DA4 = CreateTask(Pokenav_StateFunc017, 80);
}

void Pokenav_StateFunc018(void)
{
    if (FuncIsActiveTask(Pokenav_StateFunc017))
        DestroyTask(gPokenavStructPtr->taskId6DA4);
}

void Pokenav_StateFunc019(void)
{
    gPokenavStructPtr->unkD160 = 0;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (Pokenav_StateFunc020() != 0)
            ;
    }
}

bool8 Pokenav_StateFunc020(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();
        break;
    case 1:
        Text_LoadWindowTemplate(POKENAV_WINDOW_TEMPLATE_ID);
        break;
    case 2:
        MultistepInitMenuWindowBegin(POKENAV_WINDOW_TEMPLATE_ID);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        SetInputCallback(&gPokenavStructPtr->regionMap, gSaveBlock2.regionMapZoom ? TRUE : FALSE);
        break;
    case 6:
        if (IsRegionMapBkgndTilemap())
            return TRUE;
        break;
    case 7:
        LZ77UnCompVram(gPokenavHoennMapSquares_Gfx, (void *)VRAM + 0x5000);
        break;
    case 8:
        LoadPalette(gPokenavHoennMapSquares_Pal, 0x30, 0x20);
        Pokenav_StateFunc023();
        break;
    case 9:
        if (Pokenav_StateFunc024())
            return TRUE;
        break;
    case 10:
        Menu_DrawStdWindowFrame(16, 15, 29, 29);
        Pokenav_StateFunc025();
        break;
    case 11:
        if (!gPokenavStructPtr->regionMap.zoomed)
        {
            gPokenavStructPtr->unk7698 = 0;
            REG_BG0VOFS = 0;
        }
        else
        {
            gPokenavStructPtr->unk7698 = 96;
            REG_BG0VOFS = 96;
        }

        REG_BG0CNT = REG_BG0CNT;
        REG_BG0CNT |= 1;
        REG_BLDCNT = 0;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

asm(".include \"constants/gba_constants.inc\"\n");

void Pokenav_StateFunc025(void)
{
    int top;
    u16 i;
    u16 mapSectionId;
    u8 area;
    const u8 *secName;

    Menu_BlankWindowRect(17, 16, 28, 27);

    switch (gPokenavStructPtr->regionMap.unk16)
    {
    case 0:
        break;
    case 1:
    case 4:
        Menu_PrintText(gPokenavStructPtr->regionMap.mapSectionName, 17, 16);
        top = 18;
        for (i = 0; i < 4; i++)
        {
            secName = GetLandmarkName(
                gPokenavStructPtr->regionMap.mapSectionId,
                gPokenavStructPtr->regionMap.everGrandeCityArea,
                i);

            if (secName == NULL)
                break;
            StringCopyPadded(gPokenavStructPtr->filler769F, secName, 0, 10);
            Menu_PrintText(gPokenavStructPtr->filler769F, 17, top);
            top = (u16)(top + 2);
        }
        Menu_BlankWindowRect(17, top, 28, 26);
        break;
    case 2:
        Menu_PrintText(gPokenavStructPtr->regionMap.mapSectionName, 17, 16);
        mapSectionId = gPokenavStructPtr->regionMap.mapSectionId;
        area = gPokenavStructPtr->regionMap.everGrandeCityArea;
        if (gPokenavScroll->unkCDCC[mapSectionId][area] != NULL)
        {
            PokenavBlitRect((void *)(VRAM + 0xF800), 18, 18,
                gPokenavScroll->unkCDCC[mapSectionId][area], 0, 0, 10, 10, 10);
        }
        break;
    case 3:
        Menu_PrintText(gPokenavStructPtr->regionMap.mapSectionName, 17, 16);
        break;
    }

    if (gPokenavStructPtr->regionMap.unk16 == 2)
        Pokenav_StateFunc026();
    else
        Pokenav_StateFunc027();
}

void Pokenav_StateFunc028(void)
{
    if (!gPokenavStructPtr->regionMap.zoomed)
        Pokenav_StateFunc007(8);
    else
        Pokenav_StateFunc007(7);
}

bool8 Pokenav_StateFunc029(bool8 a)
{
    bool8 retVal = TRUE;

    if (a)
    {
        if (gPokenavStructPtr->unk7698 > 8)
        {
            gPokenavStructPtr->unk7698 -= 8;
        }
        else
        {
            gPokenavStructPtr->unk7698 = 0;
            retVal = FALSE;
        }
    }
    else
    {
        gPokenavStructPtr->unk7698 += 8;
        if (gPokenavStructPtr->unk7698 > 95)
        {
            gPokenavStructPtr->unk7698 = 96;
            retVal = FALSE;
        }
    }

    REG_BG0VOFS = gPokenavStructPtr->unk7698;

    return retVal;
}

void Pokenav_StateFunc023(void)
{
    gPokenavScroll->unkBC9A = 0;
    gPokenavScroll->unkBC9B = 0;
    Pokenav_StateFunc030();
}

bool8 Pokenav_StateFunc024(void)
{
    u16 i;
    u8 var1;
    u16 var2;

    if (gPokenavScroll->unkBC9A >= 16)
        return FALSE;

    var1 = gPokenavScroll->unkBC9A;
    var2 = gPokenavScroll->unkBC9B;
    for (i = 0; i < 2; i++)
    {
        if (gPokenavCityMaps[var1][i] != 0)
        {
            LZ77UnCompVram(gPokenavCityMaps[var1][i], gPokenavScroll->unkBC9C[var2]);
            gPokenavScroll->unkCDCC[var1][i] = gPokenavScroll->unkBC9C[var2];
            var2++;
        }
        else
        {
            gPokenavScroll->unkCDCC[var1][i] = NULL;
        }
    }

    if (++gPokenavScroll->unkBC9A >= 16)
        return FALSE;

    gPokenavScroll->unkBC9B = var2;
    return TRUE;
}

void Pokenav_StateFunc030(void)
{
    gPokenavStructPtr->unk769E = 0;
    gPokenavStructPtr->unk769C = 47;
    gPokenavStructPtr->unk769D = 0;
    gPokenavStructPtr->unk769A = 0;
}

void Pokenav_StateFunc026(void)
{
    gPokenavStructPtr->unk769E = 1;
    if (gPokenavStructPtr->unk769D == 1)
        gPokenavStructPtr->unk769D = 2;
}

void Pokenav_StateFunc027(void)
{
    PokenavBlitRect((void *)VRAM + 0xF800, 17, 28, gUiExtraTilemap18, 0, 0, 12, 1, 12);
    gPokenavStructPtr->unk769E = 0;
}

void Pokenav_StateFunc031(void)
{
    u8 var2 = gPokenavStructPtr->unk769D;

    switch (var2)
    {
    case 0:
    {
        u16 var1;

        gPokenavStructPtr->unk769C++;

        if (gPokenavStructPtr->unk769C > 47)
            gPokenavStructPtr->unk769C = var2;

        var1 = 48 - gPokenavStructPtr->unk769C;
        if (var1 > 12)
            var1 = 12;

        if (gPokenavStructPtr->unk769E != 0)
        {
            PokenavBlitRect((void *)VRAM + 0xF800, 17, 28, gUiExtraTilemap17,
                gPokenavStructPtr->unk769C, 0, var1, 1, 48);

            if (var1 < 12)
            {
                PokenavBlitRect((void *)VRAM + 0xF800, (u16)(17 + var1), 28, gUiExtraTilemap17,
                    0, 0, (u16)(12 - var1), 1, 48);
            }
        }

        if (gPokenavStructPtr->unk769C % 12 == 0)
        {
            gPokenavStructPtr->unk769D = 1;
            gPokenavStructPtr->unk769A = 0;
        }
        break;
    }
    case 1:
        gPokenavStructPtr->unk769A++;
        if (gPokenavStructPtr->unk769A > 120)
        {
            gPokenavStructPtr->unk769A = 0;
            gPokenavStructPtr->unk769D = 0;
        }
        break;
    case 2:
    {
        u16 var1;

        var1 = 48 - gPokenavStructPtr->unk769C;
        if (var1 > 12)
            var1 = 12;

        PokenavBlitRect((void *)VRAM + 0xF800, 17, 28, gUiExtraTilemap17,
            gPokenavStructPtr->unk769C, 0, var1, 1, 48);

        if (var1 < 12)
        {
            PokenavBlitRect((void *)VRAM + 0xF800, (u16)(17 + var1), 28, gUiExtraTilemap17,
                0, 0, (u16)(12 - var1), 1, 48);
        }

        gPokenavStructPtr->unk769D = 1;
        break;
    }
    }
}

void Pokenav_StateFunc032(void)
{
    gPokenavStructPtr->unkD160 = 0;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (Pokenav_StateFunc033())
            ;
    }
}

bool8 Pokenav_StateFunc033(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();
        gPokenavStructPtr->unkD162 = 2;
        break;
    case 1:
        Text_LoadWindowTemplate(POKENAV_CONDITION_WINDOW_TEMPLATE_ID);
        break;
    case 2:
        MultistepInitMenuWindowBegin(POKENAV_CONDITION_WINDOW_TEMPLATE_ID);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        Pokenav_StateFunc034();
        break;
    case 6:
        if (Pokenav_StateFunc035(0))
            return TRUE;
        break;
    case 7:
        LZ77UnCompVram(gPokenavConditionView_Gfx, (void *)VRAM + 0x5000);
        break;
    case 8:
        LZ77UnCompVram(gPokenavConditionScreenTilemap, (void *)VRAM + 0xF000);
        LoadPalette(gPokenavConditionMenu2_Pal, 0x20, 0x20);
        break;
    case 9:
        if (gPokenavStructPtr->unk76AA == 1)
            PokenavBlitRect((void *)VRAM + 0xF000, 0, 5, gPokenavExtraTilemap04, 0, 0, 9, 4, 9);
        break;
    case 10:
        LZ77UnCompVram(gUiExtraTilemap26, (void *)VRAM + 0xB800);
        break;
    case 11:
        LoadPalette(gPokenavExtraPalette05, 0x30, 0x20);
        LoadPalette(gPokenavConditionInterface_Pal, 0xB0, 0x20);
        LoadPalette(gPokenavConditionOverlay_Pal, 0xC0, 0x20);
        Pokenav_StateFunc036();
        break;
    case 12:
        Pokenav_StateFunc037(gPokenavScroll->unk8fe9);
        break;
    case 13:
        REG_BG3CNT = 0x1E03;
        REG_BG2CNT = 0x1702;
        REG_BLDCNT = 0x844;
        REG_BLDALPHA = 0x40B;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void Pokenav_StateFunc038(bool8 bg2on)
{
    if (bg2on)
        REG_DISPCNT |= DISPCNT_BG2_ON;
    else
        REG_DISPCNT &= ~DISPCNT_BG2_ON;
}

void Pokenav_StateFunc036(void)
{
    REG_WIN0H = WIN_RANGE(0, 240);
    REG_WIN1H = WIN_RANGE(0, 155);
    REG_WIN0V = WIN_RANGE(56, 121);
    REG_WIN1V = WIN_RANGE(56, 121);
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x001B;
}

void Pokenav_StateFunc037(u16 a)
{
    Menu_PrintText(gPokenavScroll->unk8829[a], 13, 1);

    if (gPokenavConditionWork->unk893B[a] != 0)
    {
        PokenavBlitRect((void *)VRAM + 0xF000, 21, 1, gPokenavExtraTilemap04 - 8,
            0, 0, 1, 2, 2);
    }

    if (gPokenavStructPtr->unk76AA == 1)
    {
        Menu_PrintText(gPokenavScroll->unk88E9[a], 13, 3);
        Pokenav_CopyDecimalNumber(gPokenavScroll->unk8788, gPokenavScroll->unk893c[gPokenavScroll->unk87DC].unk2_5);
        Menu_PrintText(gPokenavScroll->unk8788, 1, 6);
    }
}

void Pokenav_StateFunc040(u8 a)
{
    gPokenavStructPtr->unk306 = 0;
    gPokenavScroll->unk87CA = a;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (Pokenav_StateFunc041())
            ;
    }
}

bool8 Pokenav_StateFunc041(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();

        gPokenavScroll->unk87C8 = gPokenavScroll->unk87CA == 1;
        gPokenavStructPtr->unkD162 = 2;
        break;
    case 1:
        Text_LoadWindowTemplate(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
        break;
    case 2:
        MultistepInitMenuWindowBegin(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
        {
            return TRUE;
        }
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        LZ77UnCompVram(gUiExtraTilemap22, (void *)VRAM + 0xE800);
        break;
    case 6:
        LZ77UnCompVram(gPokenavConditionSearch2_Gfx, (void *)VRAM + 0x8000);
        break;
    case 7:
        LoadPalette(gPokenavExtraPalette07, 0x20, 0x20);
        LoadPalette(gPokenavExtraPalette07, 0xF0, 0x20);
        LoadPalette(gPokenavExtraPalette09, 0x40, 0x20);

        if (gPokenavScroll->unk87CA == 0)
        {
            LoadPalette(gPokenavConditionSearch2_Pal, 0x30, 0x20);
            gPlttBufferUnfaded[0] = gPokenavConditionSearch2_Pal[5];
            LoadPalette(gPokenavConditionSearch_Pal, 0xB0, 0x20);
            LoadPalette(gPokenavConditionPaletteA, 0xC0, 0x20);
        }
        else if (gPokenavScroll->unk87CA == 1)
        {
            LoadPalette(gPokenavExtraPalette06, 0x30, 0x20);
            gPlttBufferUnfaded[0] = gPokenavExtraPalette06[5];
            LoadPalette(gPokenavConditionSearch_Pal, 0xB0, 0x20);
            LoadPalette(gPokenavConditionPaletteA, 0xC0, 0x20);
        }
        else
        {
            LoadPalette(gUiExtraPalette04, 0x30, 0x20);
            gPlttBufferUnfaded[0] = gUiExtraPalette04[5];
            LoadPalette(gPokenavExtraPalette08, 0x50, 0x20);
        }
        break;
    case 8:
        if (gPokenavScroll->unk87CA != 2)
        {
            PokenavBlitRect((void *)VRAM + 0xE800, 0, 5, gUiExtraTilemap23, 0, 0, 9, 4, 9);
        }
        else
        {
            PokenavBlitRect((void *)VRAM + 0xE800, 0, 4, gUiExtraTilemap25, 0, 0, 12, 10, 12);
            PokenavBlitRect((void *)VRAM + 0xE800, 0, 8, gUiExtraTilemap24, 0, 0, 12, 10, 12);
        }
        break;
    case 9:
        LZ77UnCompVram(gPokenavExtraGfx03, (void *)VRAM + 0x5000);
        break;
    case 10:
    DmaClear16(3, (void *)VRAM + 0xF800, 0x800);
        break;
    case 11:
        Pokenav_StateFunc042();
        break;
    case 12:
        if (Pokenav_StateFunc043())
        {
            return TRUE;
        }
        break;
    case 13:
        if (gPokenavScroll->unk87CA != 2)
        {
            ShowMapNamePopUpWindow();
        }
        else
        {
            Pokenav_StateFunc044(0);
            Pokenav_StateFunc045((u8)gPokenavScroll->unk876E);
        }
        break;
    case 14:
        REG_BG2CNT = 0x1D0A;
        REG_BG3CNT = 0x1E03;
        REG_BG0CNT = 0x1F01;
        REG_BG3VOFS = 0xF8;

        gPokenavScroll->unk8776 = 0xF8;
        gPokenavScroll->unk8778 = 0;

        REG_BLDCNT = 0;
        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc046(s16 arg0)
{
    s16 var0;
    s16 var1;
    s16 var2;

    gPokenavScroll->unk877C = arg0 * 16;
    gPokenavScroll->unk877A = (arg0 == 1 || arg0 == -1) ? 4 : 8;
    if (arg0 < 0)
    {
        gPokenavScroll->unk877A *= -1;
        var0 = arg0 * 2 + gPokenavScroll->unk8778;
        var1 = arg0 + gPokenavScroll->unk8770;
        if (var1 < 0)
            var1 += gPokenavScroll->unk8774 + 1;

        arg0 *= -1;
    }
    else
    {
        var0 = gPokenavScroll->unk8778 + 16;
        var1 = gPokenavScroll->unk8772 + 1;
    }

    if (var1 > gPokenavScroll->unk8774)
        var1 = 0;

    var2 = var0 & 0x1F;
    Pokenav_StateFunc047(var1, var2, arg0);
}

bool8 Pokenav_StateFunc048(void)
{
    if (!Pokenav_StateFunc049())
    {
        if (gPokenavScroll->unk877C == 0)
            return FALSE;

        gPokenavScroll->unk877C -= gPokenavScroll->unk877A;
        gPokenavScroll->unk8776 += gPokenavScroll->unk877A;
        gPokenavScroll->unk8776 &= 0xFF;
        REG_BG3VOFS = gPokenavScroll->unk8776;
        if (gPokenavScroll->unk877C == 0)
        {
            gPokenavScroll->unk8778 = ((8 + gPokenavScroll->unk8776) & 0xFF) / 8;
            return FALSE;
        }
    }

    return TRUE;
}

void ShowMapNamePopUpWindow(void)
{
    switch (gPokenavScroll->unk87CA)
    {
    case 0:
        Pokenav_CopyDecimalNumber(gPokenavScroll->unk8788, gPokenavScroll->unk893c[gPokenavScroll->unk876E].unk2_5);
        break;
    case 1:
        Pokenav_CopySelectionCounter(gPokenavScroll->unk8788, gPokenavScroll->unk876E + 1);
        break;
    default:
        return;
    }

    BasicInitMenuWindow(POKENAV_MAP_NAME_WINDOW_TEMPLATE_ID);
    Menu_PrintText(gPokenavScroll->unk8788, 1, 6);
}

void Pokenav_StateFunc044(u8 arg0)
{
    u32 numTrainerBattles;

    BasicInitMenuWindow(POKENAV_MAP_NAME_WINDOW_TEMPLATE_ID);
    switch (arg0)
    {
    case 0:
    case 1:
        Menu_PrintText(gOtherText_NumberRegistered, 1, 9);
        if (arg0 != 0)
            break;
        // fall through
    case 2:
        ConvertIntToDecimalStringN(
            gPokenavScroll->unk8788,
            gPokenavScroll->unk8774 + 1,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        Menu_PrintText(gPokenavScroll->unk8788, 5, 11);
        if (arg0 != 0)
            break;
        // fall through
    case 3:
        Menu_PrintText(gOtherText_NumberBattles, 1, 13);
        if (arg0 != 0)
            break;
        // fall through
    case 4:
        numTrainerBattles = GetGameStat(GAME_STAT_TRAINER_BATTLES);
        if (numTrainerBattles > 99999)
            numTrainerBattles = 99999;

        ConvertIntToDecimalStringN(
            gPokenavScroll->unk8788,
            numTrainerBattles,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        Menu_PrintText(gPokenavScroll->unk8788, 5, 15);
        break;
    }
}

void Pokenav_StateFunc051(void)
{
    u16 line;

    StringFill(gPokenavStructPtr->fillerD114, 0, 9);
    BasicInitMenuWindow(POKENAV_MAP_NAME_WINDOW_TEMPLATE_ID);

    for (line = 0; line < 4; line++)
        Menu_PrintText(gPokenavStructPtr->fillerD114, 1, 9 + line * 2);
}

void Pokenav_StateFunc042(void)
{
    u16 var0 = (gPokenavScroll->unk8772 - gPokenavScroll->unk8770) + 1;
    s16 i;

    if ((s16)var0 < 8)
    {
        i = (s16)var0 * 2;
        StringFill(gPokenavScroll->unk8788, 0, 17);
        for (; i <= 15; i += 2)
            Menu_PrintText(gPokenavScroll->unk8788, 13, i);
    }

    {
        register u16 start asm("r0") = gPokenavScroll->unk8770;

        asm(".syntax unified\n\tadds r2, %1, #0\n\tmovs r1, #0\n\tbl Pokenav_StateFunc047\n\t.syntax divided"
            : : "r"(start), "r"(var0) : "r1", "r2", "lr");
    }
}

bool8 Pokenav_StateFunc043(void)
{
    return Pokenav_StateFunc049();
}

void Pokenav_StateFunc047(u16 arg0, u16 arg1, u16 arg2)
{
    gPokenavScroll->unk877E = arg0;
    gPokenavScroll->unk8780 = arg1;
    gPokenavScroll->unk8784 = arg2;
    gPokenavScroll->unk8786 = 0;
}

bool8 Pokenav_StateFunc049(void)
{
    s32 r8;
    if (gPokenavScroll->unk8784 == 0)
        return FALSE;
    r8 = 0;
    while (1)
    {
        gPokenavMenuActionFunctions[gPokenavScroll->unk87CA](gPokenavScroll->unk877E, gPokenavScroll->unk8780);
        if (--gPokenavScroll->unk8784 == 0)
            return FALSE;
        if (++gPokenavScroll->unk877E > gPokenavScroll->unk8774)
            gPokenavScroll->unk877E = r8;
        gPokenavScroll->unk8780 += 2;
        gPokenavScroll->unk8780 &= 0x1F;
        break;
    }
    return TRUE;
}

void Pokenav_StateFunc052(u16 arg0, u16 arg1)
{
    u8 var0 = gPokenavScroll->unk87C8 == 0 ? 2 : 1;
    u16 one;

    gPokenavScroll->unk8788[0] = 0;
    Pokenav_CopyMonDataString(&gPokenavScroll->unk8788[1], arg0, var0);
    BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
    Menu_PrintText(gPokenavScroll->unk8788, 13, arg1);
    PokenavBlitRect((void *)VRAM + 0xF000, 22, arg1, gPokenavExtraGfx03 + 0x50, 0, 0, (one = 1), 2, one);
}

void Pokenav_StateFunc053(u16 arg0, u16 arg1)
{
    HandleStringFillInitialize(gPokenavScroll->unk8788, arg0);
    arg1 &= 0x1F;
    BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
    Menu_PrintText(gPokenavScroll->unk8788, 13, arg1);
    if (arg0 < gPokenavStructPtr->unkD158 && gPokenavStructPtr->trainersEye[arg0].rematchNo != 0)
        PokenavBlitRect((void *)VRAM + 0xF000, 29, arg1, sPokenavSmallBlitSource, 0, 0, 1, 2, 1);
    else
        PokenavBlitRect((void *)VRAM + 0xF000, 29, arg1, sPokenavLargeBlitSource, 0, 0, 1, 2, 1);
}

void Pokenav_StateFunc055(void)
{
    gPokenavStructPtr->unkD15C = 0;
    gPokenavStructPtr->unk306 = 0;
    StringFill(gPokenavScroll->unk8788, 0, 17);
}

bool8 Pokenav_StateFunc056(void)
{
    u16 top;
    if (gPokenavStructPtr->unkD15C > 8)
    {
        return FALSE;
    }

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        if (gPokenavStructPtr->unkD15C < 8)
        {
            top = (gPokenavScroll->unk8778
                   + (gPokenavStructPtr->unkD15C * 2)) & 0x1F;
            if (gPokenavStructPtr->unkD15C != gPokenavScroll->unk876C)
            {
                BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
                Menu_PrintText(gPokenavScroll->unk8788, 13, top);
            }

            if (!gPokenavStructPtr->unkD15C)
                Pokenav_StateFunc051();

            gPokenavStructPtr->unkD15C++;
            return TRUE;
        }
        else
        {
            u16 i;
            BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
            top = (gPokenavScroll->unk8778 + 16) & 0x1F;
            for (i = 0; i < 8; i++)
            {
                Menu_PrintText(gPokenavScroll->unk8788, 13, top);
                top = (top + 2) & 0x1F;
            }

            gPokenavStructPtr->unkD15C++;
            return FALSE;
        }
    }
    else
    {
        return TRUE;
    }
}

void Pokenav_StateFunc057(void)
{
    gPokenavStructPtr->unkD15C = 0;
    gPokenavStructPtr->unk306 = 0;
}

bool8 Pokenav_StateFunc058(void)
{
    if (gPokenavStructPtr->unkD15C > 7)
        return FALSE;

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
        Pokenav_StateFunc053(gPokenavScroll->unk8770 + gPokenavStructPtr->unkD15C,
                    gPokenavScroll->unk8778 + gPokenavStructPtr->unkD15C * 2);

        if ((++gPokenavStructPtr->unkD15C) > 7)
        {
            Pokenav_StateFunc044(0);
            return FALSE;
        }
    }

    return TRUE;
}

void LoadTrainerEyesDescriptionLines(void)
{
    u16 i;
    int trainerEyesId;
    const u8 *curChar;

    gPokenavStructPtr->unk306 = 0;
    gPokenavStructPtr->unkD15C = 0;
    trainerEyesId = gPokenavStructPtr->trainersEye[gPokenavScroll->unk876E].rematchTableIdx;
    gPokenavStructPtr->trainerEyeDescriptionLines[0] = gTrainerEyeDescriptions[trainerEyesId];

    // Find the start of the 3 other lines in the Trainer's Eyes description.
    curChar = gPokenavStructPtr->trainerEyeDescriptionLines[0];
    for (i = 0; i < 3; i++)
    {
        while (*curChar != EOS)
            curChar++;
        gPokenavStructPtr->trainerEyeDescriptionLines[i + 1] = ++curChar;
    }
}

bool8 Pokenav_StateFunc059(void)
{
    u16 top;

    if (gPokenavStructPtr->unkD15C == 7)
        return FALSE;
    if (++gPokenavStructPtr->unk306 < 2)
        return TRUE;
    gPokenavStructPtr->unk306 = 0;
    BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
    top = (gPokenavStructPtr->unk877C + 2 + gPokenavStructPtr->unkD15C * 2) & 0x1F;

    switch (gPokenavStructPtr->unkD15C)
    {
    default:
        return FALSE;
    case 0:
        Menu_PrintText(gOtherText_Strategy, 13, top);
        break;
    case 1:
        gPokenavScroll->unk8788[0] = 0;
        StringCopyPadded(&gPokenavScroll->unk8788[1], gPokenavStructPtr->trainerEyeDescriptionLines[0], 0, 15);
        Menu_PrintText(gPokenavScroll->unk8788, 13, top);
        break;
    case 2:
        Menu_PrintText(gOtherText_TrainersPokemon, 13, top);
        break;
    case 3:
        gPokenavScroll->unk8788[0] = 0;
        StringCopyPadded(&gPokenavScroll->unk8788[1], gPokenavStructPtr->trainerEyeDescriptionLines[1], 0, 15);
        Menu_PrintText(gPokenavScroll->unk8788, 13, top);
        break;
    case 4:
        Menu_PrintText(gOtherText_SelfIntroduction, 13, top);
        break;
    case 5:
        gPokenavScroll->unk8788[0] = 0;
        StringCopyPadded(&gPokenavScroll->unk8788[1], gPokenavStructPtr->trainerEyeDescriptionLines[2], 0, 15);
        Menu_PrintText(gPokenavScroll->unk8788, 13, top);
        break;
    case 6:
        gPokenavScroll->unk8788[0] = 0;
        StringCopyPadded(&gPokenavScroll->unk8788[1], gPokenavStructPtr->trainerEyeDescriptionLines[3], 0, 15);
        Menu_PrintText(gPokenavScroll->unk8788, 13, top);
        return FALSE;
    }
    gPokenavStructPtr->unkD15C++;
    return TRUE;
}

void Pokenav_StateFunc060(void)
{
    gPokenavStructPtr->unk306 = 0;
    gPokenavStructPtr->unkD15C = 0;
    StringFill(gPokenavScroll->unk8788, CHAR_SPACE, 16);
}

bool8 Pokenav_StateFunc061(void)
{
    int top;
    if (gPokenavStructPtr->unkD15C > 6)
        return FALSE;

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        top = (gPokenavScroll->unk8778
               + 2 + gPokenavStructPtr->unkD15C * 2) & 0x1F;
        BasicInitMenuWindow(POKENAV_CONDITION_SEARCH_WINDOW_TEMPLATE_ID);
        Menu_PrintText(gPokenavScroll->unk8788, 13, top);
        gPokenavStructPtr->unkD15C++;
    }

    return TRUE;
}

void Pokenav_StateFunc062(void)
{
    s16 var0 = gPokenavScroll->unk876C;
    gPokenavScroll->unk877C = var0 * 16;
    gPokenavScroll->unk877A = var0 == 1 ? 4 : 8;
}

void Pokenav_StateFunc063(void)
{
    s16 var0 = gPokenavScroll->unk876C * -1;
    gPokenavScroll->unk877C = var0 * 16;
    gPokenavScroll->unk877A = var0 == -1 ? -4 : -8;
}

bool8 Pokenav_StateFunc064(void)
{
    return Pokenav_StateFunc048();
}

void Pokenav_StateFunc045(u8 arg0)
{
    u16 var0;
    u16 padding;

    var0 = GetMapSectionName(gPokenavScroll->unk8788,
                             gPokenavStructPtr->trainersEye[arg0].regionMapSectionId, 0)
           - gPokenavScroll->unk8788;
    for (padding = 0; padding + var0 <= 9; padding++)
        gPokenavStructPtr->unkD138[padding] = 0;
    StringCopy(&gPokenavStructPtr->unkD138[padding], gPokenavScroll->unk8788);
    BasicInitMenuWindow(POKENAV_MAP_NAME_WINDOW_TEMPLATE_ID);
    Menu_PrintText(gPokenavStructPtr->unkD138, 0, 5);
}

void Pokenav_StateFunc065(void)
{
    Pokenav_StateFunc053(gPokenavScroll->unk876E, gPokenavScroll->unk8778);
}

bool8 Pokenav_StateFunc066(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();
        gPokenavStructPtr->unkD162 = 15;
        break;
    case 1:
        Text_LoadWindowTemplate(POKENAV_RIBBON_VIEW_WINDOW_TEMPLATE_ID);
        break;
    case 2:
        MultistepInitMenuWindowBegin(POKENAV_RIBBON_VIEW_WINDOW_TEMPLATE_ID);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        Pokenav_StateFunc034();
        break;
    case 6:
        if (Pokenav_StateFunc035(1))
            return TRUE;
        break;
    case 7:
        LZ77UnCompWram(gUiExtraTilemap21, gPokenavScroll->unk934C);
        break;
    case 8:
        DrawMonRibbonIcons();
        break;
    case 9:
        Pokenav_StateFunc067();
        break;
    case 10:
        LZ77UnCompVram(gPokenavRibbonView_Gfx, (void *)(VRAM + 0x8000));
        break;
    case 11:
        LZ77UnCompVram(gPokenavRibbonsHalfGfx, (void *)(VRAM + 0x8200));
        break;
    case 12:
        LoadPalette(gPokenavRibbonView_Pal, 0x20, 0x20);
        LoadPalette(gPokenavExtraPalette10, 0xF0, 0x20);
        LoadPalette(gPokenavRibbonPalettes[0], 0x30, 0xA0);
        LoadPalette(gPokenavRibbonInterface_Pal, 0xB0, 0x20);
        LoadPalette(gPokenavRibbonPaletteTail, 0xC0, 0x20);
        break;
    case 13:
        Pokenav_StateFunc068();
        break;
    case 14:
        REG_BG2CNT = 0x1E02;
        REG_BG3CNT = 0x170B;
        REG_BLDCNT = 0;
        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void DrawMonRibbonIcons(void)
{
    u16 i;
    u16 offset;
    u8 index, palette, tile;
    u8 var0;

    offset = 0x8B;
    var0 = gPokenavScroll->unkBC8E - gPokenavScroll->unkBC8F;

    for (i = 0; i < 8; i++)
    CpuFill16(0x2000, &gPokenavScroll->unk934C[offset + i * 32], 0x24);

    for (i = 0; i < var0; i++)
    {
        index = gPokenavScroll->unkBC4C[i];
        palette = gPokenavRibbonsIconGfx[index][1] + 3;
        tile = gPokenavRibbonsIconGfx[index][0] * 2 + 0x10;
        gPokenavScroll->unk934C[offset] = (palette << 12) | tile;
        gPokenavScroll->unk934C[offset + 1] = ((palette << 12) | 0x400) | tile;
        gPokenavScroll->unk934C[offset + 0x20] = (palette << 12) | (tile + 1);
        gPokenavScroll->unk934C[offset + 0x21] = (palette << 12) | 0x400 | (tile + 1);

        if ((i + 1) % 9 == 0)
            offset += 0x30;
        else
            offset += 2;
    }

    offset = 0x14B;
    for (i = 0; i < gPokenavScroll->unkBC8F; i++)
    {
        index = gPokenavScroll->unkBC4C[var0 + i];
        palette = gPokenavRibbonsIconGfx[index][1] + 3;
        tile = gPokenavRibbonsIconGfx[index][0] * 2 + 0x10;
        gPokenavScroll->unk934C[offset] = (palette << 12) | tile;
        gPokenavScroll->unk934C[offset + 1] = ((palette << 12) | 0x400) | tile;
        gPokenavScroll->unk934C[offset + 0x20] = (palette << 12) | (tile + 1);
        gPokenavScroll->unk934C[offset + 0x21] = (palette << 12) | 0x400 | (tile + 1);

        offset += 2;
    }
}

void Pokenav_StateFunc067(void)
{
    u16 *src = gPokenavScroll->unk934C;
    u16 *dest = (u16 *)(VRAM + 0xB800);
    DmaCopy32(3, src, dest, 0x500);
    gPlttBufferUnfaded[0] = gPokenavRibbonView_Pal[14];
}

void Pokenav_StateFunc068(void)
{
    Menu_PrintText(gPokenavScroll->unk8829[0], 14, 1);
    PokenavBlitRect((void *)VRAM + 0xB800, 22, 1, gPokenavRibbonNameTilemap,
                    0, 0, 1, 2, 1);
        Pokenav_CopySelectionCounter(gPokenavScroll->unk8788, gPokenavScroll->unk876E + 1);
    Menu_PrintText(gPokenavScroll->unk8788, 1, 5);
}

void Pokenav_StateFunc069(void)
{
    u8 *buffer = gPokenavScroll->unk8788;

    StringFill(buffer, 0, 16);
    Menu_PrintText(buffer, 14, 1);
    Menu_PrintText(buffer, 12, 13);
    Menu_PrintText(buffer, 12, 15);
}

// This is a fakematching function, due to a hardcoded access of gSaveBlock1.
// Due to this hardcoded address access, gift ribbons do not properly display
// their descriptions, since the hardcoded access is inside of the LinkBattleRecords
// save data, rather than the giftRibbons array, which is almost certainly what the
// intended access is.
void Pokenav_StateFunc070(void)
{
    register u8 *arr asm("r0");

    if (gPokenavScroll->unkBC91 < 3)
    {
        sPokenavRibbonId = gPokenavScroll->unkBC91 * 9 + gPokenavScroll->unkBC90;
        sPokenavRibbonId = gPokenavScroll->unkBC4C[sPokenavRibbonId];
        StringCopyPadded((u8 *)gPokenavStructPtr + 0xBC70,
                         gRibbonDescriptions[sPokenavRibbonId][0], 0, 16);
        StringCopyPadded((u8 *)gPokenavStructPtr + 0xBC81,
                         gRibbonDescriptions[sPokenavRibbonId][1], 0, 16);
    }
    else
    {
        sPokenavRibbonId = gPokenavScroll->unkBC8E - gPokenavScroll->unkBC8F;
        sPokenavRibbonId = gPokenavScroll->unkBC4C[sPokenavRibbonId + gPokenavScroll->unkBC90];

        arr = (u8 *)&gSaveBlock1;
        sPokenavRibbonId = *(arr + sPokenavRibbonId + 0x30F7);
        if (sPokenavRibbonId)
        {
            sPokenavRibbonId--;
            StringCopyPadded((u8 *)gPokenavStructPtr + 0xBC70,
                             gGiftRibbonDescriptions[sPokenavRibbonId][0], 0, 16);
            StringCopyPadded((u8 *)gPokenavStructPtr + 0xBC81,
                             gGiftRibbonDescriptions[sPokenavRibbonId][1], 0, 16);
        }
        else
        {
            StringFill((u8 *)gPokenavStructPtr + 0xBC70, 0, 16);
            StringFill((u8 *)gPokenavStructPtr + 0xBC81, 0, 16);
        }
    }

    Menu_PrintText((u8 *)gPokenavStructPtr + 0xBC70, 12, 13);
    Menu_PrintText((u8 *)gPokenavStructPtr + 0xBC81, 12, 15);
}

void Pokenav_StateFunc071(void)
{
    u8 *buffer;
    Menu_EraseWindowRect(12, 13, 27, 16);
    buffer = StringCopy(gPokenavScroll->unk8788, gOtherText_Ribbons);
    buffer[0] = CHAR_SPACE;
    buffer++;
    buffer = ConvertIntToDecimalStringN(
        buffer,
        gPokenavScroll->unk893c[gPokenavScroll->unk87DC].unk0,
        STR_CONV_MODE_LEFT_ALIGN,
        2);
    buffer[0] = '\n';
    buffer[1] = EOS;
    Menu_PrintText(gPokenavScroll->unk8788, 12, 13);
}

void Pokenav_StateFunc034(void)
{
    gPokenavScroll->unk8764 = 0;
}

bool8 Pokenav_StateFunc035(u8 arg0)
{
    switch (gPokenavScroll->unk8764)
    {
    case 0:
        break;
    case 1:
        LZ77UnCompVram(gUiExtraTilemap27, (void *)(VRAM + 0xE800));
        break;
    case 2:
    DmaCopy16Defvars(3, gPokenavRibbonPokeView_Gfx, (void *)(VRAM + 0xE000), 0xE0);
        break;
    case 3:
        if (!arg0)
            LoadPalette(gPokenavExtraPalette03, 0xD0, 0x20);
        else
            LoadPalette(gPokenavExtraPalette04, 0xD0, 0x20);

        gPokenavScroll->unk8766 = -80;
        REG_BG0CNT = 0x1D0D;
        gPokenavScroll->unk8764++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavScroll->unk8764++;
    return TRUE;
}

bool8 Pokenav_StateFunc072(void)
{
    gPokenavScroll->unk8766 += 0x10;
    if (gPokenavScroll->unk8766 > 0)
        gPokenavScroll->unk8766 = 0;

    return gPokenavScroll->unk8766 != 0;
}

bool8 Pokenav_StateFunc073(void)
{
    gPokenavScroll->unk8766 -= 0x10;
    if (gPokenavScroll->unk8766 < -0x50)
        gPokenavScroll->unk8766 = -0x50;

    return gPokenavScroll->unk8766 != -0x50;
}

bool8 Pokenav_StateFunc074(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        Pokenav_ResetBackgroundPositions();
        gPokenavStructPtr->unkD162 = 2;
        break;
    case 1:
        Pokenav_StateFunc034();
        break;
    case 2:
        if (Pokenav_StateFunc035(0))
            return TRUE;
        break;
    case 3:
        LZ77UnCompVram(gPokenavConditionView_Gfx, (void *)(VRAM + 0x5000));
        break;
    case 4:
        LZ77UnCompVram(gPokenavConditionScreenTilemap, (void *)(VRAM + 0xF000));
        LoadPalette(gPokenavConditionMenu2_Pal, 0x20, 0x20);
        break;
    case 5:
        UnusedWriteRectCpu((void *)VRAM + 0xF000, 0, 13, sPokenavSummaryTilemap, 0, 0, 11, 4, 11);
        break;
    case 6:
        LZ77UnCompVram(gUiExtraTilemap26, (void *)(VRAM + 0xB800));
        break;
    case 7:
        LoadPalette(gPokenavExtraPalette05, 0x30, 0x20);
        LoadPalette(gPokenavConditionInterface_Pal, 0xB0, 0x20);
        LoadPalette(gPokenavConditionOverlay_Pal, 0xC0, 0x20);
        Pokenav_StateFunc036();
        break;
    case 8:
        Pokenav_StateFunc037(gPokenavScroll->unk8fe9);
        break;
    case 9:
        REG_BG3CNT = 0x1E03;
        REG_BG2CNT = 0x1702;
        REG_BLDCNT = 0x844;
        REG_BLDALPHA = 0x40B;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void Pokenav_StateFunc075(void)
{
    if (gPokenavScroll->unk893c[gPokenavScroll->unk87DC].unk3_14)
    {
        u8 nature = GetNature(&gPlayerParty[GetPartyIdFromSelectionId_(gPokenavScroll->unk87DC)]);
        StringCopyPadded(StringCopy(gPokenavScroll->unk8788, gOtherText_Nature2),
                         gNatureNamePointers[nature], 0, 5);
    }
    else
    {
        StringFill(gPokenavScroll->unk8788, 0, 10);
    }

    Menu_PrintText(gPokenavScroll->unk8788, 0, 14);
}

void Pokenav_StateFunc077(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (gPokenavStructPtr->unk6DAC == 0)
        while (Pokenav_StateFunc078());
}

bool8 Pokenav_StateFunc078(void)
{
    u16 i, j;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        for (i = 0; i < 6; i++)
        {
            for (j = 0; j < 4; j++)
                gPokenavStructPtr->unk320[i][j] = NULL;
        }

        gPokenavStructPtr->unk311 = 0;
        break;
    case 1:
        LZ77UnCompWram(gPokenavMenuOptions_Gfx, gPokenavStructPtr->unk388);
        break;
    case 2:
        LZ77UnCompWram(gPokenavConditionMenu_Gfx, gPokenavStructPtr->unk1788);
        break;
    case 3:
        LZ77UnCompWram(gPokenavConditionSearch_Gfx, gPokenavStructPtr->unk2388);
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc079(u8 arg0)
{
    gPokenavStructPtr->unk306 = 0;
    if (gPokenavStructPtr->unk6DAC == 0)
        while (Pokenav_StateFunc080(arg0));
}

bool8 Pokenav_StateFunc080(u8 arg0)
{
    u16 animNum;
    u16 topOffset;
    u16 height;
    u16 middle;
    u8 spriteId;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
    {
        Pokenav_StateFunc081(arg0);
        break;
    }
    case 1:
    {
        Pokenav_StateFunc082(arg0);
        break;
    }
    case 2:
    {
        u16 i, j;

        switch (arg0)
        {
        case 0:
            topOffset = 42;
            height = 20;
            gPokenavStructPtr->unk30E = 5;
            break;
        case 1:
            topOffset = 56;
            height = 20;
            gPokenavStructPtr->unk30E = 3;
            break;
        case 2:
            topOffset = 40;
            height = 16;
            gPokenavStructPtr->unk30E = 6;
            break;
        default:
            return FALSE;
        }

        animNum = 0;
        for (i = 0; i < gPokenavStructPtr->unk30E; i++)
        {
            middle = (height * i) + topOffset - 8;
            gPokenavStructPtr->unk314[i] = (middle << 8) | (middle + 0x11);
            if (!arg0)
            {
                if (gPokenavStructPtr->unk6DB2[i] == 0)
                {
                    for (j = 0; j < 4; j++)
                        gPokenavStructPtr->unk320[i][j] = NULL;
                    continue;
                }
                else
                {
                    animNum = (gPokenavStructPtr->unk6DB2[i] - 1) * 4;
                }
            }

            for (j = 0; j < 4; j++)
            {
                spriteId = CreateSprite(&sPokenavSpinningSpriteTemplate, j * 32 + 256, (height * i) + topOffset, 0);
                if (spriteId == MAX_SPRITES)
                    return FALSE;
                gPokenavStructPtr->unk320[i][j] = &gSprites[spriteId];
                gPokenavStructPtr->unk320[i][j]->data[0] = i;
                gPokenavStructPtr->unk320[i][j]->data[1] = j;
                gPokenavStructPtr->unk320[i][j]->data[2] = j * 32 + 152;
                gPokenavStructPtr->unk320[i][j]->data[3] = j * 32 + 256;
                StartSpriteAnim(gPokenavStructPtr->unk320[i][j], animNum++);

                if ((arg0 == 2 || arg0 == 0) && i > 2)
                {
                    gPokenavStructPtr->unk320[i][j]->oam.paletteNum = IndexOfSpritePaletteTag(0x1);
                }
            }
        }
    }
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc083(void)
{
    u16 i, j;
    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        for (j = 0; j < 4; j++)
        {
            if (gPokenavStructPtr->unk320[i][j])
                gPokenavStructPtr->unk320[i][j]->callback = Pokenav_StateFunc084;
        }
    }

    PlaySE(SE_WIN_OPEN);
}

bool8 Pokenav_StateFunc085(void)
{
    if (Pokenav_StateFunc086())
    {
        Pokenav_StateFunc087();
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

bool8 Pokenav_StateFunc088(void)
{
    return !Pokenav_StateFunc086();
}

void Pokenav_StateFunc089(void)
{
    u16 i, j;

    gPokenavStructPtr->unk30F = 0;
    Pokenav_StateFunc090();
    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        if (i != gPokenavStructPtr->unk6DAD)
        {
            for (j = 0; j < 4; j++)
            {
                if (gPokenavStructPtr->unk320[i][j])
                    gPokenavStructPtr->unk320[i][j]->callback = Pokenav_StateFunc091;
            }
        }
    }
}

bool8 Pokenav_StateFunc092(void)
{
    u16 j;

    switch (gPokenavStructPtr->unk30F)
    {
    case 0:
        if (Pokenav_StateFunc093())
        {
            for (j = 0; j < 4; j++)
            {
                struct Sprite *sprite = gPokenavStructPtr->unk320[gPokenavStructPtr->unk6DAD][j];
                sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                sprite->affineAnims = sPokenavSpinningAffineAnimTable;
                InitSpriteAffineAnim(sprite);
                sprite->data[4] = j * 4 - 6;
                sprite->data[4] /= 2;
                sprite->data[5] = sprite->data[4] * 8;
                sprite->callback = Pokenav_StateFunc091;
            }

            Pokenav_StateFunc094();
            gPokenavStructPtr->unk30F++;
        }
        break;
    case 1:
        if (Pokenav_StateFunc095())
        {
            Pokenav_StateFunc096();
            FreeSpriteTilesByTag(0x0);
            FreeSpritePaletteByTag(0x0);
            FreeSpritePaletteByTag(0x1);
            return FALSE;
        }
        break;
    }

    return TRUE;
}

void Pokenav_StateFunc097(void)
{
    if (gPokenavStructPtr->unk311 == 1)
    {
        REG_WIN0V = gPokenavStructPtr->unk314[gPokenavStructPtr->unk6DAD];
        REG_BLDY = gSineTable[gPokenavStructPtr->unk312] >> 5;
        gPokenavStructPtr->unk312 += 3;
        gPokenavStructPtr->unk312 &= 0x7F;
    }
    else if (gPokenavStructPtr->unk311 == 2)
    {
        REG_BLDALPHA = gPokenavWindowBlendAlphaTable[gPokenavStructPtr->unk312];
        if (gPokenavStructPtr->unk312 < 15)
            gPokenavStructPtr->unk312++;
    }
}

void Pokenav_StateFunc098(void)
{
    Pokenav_StateFunc090();
}

void Pokenav_StateFunc099(void)
{
    REG_WIN0H = 0x77F0;
    REG_WIN0V = gPokenavStructPtr->unk314[gPokenavStructPtr->unk6DAD];
    REG_WININ = 0x3F;
    REG_WINOUT = 0x1F;
    REG_DISPCNT |= DISPCNT_WIN0_ON;
}

void Pokenav_StateFunc100(void)
{
    REG_DISPCNT &= ~DISPCNT_WIN0_ON;
}

void Pokenav_StateFunc087(void)
{
    if (!gPokenavStructPtr->unk311)
    {
        gPokenavStructPtr->unk311 = 1;
        gPokenavStructPtr->unk312 = 0;
        REG_BLDCNT = 0x90;
        REG_BLDY = 0;
        Pokenav_StateFunc099();
    }
}

void Pokenav_StateFunc090(void)
{
    gPokenavStructPtr->unk311 = 0;
    REG_BLDCNT = 0;
    Pokenav_StateFunc100();
}

void Pokenav_StateFunc094(void)
{
    u16 j;

    if (!gPokenavStructPtr->unk311)
    {
        Pokenav_StateFunc100();
        for (j = 0; j < 4; j++)
        {
            struct Sprite *sprite = gPokenavStructPtr->unk320[gPokenavStructPtr->unk6DAD][j];
            sprite->oam.objMode = ST_OAM_OBJ_BLEND;
        }

        gPokenavStructPtr->unk311 = 2;
        gPokenavStructPtr->unk312 = 0;
        REG_BLDCNT = 0x3F40;
        REG_BLDALPHA = 0x10;
    }
}

void Pokenav_StateFunc096()
{
    gPokenavStructPtr->unk311 = 0;
    REG_BLDCNT = 0;
}

void Pokenav_StateFunc084(struct Sprite *sprite)
{
    sprite->x -= 8;
    if (sprite->x <= sprite->data[2])
    {
        sprite->x = sprite->data[2];
        sprite->callback = Pokenav_StateFunc101;
    }
}

void Pokenav_StateFunc091(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavStructPtr->unk6DAD)
    {
        if (sprite->data[5])
        {
            sprite->x += sprite->data[4];
            sprite->data[5] -= sprite->data[4];
        }

        if (sprite->affineAnimEnded)
            Pokenav_StateFunc102(sprite);
    }
    else
    {
        sprite->x += 8;
        if (sprite->x >= sprite->data[3])
            Pokenav_StateFunc102(sprite);
    }
}

void Pokenav_StateFunc101(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavStructPtr->unk6DAD)
    {
        if (sprite->x2 > -16)
            sprite->x2 -= 4;
    }
    else
    {
        if (sprite->x2 < 0)
            sprite->x2 += 4;
    }
}

bool8 Pokenav_StateFunc086(void)
{
    u16 i, j;

    for (i = 0; i < gPokenavStructPtr->unk6DAE; i++)
    {
        for (j = 0; j < 4; j++)
        {
            struct Sprite *sprite = gPokenavStructPtr->unk320[i][j];
            if (!sprite)
                return TRUE;

            if (sprite->x2 != 0 && sprite->x2 != -16)
                return FALSE;
        }
    }

    return TRUE;
}

bool8 Pokenav_StateFunc093(void)
{
    u16 i, j;

    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        if (i != gPokenavStructPtr->unk6DAD)
        {
            for (j = 0; j < 4; j++)
            {
                struct Sprite *sprite = gPokenavStructPtr->unk320[i][j];
                if (sprite)
                    return FALSE;
            }
        }
    }

    return TRUE;
}

bool8 Pokenav_StateFunc095(void)
{
    u16 j;

    for (j = 0; j < 4; j++)
    {
        struct Sprite *sprite = gPokenavStructPtr->unk320[gPokenavStructPtr->unk6DAD][j];
        if (sprite)
            return FALSE;
    }

    return TRUE;
}

void Pokenav_StateFunc102(struct Sprite *sprite)
{
    gPokenavStructPtr->unk320[sprite->data[0]][sprite->data[1]] = NULL;
    if (sprite->affineAnimEnded)
        FreeOamMatrix(sprite->oam.matrixNum);

    DestroySprite(sprite);
}

void Pokenav_StateFunc081(u8 arg0)
{
    switch (arg0)
    {
    case 0:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk388;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk388);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    case 1:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk1788;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk1788);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    case 2:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk2388;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk2388);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&gPokenavStructPtr->unk380);
}

void Pokenav_StateFunc082(u8 arg0)
{
    struct SpritePalette spritePalette;

    switch (arg0)
    {
    case 0:
        spritePalette.data = gPokenavMenuOptions1_Pal;
        spritePalette.tag = 0;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavMenuOptions2_Pal;
        spritePalette.tag = 0x1;
        break;
    case 1:
        spritePalette.data = gPokenavConditionMenu_Pal;
        spritePalette.tag = 0x0;
        break;
    case 2:
        spritePalette.data = gPokenavCondition6_Pal;
        spritePalette.tag = 0;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavCondition7_Pal;
        spritePalette.tag = 0x1;
        break;
    default:
        return;
    }

    LoadSpritePalette(&spritePalette);
}

void Pokenav_StateFunc103(void)
{
    u8 spriteId;

    gPokenavStructPtr->unk6D9C = NULL;
    if (DoesSomeoneWantRematchIn(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum) == TRUE)
    {
        LoadSpriteSheet(&gSpriteSheet_PokenavBlueLight);
        LoadSpritePalette(&gSpritePalette_PokenavBlueLight);
        spriteId = CreateSprite(&sPokenavMainMenuNavSpriteTemplate, 12, 96, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->unk6D9C = &gSprites[spriteId];
        }
        else
        {
            FreeSpriteTilesByTag(0x19);
            FreeSpritePaletteByTag(0x11);
        }
    }
}

void Pokenav_StateFunc104(void)
{
    if (gPokenavStructPtr->unk6D9C)
    {
        DestroySprite(gPokenavStructPtr->unk6D9C);
        FreeSpriteTilesByTag(0x19);
        FreeSpritePaletteByTag(0x11);
        gPokenavStructPtr->unk6D9C = NULL;
    }
}

void Pokenav_StateFunc105(struct Sprite *sprite)
{
    if (++sprite->data[0] > 6)
    {
        sprite->data[0] = 0;
        sprite->invisible = !sprite->invisible;
    }
}

void Pokenav_StateFunc106(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while(Pokenav_StateFunc107());
}

bool8 Pokenav_StateFunc107(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gPokenavMainMenu_Gfx, gPokenavStructPtr->unk3B98);
        break;
    case 1:
        LZ77UnCompWram(gPokenavConditionMenuHeader_Gfx, gPokenavStructPtr->unk4198);
        break;
    case 2:
        LZ77UnCompWram(gPokenavRibbonsHeader_Gfx, gPokenavStructPtr->unk4D98);
        break;
    case 3:
        LZ77UnCompWram(gPokenavHoennMapHeader_Gfx, gPokenavStructPtr->unk5398);
        break;
    case 4:
        LZ77UnCompWram(gPokenavConditionMenuOptions_Gfx, gPokenavStructPtr->unk5F98);
        break;
    case 5:
        LZ77UnCompWram(gPokenavConditionMenuOptions2_Gfx, gPokenavStructPtr->unk6798);
        break;
    case 6:
        LZ77UnCompWram(gPokenavTrainersEyesHeader_Gfx, gPokenavStructPtr->unk4798);
        break;
    case 7:
        LoadSpritePalettes(gPokenavMenuOptionsSpritePalettes);
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc108(u8 arg0)
{
    struct SpriteSheet spriteSheet;

    switch (arg0)
    {
    case 0:
        spriteSheet.data = gPokenavStructPtr->unk3B98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk3B98);
        spriteSheet.tag = 0x1;
        break;
    case 1:
        spriteSheet.data = gPokenavStructPtr->unk4198;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4198);
        spriteSheet.tag = 0x1;
        break;
    case 3:
        spriteSheet.data = gPokenavStructPtr->unk4798;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4798);
        spriteSheet.tag = 0x1;
        break;
    case 2:
        spriteSheet.data = gPokenavStructPtr->unk4D98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4D98);
        spriteSheet.tag = 0x1;
        break;
    case 4:
        spriteSheet.data = gPokenavStructPtr->unk5398;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk5398);
        spriteSheet.tag = 0x1;
        break;
    case 5:
        spriteSheet.data = gPokenavStructPtr->unk5F98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk5F98);
        spriteSheet.tag = 0x2;
        break;
    case 6:
        spriteSheet.data = gPokenavStructPtr->unk6198;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6198);
        spriteSheet.tag = 0x2;
        break;
    case 8:
        spriteSheet.data = gPokenavStructPtr->unk6398;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6398);
        spriteSheet.tag = 0x2;
        break;
    case 9:
        spriteSheet.data = gPokenavStructPtr->unk6598;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6598);
        spriteSheet.tag = 0x2;
        break;
    case 11:
        spriteSheet.data = gPokenavStructPtr->unk6998;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6998);
        spriteSheet.tag = 0x2;
        break;
    case 10:
        spriteSheet.data = gPokenavStructPtr->unk6798;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6798);
        spriteSheet.tag = 0x2;
        break;
    case 7:
        spriteSheet.data = gPokenavStructPtr->unk6B98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6B98);
        spriteSheet.tag = 0x2;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&spriteSheet);
}

void Pokenav_StateFunc109(u8 arg0)
{
    u16 i;
    s16 deltaX, endX, initialX;
    u16 y;
    s16 width;
    struct Sprite **sprites;
    const struct SpriteTemplate *spriteTemplate;
    u8 spriteId;

    spriteTemplate = NULL;
    switch (arg0)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        initialX = -96;
        y = 49 - gPokenavStructPtr->unk030C;
        deltaX = 8;
        endX = 32;
        width = 64;
        sprites = gPokenavStructPtr->unk3B88;
        spriteTemplate = arg0 != 3 ? &sPokenavMenuOptionSpriteTemplate : &sPokenavMenuOptionAltSpriteTemplate;
        break;
    case 4:
        initialX = 272;
        y = 49 - gPokenavStructPtr->unk030C;
        deltaX = -8;
        endX = 152;
        width = 64;
        spriteTemplate = &sPokenavMenuOptionSpriteTemplate;
        sprites = gPokenavStructPtr->unk3B88;
        break;
    case 5:
    case 6:
    case 8:
    case 9:
        spriteTemplate = &sPokenavConditionTabSpriteTemplate;
        // fall through
    case 7:
    case 10:
    case 11:
        if (spriteTemplate == NULL)
            spriteTemplate = &sPokenavConditionTabAltSpriteTemplate;

        initialX = -96;
        y = 68 - gPokenavStructPtr->unk030C;
        deltaX = 8;
        endX = 16;
        width = 32;
        sprites = gPokenavStructPtr->unk3B90;
        break;
    default:
        return;
    }

    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(spriteTemplate, i * width + initialX, y, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].data[0] = deltaX;
            gSprites[spriteId].data[1] =  endX + i * width;
            gSprites[spriteId].data[2] = i;
            gSprites[spriteId].data[3] = arg0;
            if (arg0 == 4 && i == 1)
            {
                int anim = !gPokenavStructPtr->regionMap.zoomed ? 1 : 2;
                StartSpriteAnim(&gSprites[spriteId], anim);
            }
            else
            {
                StartSpriteAnim(&gSprites[spriteId], i);
            }

            if (arg0 < 4 && i == 1)
            {
                gSprites[spriteId].oam.shape = ST_OAM_SQUARE;
                gSprites[spriteId].oam.size = 2;
            }

            sprites[i] = &gSprites[spriteId];
        }
    }
}

#define sEndX sprite->data[1]
void Pokenav_StateFunc110(struct Sprite *sprite)
{
    s16 x = sprite->x;
    sprite->x += sprite->data[0];
    if ((x <= sEndX && sprite->x >= sEndX) || (x >= sEndX && sprite->x <= sEndX))
    {
        sprite->x = sEndX;
        if (sprite->data[3] == 4 && sprite->data[2] == 1)
            sprite->callback = Pokenav_StateFunc111;
        else
            sprite->callback = SpriteCallbackDummy;
    }
}
#undef sEndX

void Pokenav_StateFunc112(struct Sprite *sprite)
{
    u16 right;

    sprite->x -= sprite->data[0];
    right = sprite->x + 32;
    if (right > 304)
    {
        if (sprite->data[2] == 1)
        {
            if (sprite->data[3] < 5)
                FreeSpriteTilesByTag(0x1);
            else
                FreeSpriteTilesByTag(0x2);
        }

        DestroySprite(sprite);
    }
}

void Pokenav_StateFunc111(struct Sprite *sprite)
{
    int anim = !gPokenavStructPtr->regionMap.zoomed ? 1 : 2;
    StartSpriteAnim(sprite, anim);
}

void Pokenav_StateFunc113(u8 arg0)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc114(arg0));
}

bool8 Pokenav_StateFunc114(u8 arg0)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        Pokenav_StateFunc108(arg0);
        gPokenavStructPtr->unk306++;
        return TRUE;
    case 1:
        Pokenav_StateFunc109(arg0);
        gPokenavStructPtr->unk306++;
        return FALSE;
    default:
        return FALSE;
    }
}

void Pokenav_StateFunc115(u8 arg0)
{
    u16 i;

    if (arg0 < 5)
    {
        for (i = 0; i < 2; i++)
            gPokenavStructPtr->unk3B88[i]->callback = Pokenav_StateFunc112;
    }
    else
    {
        for (i = 0; i < 2; i++)
            gPokenavStructPtr->unk3B90[i]->callback = Pokenav_StateFunc112;
    }
}

void Pokenav_StateFunc116(u8 arg0)
{
    u16 i;

    if (arg0 < 5)
    {
        FreeSpriteTilesByTag(0x1);
        for (i = 0; i < 2; i++)
            DestroySprite(gPokenavStructPtr->unk3B88[i]);
    }
    else
    {
        FreeSpriteTilesByTag(0x2);
        for (i = 0; i < 2; i++)
            DestroySprite(gPokenavStructPtr->unk3B90[i]);
    }
}

void Pokenav_StateFunc117(void)
{
    CreateRegionMapCursor(7, 7);
    CreateRegionMapPlayerIcon(8, 8);
    TrySetPlayerIconBlink();
}

void Pokenav_StateFunc118(void)
{
    FreeRegionMapIconResources();
}

void Pokenav_StateFunc119(struct Sprite *sprite)
{
    sprite->x = gPokenavScroll->unk8766 + 38;
}

void Pokenav_StateFunc120(u8 arg0)
{
    u8 spriteId;
    struct SpriteTemplate spriteTemplate;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheet;

    if (!gPokenavScroll->unk8768)
    {
        spriteSheet = gPokenavScrollIndicatorSpriteSheet;
        spriteTemplate = sPokenavScrollIndicatorSpriteTemplate;
        spritePalette = gPokenavScrollIndicatorSpritePalette;

        spriteSheet.data = gPokenavStructPtr->unkD1E4[arg0];
        spritePalette.data = gPokenavStructPtr->unk0[arg0];
        gPokenavStructPtr->unkD1DC = LoadSpritePalette(&spritePalette);
        gPokenavStructPtr->unkD1DE = LoadSpriteSheet(&spriteSheet);

        spriteId = CreateSprite(&spriteTemplate, 38, 104, 0);
        if (spriteId == MAX_SPRITES)
        {
            FreeSpriteTilesByTag(0x6);
            FreeSpritePaletteByTag(0x6);
            gPokenavScroll->unk8768 = NULL;
        }
        else
        {
            gPokenavScroll->unk8768 = &gSprites[spriteId];
            gPokenavStructPtr->unkD1E0 = (void *)(VRAM + 0x10000) + gPokenavStructPtr->unkD1DE * 32;
            gPokenavStructPtr->unkD1DC = gPokenavStructPtr->unkD1DC * 16 + 0x100;
        }
    }
    else
    {
        DmaCopy16Defvars(3, gPokenavStructPtr->unkD1E4[arg0], gPokenavStructPtr->unkD1E0, 0x800);
        LoadPalette(gPokenavStructPtr->unk0[arg0], gPokenavStructPtr->unkD1DC, 0x20);
    }
}

void Pokenav_StateFunc121(void)
{
    if (gPokenavScroll->unk8768)
    {
        DestroySprite(gPokenavScroll->unk8768);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavScroll->unk8768 = NULL;
    }
}

void Pokenav_StateFunc122(u8 arg0)
{
    Pokenav_StateFunc120(arg0);
    gPokenavScroll->unkCED0 = gPokenavScroll->unk8768;
    gPokenavScroll->unkCED0->callback = Pokenav_StateFunc123;
}

void Pokenav_StateFunc124(void)
{
    if (gPokenavScroll->unkCED0)
    {
        DestroySprite(gPokenavScroll->unkCED0);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavScroll->unkCED0 = NULL;
        gPokenavScroll->unk8768 = NULL;
    }
}

void Pokenav_StateFunc123(struct Sprite *sprite)
{
    sprite->x = gPokenavStructPtr->unkD15A + 40;
    sprite->y = 104;
}

void Pokenav_StateFunc125(u8 arg0)
{
    u16 i;
    u8 spriteId;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheets[3];

    memcpy(spriteSheets, gPokenavArrowSpriteSheets, sizeof(gPokenavArrowSpriteSheets));
    spritePalette = gPokenavArrowSpritePalette;
    switch (arg0)
    {
    case 1:
    case 2:
        spritePalette.data = sPokenavArrowsAlternatePalette;
        break;
    }

    LoadSpriteSheets(spriteSheets);
    LoadSpritePalette(&spritePalette);
    spriteId = CreateSprite(&sPokenavSmallArrowSpriteTemplate, 108, 0, 0);
    if (spriteId == MAX_SPRITES)
    {
        gPokenavScroll->unk87CC = NULL;
    }
    else
    {
        gPokenavScroll->unk87CC = &gSprites[spriteId];
        for (i = 0; i < 2; i++)
        {
            spriteId = CreateSprite(&sPokenavUpDownArrowSpriteTemplate, 168, i * 128 + 8, 0);
            if (spriteId != MAX_SPRITES)
            {
                gPokenavScroll->unk87D0[i] = &gSprites[spriteId];
                gSprites[spriteId].invisible = TRUE;
                gSprites[spriteId].data[0] = 0;
                gSprites[spriteId].data[1] = 0;
                gSprites[spriteId].data[2] = i == 0 ? -1 : 1;
                gSprites[spriteId].data[3] = i;
                gSprites[spriteId].data[4] = 1;
                StartSpriteAnim(&gSprites[spriteId], i);
            }
            else
            {
                gPokenavScroll->unk87D0[i] = NULL;
            }
        }
    }
}

void Pokenav_StateFunc126(void)
{
    u16 i;

    if (gPokenavScroll->unk87CC)
    {
        DestroySprite(gPokenavScroll->unk87CC);
        FreeSpriteTilesByTag(0x9);
        FreeSpritePaletteByTag(0x9);
        gPokenavScroll->unk87CC = NULL;
    }

    for (i = 0; i < 2; i++)
    {
        if (gPokenavScroll->unk87D0[i])
        {
            DestroySprite(gPokenavScroll->unk87D0[i]);
            gPokenavScroll->unk87D0[i] = NULL;
        }
    }

    FreeSpriteTilesByTag(0xA);
}

void Pokenav_StateFunc127(struct Sprite *sprite)
{
    sprite->y = gPokenavScroll->unk876C * 16 + 16;
}

void Pokenav_StateFunc128(struct Sprite *sprite)
{
    if (gPokenavScroll->unk87C9)
    {
        if (sprite->data[4])
        {
            if (!sprite->data[3])
                sprite->invisible = gPokenavScroll->unk8770 == 0;
            else
                sprite->invisible = gPokenavScroll->unk8772 == gPokenavScroll->unk8774;

            sprite->data[4] = 0;
        }

        if (++sprite->data[0] > 4)
        {
            sprite->data[0] = 0;
            if (++sprite->data[1] < 5)
            {
                sprite->y2 += sprite->data[2];
            }
            else
            {
                sprite->data[1] = 0;
                sprite->y2 = 0;
            }
        }
    }
}

void Pokenav_StateFunc129(void)
{
    u16 i;

    for (i = 0; i < 2; i++)
    {
        if (gPokenavScroll->unk87D0[i])
            gPokenavScroll->unk87D0[i]->data[4] = 1;
    }
}

void Pokenav_StateFunc130(u8 arg0)
{
    gPokenavScroll->unk87CC->invisible = arg0;
    if (gPokenavScroll->unk87C9)
    {
        if (arg0 == 1)
        {
            gPokenavScroll->unk87D0[0]->invisible = arg0;
            gPokenavScroll->unk87D0[1]->invisible = arg0;
        }
        else
        {
            gPokenavScroll->unk87D0[0]->data[4] = 1;
            gPokenavScroll->unk87D0[1]->data[4] = 1;
        }
    }
}

void Pokenav_StateFunc131(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavScroll->unk87DC)
        StartSpriteAnim(sprite, 0);
    else
        StartSpriteAnim(sprite, 1);
}

void Pokenav_StateFunc132(struct Sprite *sprite)
{
    if (gPokenavScroll->unk87DC == gPokenavScroll->unk87DA - 1)
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x4);
    else
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x5);
}

void Pokenav_StateFunc133(void)
{
    u16 i;
    u8 spriteId;
    struct SpriteSheet spriteSheets[4];
    struct SpritePalette spritePalettes[3];
    struct SpriteTemplate spriteTemplate;

    memcpy(spriteSheets, gPokenavConditionSpriteSheets, sizeof(gPokenavConditionSpriteSheets));
    memcpy(spritePalettes, gPokenavConditionSpritePalettes, sizeof(gPokenavConditionSpritePalettes));
    spriteTemplate = sPokenavConditionBallSpriteTemplate;
    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);

    for (i = 0; i < gPokenavScroll->unk87DA - 1; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 226, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavScroll->unk87E4[i] = &gSprites[spriteId];
            gPokenavScroll->unk87E4[i]->data[0] = i;
        }
        else
        {
            gPokenavScroll->unk87E4[i] = NULL;
        }
    }

    spriteTemplate.tileTag = 0x4;
    spriteTemplate.callback = SpriteCallbackDummy;
    for (; i < 6; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 230, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavScroll->unk87E4[i] = &gSprites[spriteId];
            gPokenavScroll->unk87E4[i]->oam.size = 0;
        }
        else
        {
            gPokenavScroll->unk87E4[i] = NULL;
        }
    }

    spriteTemplate.tileTag = 0x5;
    spriteTemplate.callback = Pokenav_StateFunc132;
    spriteId = CreateSprite(&spriteTemplate, 222, i * 20 + 8, 0);
    if (spriteId != MAX_SPRITES)
    {
        gPokenavScroll->unk87E4[i] = &gSprites[spriteId];
        gPokenavScroll->unk87E4[i]->oam.shape = ST_OAM_H_RECTANGLE;
        gPokenavScroll->unk87E4[i]->oam.size = 2;
    }
    else
    {
        gPokenavScroll->unk87E4[i] = NULL;
    }
}

void Pokenav_StateFunc134(void)
{
    u16 i;

    for (i = 0; i < 7; i++)
    {
        if (gPokenavScroll->unk87E4[i])
        {
            DestroySprite(gPokenavScroll->unk87E4[i]);
            gPokenavScroll->unk87E4[i] = NULL;
        }
    }
}

void Pokenav_StateFunc135(void)
{
    struct Sprite *sprite;

    gPokenavStructPtr->unk76B0.baseTileTag = 0x1C;
    gPokenavStructPtr->unk76B0.basePaletteTag = 0x13;
    InitMonMarkingsMenu(&gPokenavStructPtr->unk76B0);
    HandleStateTileLoadState();
    sprite = InitMonMarkingsMenuPaletteInitialize(27, 21, gPokenavExtraPalette11);
    sprite->oam.priority = 3;
    sprite->x = 192;
    sprite->y = 32;
    sprite->callback = Pokenav_StateFunc138;
    gPokenavStructPtr->unk76AC = sprite;
}

void Pokenav_StateFunc139(void)
{
    DestroySprite(gPokenavStructPtr->unk76AC);
    FreeSpriteTilesByTag(0x1B);
    FreeSpritePaletteByTag(0x15);
}

void Pokenav_StateFunc138(struct Sprite *sprite)
{
    StartSpriteAnim(sprite, gPokenavScroll->unk8934[gPokenavScroll->unk8fe9]);
}

void Pokenav_StateFunc140(void)
{
    OpenMonMarkingsMenu(gPokenavScroll->unk8934[gPokenavScroll->unk8fe9], 176, 32);
}

void Pokenav_StateFunc142(void)
{
    struct UnkUsePokeblockSub *var0 = &gPokenavScroll->unk893c[gPokenavScroll->unk87DC];
    gPokenavScroll->unk8934[gPokenavScroll->unk8fe9] = gPokenavStructPtr->unk76B0.markings;
    SetMonMarkings(var0->unk1, var0->partyIdx, gPokenavStructPtr->unk76B0.markings);
    FreeMonMarkingsMenu();
}

void Pokenav_StateFunc144(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc145());
}

bool8 Pokenav_StateFunc145(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gPokenavRibbonsFullGfx, gPokenavScroll->unk984C);
        break;
    case 1:
        Pokenav_StateFunc146();
        gPokenavStructPtr->unk306++;
        // fall through
    case 2:
        if (Pokenav_StateFunc147())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc146(void)
{
    gPokenavScroll->unkBC93 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc147());
}

bool8 Pokenav_StateFunc147(void)
{
    u16 i;
    u8 j, k, l, m;

    if (gPokenavScroll->unkBC93 > 11)
        return FALSE;

    for (i = 0; i < 2; i++)
    {
        u8 *r4 = &gPokenavScroll->unk984C[gPokenavScroll->unkBC93][0];
        u8 *r5 = &gPokenavScroll->unkA44C[gPokenavScroll->unkBC93][0];
        for (j = 0; j < 4; j++)
        {
            CpuFastSet(r4, r5, 0x10);
            r5 += 0x40;
            r4 += 0x20;
            for (k = 0; k < 2; k++)
            {
                for (l = 0; l < 8; l++)
                {
                    r4 += 4;
                    for (m = 0; m < 4; m++)
                    {
                        r4 -= 1;
                        *r5 = (*r4 << 4) | ((*r4 >> 4) & 0xF);
                        r5++;
                    }

                    r4 += 4;
                }

                r4 -= 0x40;
            }

            r4 += 0x60;
        }

        if (++gPokenavScroll->unkBC93 > 11)
            return FALSE;
    }

    if (gPokenavScroll->unkBC93 > 11)
        return FALSE;

    return TRUE;
}

void Pokenav_StateFunc148(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc149());
}

bool8 Pokenav_StateFunc149(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        gPokenavScroll->unk9348 = NULL;
        gPokenavScroll->unkBC92 = 0;
        break;
    case 1:
        Pokenav_StateFunc120(0);
        break;
    case 2:
        Pokenav_StateFunc150();
        gPokenavStructPtr->unk306++;
        // fall through
    case 3:
        if (Pokenav_StateFunc151())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc150(void)
{
    gPokenavScroll->unkBC93 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc151());
}

bool8 Pokenav_StateFunc151(void)
{
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;
    if (gPokenavScroll->unkBC93 > 11)
        return FALSE;

    spriteSheet.data = &gPokenavScroll->unkA44C[gPokenavScroll->unkBC93][0];
    spriteSheet.size = 0x200;
    spriteSheet.tag = gPokenavScroll->unkBC93 + 11;
    LoadSpriteSheet(&spriteSheet);
    if (gPokenavScroll->unkBC93 < 5)
    {
        spritePalette.data = gPokenavRibbonPalettes[gPokenavScroll->unkBC93];
        spritePalette.tag = gPokenavScroll->unkBC93 + 10;
        LoadSpritePalette(&spritePalette);
    }

    if (++gPokenavScroll->unkBC93 > 11)
        return FALSE;

    return TRUE;
}

struct Sprite *Pokenav_CreateRibbonSprite(u16 arg0, u16 arg1)
{
    struct SpriteTemplate spriteTemplate;
    u16 var0;
    u8 ribbon;
    u8 spriteId;

    if (arg1 < 3)
        var0 = arg0 + arg1 * 9;
    else
        var0 = arg0 + (gPokenavScroll->unkBC8E - gPokenavScroll->unkBC8F);

    ribbon = gPokenavScroll->unkBC4C[var0];
    spriteTemplate = sPokenavRibbonSparkleSpriteTemplate;
    spriteTemplate.tileTag = gPokenavRibbonsIconGfx[ribbon][0] + 11;
    spriteTemplate.paletteTag = gPokenavRibbonsIconGfx[ribbon][1] + 10;
    spriteId = CreateSprite(&spriteTemplate, arg0 * 16 + 96, arg1 * 16 + 40, 2);
    if (spriteId != MAX_SPRITES)
        return &gSprites[spriteId];
    else
        return NULL;
}

void Pokenav_StateFunc153(void)
{
    gPokenavScroll->unk9348 = Pokenav_CreateRibbonSprite(gPokenavScroll->unkBC90, gPokenavScroll->unkBC91);
    if (gPokenavScroll->unk9348)
    {
        StartSpriteAffineAnim(gPokenavScroll->unk9348, 1);
        gPokenavScroll->unkBC92 = 1;
    }
    else
    {
        gPokenavScroll->unkBC92 = 0;
    }
}

bool8 Pokenav_StateFunc154(void)
{
    if (gPokenavScroll->unkBC92)
    {
        gPokenavScroll->unkBC92 = !gPokenavScroll->unk9348->affineAnimEnded;
        return gPokenavScroll->unkBC92;
    }
    else
    {
        return FALSE;
    }
}

void Pokenav_StateFunc155(void)
{
    if (gPokenavScroll->unk9348)
    {
        StartSpriteAffineAnim(gPokenavScroll->unk9348, 2);
        gPokenavScroll->unkBC92 = 1;
    }
    else
    {
        gPokenavScroll->unkBC92 = 0;
    }
}

bool8 Pokenav_StateFunc156(void)
{
    if (gPokenavScroll->unkBC92)
    {
        gPokenavScroll->unkBC92 = !gPokenavScroll->unk9348->affineAnimEnded;
        if (!gPokenavScroll->unkBC92)
        {
            FreeOamMatrix(gPokenavScroll->unk9348->oam.matrixNum);
            DestroySprite(gPokenavScroll->unk9348);
            gPokenavScroll->unk9348 = NULL;
        }

        return gPokenavScroll->unkBC92;
    }
    else
    {
        return FALSE;
    }
}

void Pokenav_StateFunc157(void)
{
    u16 i;

    if (gPokenavScroll->unk9348)
    {
        FreeOamMatrix(gPokenavScroll->unk9348->oam.matrixNum);
        DestroySprite(gPokenavScroll->unk9348);
        gPokenavScroll->unk9348 = NULL;
    }

    for (i = 0; i < 12; i++)
        FreeSpriteTilesByTag(i + 0xB);

    for (i = 0; i < 5; i++)
        FreeSpritePaletteByTag(i + 0xA);

    Pokenav_StateFunc121();
}

void Pokenav_StateFunc158(void)
{
    u16 i;
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;

    spriteSheet = gPokenavSparkleSpriteSheet;
    spritePalette = gPokenavSparkleSpritePalette;
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&spritePalette);
    for (i = 0; i < 10; i++)
        gPokenavScroll->unk8800[i] = NULL;
}

void Pokenav_StateFunc159(void)
{
    move_anim_execute();
    FreeSpriteTilesByTag(0x17);
    FreeSpritePaletteByTag(0xF);
}

void Pokenav_StateFunc160(void)
{
    u8 spriteId;
    u16 i;
    u8 var1;
    struct UnkUsePokeblockSub *var0 = &gPokenavScroll->unk893c[gPokenavScroll->unk87DC];

    if (!var0->unk3_14)
        return;

    var1 = gPokenavScroll->unk8931[gPokenavScroll->unk8fe9];
    for (i = 0; i < var1 + 1; i++)
    {
        spriteId = CreateSprite(&sPokenavConditionSparkleSpriteTemplate, 0, 0, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavScroll->unk8800[i] = &gSprites[spriteId];
            gPokenavScroll->unk8800[i]->invisible = TRUE;
        }
        else
        {
            break;
        }
    }

    Pokenav_StateFunc161(var1, 1);
}

void move_anim_execute(void)
{
    u16 i;

    for (i = 0; i < 10; i++)
    {
        if (!gPokenavScroll->unk8800[i])
            return;

        DestroySprite(gPokenavScroll->unk8800[i]);
        gPokenavScroll->unk8800[i] = NULL;
    }
}

void Pokenav_StateFunc162(struct Sprite *sprite)
{
    if (++sprite->data[1] > 60)
    {
        sprite->data[1] = 0;
        Pokenav_StateFunc161(sprite->data[2], 0);
    }
}

void Pokenav_StateFunc163(struct Sprite *sprite)
{
    if (sprite->animEnded)
    {
        sprite->data[1] = 0;
        sprite->callback = Pokenav_StateFunc162;
    }
}

void Pokenav_StateFunc164(struct Sprite *sprite)
{
    if (gPokenavScroll->unk8768)
    {
        sprite->x = gPokenavScroll->unk8768->x
                         + gPokenavScroll->unk8768->x2
                         + gPokenavConditionSparkleOffsets[sprite->data[0]][0];
        sprite->y = gPokenavScroll->unk8768->y
                         + gPokenavScroll->unk8768->y2
                         + gPokenavConditionSparkleOffsets[sprite->data[0]][1];
    }
    else
    {
        sprite->x = gPokenavConditionSparkleOffsets[sprite->data[0]][0] + 40;
        sprite->y = gPokenavConditionSparkleOffsets[sprite->data[0]][1] + 104;
    }
}

void Pokenav_StateFunc165(struct Sprite *sprite)
{
    if (sprite->data[1])
    {
        if (--sprite->data[1])
            return;

        SeekSpriteAnim(sprite, 0);
        sprite->invisible = FALSE;
    }

    Pokenav_StateFunc164(sprite);
    if (sprite->animEnded)
    {
        sprite->invisible = TRUE;
        if (sprite->data[3] == sprite->data[2])
        {
            if (sprite->data[3] == 9)
            {
                Pokenav_StateFunc166();
                sprite->callback = Pokenav_StateFunc163;
            }
            else
            {
                sprite->callback = Pokenav_StateFunc162;
            }
        }
        else
        {
            sprite->callback = SpriteCallbackDummy;
        }
    }
}

void Pokenav_StateFunc161(u8 arg0, u8 arg1)
{
    u16 i;

    for (i = 0; i < 10; i++)
    {
        if (gPokenavScroll->unk8800[i])
        {
            gPokenavScroll->unk8800[i]->data[0] = i;
            gPokenavScroll->unk8800[i]->data[1] = i * 16 + 1;
            gPokenavScroll->unk8800[i]->data[2] = arg0;
            gPokenavScroll->unk8800[i]->data[3] = i;

            if (!arg1 || arg0 != 9)
            {
                gPokenavScroll->unk8800[i]->callback = Pokenav_StateFunc165;
            }
            else
            {
                Pokenav_StateFunc164(gPokenavScroll->unk8800[i]);
                Pokenav_StateFunc166();
                gPokenavScroll->unk8800[i]->callback = Pokenav_StateFunc163;
                gPokenavScroll->unk8800[i]->invisible = FALSE;
            }
        }
    }
}

void Pokenav_StateFunc166(void)
{
    u16 i;

    for (i = 0; i < 10; i++)
    {
        if (gPokenavScroll->unk8800[i])
        {
            SeekSpriteAnim(gPokenavScroll->unk8800[i], 0);
            gPokenavScroll->unk8800[i]->invisible = FALSE;
        }
    }
}

void Pokenav_StateFunc167(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_StateFunc168());
}

bool8 Pokenav_StateFunc168(void)
{
    u8 paletteIndex;
    u8 spriteId;
    struct SpritePalette spritePalette;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gPokenavIconGfx, gPokenavStructPtr->unk131E4);
        break;
    case 1:
    {
        struct SpriteSheet spriteSheet = {
            .data = gPokenavStructPtr->unk131E4,
            .size = sizeof(gPokenavStructPtr->unk131E4),
            .tag = 0x18,
        };
        LoadSpriteSheet(&spriteSheet);
        break;
    }
    case 2:
        spritePalette = gPokenavIconSpritePalette;
        LoadSpritePalette(&spritePalette);
        paletteIndex = IndexOfSpritePaletteTag(0x10);
        gPokenavStructPtr->unk308 = -3 & ~(1 << (paletteIndex + 0x10));
        break;
    case 3:
        spriteId = CreateSprite(&sPokenavMonIconSpriteTemplate, 218, 14, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->unk6D98 = &gSprites[spriteId];
            gPokenavStructPtr->unk6D98->data[0] = 0;
        }
        else
        {
            gPokenavStructPtr->unk6D98 = NULL;
        }

        gPokenavStructPtr->unk306++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void Pokenav_StateFunc169(struct Sprite *sprite)
{
    sprite->y2 = -gPokenavStructPtr->unk030C;
    if (sprite->y2 <= -32)
    {
        if (sprite->data[0] == 0)
        {
            sprite->invisible = TRUE;
            sprite->data[0] = 1;
        }
    }
    else
    {
        if (sprite->data[0] == 1)
        {
            sprite->invisible = FALSE;
            sprite->data[0] = 0;
        }
    }
}

void Pokenav_StateFunc170(u8 *arg0)
{
    u16 i, tileOffset;
    u8 spriteId;
    struct SpriteSheet spriteSheet = {
        .data = gPokenavStructPtr->unkD1E4[0],
        .size = 0x800,
        .tag = 0x1A,
    };

    StorageSystem_DrawFontCells(arg0, (u8 *)spriteSheet.data, 1, 1,
                                (u8 *)gPokenavStructPtr + 0x131E4);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&gPokenavTrainerEyesSpritePalette);

    tileOffset = 0;
    for (i = 0; i < 4; i++)
    {
        spriteId = CreateSprite(&sPokenavTrainerEyesSpriteTemplate, i * 32 + 120, 16, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.tileNum += tileOffset;
            gPokenavScroll->unkCED4[i] = &gSprites[spriteId];
        }
        else
        {
            gPokenavScroll->unkCED4[i] = NULL;
        }

        tileOffset += 8;
    }
}

void Pokenav_StateFunc171(void)
{
    u16 i;

    for (i = 0; i < 4; i++)
    {
        if (gPokenavScroll->unkCED4[i])
            DestroySprite(gPokenavScroll->unkCED4[i]);
    }

    FreeSpriteTilesByTag(0x1A);
    FreeSpritePaletteByTag(0x12);
}

void Pokenav_StateFunc172(u8 *arg0)
{
    u16 tile;

    StorageSystem_DrawFontCells(arg0, (u8 *)gPokenavStructPtr->unkD1E4[0], 1, 1,
                                (u8 *)gPokenavStructPtr + 0x131E4);
    tile = GetSpriteTileStartByTag(0x1A);
    if (tile != 0xFFFF)
    DmaCopy32Defvars(3, gPokenavStructPtr->unkD1E4[0], (void *)(VRAM + 0x10000 + (tile * 32)), 0x800);
}

u8 *PokenavCopyStringPadded(u8 *dest, const u8 *src, s16 n)
{
    while (*src != EOS)
    {
        *dest++ = *src++;
        n = (s16)(n + 0xFFFF);
    }

    while (n-- > 0)
    {
        *dest++ = 0;
    }

    *dest = EOS;
    return dest;
}

u8 *Pokenav_CopyMonDataString(u8 *dest, u16 listId, u8 displayMode)
{
    u8 box;
    u8 monNo;
    u16 species;
    u16 level;
    u8 gender;
    u16 i;
    u8 *ptr;

    box = gPokenavConditionWork->monData[listId].unk1;
    monNo = gPokenavConditionWork->monData[listId].partyIdx;

    if (Pokenav_GetMonData(box, monNo, MON_DATA_IS_EGG, NULL))
        return StringCopyPadded(dest, gText_EggNickname, 0, 12);

    Pokenav_GetMonData(box, monNo, MON_DATA_NICKNAME, dest);
    StringGetEnd10(dest);
    species = Pokenav_GetMonData(box, monNo, MON_DATA_SPECIES, NULL);
    if (box == 14)
    {
        level = GetMonData(&gPlayerParty[monNo], MON_DATA_LEVEL);
        gender = GetMonGender(&gPlayerParty[monNo]);
    }
    else
    {
        level = GetLevelFromBoxMonExp(&gPokemonStorage.boxes[box][monNo]);
        gender = GetGenderFromSpeciesAndPersonality(
            species, Pokenav_GetMonData(box, monNo, MON_DATA_PERSONALITY, NULL));
    }
    if ((species == SPECIES_NIDORAN_F || species == SPECIES_NIDORAN_M)
        && StringCompare(dest, gJapaneseSpeciesNames[species]) == 0)
        gender = MON_GENDERLESS;

    ptr = dest;
    i = 0;
    while (*ptr != EOS)
    {
        ptr++;
        i++;
    }

    while (i++ <= 4)
    {
        *ptr++ = 0;
    }

    *ptr++ = 0;
    *ptr++ = EXT_CTRL_CODE_BEGIN;
    *ptr++ = 0x05;

    switch (gender)
    {
    case MON_MALE:
        *ptr++ = 0x0B;
        *ptr++ = 0xB5;
        break;
    case MON_FEMALE:
        *ptr++ = 0x0C;
        *ptr++ = 0xB6;
        break;
    default:
        *ptr++ = gPokenavStructPtr->unkD162;
        *ptr++ = 0;
        break;
    }

    *ptr++ = EXT_CTRL_CODE_BEGIN;
    *ptr++ = 0x05;
    *ptr++ = gPokenavStructPtr->unkD162;
    *ptr++ = CHAR_SLASH;
    *ptr++ = 0;

    {
        u8 *levelStart = ptr;
        ptr = ConvertIntToDecimalStringN(ptr, level, 0, 3);
        i = ptr - levelStart;
    }

    *ptr++ = 0;

    if (displayMode == 0)
    {
        i = (u16)(3 - i);
        i--;
        while (i != 0xFFFF)
        {
            *ptr++ = 0;
            i--;
        }
    }
    if (displayMode == 1)
    {
        i = (u16)(3 - i);
        i--;
        while (i != 0xFFFF)
        {
            *ptr++ = 0;
            i--;
        }

        ptr = ConvertIntToDecimalStringN(
            ptr, gPokenavConditionWork->monData[listId].unk0, 1, 2);
        *ptr++ = 0x0A;
    }
    if (displayMode == 2)
    {
        i = (u16)(4 - i);
        i--;
        while (i != 0xFFFF)
        {
            *ptr++ = 0;
            i--;
        }
    }

    *ptr = EOS;
    return ptr;
}

u8 *Pokenav_CopyDecimalNumber(u8 *arg0, u16 arg1)
{
    u8 *buffer = ConvertIntToDecimalStringN(arg0, arg1, 1, 4);
    return StringCopy(buffer, gOtherText_Number);
}

u8 *Pokenav_CopySelectionCounter(u8 *arg0, u16 arg1)
{
    u8 *buffer = ConvertIntToDecimalStringN(arg0, arg1, 1, 3);
    buffer[0] = CHAR_SLASH;
    buffer++;
    buffer = ConvertIntToDecimalStringN(buffer, gPokenavScroll->unk8774 + 1, 1, 3);
    return buffer;
}

u32 Pokenav_GetMonData(u16 box, u16 monIndex, int monDataField, u8 *text)
{
    if (box == 14)
    {
        if (monDataField == MON_DATA_NICKNAME || monDataField == MON_DATA_OT_NAME)
            return GetMonData(&gPlayerParty[monIndex], monDataField, text);
        else
            return GetMonData(&gPlayerParty[monIndex], monDataField);
    }
    else
    {
        if (monDataField == MON_DATA_NICKNAME || monDataField == MON_DATA_OT_NAME)
            return GetBoxMonData(&gPokemonStorage.boxes[box][monIndex], monDataField, text);
        else
            return GetBoxMonData(&gPokemonStorage.boxes[box][monIndex], monDataField);
    }
}

void SetMonMarkings(u16 box, u16 monIndex, u8 markings)
{
    if (box == 14)
        SetMonData(&gPlayerParty[monIndex], MON_DATA_MARKINGS, &markings);
    else
        SetBoxMonData(&gPokemonStorage.boxes[box][monIndex], MON_DATA_MARKINGS, &markings);
}

#define POKENAV_MON_NAME_LENGTH 12
#define POKENAV_BOX_NAME_LENGTH 8

// The Japanese sort table starts at 0x8940; byte 3 holds the enabled flag.
#define POKENAV_SORT_ENTRY(base) ((const u8 *)(base) + 0x8940)

#define POKENAV_SORT_ENTRY_BOX(base) \
    (*(const u8 *)((const u8 *)(base) + 0x8941))

#define POKENAV_SORT_ENTRY_IS_ENABLED(base) \
    ((s32)(POKENAV_SORT_ENTRY(base)[3] << 25) < 0)

void Pokenav_SetMonInfoStrings(s16 listId, u8 loadId)
{
    u8 *navBase;
    u8 *entryBase;
    u16 charIndex;
    u8 box;

    navBase = (u8 *)gPokenavStructPtr;
    entryBase = navBase + listId * 4;
    if (POKENAV_SORT_ENTRY_IS_ENABLED(entryBase))
    {
        Pokenav_CopyMonDataString(
            gPokenavScroll->unk8829[loadId], listId, 0);

        box = POKENAV_SORT_ENTRY_BOX(entryBase);
        if (box == 14)
        {
            PokenavCopyStringPadded(
                gPokenavScroll->unk88E9[loadId],
                gOtherText_InParty, POKENAV_BOX_NAME_LENGTH);
        }
        else
        {
            PokenavCopyStringPadded(
                gPokenavScroll->unk88E9[loadId],
                gPokemonStorage.boxNames[box], POKENAV_BOX_NAME_LENGTH);
        }

        gPokenavScroll->unk8937[loadId] = 1;
    }
    else
    {
        for (charIndex = 0; charIndex < POKENAV_MON_NAME_LENGTH; charIndex++)
            gPokenavScroll->unk8829[loadId][charIndex] = 0;
        gPokenavScroll->unk8829[loadId][charIndex] = EOS;

        for (charIndex = 0; charIndex < POKENAV_BOX_NAME_LENGTH; charIndex++)
            gPokenavScroll->unk88E9[loadId][charIndex] = 0;
        gPokenavScroll->unk88E9[loadId][charIndex] = EOS;

        gPokenavScroll->unk8937[loadId] = 0;
    }
}

void Pokenav_SetMonConditionParameters(s16 arg0, u8 arg1)
{
    u16 i;
    u16 box;
    u16 monIndex;

    if (gPokenavConditionWork->monData[arg0].unk3_14)
    {
        box = gPokenavConditionWork->monData[arg0].unk1;
        monIndex = gPokenavConditionWork->monData[arg0].partyIdx;
        gPokenavConditionWork->conditions[arg1][0] = Pokenav_GetMonData(box, monIndex, MON_DATA_COOL, NULL);
        gPokenavConditionWork->conditions[arg1][1] = Pokenav_GetMonData(box, monIndex, MON_DATA_TOUGH, NULL);
        gPokenavConditionWork->conditions[arg1][2] = Pokenav_GetMonData(box, monIndex, MON_DATA_SMART, NULL);
        gPokenavConditionWork->conditions[arg1][3] = Pokenav_GetMonData(box, monIndex, MON_DATA_CUTE, NULL);
        gPokenavConditionWork->conditions[arg1][4] = Pokenav_GetMonData(box, monIndex, MON_DATA_BEAUTY, NULL);

        gPokenavConditionWork->numSparkles[arg1] = Pokenav_GetMonData(box, monIndex, MON_DATA_SHEEN, NULL) != 255
                                              ? Pokenav_GetMonData(box, monIndex, MON_DATA_SHEEN, NULL) / 29
                                              : 9;

        gPokenavConditionWork->monMarks[arg1] = Pokenav_GetMonData(box, monIndex, MON_DATA_MARKINGS, NULL);
        Pokenav_CalcRadarPositions(gPokenavConditionWork->conditions[arg1], gPokenavConditionWork->savedPositions[arg1]);
    }
    else
    {
        for (i = 0; i < 5; i++)
        {
            gPokenavConditionWork->conditions[arg1][i] = 0;
            gPokenavConditionWork->savedPositions[arg1][i].unk0 = 0x9B;
            gPokenavConditionWork->savedPositions[arg1][i].unk2 = 0x5B;
        }
    }
}

void Pokenav_LoadMonImage(s16 arg0, u8 arg1)
{
    u16 species;
    u32 otId;
    u32 personality;
    u16 box;
    u16 monIndex;

    if (gPokenavConditionWork->monData[arg0].unk3_14)
    {
        box = gPokenavConditionWork->monData[arg0].unk1;
        monIndex = gPokenavConditionWork->monData[arg0].partyIdx;
        species = Pokenav_GetMonData(box, monIndex, MON_DATA_SPECIES2, NULL);
        otId = Pokenav_GetMonData(box, monIndex, MON_DATA_OT_ID, NULL);
        personality = Pokenav_GetMonData(box, monIndex, MON_DATA_PERSONALITY, NULL);

        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].coords,
            1,
            gPokenavStructPtr->unk131E4,
            gPokenavStructPtr->unkD1E4[arg1],
            species,
            personality);

        LZ77UnCompWram(GetMonSpritePalFromOtIdPersonality(species, otId, personality), gPokenavStructPtr->unk0[arg1]);
        gPokenavStructPtr->unkD1D6[arg1] = species;
    }
}

void Pokenav_SetMonConditionData(s16 arg0, u8 arg1)
{
    Pokenav_SetMonInfoStrings(arg0, arg1);
    Pokenav_SetMonConditionParameters(arg0, arg1);
    Pokenav_LoadMonImage(arg0, arg1);
}

void Pokenav_InitMonSort(void)
{
    gPokenavConditionWork->listCount = 0;
}

void Pokenav_AddMonToSort(struct UnkUsePokeblockSub *arg0) // This looks like a sorting algorithm. Proposal: Make local variables min, max, and currPos
{
    u16 min, max, currPos;

    min = 0;
    max = gPokenavConditionWork->listCount;
    currPos = min + (max - min)/ 2;
    while (max != currPos)
    {
        if (arg0->unk0 > gPokenavConditionWork->monData[currPos].unk0)
            max = currPos;
        else
            min = currPos + 1;

        currPos = min + (max - min) / 2;
    }

    for ( max = gPokenavConditionWork->listCount; max > currPos; max--)
    {
        gPokenavConditionWork->monData[max] = gPokenavConditionWork->monData[max - 1];
    }

    gPokenavConditionWork->monData[currPos] = *arg0;
    gPokenavConditionWork->listCount++;
}

void Pokenav_FinalizeMonSort(void)
{
    u16 i;

    gPokenavConditionWork->monData[0].unk2_5 = 1;
    for (i = 1; i < gPokenavConditionWork->listCount; i++)
    {
        if (gPokenavConditionWork->monData[i].unk0 == gPokenavConditionWork->monData[i - 1].unk0)
            gPokenavConditionWork->monData[i].unk2_5 = gPokenavConditionWork->monData[i - 1].unk2_5;
        else
            gPokenavConditionWork->monData[i].unk2_5 = i + 1;
    }

    gPokenavScroll->unk876C = 0;
    gPokenavScroll->unk8770 = 0;
    gPokenavScroll->unk876E = 0;
    gPokenavScroll->unk8772 = gPokenavConditionWork->listCount < 9
                              ? (gPokenavConditionWork->listCount - 1)
                              : 7;
    gPokenavScroll->unk8774 = gPokenavConditionWork->listCount - 1;
    gPokenavScroll->unk87C9 = gPokenavScroll->unk8774 > 7;
}

void Pokenav_SetConditionDisplayData(void)
{
    s16 var0;
    s16 var1;

    Pokenav_SetMonConditionData(gPokenavScroll->unk87DC, 0);
    Pokenav_StateFunc120(0);
    if (gPokenavScroll->unk87DA == 1)
    {
        gPokenavScroll->unk8fe9 = 0;
        gPokenavScroll->unk8FEA = 0;
        gPokenavScroll->unk8FEB = 0;
    }
    else
    {
        gPokenavScroll->unk8fe9 = 0;
        gPokenavScroll->unk8FEA = 1;
        gPokenavScroll->unk8FEB = 2;

        var0 = gPokenavScroll->unk87DC + 1;
        if (var0 >= gPokenavScroll->unk87DA)
            var0 = 0;

        var1 = gPokenavScroll->unk87DC - 1;
        if (var1 < 0)
            var1 = gPokenavScroll->unk87DA - 1;

        Pokenav_SetMonConditionData(var0, 1);
        Pokenav_SetMonConditionData(var1, 2);
    }
}

void Pokenav_LoadPartyMonSort(void)
{
    u16 i, j;

    for (i = 0, j = 0; i < gPokenavScroll->unk8828; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            gPokenavConditionWork->monData[j].unk1 = 14;
            gPokenavConditionWork->monData[j].partyIdx = i;
            gPokenavConditionWork->monData[j].unk2_5 = j + 1;
            gPokenavConditionWork->monData[j].unk3_14 = 1;
            j++;
        }
    }

    gPokenavConditionWork->monData[j].unk1 = 0;
    gPokenavConditionWork->monData[j].partyIdx = 0;
    gPokenavConditionWork->monData[j].unk2_5 = 0;
    gPokenavConditionWork->monData[j].unk3_14 = 0;
    gPokenavScroll->unk87DC = 0;
    gPokenavScroll->unk87DA = j + 1;
    Pokenav_SetConditionDisplayData();
    gPokenavScroll->unk87CB = 1;
}

void Pokenav_SyncSortCursor(void)
{
    gPokenavScroll->unk87DC = gPokenavScroll->unk876E;
    Pokenav_SetConditionDisplayData();

    if (gPokenavScroll->unk8774 == 0)
        gPokenavScroll->unk87CB = 0;
    else
        gPokenavScroll->unk87CB = 1;
}

void Pokenav_BeginMonSort(void)
{
    gPokenavScroll->unk8FE6 = 0;
    gPokenavScroll->unk8FE7 = 0;
    Pokenav_InitMonSort();

    if (!gPokenavStructPtr->unk6DAC)
        while (Pokenav_UpdateMonSort());
}

bool8 Pokenav_UpdateMonSort(void)
{
    u16 i;
    register int mask asm("r3"); // FIXME
    int nextValue;
    struct UnkUsePokeblockSub var0;

    switch (gPokenavScroll->unk8FE6)
    {
    default:
        var0.unk3_14 = 1;
        for (i = 0; i < 15; i++)
        {

            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavScroll->unk8FE6][gPokenavScroll->unk8FE7], MON_DATA_SPECIES)
                && !GetBoxMonData(&gPokemonStorage.boxes[gPokenavScroll->unk8FE6][gPokenavScroll->unk8FE7], MON_DATA_IS_EGG))
            {
                var0.unk1 = gPokenavScroll->unk8FE6;
                var0.partyIdx = gPokenavScroll->unk8FE7;
                var0.unk0 = GetBoxMonData(
                    &gPokemonStorage.boxes[gPokenavScroll->unk8FE6][gPokenavScroll->unk8FE7],
                    gPokenavScroll->unk87D8);
                Pokenav_AddMonToSort(&var0);
            }

            gPokenavScroll->unk8FE7++;
            mask = 0xFF;
            if (gPokenavScroll->unk8FE7 == 30)
            {
                gPokenavScroll->unk8FE7 = 0;
                nextValue = gPokenavScroll->unk8FE6 + 1;
                gPokenavScroll->unk8FE6 = nextValue;
                if ((nextValue & mask) == 14)
                    break;
            }
        }
        break;
    case 14:
        var0.unk3_14 = 1;
        var0.unk1 = 14;
        for (i = 0; i < gPokenavScroll->unk8828; i++)
        {
            if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            {
                var0.partyIdx = i;
                var0.unk0 = GetMonData(&gPlayerParty[i], gPokenavScroll->unk87D8);
                Pokenav_AddMonToSort(&var0);
            }
        }

        Pokenav_FinalizeMonSort();
        gPokenavScroll->unk87DA = gPokenavConditionWork->listCount;
        gPokenavScroll->unk8FE6++;
        break;
    case 15:
        return FALSE;
    }

    return TRUE;
}

void Pokenav_BeginConditionSlideIn(void)
{
    Pokenav_InitConditionGraphAnim(gPokenavScroll->unk9004[3], gPokenavScroll->unk9004[gPokenavScroll->unk8fe9]);
    Pokenav_UpdateConditionGraphAnim();
}

bool8 Pokenav_IsConditionSlideInDone(void)
{
    bool8 var0 = Pokenav_UpdateConditionGraphAnim();
    bool8 var1 = Pokenav_StateFunc072();
    return var0 || var1;
}

void Pokenav_BeginConditionSlideOut(void)
{
    if (gPokenavStructPtr->unk76AA || gPokenavScroll->unk87DC != gPokenavScroll->unk8828)
        Pokenav_InitConditionGraphAnim(gPokenavScroll->unk9004[gPokenavScroll->unk8fe9], gPokenavScroll->unk9004[3]);
}

bool8 Pokenav_IsConditionSlideOutDone(void)
{
    bool8 var0 = Pokenav_UpdateConditionGraphAnim();
    bool8 var1 = Pokenav_StateFunc073();
    return var0 || var1;
}

void Pokenav_MoveMonSelection(u8 arg0)
{
    u16 var0;
    u8 var1;
    u8 var2;

    if (arg0)
        var0 = gPokenavScroll->unk8FEB;
    else
        var0 = gPokenavScroll->unk8FEA;

    Pokenav_InitConditionGraphAnim(gPokenavScroll->unk9004[gPokenavScroll->unk8fe9], gPokenavScroll->unk9004[var0]);
    var1 = gPokenavConditionWork->monData[gPokenavScroll->unk87DC].unk3_14;
    if (arg0)
    {
        gPokenavScroll->unk8FEB = gPokenavScroll->unk8FEA;
        gPokenavScroll->unk8FEA = gPokenavScroll->unk8fe9;
        gPokenavScroll->unk8fe9 = var0;
        gPokenavScroll->unk8FEC = gPokenavScroll->unk8FEB;

        gPokenavScroll->unk87DC = gPokenavScroll->unk87DC
                                  ? gPokenavScroll->unk87DC - 1
                                  : gPokenavScroll->unk87DA - 1;
        gPokenavScroll->unk8FEE = gPokenavScroll->unk87DC
                                  ? gPokenavScroll->unk87DC - 1
                                  : gPokenavScroll->unk87DA - 1;
    }
    else
    {
        gPokenavScroll->unk8FEA = gPokenavScroll->unk8FEB;
        gPokenavScroll->unk8FEB = gPokenavScroll->unk8fe9;
        gPokenavScroll->unk8fe9 = var0;
        gPokenavScroll->unk8FEC = gPokenavScroll->unk8FEA;

        gPokenavScroll->unk87DC = (gPokenavScroll->unk87DC < gPokenavScroll->unk87DA - 1)
                                     ? gPokenavScroll->unk87DC + 1
                                     : 0;
        gPokenavScroll->unk8FEE = (gPokenavScroll->unk87DC < gPokenavScroll->unk87DA - 1)
                                     ? gPokenavScroll->unk87DC + 1
                                     : 0;
    }

    var2 = gPokenavConditionWork->monData[gPokenavScroll->unk87DC].unk3_14;
    if (!var1)
        gPokenavScroll->unk87E0 = Pokenav_ChangeMonBothValid;
    else if (!var2)
        gPokenavScroll->unk87E0 = Pokenav_ChangeMonNextInvalid;
    else
        gPokenavScroll->unk87E0 = Pokenav_ChangeMonPrevInvalid;

    gPokenavScroll->unk87DE = 0;
}

bool8 Pokenav_UpdateActiveTransition(void)
{
    return gPokenavScroll->unk87E0();
}

bool8 Pokenav_ChangeMonBothValid(void)
{
    switch (gPokenavScroll->unk87DE)
    {
    case 0:
        Pokenav_StateFunc120(gPokenavScroll->unk8fe9);
        Pokenav_StateFunc037(gPokenavScroll->unk8fe9);
        gPokenavScroll->unk87DE++;
        // fall through
    case 1:
        if (!Pokenav_IsConditionSlideInDone())
        {
            Pokenav_SetMonConditionData(gPokenavScroll->unk8FEE, gPokenavScroll->unk8FEC);
            gPokenavScroll->unk87DE++;
        }
        break;
    case 2:
        return FALSE;
    }

    return TRUE;
}

bool8 Pokenav_ChangeMonNextInvalid(void)
{
    switch (gPokenavScroll->unk87DE)
    {
    case 0:
        if (!Pokenav_IsConditionSlideOutDone())
        {
            Pokenav_StateFunc037(gPokenavScroll->unk8fe9);
            Pokenav_SetMonConditionData(gPokenavScroll->unk8FEE, gPokenavScroll->unk8FEC);
            gPokenavScroll->unk87DE++;
        }
        break;
    case 1:
        return FALSE;
    }

    return TRUE;
}

bool8 Pokenav_ChangeMonPrevInvalid(void)
{
    switch (gPokenavScroll->unk87DE)
    {
    case 0:
        Pokenav_UpdateConditionGraphAnim();
        if (!Pokenav_StateFunc073())
        {
            Pokenav_StateFunc120(gPokenavScroll->unk8fe9);
            Pokenav_StateFunc037(gPokenavScroll->unk8fe9);
            gPokenavScroll->unk87DE++;
        }
        break;
    case 1:
        if (!Pokenav_IsConditionSlideInDone())
            gPokenavScroll->unk87DE++;
        break;
    case 2:
        Pokenav_SetMonConditionData(gPokenavScroll->unk8FEE, gPokenavScroll->unk8FEC);
        return FALSE;
    }

    return TRUE;
}

void Pokenav_InitConditionGraphAnim(struct UnkPokenav11 *arg0, struct UnkPokenav11 *arg1)
{
    u16 i, j;
    int r5;
    int r6;

    for (i = 0; i < 5; i++)
    {
        r5 = arg0[i].unk0 << 8;
        r6 = ((arg1[i].unk0 - arg0[i].unk0) << 8) / 10;
        for (j = 0; j < 9; j++)
        {
            gPokenavAnimWork->newPositions[j][i].unk0 = (r5 >> 8) + ((r5 >> 7) & 1);
            r5 += r6;
        }

        gPokenavAnimWork->newPositions[j][i].unk0 = arg1[i].unk0;
        r5 = arg0[i].unk2 << 8;
        r6 = ((arg1[i].unk2 - arg0[i].unk2) << 8) / 10;
        for (j = 0; j < 9; j++)
        {
            gPokenavAnimWork->newPositions[j][i].unk2 = (r5 >> 8) + ((r5 >> 7) & 1);
            r5 += r6;
        }

        gPokenavAnimWork->newPositions[j][i].unk2 = arg1[i].unk2;
    }

    gPokenavAnimWork->updateCounter = 0;
}

bool8 Pokenav_UpdateConditionGraphAnim(void)
{
    if (gPokenavAnimWork->updateCounter < 10)
    {
        Pokenav_SetRadarPoint(gPokenavAnimWork->newPositions[gPokenavAnimWork->updateCounter++]);
        return gPokenavAnimWork->updateCounter != 10;
    }
    else
    {
        return FALSE;
    }
}

void Pokenav_SetConditionGraphEndpoints(struct UnkPokenav11 *arg0, struct UnkPokenav11 *arg1)
{
    Pokenav_InitConditionGraphAnim(arg0, arg1);
}

bool8 Pokenav_StepConditionGraphAnim(void)
{
    return Pokenav_UpdateConditionGraphAnim();
}

void Pokenav_SetRadarPoint(struct UnkPokenav11 *arg0)
{
    u16 i;

    for (i = 0; i < 5; i++)
        gPokenavAnimWork->curPositions[i] = arg0[i];

    gPokenavAnimWork->needsDraw = 1;
}

void Pokenav_CalcRadarPositions(u8 *a0, struct UnkPokenav11 a1[])
{
    u16 i;
    u8 r2 = gPokenavRadarPointRadii[*a0++];
    u8 r7;
    s8 r12;

    a1[0].unk0 = 0x9b;
    a1[0].unk2 = 0x5b - r2;

    r7 = 0x40;
    r12 = 0;
    for (i = 1; i < 5; i++)
    {
        r7 += 0x33;
        r12--;
        if (r12 < 0)
            r12 = 4;
        if (r12 == 2)
            r7++;
        r2 = gPokenavRadarPointRadii[*a0++];
        a1[r12].unk0 = ((r2 * gSineTable[r7 + 0x40]) >> 8) + 0x9b;
        a1[r12].unk2 = 0x5b - ((r2 * gSineTable[r7]) >> 8);

        if (r12 <= 2 && (r2 != 0x20 || r12 != 2))
            a1[r12].unk0 = ((r2 * gSineTable[r7 + 0x40]) >> 8) + 0x9c;
    }
}

void Pokenav_CalcRadarPositionsEx(u8 *a0, struct UnkPokenav11 a1[])
{
    Pokenav_CalcRadarPositions(a0, a1);
}

void Pokenav_DrawRadarLine(u16 * arg1, struct UnkPokenav11 * arg2, struct UnkPokenav11 * arg3, u8 arg4, u16 * arg5)
{
    u16 i, r8, r10, r0, var_30;
    u16 *ptr;
    s32 r4, var_2C;

    var_2C = 0;
    if (arg2->unk2 < arg3->unk2)
    {
        r10 = arg2->unk2;
        r0 = arg3->unk2;
        r4 = arg2->unk0 << 10;
        var_30 = arg3->unk0;
        r8 = r0 - r10;
        if (r8 != 0)
            var_2C = ((var_30 - arg2->unk0) << 10) / r8;
    }
    else
    {
        r0 = arg2->unk2;
        r10 = arg3->unk2;
        r4 = arg3->unk0 << 10;
        var_30 = arg2->unk0;
        r8 = r0 - r10;
        if (r8 != 0)
            var_2C = ((var_30 - arg3->unk0) << 10) / r8;
    }

    r8++;
    if (arg5 == NULL)
    {
        arg1 += (r10 - 56) * 2;
        for (i = 0; i < r8; i++)
        {
            arg1[arg4] = (r4 >> 10) + ((r4 >> 9) & 1) + arg4;
            r4 += var_2C;
            arg1 += 2;
        }

        ptr = arg1 - 2;
    }
    else if (var_2C > 0)
    {
        arg5 += (r10 - 56) * 2;
        // Less readable than the other loops, but it has to be written this way to match.
        for (i = 0; i < r8; arg5[arg4] = (r4 >> 10) + ((r4 >> 9) & 1) + arg4, r4 += var_2C, arg5 += 2, i++)
        {
            if (r4 >= (155 << 10))
                break;
        }

        gPokenavAnimWork->bottom = r10 + i;
        arg1 += (gPokenavAnimWork->bottom - 56) * 2;
        for (; i < r8; i++)
        {
            arg1[arg4] = (r4 >> 10) + ((r4 >> 9) & 1) + arg4;
            r4 += var_2C;
            arg1 += 2;
        }

        ptr = arg1 - 2;
    }
    else if (var_2C < 0)
    {
        arg1 += (r10 - 56) * 2;
        for (i = 0; i < r8; i++)
        {
            arg1[arg4] = (r4 >> 10) + ((r4 >> 9) & 1) + arg4;
            if (r4 < (155 << 10))
            {
                arg1[arg4] = 155;
                break;
            }
            r4 += var_2C;
            arg1 += 2;
        }

        gPokenavAnimWork->bottom = r10 + i;
        arg5 += (gPokenavAnimWork->bottom - 56) * 2;
        for (; i < r8; i++)
        {
            arg5[arg4] = (r4 >> 10) + ((r4 >> 9) & 1) + arg4;
            r4 += var_2C;
            arg5 += 2;
        }

        ptr = arg5 - 2;
    }
    else
    {
        gPokenavAnimWork->bottom = r10;
        arg1 += (r10 - 56) * 2;
        arg5 += (r10 - 56) * 2;
        arg1[1] = arg2->unk0 + 1;
        arg5[0] = arg3->unk0;
        arg5[1] = 155;
        return;
    }

    ptr[arg4] = arg4 + var_30;
}

void Pokenav_CalcRadarRightArea(struct UnkPokenav11 * a0)
{
    u16 i, r6, varMax;

    if (a0[0].unk2 < a0[1].unk2)
    {
        r6 = a0[0].unk2;
        Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9130, &a0[0], &a0[1], 1, NULL);
    }
    else
    {
        r6 = a0[1].unk2;
        Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9130, &a0[1], &a0[0], 0, NULL);
    }
    Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9130, &a0[1], &a0[2], 1, NULL);

    i = a0[2].unk2 <= a0[3].unk2;
    Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9130, &a0[2], &a0[3], i, (u16 *)gPokenavScroll->unk9238);
    for (i = 56; i < r6; i++)
    {
        gPokenavScroll->unk9130[i - 56][0] = 0;
        gPokenavScroll->unk9130[i - 56][1] = 0;
    }

    for (i = a0[0].unk2; i <= gPokenavAnimWork->bottom; i++)
        gPokenavScroll->unk9130[i - 56][0] = 155;

    varMax = max(gPokenavAnimWork->bottom, a0[2].unk2);
    for (i = varMax + 1; i < 122; i++)
    {
        gPokenavScroll->unk9130[i - 56][0] = 0;
        gPokenavScroll->unk9130[i - 56][1] = 0;
    }

//    for (i = 56; i < 122; i++)
//    {
//        if (gPokenavStructPtr->unk9130[i - 56][0] == 0 && gPokenavStructPtr->unk9130[i - 56][1] != 0)
//            gPokenavStructPtr->unk9130[i - 56][0] = 155;
//    }
}

void Pokenav_CalcRadarLeftArea(struct UnkPokenav11 *arg0)
{
    u16 i, r6, varMax;

    if (arg0[0].unk2 < arg0[4].unk2)
    {
        r6 = arg0[0].unk2;
        Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9238, &arg0[0], &arg0[4], 0, NULL);
    }
    else
    {
        r6 = arg0[4].unk2;
        Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9238, &arg0[4], &arg0[0], 1, NULL);
    }

    Pokenav_DrawRadarLine((u16 *)gPokenavScroll->unk9238, &arg0[4], &arg0[3], 0, NULL);

    for (i = 56; i < r6; i++)
    {
        gPokenavScroll->unk9238[i - 56][0] = 0;
        gPokenavScroll->unk9238[i - 56][1] = 0;
    }

    for (i = arg0[0].unk2; i <= gPokenavAnimWork->bottom; i++)
        gPokenavScroll->unk9238[i - 56][1] = 155;

    varMax = max(gPokenavAnimWork->bottom, arg0[3].unk2 + 1);
    for (i = varMax; i < 122; i++)
    {
        gPokenavScroll->unk9238[i - 56][0] = 0;
        gPokenavScroll->unk9238[i - 56][1] = 0;
    }

//    for (i = 0; i < 66; i++)
//    {
//        if (gPokenavStructPtr->unk9238[i][0] >= gPokenavStructPtr->unk9238[i][1])
//        {
//            gPokenavStructPtr->unk9238[i][1] = 0;
//            gPokenavStructPtr->unk9238[i][0] = 0;
//        }
//    }
}

void Pokenav_InitScanlineEffect(void)
{
    gPokenavAnimWork->scanlineResetState = 0;
}

extern const struct ScanlineEffectParams gPokenavScanlineEffectParams;

bool8 Pokenav_UpdateScanlineEffect(void)
{
    struct ScanlineEffectParams params;

    switch (gPokenavAnimWork->scanlineResetState)
    {
    case 0:
        ScanlineEffect_Clear();
        gPokenavAnimWork->scanlineResetState++;
        return TRUE;
    case 1:
        params = gPokenavScanlineEffectParams;
        ScanlineEffect_SetParams(params);
        gPokenavAnimWork->scanlineResetState++;
        break;
    }
    return FALSE;
}

void Pokenav_SetScanlineState(void)
{
    gScanlineEffect.state = 3;
    ScanlineEffect_InitHBlankDmaTransfer();
}

void Pokenav_DrawConditionScanlines(void)
{
    u16 i;

    if (gPokenavAnimWork->needsDraw)
    {
        Pokenav_CalcRadarRightArea(gPokenavAnimWork->curPositions);
        Pokenav_CalcRadarLeftArea(gPokenavAnimWork->curPositions);
        for (i = 0; i < 66; i++)
        {
            gScanlineEffectRegBuffers[1][(i + 55) * 2 + 0] = gScanlineEffectRegBuffers[0][(i + 55) * 2 + 0] = (gPokenavScroll->unk9130[i][0] << 8) | (gPokenavScroll->unk9130[i][1]);
            gScanlineEffectRegBuffers[1][(i + 55) * 2 + 1] = gScanlineEffectRegBuffers[0][(i + 55) * 2 + 1] = (gPokenavScroll->unk9238[i][0] << 8) | (gPokenavScroll->unk9238[i][1]);
        }
        gPokenavAnimWork->needsDraw = 0;
    }
}

void Pokenav_DrawConditionScanlinesOffset(u8 a0)
{
    u16 i, r5;

    if (gPokenavAnimWork->needsDraw)
    {
        Pokenav_CalcRadarRightArea(gPokenavAnimWork->curPositions);
        Pokenav_CalcRadarLeftArea(gPokenavAnimWork->curPositions);
        r5 = 2 * (55 - a0);
        for (i = 0; i < 66; i ++)
        {
            gScanlineEffectRegBuffers[1][r5 + 0] = gScanlineEffectRegBuffers[0][r5 + 0] = (gPokenavScroll->unk9130[i][0] << 8) | (gPokenavScroll->unk9130[i][1]);
            gScanlineEffectRegBuffers[1][r5 + 1] = gScanlineEffectRegBuffers[0][r5 + 1] = (gPokenavScroll->unk9238[i][0] << 8) | (gPokenavScroll->unk9238[i][1]);
            r5 += 2;
        }
        gPokenavAnimWork->needsDraw = 0;
    }
}

u8 Pokenav_HandleConditionInput(void)
{
    if (JOY_REPT(DPAD_UP))
    {
        return Pokenav_ScrollUp();
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        return Pokenav_ScrollDown();
    }
    else if (JOY_REPT(DPAD_LEFT))
    {
        return Pokenav_ScrollPageUp();
    }
    else if (JOY_REPT(DPAD_RIGHT))
    {
        return Pokenav_ScrollPageDown();
    }
    else
    {
        return 0;
    }
}

u8 Pokenav_ScrollUp(void)
{
    if (gPokenavScroll->unk876E == 0)
    {
        return 0;
    }
    if (gPokenavScroll->unk87C9 != 0 && gPokenavScroll->unk876C == 0)
    {
        Pokenav_StateFunc046(-1);
        Pokenav_ShiftScrollWindow(-1);
        return 2;
    }
    gPokenavScroll->unk876C--;
    if (gPokenavScroll->unk87C9 == 0 && gPokenavScroll->unk876C < 0)
    {
        gPokenavScroll->unk876C = gPokenavScroll->unk8772;
    }
    gPokenavScroll->unk876E = gPokenavScroll->unk8770 + gPokenavScroll->unk876C;
    if (gPokenavScroll->unk876E > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk876E -= gPokenavScroll->unk8774 + 1;
    }
    return 1;
}

u8 Pokenav_ScrollDown(void)
{
    if (gPokenavScroll->unk876E == gPokenavScroll->unk8774)
    {
        return 0;
    }
    if (gPokenavScroll->unk87C9 != 0 && gPokenavScroll->unk876C == 7)
    {
        Pokenav_StateFunc046(1);
        Pokenav_ShiftScrollWindow(1);
        return 2;
    }
    gPokenavScroll->unk876C++;
    if (gPokenavScroll->unk87C9 == 0 && gPokenavScroll->unk876C > gPokenavScroll->unk8772)
    {
        gPokenavScroll->unk876C = 0;
    }
    gPokenavScroll->unk876E = gPokenavScroll->unk8770 + gPokenavScroll->unk876C;
    if (gPokenavScroll->unk876E > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk876E -= gPokenavScroll->unk8774 + 1;
    }
    return 1;
}

u8 Pokenav_ScrollPageUp(void)
{
    s16 r4;
    if (gPokenavScroll->unk8770 == 0 || gPokenavScroll->unk87C9 == 0)
    {
        return 0;
    }
    if (gPokenavScroll->unk8770 < 8)
    {
        r4 = -gPokenavScroll->unk8770;
    }
    else
    {
        r4 = -8;
    }
    Pokenav_StateFunc046(r4);
    Pokenav_ShiftScrollWindow(r4);
    return 2;
}

u8 Pokenav_ScrollPageDown(void)
{
    s16 r4;
    if (gPokenavScroll->unk8772 == gPokenavScroll->unk8774 || gPokenavScroll->unk87C9 == 0)
    {
        return 0;
    }
    r4 = gPokenavScroll->unk8774 - gPokenavScroll->unk8772;
    if (r4 > 8)
    {
        r4 = 8;
    }
    Pokenav_StateFunc046(r4);
    Pokenav_ShiftScrollWindow(r4);
    return 2;
}

void Pokenav_ShiftScrollWindow(s16 a0)
{
    gPokenavScroll->unk8770 += a0;
    if (gPokenavScroll->unk8770 > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk8770 -= gPokenavScroll->unk8774 + 1;
    }
    if (gPokenavScroll->unk8770 < 0)
    {
        gPokenavScroll->unk8770 += gPokenavScroll->unk8774 + 1;
    }
    gPokenavScroll->unk8772 += a0;
    if (gPokenavScroll->unk8772 > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk8772 -= gPokenavScroll->unk8774 + 1;
    }
    if (gPokenavScroll->unk8772 < 0)
    {
        gPokenavScroll->unk8772 += gPokenavScroll->unk8774 + 1;
    }
    gPokenavScroll->unk876E += a0;
    if (gPokenavScroll->unk876E > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk876E -= gPokenavScroll->unk8774 + 1;
    }
    if (gPokenavScroll->unk876E < 0)
    {
        gPokenavScroll->unk876E += gPokenavScroll->unk8774 + 1;
    }
}

void Pokenav_SetScrollPosition(void)
{
    if (gPokenavScroll->unk87C9 != 0)
    {
        if (gPokenavScroll->unk87DC < gPokenavScroll->unk8774 - 7)
        {
            gPokenavScroll->unk876C = 0;
            gPokenavScroll->unk8770 = gPokenavScroll->unk87DC;
            gPokenavScroll->unk876E = gPokenavScroll->unk87DC;
            gPokenavScroll->unk8772 = gPokenavScroll->unk8770 + 7;
            if (gPokenavScroll->unk8772 > gPokenavScroll->unk8774)
            {
                gPokenavScroll->unk8772 -= gPokenavScroll->unk8774 + 1;
            }
        }
        else
        {
            gPokenavScroll->unk8770 = gPokenavScroll->unk8774 - 7;
            gPokenavScroll->unk8772 = gPokenavScroll->unk8774;
            gPokenavScroll->unk876E = gPokenavScroll->unk87DC;
            gPokenavScroll->unk876C = 7 - (gPokenavScroll->unk8774 -  gPokenavScroll->unk876E);
        }
    }
    else
    {
        gPokenavScroll->unk876C = gPokenavScroll->unk87DC;
        gPokenavScroll->unk876E = gPokenavScroll->unk87DC;
    }
}

void Pokenav_FindRibbonMon(void)
{
    gPokenavScroll->unk8FE6 = 0;
    gPokenavScroll->unk8FE7 = 0;
    gPokenavScroll->unk8FE8 = 0xFF;
    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (Pokenav_FindRibbonMonStep())
            ;
    }
}

bool8 Pokenav_FindRibbonMonStep(void)
{
    u16 i;

    if (gPokenavScroll->unk8FE8 != -1)
        return FALSE;

    switch (gPokenavScroll->unk8FE6)
    {
    default:
        for (i = 0; i < 10; i++)
        {
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavScroll->unk8FE6 + 0][gPokenavScroll->unk8FE7], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavScroll->unk8FE8 = 1;
                return FALSE;
            }
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavScroll->unk8FE6 + 7][gPokenavScroll->unk8FE7], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavScroll->unk8FE8 = 1;
                return FALSE;
            }
            if (++gPokenavScroll->unk8FE7 >= 30)
            {
                gPokenavScroll->unk8FE7 = 0;
                if (++gPokenavScroll->unk8FE6 >= 7)
                {
                    break;
                }
            }
        }
        break;
    case 8:
        return FALSE;
    case 7:
        gPokenavScroll->unk8FE8 = 0;
        for (i = 0; i < 6; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavScroll->unk8FE8 = 1;
                break;
            }
        }
        gPokenavScroll->unk8FE6++;
        return FALSE;
    }
    return TRUE;
}

void Pokenav_SortRibbonMon(void)
{
    gPokenavScroll->unk8FE6 = 0;
    gPokenavScroll->unk8FE7 = 0;
    Pokenav_InitMonSort();
    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (Pokenav_SortRibbonMonStep())
            ;
    }
}

bool8 Pokenav_SortRibbonMonStep(void)
{
    struct UnkUsePokeblockSub sp0;
    u8 ribbons;
    u16 i;

    switch (gPokenavScroll->unk8FE6)
    {
    default:
        sp0.unk3_14 = 1;
        for (i = 0; i < 15; i++)
        {
            ribbons = GetBoxMonData(&gPokemonStorage.boxes[gPokenavScroll->unk8FE6][gPokenavScroll->unk8FE7 + 0], MON_DATA_RIBBON_COUNT);
            if (ribbons != 0)
            {
                sp0.unk1 = gPokenavScroll->unk8FE6;
                sp0.partyIdx = gPokenavScroll->unk8FE7;
                sp0.unk0 = ribbons;
                Pokenav_AddMonToSort(&sp0);
            }
            if (++gPokenavScroll->unk8FE7 == 30)
            {
                gPokenavScroll->unk8FE7 = 0;
                if (++gPokenavScroll->unk8FE6 == 14)
                    break;
            }
        }
        break;
    case 15:
        return FALSE;
    case 14:
        sp0.unk3_14 = 1;
        sp0.unk1 = 14;
        for (i = 0; i < 6; i++)
        {
            ribbons = GetMonData(&gPlayerParty[i], MON_DATA_RIBBON_COUNT);
            if (ribbons != 0)
            {
                sp0.partyIdx = i;
                sp0.unk0 = ribbons;
                Pokenav_AddMonToSort(&sp0);
            }
        }
        Pokenav_FinalizeMonSort();
        gPokenavScroll->unk8FE6++;
        return FALSE;
    }
    return TRUE;
}

extern const u16 gPokenavRibbonMonDataFields[];

void Pokenav_SetMonRibbonData(void)
{
    u8 r9;
    u32 r7;
    u16 i, j;
    u8 r2;
    u8 r0;

    Pokenav_CopyMonDataString(
        gPokenavScroll->unk8829[0], gPokenavScroll->unk876E, 0);
    Pokenav_LoadMonImage(gPokenavScroll->unk876E, 0);
    gPokenavScroll->unk87DC = gPokenavScroll->unk876E;
    gPokenavScroll->unkBC8E = 0;
    r9 = 0;
    r7 = Pokenav_GetMonData(gPokenavConditionWork->monData[gPokenavScroll->unk876E].unk1, gPokenavConditionWork->monData[gPokenavScroll->unk876E].partyIdx, MON_DATA_RIBBONS, NULL);
    gPokenavScroll->unkBC8F = 0;
    for (i = 0; i < 17; i++)
    {
        switch (gPokenavRibbonMonDataFields[i])
        {
        case MON_DATA_COOL_RIBBON:
        case MON_DATA_BEAUTY_RIBBON:
        case MON_DATA_CUTE_RIBBON:
        case MON_DATA_SMART_RIBBON:
        case MON_DATA_TOUGH_RIBBON:
            r2 = r7 & 7;
            r7 >>= 3;
            r0 = 4;
            break;
        default:
            r2 = r7 & 1;
            r7 >>= 1;
            r0 = 1;
            break;
        };
        for (j = 0; j < r2; j++)
            gPokenavScroll->unkBC4C[gPokenavScroll->unkBC8E++] = r9 + j;
        if (r2 && r9 > 24)
            gPokenavScroll->unkBC8F++;
        r9 += r0;
    }
    if (gPokenavScroll->unkBC8E != gPokenavScroll->unkBC8F)
    {
        gPokenavScroll->unkBC90 = 0;
        gPokenavScroll->unkBC91 = 0;
    }
    else
    {
        gPokenavScroll->unkBC90 = 0;
        gPokenavScroll->unkBC91 = 3;
    }
    r2 = gPokenavScroll->unkBC8E - gPokenavScroll->unkBC8F;
    for (i = 0; i < 3; i++)
    {
        if (r2 > 8)
        {
            gPokenavScroll->unkBC96[i] = 9;
            r2 -= 9;
        }
        else
        {
            gPokenavScroll->unkBC96[i] = r2;
            r2 = 0;
        }
    }
    gPokenavScroll->unkBC96[i] = gPokenavScroll->unkBC8F;
}

u8 Pokenav_UpdateRibbonCursor(void)
{
    s8 r5 = gPokenavScroll->unkBC90;
    s8 r4 = gPokenavScroll->unkBC91;
    s8 r12 = 1;
    do
    {
        if (JOY_REPT(DPAD_UP) && r4 > 0)
        {
            while (r4 > 0)
            {
                r4--;
                if (gPokenavScroll->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavScroll->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavScroll->unkBC96[r4])
                    r5 = gPokenavScroll->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavScroll->unkBC91;
        }
        if (JOY_REPT(DPAD_DOWN) && r4 < 3)
        {
            while (r4 < 3)
            {
                r4++;
                if (gPokenavScroll->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavScroll->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavScroll->unkBC96[r4])
                    r5 = gPokenavScroll->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavScroll->unkBC91;
        }
        if (JOY_REPT(DPAD_LEFT))
        {
            if (r5 > 0)
            {
                r5--;
                break;
            }
        }
        if (JOY_REPT(DPAD_RIGHT))
        {
            if (r5 < gPokenavScroll->unkBC96[r4] - 1)
            {
                r5++;
                break;
            }
        }
        r12 = 0;
    } while (0);
    if (r12)
    {
        if (r5 != gPokenavScroll->unkBC90 || r4 != gPokenavScroll->unkBC91)
        {
            gPokenavScroll->unkBC90 = r5;
            gPokenavScroll->unkBC91 = r4;
        }
        else
            r12 = 0;
    }
    return r12;
}

void Pokenav_StartRibbonSlide(s8 a0)
{
    gPokenavScroll->unk876E += a0;
    if (gPokenavScroll->unk876E < 0)
    {
        gPokenavScroll->unk876E = gPokenavScroll->unk8774;
    }
    if (gPokenavScroll->unk876E > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk876E = 0;
    }
    gPokenavScroll->unkBC94 = a0;
    gPokenavScroll->unk87DC = gPokenavScroll->unk876E;
    REG_WININ = 0x3F37;
    REG_WINOUT = 0x3F3F;
    REG_WIN0H = 0x58F0;
    REG_WIN0V = 0x2060;
    gPokenavScroll->unk87DE = 0;
}

bool8 Pokenav_UpdateRibbonSlide(void)
{
    switch (gPokenavScroll->unk87DE)
    {
    case 0:
        if (!Pokenav_StateFunc073())
        {
            gPokenavScroll->unk87DE++;
        }
        break;
    case 1:
        REG_DISPCNT |= DISPCNT_WIN0_ON;
        Pokenav_StateFunc069();
        Pokenav_SetMonRibbonData();
        gPokenavScroll->unk87DE++;
        break;
    case 2:
        DrawMonRibbonIcons();
        gPokenavScroll->unk87DE++;
        break;
    case 3:
        Pokenav_StateFunc067();
        gPokenavScroll->unk87DE++;
        break;
    case 4:
        Pokenav_LoadMonImage(gPokenavScroll->unk876E, 0);
        gPokenavScroll->unk87DE++;
        break;
    case 5:
        Pokenav_StateFunc120(0);
        gPokenavScroll->unk87DE++;
        break;
    case 6:
        if (!Pokenav_StateFunc072())
        {
            Pokenav_StateFunc068();
            REG_DISPCNT &= ~DISPCNT_WIN0_ON;
            gPokenavScroll->unk87DE++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

#include "constants/opponents.h"
#include "constants/region_map_sections.h"
