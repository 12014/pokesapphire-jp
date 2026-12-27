#include "global.h"
#include "text.h"
#include "fonts.h"
#include "battle.h"
#include "contest.h"
#include "main.h"
#include "palette.h"
#include "constants/songs.h"
#include "sound.h"
#include "string_util.h"
#include "start_menu.h"

enum
{
    WIN_STATE_END,
    WIN_STATE_BEGIN,
    WIN_STATE_NORMAL,
    WIN_STATE_CHAR_DELAY,
    WIN_STATE_PAUSE,
    WIN_STATE_WAIT_BUTTON,
    WIN_STATE_NEWLINE,
    WIN_STATE_PLACEHOLDER,
    WIN_STATE_WAIT_CLEAR,
    WIN_STATE_WAIT_SCROLL,
    WIN_STATE_WAIT_SOUND,
};

enum
{
    TEXT_PRINT_END,
    TEXT_PRINT_PUT,
    TEXT_PRINT_CONTROL,
};

enum
{
    TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    TEXT_MODE_MONOSPACE,
    TEXT_MODE_WINDOW_TILE_GRID,  // variable width?
    TEXT_MODE_FIXED_SCREEN,
};

enum
{
    WAIT_TYPE_NORMAL,      // allows the player to interrupt the text delay with A or B
    WAIT_TYPE_BATTLE,      // disables interrupting the text delay if in a link battle
    WAIT_TYPE_AUTOSCROLL,  // disables interrupting the text delay
    WAIT_TYPE_CONTEST,     // disables interrupting the text delay if in a link contest
};

struct Font
{
    u32 type;
    u8 *glyphs;
    u16 glyphSize;
    u16 lowerTileOffset;
};

struct GlyphBuffer
{
    // 0-7  left tile
    // 8-15 right tile (if it exists)
    u32 pixelRows[2 * TILE_HEIGHT];

    // pixel row filled with BG color
    u32 background;

    // table of color indices (not a palette)
    u32 colors[16];
};

struct GlyphTileInfo
{
    u8 textMode;
    u8 startPixel;
    u8 width;
    u8 *src;
    u32 *dest;
    u32 *colors;
};

struct ShiftAmount
{
    u32 left;
    u32 right;
};

struct GlyphPair
{
    u8 upperTile;
    u8 lowerTile;
    u16 padding;
};

struct Window *sMultistepLoadFont_Window;
u16 sMultistepLoadFont_StartOffset;
u16 sMultistepLoadFont_Index;
struct Window sTempWindow;
struct GlyphBuffer sGlyphBuffer;

EWRAM_DATA u16 gBGTilemapBuffers[NUM_BACKGROUNDS][BG_SCREEN_SIZE / sizeof(u16)] = {0};

vu16 *const gBGControlRegs[] =
{
    &REG_BG0CNT,
    &REG_BG1CNT,
    &REG_BG2CNT,
    &REG_BG3CNT,
};

vu16 *const gBGHOffsetRegs[] =
{
    &REG_BG0HOFS,
    &REG_BG1HOFS,
    &REG_BG2HOFS,
    &REG_BG3HOFS,
};

vu16 *const gBGVOffsetRegs[] =
{
    &REG_BG0VOFS,
    &REG_BG1VOFS,
    &REG_BG2VOFS,
    &REG_BG3VOFS,
};

const u16 gBgLayerDisplayFlags[] = { DISPCNT_BG0_ON, DISPCNT_BG1_ON, DISPCNT_BG2_ON, DISPCNT_BG3_ON };
const u16 gOverworldBackgroundLayerFlags[] = { BLDCNT_TGT2_BG0, BLDCNT_TGT2_BG1, BLDCNT_TGT2_BG2, BLDCNT_TGT2_BG3 };
const u16 gOrbEffectBackgroundLayerFlags[] = { BLDCNT_TGT1_BG0, BLDCNT_TGT1_BG1, BLDCNT_TGT1_BG2, BLDCNT_TGT1_BG3 };

static const struct Window sInitialPrinterWindow = {0};

#include "data/text/type1_map.h"
#include "data/text/type3_map.h"

const u8 sBlankTile[TILE_SIZE_1BPP] __attribute__((section(".rodata.sBlankTile"), aligned(1))) = { 0, 0, 0, 0, 0, 0, 0, 0, };
const u16 gFontDefaultPalette[] __attribute__((section(".rodata.gFontDefaultPalette"), aligned(1))) = INCGFX_U16("graphics/fonts/default.pal", ".gbapal");

const u8 sFont0JapaneseGlyphs[] __attribute__((section(".rodata.sFont0JapaneseGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font0_jpn.1bpp");
const u8 sFont1JapaneseGlyphs[] __attribute__((section(".rodata.sFont1JapaneseGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font1_jpn.1bpp");
const u8 sBrailleGlyphs[] __attribute__((section(".rodata.sBrailleGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/braille.1bpp");
const u32 sDownArrowTiles[] __attribute__((section(".rodata.sDownArrowTiles"), aligned(1))) = INCGFX_U32("graphics/fonts/down_arrow.png", ".4bpp");

typedef void (*PrintGlyphFunc)(struct Window *, int);

void PrintGlyph_TextMode0(struct Window *win, int glyphId);
void PrintGlyph_TextMode1(struct Window *win, int glyphId);
void PrintGlyph_TextMode2(struct Window *win, int glyphId);
void PrintGlyph_TextMode3(struct Window *win, int glyphId);
static void WriteGlyphTilemap_Font0_Font3(struct Window *win, int glyphId);
static void WriteGlyphTilemap_Font1_Font4(struct Window *win, int glyphId);
static void WriteGlyphTilemap_Font2_Font5(struct Window *win, int glyphId);
static void WriteGlyphTilemap_Font6(struct Window *win, int glyphId);

static const PrintGlyphFunc sPrintGlyphFuncs[] =
{
    PrintGlyph_TextMode0,
    PrintGlyph_TextMode1,
    PrintGlyph_TextMode2,
    PrintGlyph_TextMode3,
};

typedef void (*WriteGlyphTilemapFunc)(struct Window *, int);

static const WriteGlyphTilemapFunc sWriteGlyphTilemapFuncs[] =
{
    WriteGlyphTilemap_Font0_Font3,
    WriteGlyphTilemap_Font1_Font4,
    WriteGlyphTilemap_Font2_Font5,
    WriteGlyphTilemap_Font0_Font3,
    WriteGlyphTilemap_Font1_Font4,
    WriteGlyphTilemap_Font2_Font5,
    [FONT_BRAILLE] = WriteGlyphTilemap_Font6,
};

static const u8 sTextSpeedFrameDelays[] =
{
    [OPTIONS_TEXT_SPEED_SLOW] = 8,
    [OPTIONS_TEXT_SPEED_MID]  = 4,
    [OPTIONS_TEXT_SPEED_FAST] = 1
};

void LoadFixedWidthGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor);

static void Text_FillFixedScreenGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor);
static void Text_DrawFixedScreenGlyph(struct Window *win, int glyphId);
static void Text_WriteFixedScreenTilemap(struct Window *win);
static u32 Text_GetFixedScreenTileAddress(struct Window *win);
static u32 Text_GetFixedScreenTileOffset(struct Window *win, u8 tileX, u8 tileY);
static void Text_DrawVariableGlyph(struct Window *win, int glyphId);
static void WriteGlyphTilemap(struct Window *win, u16 upperTileNum, u16 lowerTileNum);
static u32 Text_GetTilemapAddress(struct Window *win);

static void GetGlyphTilePointers(u8 fontId, u16 glyphId, u32 *upperTilePtr, u32 *lowerTilePtr);
static void ApplyColors_UnshadowedFont(u32 src, u32 dest, u8 fgColor, u8 bgColor);
static void ApplyColors_ShadowedFont(u32 glyphSrc, u32 dest, u8 fgColor, u8 shadowColor, u8 bgColor);
static void ScrollWindowTextLines_TextMode0(struct Window *win);
static void ScrollWindowTextLines_TextModeMonospace(struct Window *win);
static void ScrollWindowTextLines_TextMode3(struct Window *win);
static void Text_ScrollFixedLines(struct Window *win, u16 lineLength);
static void Text_ScrollFixedScreenLines(struct Window *win, u8 lineLength);
static void ClearWindowTextLines_TextMode0_TextMode1(struct Window *win, u8 lineLength);
static void ClearWindowTextLines_TextMode3(struct Window *win, u8 lineLength);
static void Text_SetFixedScreenRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
static void DrawDownArrow(struct Window *win);
static void Text_EraseWaitCursor(struct Window *win);
static void UpdateDownArrowAnimation(struct Window *win);
static u16 GetBlankTileNum(struct Window *win);

#define TEXT_APPLY_COLORS_UNSHADOWED_FONT(source, dest, foreground, background) \
    ApplyColors_UnshadowedFont((u32)(source), (u32)(dest), (foreground), (background))
#define TEXT_APPLY_COLORS_SHADOWED_FONT(source, dest, foreground, shadow, background) \
    ApplyColors_ShadowedFont((u32)(source), (u32)(dest), (foreground), (shadow), (background))

static BSS_DATA const struct WindowTemplate *sCurrentWindowConfig = NULL;
BSS_DATA u8 sWaitType = 0;
BSS_DATA u8 sLineLength = 0;
static BSS_DATA const struct WindowTemplate *sSplitWindowConfig = NULL;
static BSS_DATA u16 sSplitFontStartOffset = 0;
static BSS_DATA u16 sSplitFontGlyphIndex = 0;
static EWRAM_DATA struct Window sBoldTextWindow = {0};
EWRAM_DATA u8 gStringVar1[0x14] = {0};
EWRAM_DATA u8 gStringVar2[0x14] = {0};
EWRAM_DATA u8 gStringVar3[0x14] = {0};
EWRAM_DATA u8 gStringVar4[0x14] = {0};

static u8 PrintNextChar(struct Window *win);

static void ClearBGMem(const struct WindowTemplate *winTemplate);
static void Text_LoadContextPalette(const struct WindowTemplate *winTemplate);
static void UpdateBGRegs(const struct WindowTemplate *winTemplate);

void Text_LoadWindowTemplate(int templateId)
{
    const struct WindowTemplate **contextSlot = &sCurrentWindowConfig;

    *contextSlot = Text_GetWindowConfig(templateId);
    UpdateBGRegs(sCurrentWindowConfig);
    ClearBGMem(sCurrentWindowConfig);
    Text_LoadContextPalette(sCurrentWindowConfig);
}

void Text_InitBg(int templateId)
{
    ClearBGMem(Text_GetWindowConfig(templateId));
}

void LoadFontDefaultPalette(int templateId)
{
    Text_LoadContextPalette(Text_GetWindowConfig(templateId));
}

void Text_InitRegisters(int templateId)
{
    UpdateBGRegs(Text_GetWindowConfig(templateId));
}

static void ClearBGMem(const struct WindowTemplate *winTemplate)
{
    CpuFastFill(0, (void *)winTemplate->tileDataAddress, TILE_SIZE_4BPP);
    CpuFastFill(0, (void *)winTemplate->tilemapAddress, BG_SCREEN_SIZE);
}

static void Text_LoadContextPalette(const struct WindowTemplate *winTemplate)
{
    LoadPalette(gFontDefaultPalette, PLTT_ID(winTemplate->paletteNum), PLTT_SIZE_4BPP);
}

static void UpdateBGRegs(const struct WindowTemplate *winTemplate)
{
    *gBGHOffsetRegs[winTemplate->bg] = 0;
    *gBGVOffsetRegs[winTemplate->bg] = 0;
    *gBGControlRegs[winTemplate->bg] = BGCNT_PRIORITY(winTemplate->priority) | BGCNT_SCREENBASE(winTemplate->mapBaseIndex) | BGCNT_CHARBASE(winTemplate->charBaseIndex);
}

static u16 LoadFixedWidthFont(const struct WindowTemplate *windowConfig, u16 startOffset);
static u16 LoadFixedWidthFont_Font1Japanese(const struct WindowTemplate *windowConfig, u16 startOffset);
static u16 LoadFixedWidthFont_Font4Japanese(const struct WindowTemplate *windowConfig, u16 startOffset);
static u16 LoadFixedWidthFont_Braille(const struct WindowTemplate *windowConfig, u16 startOffset);
static u16 Text_InitFixedScreenFont(struct Window *win, u16 startOffset);

u16 InitWindowTileData(struct Window *win, u16 startOffset)
{
    win->tileDataStartOffset = startOffset;

    switch (win->template->textMode)
    {
    case TEXT_MODE_WINDOW_TILE_GRID:
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        return 0;
    case TEXT_MODE_FIXED_SCREEN:
        return Text_InitFixedScreenFont(win, startOffset);
    case TEXT_MODE_MONOSPACE:
        break;
    }

    switch (win->template->fontId)
    {
    case 0:
    case 3:
        return LoadFixedWidthFont(win->template, startOffset);
    case 1:
    case 2:
        return LoadFixedWidthFont_Font1Japanese(win->template, startOffset);
    case 4:
    case 5:
        return LoadFixedWidthFont_Font4Japanese(win->template, startOffset);
    case FONT_BRAILLE:
        return LoadFixedWidthFont_Braille(win->template, startOffset);
    }

    return 0;
}

static void MultistepLoadFont_LoadGlyph(const struct WindowTemplate *winTemplate, u16 startOffset, u8 glyphId);

u32 MultistepInitWindowTileData(struct Window *win, u16 startOffset)
{
    sSplitFontGlyphIndex = 0;
    sSplitWindowConfig = win->template;
    sSplitFontStartOffset = startOffset;
    win->tileDataStartOffset = startOffset;

    switch (win->template->textMode)
    {
    case TEXT_MODE_MONOSPACE:
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        return 0;
    case TEXT_MODE_FIXED_SCREEN:
        return Text_InitFixedScreenFont(win, startOffset);
    }

    switch (win->template->fontId)
    {
    case 0:
    case 3:
        return 256 * 2;
    case 1:
    case 2:
    case 4:
    case 5:
        return 256;
    }

    return 0;
}

bool32 MultistepLoadFont(void)
{
    int glyph;

    switch (sSplitWindowConfig->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
    case TEXT_MODE_WINDOW_TILE_GRID:
    case TEXT_MODE_FIXED_SCREEN:
        return TRUE;
    }

    for (glyph = sSplitFontGlyphIndex; glyph < sSplitFontGlyphIndex + 16; glyph++)
        MultistepLoadFont_LoadGlyph(sSplitWindowConfig, sSplitFontStartOffset, glyph);

    sSplitFontGlyphIndex += 16;
    if (sSplitFontGlyphIndex == 256)
        return TRUE;
    return FALSE;
}

static void MultistepLoadFont_LoadGlyph(const struct WindowTemplate *winTemplate, u16 startOffset, u8 glyphId)
{
    u32 dest;

    switch (winTemplate->fontId)
    {
    case 0:
    case 3:
        dest = winTemplate->tileDataAddress + TILE_SIZE_4BPP * startOffset + 2 * TILE_SIZE_4BPP * glyphId;
        LoadFixedWidthGlyph(glyphId, (u32)dest, winTemplate->fontId, winTemplate->fgColor, winTemplate->bgColor, winTemplate->shadowColor);
        break;
    case 1:
    case 2:
        dest = winTemplate->tileDataAddress + TILE_SIZE_4BPP * (glyphId + startOffset);
        TEXT_APPLY_COLORS_UNSHADOWED_FONT(&sFont1JapaneseGlyphs[TILE_SIZE_1BPP * glyphId], (void *)dest, winTemplate->fgColor, winTemplate->bgColor);
        break;
    case 4:
    case 5:
        dest = winTemplate->tileDataAddress + TILE_SIZE_4BPP * (glyphId + startOffset);
        TEXT_APPLY_COLORS_SHADOWED_FONT(&gFont4JapaneseGlyphs[TILE_OFFSET_4BPP(glyphId)], (void *)dest, winTemplate->fgColor, winTemplate->shadowColor, winTemplate->bgColor);
        break;
    }
}

static u16 LoadFixedWidthFont(const struct WindowTemplate *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + TILE_SIZE_4BPP * startOffset + 2 * TILE_SIZE_4BPP * glyph);
        LoadFixedWidthGlyph(glyph, (u32)dest, windowConfig->fontId, windowConfig->fgColor, windowConfig->bgColor, windowConfig->shadowColor);
    }
    return glyph * 2;
}

static u16 LoadFixedWidthFont_Font1Japanese(const struct WindowTemplate *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + TILE_SIZE_4BPP * (glyph + startOffset));
        TEXT_APPLY_COLORS_UNSHADOWED_FONT(&sFont1JapaneseGlyphs[TILE_SIZE_1BPP * glyph], dest, windowConfig->fgColor, windowConfig->bgColor);
    }
    return glyph;
}

static u16 LoadFixedWidthFont_Font4Japanese(const struct WindowTemplate *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + TILE_SIZE_4BPP * (glyph + startOffset));
        TEXT_APPLY_COLORS_SHADOWED_FONT(&gFont4JapaneseGlyphs[TILE_OFFSET_4BPP(glyph)], dest, windowConfig->fgColor, windowConfig->shadowColor, windowConfig->bgColor);
    }
    return glyph;
}

static u16 LoadFixedWidthFont_Braille(const struct WindowTemplate *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + TILE_SIZE_4BPP * (glyph + startOffset));
        TEXT_APPLY_COLORS_UNSHADOWED_FONT(&sBrailleGlyphs[TILE_SIZE_1BPP * glyph], dest, windowConfig->fgColor, windowConfig->bgColor);
    }
    return glyph;
}

static u16 Text_InitFixedScreenFont(struct Window *win, u16 startOffset)
{
    win->tileDataStartOffset = startOffset;
    CpuFastFill(0, (void *)(win->template->tileDataAddress + win->tileDataStartOffset * 32), 32);
    TEXT_APPLY_COLORS_UNSHADOWED_FONT(sBlankTile, (void *)(win->template->tileDataAddress + (win->tileDataStartOffset + 1) * 32), win->template->fgColor, win->template->bgColor);
    return win->tileDataStartOffset + 2 + 30 * 20;
}

void EmptyFunc(void)
{
}

void Text_InitWindowWithTemplate(struct Window *win, int templateId)
{
    *win = sInitialPrinterWindow;
    win->template = Text_GetWindowConfig(templateId);
    win->textMode = win->template->textMode;
    win->fontId = win->template->fontId;
    win->fgColor = win->template->fgColor;
    win->bgColor = win->template->bgColor;
    win->shadowColor = win->template->shadowColor;
    win->paletteNum = win->template->paletteNum;
}

static void Text_SetupMessage(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    win->state = 1;
    win->downArrowCounter = 0;
    win->scrollLineToggle = 0;
    win->textMode = win->template->textMode;
    win->fontId = win->template->fontId;
    win->fgColor = win->template->fgColor;
    win->bgColor = win->template->bgColor;
    win->shadowColor = win->template->shadowColor;
    win->paletteNum = win->template->paletteNum;
    win->text = text;
    win->textIndex = 0;
    win->tileDataStartOffset = tileDataStartOffset;
    win->tileDataOffset = 0;
    win->tilemapLeft = left;
    win->cursorX = 0;
    win->tilemapTop = top;
    win->cursorY = 0;
    win->delayCounter = 0;
}

void RenderTextHandleBold(u8 *pixels, const u8 *str)
{
    sBoldTextWindow.template = Text_GetWindowConfig(5);
    Text_SetupMessage(&sBoldTextWindow, str, 0, 0, 0);
    sBoldTextWindow.textMode = TEXT_MODE_WINDOW_TILE_GRID;
    sBoldTextWindow.tileData = pixels;
    Text_PrintWindowToEnd(&sBoldTextWindow);
}

void Text_InitWindow(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    Text_SetupMessage(win, text, tileDataStartOffset, left, top);
}

#define TEXT_READ_BYTE(win) ((win)->text[(win)->textIndex++])
#define TEXT_SKIP_CODE(win) ((win)->textIndex++)

#define TEXT_BATTLE_WAIT 60

u8 PlayerCannotInterruptDelay(struct Window *win);
u8 GetTextDelay(struct Window *win);
u8 TextPrinterWaitWithDownArrow(struct Window *win);

void ScrollWindowTextLines(struct Window *win);
void DrawInitialDownArrow(struct Window *win);
static u8 PrintPlaceholderText(struct Window *, const u8 *);
static u8 UpdateWindowText(struct Window *win);
static u8 HandleExtCtrlCode(struct Window *win);

void Text_StartPrinter(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    gMain.watchedKeysMask = A_BUTTON | B_BUTTON;
    gMain.watchedKeysPressed = FALSE;
    sWaitType = WAIT_TYPE_NORMAL;
    sLineLength = 22;

    Text_SetupMessage(win, text, tileDataStartOffset, left, top);

    if (win->textMode == TEXT_MODE_SEQUENTIAL_TILE_PAIRS)
    {
        TEXT_APPLY_COLORS_UNSHADOWED_FONT(
            sBlankTile,
            (u32 *)(win->template->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * 32),
            win->bgColor,
            win->bgColor);
        TEXT_APPLY_COLORS_UNSHADOWED_FONT(
            &sFont1JapaneseGlyphs[8 * 110],
            (u32 *)(win->template->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * 32 + 32),
            win->fgColor,
            win->bgColor);
        win->tileDataOffset = 4;
    }
}

static u8 PrintPlaceholderText(struct Window *win, const u8 *text)
{
    u8 retVal;
    const u8 *savedText = win->text;

    u16 savedTextIndex = win->textIndex;
    win->text = text;
    win->textIndex = 0;
    win->state = WIN_STATE_NORMAL;
    retVal = Text_PrintWindowToEnd(win);
    win->text = savedText;
    win->textIndex = savedTextIndex;
    win->state = WIN_STATE_NORMAL;
    return retVal;
}

u8 Text_PrintWindowToEnd(struct Window *win)
{
    while (win->state != WIN_STATE_END)
    {
        if (win->state == WIN_STATE_NEWLINE)
        {
            win->cursorX = 0;
            win->cursorY += 2;
            win->state = WIN_STATE_NORMAL;
        }
        else if (win->state == WIN_STATE_PLACEHOLDER)
        {
            PrintPlaceholderText(win, GetExpandedPlaceholder(TEXT_READ_BYTE(win)));
        }

        PrintNextChar(win);
    }
    return 1;
}

void Text_SetWindowText(struct Window *win, const u8 *text)
{
    win->state = WIN_STATE_NORMAL;
    win->text = text;
    win->textIndex = 0;
    win->downArrowCounter = 0;
    win->scrollLineToggle = 0;
    win->delayCounter = 0;
}

// Prints the window text without expanding any placeholders
u8 Text_PrintWindowSimple(struct Window *win)
{
    while (win->state != WIN_STATE_END)
    {
        if (win->state == WIN_STATE_NEWLINE)
        {
            win->cursorX = 0;
            win->cursorY += 2;
            win->state = WIN_STATE_NORMAL;
        }
        if (PrintNextChar(win) == TEXT_PRINT_PUT)
            return 0;
    }
    return 1;
}

static u8 UpdateWindowText(struct Window *win)
{
    switch (win->state)
    {
    case WIN_STATE_END:
        return TRUE;
    case WIN_STATE_WAIT_BUTTON:
        if (PlayerCannotInterruptDelay(win) == TRUE)
        {
            win->delayCounter--;
            if (win->delayCounter == 0)
                win->state = WIN_STATE_NORMAL;
        }
        else if (gMain.newKeys & (A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            win->state = WIN_STATE_NORMAL;
        }
        return FALSE;
    case WIN_STATE_CHAR_DELAY:
        if (PlayerCannotInterruptDelay(win) != TRUE)
        {
            if ((gMain.heldKeys & (A_BUTTON | B_BUTTON)) && gMain.watchedKeysPressed == 1)
            {
                win->delayCounter = 0;
                win->state = WIN_STATE_NORMAL;
                break;
            }
        }
        if (win->delayCounter != 0)
            win->delayCounter--;
        if (win->delayCounter != 0)
            return FALSE;
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_WAIT_CLEAR:
        if (TextPrinterWaitWithDownArrow(win))
        {
            Text_ClearWindow(win);
            win->state = WIN_STATE_NORMAL;
        }
        return FALSE;
    case WIN_STATE_WAIT_SCROLL:
        if (TextPrinterWaitWithDownArrow(win))
        {
            ScrollWindowTextLines(win);
            win->state = WIN_STATE_NORMAL;
        }
        return FALSE;
    case WIN_STATE_PAUSE:
        if (win->delayCounter != 0)
            win->delayCounter--;
        if (win->delayCounter != 0)
            return FALSE;
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_PLACEHOLDER:
        TEXT_SKIP_CODE(win);
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_NEWLINE:
        ScrollWindowTextLines(win);
        win->state = WIN_STATE_NORMAL;
        return FALSE;
    case WIN_STATE_BEGIN:
        Text_ClearWindow(win);
    case WIN_STATE_NORMAL:
        break;
    case WIN_STATE_WAIT_SOUND:
        if (IsSEPlaying())
            return FALSE;
        win->state = WIN_STATE_NORMAL;
        break;
    default:
        win->state = WIN_STATE_END;
        return TRUE;
    }

    PrintNextChar(win);

    switch (win->state)
    {
    case WIN_STATE_NEWLINE:
    case WIN_STATE_WAIT_SOUND:
    case WIN_STATE_PAUSE:
        return FALSE;
    case WIN_STATE_WAIT_BUTTON:
    case WIN_STATE_WAIT_CLEAR:
    case WIN_STATE_WAIT_SCROLL:
        if (PlayerCannotInterruptDelay(win) == TRUE)
            win->delayCounter = TEXT_BATTLE_WAIT;
        return FALSE;
    case WIN_STATE_END:
        return TRUE;
    }

    win->state = WIN_STATE_CHAR_DELAY;
    win->delayCounter = GetTextDelay(win);
    return FALSE;
}

u8 Text_UpdateWindow(struct Window *win)
{
    sWaitType = WAIT_TYPE_NORMAL;
    return UpdateWindowText(win);
}

u8 Text_UpdateWindowInBattle(struct Window *win)
{
    u8 retVal;

    sWaitType = WAIT_TYPE_BATTLE;
    sLineLength = 26;
    retVal = UpdateWindowText(win);
    sLineLength = 22;
    sWaitType = WAIT_TYPE_NORMAL;
    return retVal;
}

u8 Text_UpdateWindowAutoscroll(struct Window *win)
{
    u8 retVal;

    sWaitType = WAIT_TYPE_AUTOSCROLL;
    retVal = UpdateWindowText(win);
    sWaitType = WAIT_TYPE_NORMAL;
    return retVal;
}

u8 Contest_RunTextPrinter(struct Window *win)
{
    u8 retVal;

    sWaitType = WAIT_TYPE_CONTEST;
    sLineLength = 16;
    retVal = UpdateWindowText(win);
    sLineLength = 22;
    return retVal;
}

u8 Text_InitWindowAndPrintText(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    Text_InitWindow(win, text, tileDataStartOffset, left, top);
    return Text_PrintWindowToEnd(win);
}

u8 Text_InitWindowAndPrintChar(struct Window *win, u8 c, u16 tileDataStartOffset, u8 left, u8 top)
{
    u8 text[2];

    text[0] = c;
    text[1] = EOS;
    Text_SetupMessage(win, text, tileDataStartOffset, left, top);
    return PrintNextChar(win);
}

static u8 HandleExtCtrlCode(struct Window *win)
{
    u16 musicId = 0;

    switch (TEXT_READ_BYTE(win))
    {
    case EXT_CTRL_CODE_COLOR:
        win->fgColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_HIGHLIGHT:
        win->bgColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_SHADOW:
        win->shadowColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW:
        win->fgColor = TEXT_READ_BYTE(win);
        win->bgColor = TEXT_READ_BYTE(win);
        win->shadowColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PALETTE:
        win->paletteNum = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_FONT:
        win->fontId = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_RESET_FONT:
        win->fontId = win->template->fontId;
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PAUSE:
        win->state = WIN_STATE_PAUSE;
        win->delayCounter = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PAUSE_UNTIL_PRESS:
        win->state = WIN_STATE_WAIT_BUTTON;
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_WAIT_SE:
        win->state = WIN_STATE_WAIT_SOUND;
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PLAY_BGM:
        musicId = TEXT_READ_BYTE(win);
        musicId |= TEXT_READ_BYTE(win) << 8;
        PlayBGM(musicId);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PLAY_SE:
        musicId = TEXT_READ_BYTE(win);
        musicId |= TEXT_READ_BYTE(win) << 8;
        PlaySE(musicId);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_ESCAPE:
        sPrintGlyphFuncs[win->textMode](win, TEXT_READ_BYTE(win));
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_SHIFT_TEXT:
        win->cursorX += TEXT_READ_BYTE(win);
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_SHIFT_DOWN:
        win->cursorY += TEXT_READ_BYTE(win);
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_FILL_WINDOW:
        Text_ClearWindow(win);
        return TEXT_PRINT_CONTROL;
    default:
        return TEXT_PRINT_CONTROL;
    }
}

static u8 PrintNextChar(struct Window *win)
{
    int c;

    c = TEXT_READ_BYTE(win);

    switch (c)
    {
    case EOS:
        win->state = WIN_STATE_END;
        return TEXT_PRINT_END;
    case PLACEHOLDER_BEGIN:
        win->state = WIN_STATE_PLACEHOLDER;
        return TEXT_PRINT_CONTROL;
    case CHAR_NEWLINE:
        win->state = WIN_STATE_NEWLINE;
        return TEXT_PRINT_CONTROL;
    case CHAR_PROMPT_CLEAR:
        DrawInitialDownArrow(win);
        win->state = WIN_STATE_WAIT_CLEAR;
        return TEXT_PRINT_CONTROL;
    case CHAR_PROMPT_SCROLL:
        DrawInitialDownArrow(win);
        win->state = WIN_STATE_WAIT_SCROLL;
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_BEGIN:
        return HandleExtCtrlCode(win);
    default:
        sPrintGlyphFuncs[win->textMode](win, c);
        return TEXT_PRINT_PUT;
    }
}

static u8 ALIGNED(4) sColorConversionBuffer[32];

#define TEXT_TILEMAP_ROW_SIZE 32
#define TEXT_DISPLAY_ROW_SIZE 30
#define TEXT_FIXED_SCREEN_FONT_OFFSET 2
#define TEXT_FIXED_SCREEN_CODE(win, x, y) \
    ((win)->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + (win)->tilemapLeft + (win)->cursorX + (x) \
     + ((win)->tilemapTop + (win)->cursorY + (y)) * TEXT_DISPLAY_ROW_SIZE)
#define TEXT_WAIT_CURSOR_SIZE (TILE_SIZE_4BPP * 2)
#define TEXT_CURSOR_FRAME_DELAY 6
#define TEXT_WAIT_CURSOR_PATTERN_COUNT 4

void PrintGlyph_TextMode2(struct Window *win, int glyphId)
{
    LoadFixedWidthGlyph(glyphId, (u32)win->tileData, win->fontId, win->fgColor, win->bgColor, win->shadowColor);
    win->tileData = (u8 *)win->tileData + TILE_SIZE_4BPP * 2;
}

static void Text_FillFixedScreenGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor)
{
    u32 upperTile;
    u32 lowerTile;

    GetGlyphTilePointers(fontId, glyphId, &upperTile, &lowerTile);

    switch (fontId)
    {
    case 0:
    case 1:
    case 2:
    case 6:
        ApplyColors_UnshadowedFont(upperTile, dest, fgColor, bgColor);
        ApplyColors_UnshadowedFont(lowerTile, dest + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, fgColor, bgColor);
        break;
    case 3:
    case 4:
    case 5:
        ApplyColors_ShadowedFont(upperTile, dest, fgColor, shadowColor, bgColor);
        ApplyColors_ShadowedFont(lowerTile, dest + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, fgColor, shadowColor, bgColor);
        break;
    }
}

static void Text_DrawFixedScreenGlyph(struct Window *win, int glyphId)
{
    vu32 tileDataAddress;

    tileDataAddress = Text_GetFixedScreenTileAddress(win);
    Text_FillFixedScreenGlyph(glyphId, tileDataAddress, win->fontId, win->fgColor, win->bgColor, win->shadowColor);
    Text_WriteFixedScreenTilemap(win);
}

void PrintGlyph_TextMode3(struct Window *win, int glyphId)
{
    Text_DrawFixedScreenGlyph(win, glyphId);
    win->cursorX++;
}

static void Text_WriteFixedScreenTilemap(struct Window *win)
{
    u16 upperTile;
    u16 lowerTile;

    upperTile = TEXT_FIXED_SCREEN_CODE(win, 0, 0);
    lowerTile = TEXT_FIXED_SCREEN_CODE(win, 0, 1);
    WriteGlyphTilemap(win, upperTile, lowerTile);
}

static u32 Text_GetFixedScreenTileAddress(struct Window *win)
{
    u16 tileX;
    u16 tileY;

    tileX = win->tilemapLeft + win->cursorX;
    tileY = win->tilemapTop + win->cursorY;
    return Text_GetFixedScreenTileOffset(win, tileX, tileY);
}

static u32 Text_GetFixedScreenTileOffset(struct Window *win, u8 tileX, u8 tileY)
{
    return win->template->tileDataAddress
         + TILE_SIZE_4BPP
         * (win->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + tileX + tileY * TEXT_DISPLAY_ROW_SIZE);
}

static void Text_DrawVariableGlyph(struct Window *win, int glyphId)
{
    u32 tileDataAddress;
    u16 tile;

    tileDataAddress = win->template->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * TILE_SIZE_4BPP;
    LoadFixedWidthGlyph(glyphId, tileDataAddress, win->fontId, win->fgColor, win->bgColor, win->shadowColor);
    tile = win->tileDataStartOffset + win->tileDataOffset;
    WriteGlyphTilemap(win, tile, tile + 1);
}

void PrintGlyph_TextMode0(struct Window *win, int glyphId)
{
    Text_DrawVariableGlyph(win, glyphId);
    win->tileDataOffset += 2;
    win->cursorX++;
}

static void WriteGlyphTilemap_Font0_Font3(struct Window *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + glyphId * 2;
    lowerTileNum = upperTileNum + 1;
    WriteGlyphTilemap(win, upperTileNum, lowerTileNum);
}

static void WriteGlyphTilemap_Font1_Font4(struct Window *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + sFontType1Map[glyphId].upperTile;
    lowerTileNum = win->tileDataStartOffset + sFontType1Map[glyphId].lowerTile;
    WriteGlyphTilemap(win, upperTileNum, lowerTileNum);
}

static void WriteGlyphTilemap_Font2_Font5(struct Window *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + 212;
    lowerTileNum = win->tileDataStartOffset + glyphId;
    WriteGlyphTilemap(win, upperTileNum, lowerTileNum);
}

static void WriteGlyphTilemap_Font6(struct Window *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + sFontType3Map[glyphId].upperTile;
    lowerTileNum = win->tileDataStartOffset + sFontType3Map[glyphId].lowerTile;
    WriteGlyphTilemap(win, upperTileNum, lowerTileNum);
}

void PrintGlyph_TextMode1(struct Window *win, int glyphId)
{
    sWriteGlyphTilemapFuncs[win->fontId](win, glyphId);
    win->cursorX++;
}

void LoadFixedWidthGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor)
{
    u32 upperTile;
    u32 lowerTile;

    GetGlyphTilePointers(fontId, glyphId, &upperTile, &lowerTile);

    switch (fontId)
    {
    case 0:
    case 1:
    case 2:
    case 6:
        ApplyColors_UnshadowedFont(upperTile, dest, fgColor, bgColor);
        ApplyColors_UnshadowedFont(lowerTile, dest + TILE_SIZE_4BPP, fgColor, bgColor);
        break;
    case 3:
    case 4:
    case 5:
        ApplyColors_ShadowedFont(upperTile, dest, fgColor, shadowColor, bgColor);
        ApplyColors_ShadowedFont(lowerTile, dest + TILE_SIZE_4BPP, fgColor, shadowColor, bgColor);
        break;
    }
}

static void WriteGlyphTilemap(struct Window *win, u16 upperTileNum, u16 lowerTileNum)
{
    u32 tilemapAddr;

    tilemapAddr = Text_GetTilemapAddress(win);
    *(u16 *)tilemapAddr = (win->paletteNum << 12) | upperTileNum;
    *(u16 *)(tilemapAddr + TILE_SIZE_4BPP * 2) = (win->paletteNum << 12) | lowerTileNum;
}

static u32 Text_GetTilemapAddress(struct Window *win)
{
    u8 x;
    u8 y;

    x = win->tilemapLeft + win->cursorX;
    y = win->tilemapTop + win->cursorY;
    return win->template->tilemapAddress + 2 * (TEXT_TILEMAP_ROW_SIZE * y + x);
}

u16 Text_GetWindowPaletteBits(struct Window *win)
{
    return win->paletteNum << 12;
}

static void GetGlyphTilePointers(u8 fontId, u16 glyphId, u32 *upperTilePtr, u32 *lowerTilePtr)
{
    switch (fontId)
    {
    case 0:
        *upperTilePtr = (u32)sFont0JapaneseGlyphs + glyphId * 16;
        *lowerTilePtr = *upperTilePtr + 8;
        break;
    case 1:
        *upperTilePtr = (u32)sFont1JapaneseGlyphs + sFontType1Map[glyphId].upperTile * 8;
        *lowerTilePtr = (u32)sFont1JapaneseGlyphs + sFontType1Map[glyphId].lowerTile * 8;
        break;
    case 2:
        *upperTilePtr = (u32)sFont1JapaneseGlyphs + 212 * 8;
        *lowerTilePtr = (u32)sFont1JapaneseGlyphs + glyphId * 8;
        break;
    case 3:
        *upperTilePtr = (u32)gFont3JapaneseGlyphs + ((glyphId & 0xFFF0) * 64 + (glyphId & 0xF) * 32);
        *lowerTilePtr = *upperTilePtr + 512;
        break;
    case 4:
        *upperTilePtr = (u32)gFont4JapaneseGlyphs + sFontType1Map[glyphId].upperTile * 32;
        *lowerTilePtr = (u32)gFont4JapaneseGlyphs + sFontType1Map[glyphId].lowerTile * 32;
        break;
    case 5:
        *upperTilePtr = (u32)gFont4JapaneseGlyphs + 212 * 32;
        *lowerTilePtr = (u32)gFont4JapaneseGlyphs + glyphId * 32;
        break;
    case 6:
        *upperTilePtr = (u32)sBrailleGlyphs + sFontType3Map[glyphId].upperTile * 8;
        *lowerTilePtr = (u32)sBrailleGlyphs + sFontType3Map[glyphId].lowerTile * 8;
        break;
    }
}

static void ApplyColors_UnshadowedFont(u32 src, u32 dest, u8 fgColor, u8 bgColor)
{
    u8 row;
    u8 column;
    u8 srcRow;
    u32 destRow;

    for (row = 0; row < 8; row++)
    {
        destRow = 0;
        srcRow = *(u8 *)(src + row);
        for (column = 0; column < 8; column++)
        {
            if (srcRow & 0x80)
                destRow |= (u32)fgColor << (4 * column);
            else
                destRow |= (u32)bgColor << (4 * column);
            srcRow <<= 1;
        }
        *(u32 *)(dest + row * 4) = destRow;
    }
}

static void ApplyColors_ShadowedFont(u32 glyphSrc, u32 dest, u8 fgColor, u8 shadowColor, u8 bgColor)
{
    int byteIndex;
    u8 srcNibble;
    u8 recoloredByte;

    for (byteIndex = 0; byteIndex < 32; byteIndex++)
    {
        srcNibble = ((u8 *)glyphSrc)[byteIndex] & 0xF0;
        if (srcNibble == 0)
            recoloredByte = bgColor << 4;
        else if (srcNibble == 0xF0)
            recoloredByte = fgColor << 4;
        else if (srcNibble == 0xE0)
            recoloredByte = shadowColor << 4;
        else
            recoloredByte = srcNibble & 0xF0;

        srcNibble = ((u8 *)glyphSrc)[byteIndex] & 0x0F;
        if (srcNibble == 0)
            recoloredByte |= bgColor;
        else if (srcNibble == 0x0F)
            recoloredByte |= fgColor;
        else if (srcNibble == 0x0E)
            recoloredByte |= shadowColor;
        else
            recoloredByte |= srcNibble;

        sColorConversionBuffer[byteIndex] = recoloredByte;
    }

    CpuCopy32(sColorConversionBuffer, (void *)dest, 32);
}

u8 GetTextDelay(struct Window *win)
{
    if (PlayerCannotInterruptDelay(win))
        return 4;
    return sTextSpeedFrameDelays[gSaveBlock2.optionsTextSpeed];
}

u8 PlayerCannotInterruptDelay(struct Window *win)
{
    if (sWaitType == WAIT_TYPE_AUTOSCROLL)
        return TRUE;
    if (sWaitType == WAIT_TYPE_NORMAL)
        return FALSE;
    if (sWaitType == WAIT_TYPE_CONTEST)
    {
        if (gLinkContestFlags)
            return TRUE;
        return FALSE;
    }
    if (sWaitType == WAIT_TYPE_BATTLE)
    {
        if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            return TRUE;
        return FALSE;
    }
    return FALSE;
}

void ScrollWindowTextLines(struct Window *win)
{
    switch (win->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        ScrollWindowTextLines_TextMode0(win);
        break;
    case TEXT_MODE_MONOSPACE:
        ScrollWindowTextLines_TextModeMonospace(win);
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
        break;
    case TEXT_MODE_FIXED_SCREEN:
        ScrollWindowTextLines_TextMode3(win);
        break;
    }
}

static void ScrollWindowTextLines_TextMode0(struct Window *win)
{
    if (win->cursorY == 0)
    {
        win->tileDataOffset = 4 + sLineLength * 2;
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        if (win->scrollLineToggle & 2)
            win->tileDataOffset = 4 + sLineLength * 2;
        else
            win->tileDataOffset = 4;

        win->scrollLineToggle ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedLines(win, sLineLength);
    }
}

static void ScrollWindowTextLines_TextModeMonospace(struct Window *win)
{
    if (win->cursorY == 0)
    {
        // Advance to the next line
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        win->scrollLineToggle ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedLines(win, sLineLength);
    }
}

static void ScrollWindowTextLines_TextMode3(struct Window *win)
{
    if (win->cursorY == 0)
    {
        // Advance to the next line
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        win->scrollLineToggle ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedScreenLines(win, sLineLength);
    }
}

static void Text_ScrollFixedLines(struct Window *win, u16 lineLength)
{
    int column;
    u16 *buffer;
    u16 fill;

    fill = Text_GetWindowPaletteBits(win) | GetBlankTileNum(win);
    buffer = (u16 *)Text_GetTilemapAddress(win);
    buffer -= TEXT_TILEMAP_ROW_SIZE * 2;

    CpuCopy16(&buffer[TEXT_TILEMAP_ROW_SIZE * 2], &buffer[0], lineLength * 2);
    CpuCopy16(&buffer[TEXT_TILEMAP_ROW_SIZE * 3], &buffer[TEXT_TILEMAP_ROW_SIZE * 1], lineLength * 2);

    for (column = 0; column < lineLength; column++)
    {
        buffer[column + TEXT_TILEMAP_ROW_SIZE * 2] = fill;
        buffer[column + TEXT_TILEMAP_ROW_SIZE * 3] = fill;
    }
}

static void Text_ScrollFixedScreenLines(struct Window *win, u8 lineLength)
{
    u32 src;
    u32 dest;
    u32 blankTileSrc;

    src = Text_GetFixedScreenTileAddress(win);
    dest = src - 2 * TEXT_DISPLAY_ROW_SIZE * TILE_SIZE_4BPP;
    CpuCopy32((void *)src, (void *)dest, lineLength * TILE_SIZE_4BPP);

    src = Text_GetFixedScreenTileAddress(win) + TEXT_DISPLAY_ROW_SIZE * TILE_SIZE_4BPP;
    dest = src - 2 * TEXT_DISPLAY_ROW_SIZE * TILE_SIZE_4BPP;
    CpuCopy32((void *)src, (void *)dest, lineLength * TILE_SIZE_4BPP);

    Text_DrawFixedScreenGlyph(win, 0);
    blankTileSrc = Text_GetFixedScreenTileAddress(win);
    CpuCopy32((void *)blankTileSrc, (void *)(blankTileSrc + TILE_SIZE_4BPP), (lineLength - 1) * TILE_SIZE_4BPP);
    CpuCopy32((void *)blankTileSrc, (void *)(blankTileSrc + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE), lineLength * TILE_SIZE_4BPP);
}

void Text_ClearWindow(struct Window *win)
{
    switch (win->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        ClearWindowTextLines_TextMode0_TextMode1(win, sLineLength);
        win->tileDataOffset = 4;
        break;
    case TEXT_MODE_MONOSPACE:
        ClearWindowTextLines_TextMode0_TextMode1(win, sLineLength);
        break;
    case TEXT_MODE_FIXED_SCREEN:
        ClearWindowTextLines_TextMode3(win, sLineLength);
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
        break;
    }
}

static void ClearWindowTextLines_TextMode0_TextMode1(struct Window *win, u8 lineLength)
{
    u16 *buffer;
    u16 fill;
    u8 x;
    u8 y;

    win->cursorX = 0;
    win->cursorY = 0;
    win->scrollLineToggle = 0;

    buffer = (u16 *)Text_GetTilemapAddress(win);
    fill = Text_GetWindowPaletteBits(win) | GetBlankTileNum(win);

    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < lineLength; x++)
            buffer[TEXT_TILEMAP_ROW_SIZE * y + x] = fill;
    }
}

static void ClearWindowTextLines_TextMode3(struct Window *win, u8 lineLength)
{
    u32 tileDataAddress;

    win->cursorX = 0;
    win->cursorY = 0;
    win->scrollLineToggle = 0;

    Text_DrawFixedScreenGlyph(win, 0);
    tileDataAddress = Text_GetFixedScreenTileAddress(win);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP), (lineLength - 1) * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 1), lineLength * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 2), lineLength * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 3), lineLength * TILE_SIZE_4BPP);

    Text_SetFixedScreenRect(win, win->tilemapLeft, win->tilemapTop, win->tilemapLeft + lineLength, win->tilemapTop + 4);
}

static void Text_SetFixedScreenRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 paletteBits;
    u16 firstTile;
    u16 *tilemap;

    paletteBits = Text_GetWindowPaletteBits(win);
    tilemap = (u16 *)(win->template->tilemapAddress + 2 * (top * TEXT_TILEMAP_ROW_SIZE + left));
    firstTile = win->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + left + top * TEXT_DISPLAY_ROW_SIZE;

    for (row = 0; row < bottom - top; row++)
    {
        for (column = 0; column < right - left; column++)
            tilemap[row * TEXT_TILEMAP_ROW_SIZE + column] = (firstTile + column + TEXT_DISPLAY_ROW_SIZE * row) | paletteBits;
    }
}

static void DrawDownArrow(struct Window *win)
{
    u8 downArrowPos;
    u32 tileDataAddress;
    u32 downArrowTiles;
    u16 tile;

    if (PlayerCannotInterruptDelay(win) == TRUE)
        return;

    downArrowPos = (win->downArrowCounter >> 8) & 0x0F;
    downArrowTiles = (u32)sDownArrowTiles + downArrowPos * TEXT_WAIT_CURSOR_SIZE;

    switch (win->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        tileDataAddress = win->template->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * TILE_SIZE_4BPP;
        ApplyColors_ShadowedFont(downArrowTiles, tileDataAddress, win->fgColor, win->shadowColor, win->bgColor);
        ApplyColors_ShadowedFont(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP, win->fgColor, win->shadowColor, win->bgColor);
        tile = win->tileDataStartOffset + win->tileDataOffset;
        WriteGlyphTilemap(win, tile, tile + 1);
        break;
    case TEXT_MODE_MONOSPACE:
        switch (win->fontId)
        {
        case 0:
        case 3:
            tile = win->tileDataStartOffset + 0xFE * 2;
            break;
        case 2:
        case 5:
        case 1:
        case 4:
        case 6:
        default:
            tile = win->tileDataStartOffset + 0xFE;
            break;
        }
        tileDataAddress = win->template->tileDataAddress + tile * TILE_SIZE_4BPP;
        ApplyColors_ShadowedFont(downArrowTiles, tileDataAddress, win->fgColor, win->shadowColor, win->bgColor);
        ApplyColors_ShadowedFont(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP, win->fgColor, win->shadowColor, win->bgColor);
        WriteGlyphTilemap(win, tile, tile + 1);
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
        break;
    case TEXT_MODE_FIXED_SCREEN:
        tileDataAddress = Text_GetFixedScreenTileAddress(win);
        ApplyColors_ShadowedFont(downArrowTiles, tileDataAddress, win->fgColor, win->shadowColor, win->bgColor);
        ApplyColors_ShadowedFont(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, win->fgColor, win->shadowColor, win->bgColor);
        Text_WriteFixedScreenTilemap(win);
        break;
    }
}

static void Text_EraseWaitCursor(struct Window *win)
{
    if (PlayerCannotInterruptDelay(win) == TRUE)
        return;

    switch (win->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        Text_DrawVariableGlyph(win, 0);
        break;
    case TEXT_MODE_MONOSPACE:
        sWriteGlyphTilemapFuncs[win->fontId](win, 0);
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
        break;
    case TEXT_MODE_FIXED_SCREEN:
        Text_DrawFixedScreenGlyph(win, 0);
        break;
    }
}

void DrawInitialDownArrow(struct Window *win)
{
    win->downArrowCounter = 0;
    DrawDownArrow(win);
}

static void TryEraseDownArrow(struct Window *win)
{
    win->downArrowCounter = 0;
    Text_EraseWaitCursor(win);
}

static void UpdateDownArrowAnimation(struct Window *win)
{
    u8 wait;
    u8 downArrowPos;

    wait = win->downArrowCounter & 0x0F;
    downArrowPos = (win->downArrowCounter >> 8) & 0x0F;

    wait++;
    if (wait == TEXT_CURSOR_FRAME_DELAY)
    {
        wait = 0;
        downArrowPos++;
        if (downArrowPos >= TEXT_WAIT_CURSOR_PATTERN_COUNT)
            downArrowPos = 0;
        win->downArrowCounter = wait | (downArrowPos << 8);
        DrawDownArrow(win);
    }
    win->downArrowCounter = wait | (downArrowPos << 8);
}

u8 TextPrinterWaitWithDownArrow(struct Window *win)
{
    if (PlayerCannotInterruptDelay(win))
    {
        win->delayCounter--;
        if (win->delayCounter == 0)
        {
            TryEraseDownArrow(win);
            return TRUE;
        }
        UpdateDownArrowAnimation(win);
        return FALSE;
    }
    if (gMain.newKeys & (A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        TryEraseDownArrow(win);
        return TRUE;
    }
    UpdateDownArrowAnimation(win);
    return FALSE;
}

u16 Text_GetWindowTilemapEntry(struct Window *win, u8 x, u8 y)
{
    u16 *tilemap = (u16 *)win->template->tilemapAddress;
    return tilemap[x + y * TEXT_TILEMAP_ROW_SIZE];
}

void Text_FillWindowBorder(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 *tilemap = (u16 *)win->template->tilemapAddress;

    for (row = top; row <= bottom; row++)
    {
        if (row == top || row == bottom)
        {
            for (column = left; column <= right; column++)
                tilemap[column + row * TEXT_TILEMAP_ROW_SIZE] = tilemapEntry;
        }
        else
        {
            tilemap[left + row * TEXT_TILEMAP_ROW_SIZE] = tilemapEntry;
            tilemap[right + row * TEXT_TILEMAP_ROW_SIZE] = tilemapEntry;
        }
    }
}

void DrawWindowRect_DefaultPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom)
{
    tileNum |= win->paletteNum << 12;
    Text_FillWindowBorder(win, tileNum, left, top, right, bottom);
}

void Text_FillWindowRect(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 *tilemap = (u16 *)win->template->tilemapAddress;

    for (column = left; column <= right; column++)
    {
        for (row = top; row <= bottom; row++)
            tilemap[column + row * TEXT_TILEMAP_ROW_SIZE] = tilemapEntry;
    }
}

void Text_FillWindowRectDefPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom)
{
    tileNum |= win->paletteNum << 12;
    Text_FillWindowRect(win, tileNum, left, top, right, bottom);
}

void Text_EraseWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom)
{
    Text_FillWindowRectDefPalette(win, 0, left, top, right, bottom);
}

void Text_BlankWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom)
{
    u16 tileNum = GetBlankTileNum(win);

    Text_FillWindowRectDefPalette(win, tileNum, left, top, right, bottom);
}

static u16 GetBlankTileNum(struct Window *win)
{
    switch (win->textMode)
    {
    case TEXT_MODE_SEQUENTIAL_TILE_PAIRS:
        return win->tileDataStartOffset;
    case TEXT_MODE_MONOSPACE:
        switch (win->fontId)
        {
        case 0:
        case 3:
            return win->tileDataStartOffset + 0;
        case 1:
        case 2:
        case 4:
        case 5:
            return win->tileDataStartOffset + 212;
        case 6:
            return win->tileDataStartOffset + 0;
        }
        break;
    case TEXT_MODE_WINDOW_TILE_GRID:
        return 0;
    case TEXT_MODE_FIXED_SCREEN:
        return win->tileDataStartOffset + 1;
    default:
        return 0;
    }
    return 0;
}

// Window configurations indexed by template ID.

static const struct WindowTemplate sWindowConfigDefault =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 0,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigBattle =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 24,
    .priority = 0,
    .paletteNum = 0,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigTileData =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 0,
    .priority = 0,
    .paletteNum = 0,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 3,
    .fontId = 4,
    .textMode = TEXT_MODE_WINDOW_TILE_GRID,
    .tileDataAddress = 0x06010000,
    .tilemapAddress = 0x00000000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPartyList =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 30,
    .priority = 2,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 0,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPartyListAlt =
{
    .bg = 0,
    .charBaseIndex = 1,
    .mapBaseIndex = 30,
    .priority = 2,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 1,
    .fontId = 4,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigFieldMessage =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 12,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_FIXED_SCREEN,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigFieldMenu =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_FIXED_SCREEN,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPartyMenu =
{
    .bg = 2,
    .charBaseIndex = 2,
    .mapBaseIndex = 15,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPcBoxMenu =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPcBoxStatus =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 31,
    .priority = 1,
    .paletteNum = 1,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 14,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigDialogue =
{
    .bg = 3,
    .charBaseIndex = 0,
    .mapBaseIndex = 15,
    .priority = 3,
    .paletteNum = 2,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigDialogueDisabled =
{
    .bg = 3,
    .charBaseIndex = 0,
    .mapBaseIndex = 15,
    .priority = 3,
    .paletteNum = 3,
    .fgColor = 1,
    .bgColor = 3,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigDialogueAlt =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 14,
    .priority = 1,
    .paletteNum = 0,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPlayerStatus =
{
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 23,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600B800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPlayerStatusAlt =
{
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 23,
    .priority = 0,
    .paletteNum = 14,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600B800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigBag =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigBagAlt =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 1,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigBerryTag =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 1,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokeblockCase =
{
    .bg = 1,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 1,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokeblockCaseAlt =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 28,
    .priority = 0,
    .paletteNum = 13,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokemonStatus =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 30,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokemonStatusAlt =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 30,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 9,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingBg0 =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardHiraganaBg1 =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 16,
    .priority = 1,
    .paletteNum = 1,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardHiraganaBg2 =
{
    .bg = 2,
    .charBaseIndex = 0,
    .mapBaseIndex = 16,
    .priority = 2,
    .paletteNum = 1,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardKatakanaBg1 =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 17,
    .priority = 1,
    .paletteNum = 2,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardKatakanaBg2 =
{
    .bg = 2,
    .charBaseIndex = 0,
    .mapBaseIndex = 17,
    .priority = 2,
    .paletteNum = 2,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardSymbolsBg1 =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 17,
    .priority = 1,
    .paletteNum = 3,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingScreenKeyboardSymbolsBg2 =
{
    .bg = 2,
    .charBaseIndex = 0,
    .mapBaseIndex = 17,
    .priority = 2,
    .paletteNum = 3,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigNamingBg3 =
{
    .bg = 3,
    .charBaseIndex = 0,
    .mapBaseIndex = 18,
    .priority = 3,
    .paletteNum = 0,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06009000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigBerryBlender =
{
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigTrade =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 1,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigCableClub =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigContestResult =
{
    .bg = 1,
    .charBaseIndex = 0,
    .mapBaseIndex = 24,
    .priority = 3,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigContestResultAlt =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 30,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigContest =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 24,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigContestDialogue =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 24,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigMoveList =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 30,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokedexMain =
{
    .bg = 3,
    .charBaseIndex = 2,
    .mapBaseIndex = 15,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokedexList =
{
    .bg = 2,
    .charBaseIndex = 2,
    .mapBaseIndex = 14,
    .priority = 2,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokenav =
{
    .bg = 3,
    .charBaseIndex = 0,
    .mapBaseIndex = 30,
    .priority = 3,
    .paletteNum = 2,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokenavAlt =
{
    .bg = 0,
    .charBaseIndex = 0,
    .mapBaseIndex = 31,
    .priority = 1,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokenavAlt2 =
{
    .bg = 2,
    .charBaseIndex = 0,
    .mapBaseIndex = 30,
    .priority = 2,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigPokenavAlt3 =
{
    .bg = 3,
    .charBaseIndex = 0,
    .mapBaseIndex = 30,
    .priority = 3,
    .paletteNum = 2,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigSlotMachine =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigSlotInfo =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 13,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigContestArtwork =
{
    .bg = 1,
    .charBaseIndex = 1,
    .mapBaseIndex = 10,
    .priority = 1,
    .paletteNum = 14,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x06005000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigTradeDemo =
{
    .bg = 0,
    .charBaseIndex = 3,
    .mapBaseIndex = 31,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigLink =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 15,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 15,
    .bgColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigLinkAlt =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 15,
    .priority = 0,
    .paletteNum = 15,
    .fgColor = 1,
    .bgColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigLinkWindow =
{
    .bg = 1,
    .charBaseIndex = 1,
    .mapBaseIndex = 28,
    .priority = 0,
    .paletteNum = 5,
    .fgColor = 13,
    .bgColor = 14,
    .shadowColor = 15,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigLinkWindowAlt =
{
    .bg = 2,
    .charBaseIndex = 1,
    .mapBaseIndex = 30,
    .priority = 0,
    .paletteNum = 5,
    .fgColor = 13,
    .bgColor = 14,
    .shadowColor = 15,
    .fontId = 3,
    .textMode = TEXT_MODE_SEQUENTIAL_TILE_PAIRS,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct WindowTemplate sWindowConfigCredits =
{
    .bg = 0,
    .charBaseIndex = 2,
    .mapBaseIndex = 28,
    .priority = 0,
    .paletteNum = 8,
    .fgColor = 1,
    .bgColor = 0,
    .shadowColor = 2,
    .fontId = 3,
    .textMode = TEXT_MODE_MONOSPACE,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

struct WindowTemplateEntry
{
    const struct WindowTemplate *windowConfig;
    int templateId;
};

static const struct WindowTemplateEntry sTextWindowConfigs[] =
{
    { &sWindowConfigDefault, 0 },
    { &sWindowConfigBattle, 1 },
    { &sWindowConfigPartyList, 2 },
    { &sWindowConfigPartyListAlt, 3 },
    { &sWindowConfigFieldMessage, 4 },
    { &sWindowConfigTileData, 5 },
    { &sWindowConfigFieldMenu, 6 },
    { &sWindowConfigPartyMenu, 7 },
    { &sWindowConfigPcBoxMenu, 8 },
    { &sWindowConfigPcBoxStatus, 24 },
    { &sWindowConfigPlayerStatus, 9 },
    { &sWindowConfigPlayerStatusAlt, 10 },
    { &sWindowConfigBag, 11 },
    { &sWindowConfigBagAlt, 12 },
    { &sWindowConfigPokemonStatus, 13 },
    { &sWindowConfigPokemonStatusAlt, 14 },
    { &sWindowConfigNamingBg0, 15 },
    { &sWindowConfigNamingScreenKeyboardHiraganaBg1, 16 },
    { &sWindowConfigNamingScreenKeyboardHiraganaBg2, 17 },
    { &sWindowConfigNamingScreenKeyboardKatakanaBg1, 18 },
    { &sWindowConfigNamingScreenKeyboardKatakanaBg2, 19 },
    { &sWindowConfigNamingScreenKeyboardSymbolsBg1, 20 },
    { &sWindowConfigNamingScreenKeyboardSymbolsBg2, 21 },
    { &sWindowConfigNamingBg3, 22 },
    { &sWindowConfigTrade, 23 },
    { &sWindowConfigCableClub, 25 },
    { &sWindowConfigContestResult, 26 },
    { &sWindowConfigContestResultAlt, 27 },
    { &sWindowConfigContest, 28 },
    { &sWindowConfigContestDialogue, 29 },
    { &sWindowConfigMoveList, 30 },
    { &sWindowConfigPokedexMain, 31 },
    { &sWindowConfigPokedexList, 32 },
    { &sWindowConfigDialogue, 33 },
    { &sWindowConfigDialogueDisabled, 34 },
    { &sWindowConfigBerryBlender, 35 },
    { &sWindowConfigPokenav, 36 },
    { &sWindowConfigPokenavAlt, 37 },
    { &sWindowConfigPokenavAlt2, 38 },
    { &sWindowConfigSlotMachine, 39 },
    { &sWindowConfigSlotInfo, 40 },
    { &sWindowConfigPokeblockCase, 41 },
    { &sWindowConfigPokeblockCaseAlt, 42 },
    { &sWindowConfigContestArtwork, 43 },
    { &sWindowConfigTradeDemo, 44 },
    { &sWindowConfigLink, 45 },
    { &sWindowConfigLinkAlt, 46 },
    { &sWindowConfigPokenavAlt3, 47 },
    { &sWindowConfigBerryTag, 48 },
    { &sWindowConfigLinkWindow, 49 },
    { &sWindowConfigLinkWindowAlt, 50 },
    { &sWindowConfigDialogueAlt, 51 },
    { &sWindowConfigCredits, 52 },
    { NULL, -1 },
};

const struct WindowTemplate *Text_GetWindowConfig(int templateId)
{
    const struct WindowTemplateEntry *entry;

    for (entry = sTextWindowConfigs; entry->windowConfig != NULL; entry++)
    {
        if (entry->templateId == templateId)
            return entry->windowConfig;
    }

    return NULL;
}

u8 *Text_GetWindowTilemap(struct Window *win)
{
    return (u8 *)win->template->tilemapAddress;
}

u8 *Text_GetWindowTileData(struct Window *win)
{
    return (u8 *)win->template->tileDataAddress;
}
