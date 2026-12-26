#define TEXT_COMPAT_DEFINE_WRAPPERS

#include "global.h"
#include "text.h"
#include "battle.h"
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
    TEXT_MODE_UNKNOWN0,
    TEXT_MODE_MONOSPACE,
    TEXT_MODE_UNKNOWN2,  // variable width?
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
    u32 pixelRows[16];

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

void Text_ClearWindow(struct Window *);

struct Window *sMultistepLoadFont_Window;
u16 sMultistepLoadFont_StartOffset;
u16 sMultistepLoadFont_Index;
struct Window sTempWindow;
struct GlyphBuffer sGlyphBuffer;

EWRAM_DATA u16 gBGTilemapBuffers[4][0x400] = {0};

#define EWRAM_TEXT_STRINGS __attribute__((section("ewram_text_strings")))

EWRAM_TEXT_STRINGS u8 gStringVar1[0x14] = {0};
EWRAM_TEXT_STRINGS u8 gStringVar2[0x14] = {0};
EWRAM_TEXT_STRINGS u8 gStringVar3[0x14] = {0};
EWRAM_TEXT_STRINGS u8 gStringVar4[0x14] = {0};

extern u16 gBattleTypeFlags;
extern u8 gIsLinkContest;
extern u8 gTileBuffer[];

vu16 *const gBGControlRegs[] __attribute__((section(".rodata.gBGControlRegs"))) =
{
    &REG_BG0CNT,
    &REG_BG1CNT,
    &REG_BG2CNT,
    &REG_BG3CNT,
};

vu16 *const gBGHOffsetRegs[] __attribute__((section(".rodata.gBGHOffsetRegs"))) =
{
    &REG_BG0HOFS,
    &REG_BG1HOFS,
    &REG_BG2HOFS,
    &REG_BG3HOFS,
};

vu16 *const gBGVOffsetRegs[] __attribute__((section(".rodata.gBGVOffsetRegs"))) =
{
    &REG_BG0VOFS,
    &REG_BG1VOFS,
    &REG_BG2VOFS,
    &REG_BG3VOFS,
};

const u16 sBgDisplayControlBits[] __attribute__((section(".rodata.sBgDisplayControlBits"))) = { 0x100, 0x200, 0x400, 0x800 };
const u16 sBgBlendControlBits[] __attribute__((section(".rodata.sBgBlendControlBits"))) = { 0x100, 0x200, 0x400, 0x800 };
const u16 sBldCntFirstTarget[] __attribute__((section(".rodata.sBldCntFirstTarget"))) = { 1, 2, 4, 8 };

static const struct TextPrinterWindow sInitialPrinterWindow
    __attribute__((section(".rodata.sInitialPrinterWindow"))) = {0};

#include "data/text/type1_map.h"
#include "data/text/type3_map.h"

const u8 sBlankTile[8] __attribute__((section(".rodata.sBlankTile"), aligned(1))) = { 0, 0, 0, 0, 0, 0, 0, 0, };
const u16 gFontDefaultPalette[] __attribute__((section(".rodata.gFontDefaultPalette"), aligned(1))) = INCBIN_U16("graphics/fonts/default.gbapal");

extern const u8 sLatinTextPrefix[];
const u8 sFont0JapaneseGlyphs[] __attribute__((section(".rodata.sFont0JapaneseGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font0.1bpp");
const u8 sFont1JapaneseGlyphs[] __attribute__((section(".rodata.sFont1JapaneseGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font1.1bpp");
const u8 sShadowFontGlyphs[] __attribute__((section(".rodata.sShadowFontGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font4.4bpp");
const u32 sFont3Glyphs[] __attribute__((section(".rodata.sFont3Glyphs"), aligned(1))) = INCBIN_U32("graphics/fonts/font3.4bpp");
const u8 sBrailleGlyphs[] __attribute__((section(".rodata.sBrailleGlyphs"), aligned(1))) = INCBIN_U8("graphics/fonts/font6_braille.1bpp");
const u32 sDownArrowTiles[] __attribute__((section(".rodata.sDownArrowTiles"), aligned(1))) = INCBIN_U32("graphics/fonts/down_arrow.4bpp");

typedef void (*TextGlyphPrintFunc)(struct TextPrinterWindow *, int);

void Text_PrintVariableGlyph(struct TextPrinterWindow *win, int glyphId);
void Text_PrintFixedGlyph(struct TextPrinterWindow *win, int glyphId);
void Text_DrawGlyphToBuffer(struct TextPrinterWindow *win, int glyphId);
void Text_PrintFixedScreenGlyph(struct TextPrinterWindow *win, int glyphId);
static void Text_Write8x16Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_Write8x8Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteRaw8x8Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteBrailleTilemap(struct TextPrinterWindow *win, int glyphId);

static TextGlyphPrintFunc const sGlyphPrintFuncs[] =
{
    Text_PrintVariableGlyph,
    Text_PrintFixedGlyph,
    Text_DrawGlyphToBuffer,
    Text_PrintFixedScreenGlyph,
};

static void (*const sFixedGlyphWriteFuncs[])(struct TextPrinterWindow *, int) =
{
    Text_Write8x16Tilemap,
    Text_Write8x8Tilemap,
    Text_WriteRaw8x8Tilemap,
    Text_Write8x16Tilemap,
    Text_Write8x8Tilemap,
    Text_WriteRaw8x8Tilemap,
    Text_WriteBrailleTilemap,
};

static const u8 sTextSpeedDelays[] __attribute__((section(".rodata.sTextSpeedDelays"), aligned(1))) = { 8, 4, 1 };

u8 Text_PutMessage(struct TextPrinterWindow *win);
void Text_DrawGlyphTile(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor);

static void Text_FillFixedScreenGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor);
static void Text_DrawFixedScreenGlyph(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteFixedScreenTilemap(struct TextPrinterWindow *win);
static u32 Text_GetFixedScreenTileAddress(struct TextPrinterWindow *win);
static u32 Text_GetFixedScreenTileOffset(struct TextPrinterWindow *win, u8 tileX, u8 tileY);
static void Text_DrawVariableGlyph(struct TextPrinterWindow *win, int glyphId);
static void Text_Write8x16Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_Write8x8Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteRaw8x8Tilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteBrailleTilemap(struct TextPrinterWindow *win, int glyphId);
static void Text_WriteTilemap(struct TextPrinterWindow *win, u16 upperTileNum, u16 lowerTileNum);
static u32 Text_GetTilemapAddress(struct TextPrinterWindow *win);
u16 Text_GetPrinterPaletteBits(struct TextPrinterWindow *win);
static void Text_GetGlyphData(u8 fontId, u16 glyphId, u32 *upperTilePtr, u32 *lowerTilePtr);
static void Text_ApplyColors1bpp(u32 src, u32 dest, u8 fgColor, u8 bgColor);
static void Text_ApplyColors4bpp(u32 glyphSrc, u32 dest, u8 fgColor, u8 shadowColor, u8 bgColor);
static void Text_NewLineVariable(struct TextPrinterWindow *win);
static void Text_NewLineFixed(struct TextPrinterWindow *win);
static void Text_NewLineFixedScreen(struct TextPrinterWindow *win);
static void Text_ScrollFixedLines(struct TextPrinterWindow *win, u16 lineLength);
static void Text_ScrollFixedScreenLines(struct TextPrinterWindow *win, u8 lineLength);
static void Text_ClearMessageLines(struct TextPrinterWindow *win, u8 lineLength);
static void Text_ClearMessageFixedScreen(struct TextPrinterWindow *win, u8 lineLength);
static void Text_SetFixedScreenRect(struct TextPrinterWindow *win, u8 left, u8 top, u8 right, u8 bottom);
static void Text_DrawWaitCursor(struct TextPrinterWindow *win);
static void Text_EraseWaitCursor(struct TextPrinterWindow *win);
static void Text_UpdateWaitCursor(struct TextPrinterWindow *win);
u16 Text_GetTilemapEntry(struct TextPrinterWindow *win, u8 x, u8 y);
void Text_DrawBoxOutlineRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_DrawBoxOutline(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillRectRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillRect(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
static u16 GetPrinterBlankTileNum(struct TextPrinterWindow *win);

#define Text_SpreadTile(source, dest, foreground, background) \
    Text_ApplyColors1bpp((u32)(source), (u32)(dest), (foreground), (background))
#define Text_SpreadShadowTile(source, dest, foreground, shadow, background) \
    Text_ApplyColors4bpp((u32)(source), (u32)(dest), (foreground), (shadow), (background))

#define IWRAM_TEXT_STATE __attribute__((section("iwram_text_state")))

static const struct TextWindowConfig *sCurrentWindowConfig IWRAM_TEXT_STATE = NULL;
u8 sWaitType IWRAM_TEXT_STATE = 0;
u8 sTextLineWidth IWRAM_TEXT_STATE = 0;
static const struct TextWindowConfig *sSplitWindowConfig IWRAM_TEXT_STATE = NULL;
static u16 sSplitFontStartOffset IWRAM_TEXT_STATE = 0;
static u16 sSplitFontGlyphIndex IWRAM_TEXT_STATE = 0;
static struct TextPrinterWindow sBoldTextWindow __attribute__((section("ewram_bold_text_window"))) = {0};

static u8 Text_PrintNextCharacter(struct TextPrinterWindow *win);

static void Text_InitBackground(const struct TextWindowConfig *windowConfig);
static void Text_LoadContextPalette(const struct TextWindowConfig *windowConfig);
static void Text_ConfigureBackgroundRegisters(const struct TextWindowConfig *windowConfig);

const struct TextWindowConfig *Text_GetWindowConfig(int templateId);

void Text_InitScreen(int templateId)
{
    const struct TextWindowConfig **contextSlot = &sCurrentWindowConfig;

    *contextSlot = Text_GetWindowConfig(templateId);
    Text_ConfigureBackgroundRegisters(sCurrentWindowConfig);
    Text_InitBackground(sCurrentWindowConfig);
    Text_LoadContextPalette(sCurrentWindowConfig);
}

void Text_InitBg(int templateId)
{
    Text_InitBackground(Text_GetWindowConfig(templateId));
}

void Text_InitPalette(int templateId)
{
    Text_LoadContextPalette(Text_GetWindowConfig(templateId));
}

void Text_InitRegisters(int templateId)
{
    Text_ConfigureBackgroundRegisters(Text_GetWindowConfig(templateId));
}

static void Text_InitBackground(const struct TextWindowConfig *windowConfig)
{
    CpuFastFill(0, (void *)windowConfig->tileDataAddress, 32);
    CpuFastFill(0, (void *)windowConfig->tilemapAddress, 0x800);
}

static void Text_LoadContextPalette(const struct TextWindowConfig *windowConfig)
{
    LoadPalette(gFontDefaultPalette, 16 * windowConfig->paletteNum, 32);
}

static void Text_ConfigureBackgroundRegisters(const struct TextWindowConfig *windowConfig)
{
    *gBGHOffsetRegs[windowConfig->bgNum] = 0;
    *gBGVOffsetRegs[windowConfig->bgNum] = 0;
    *gBGControlRegs[windowConfig->bgNum] = windowConfig->priority | (windowConfig->screenBaseBlock << 8) | (windowConfig->charBaseBlock << 2);
}

static u16 Text_Load8x16Font(const struct TextWindowConfig *windowConfig, u16 startOffset);
static u16 Text_Load8x8Font(const struct TextWindowConfig *windowConfig, u16 startOffset);
static u16 Text_LoadShadowFont(const struct TextWindowConfig *windowConfig, u16 startOffset);
static u16 Text_LoadBrailleFont(const struct TextWindowConfig *windowConfig, u16 startOffset);
static u16 Text_InitFixedScreenFont(struct TextPrinterWindow *win, u16 startOffset);

u16 Text_InitFont(struct TextPrinterWindow *win, u16 startOffset)
{
    win->tileDataStartOffset = startOffset;

    switch (win->windowConfig->textMode)
    {
    case 2:
    case 0:
        return 0;
    case 3:
        return Text_InitFixedScreenFont(win, startOffset);
    case 1:
        break;
    }

    switch (win->windowConfig->fontId)
    {
    case 0:
    case 3:
        return Text_Load8x16Font(win->windowConfig, startOffset);
    case 1:
    case 2:
        return Text_Load8x8Font(win->windowConfig, startOffset);
    case 4:
    case 5:
        return Text_LoadShadowFont(win->windowConfig, startOffset);
    case 6:
        return Text_LoadBrailleFont(win->windowConfig, startOffset);
    }

    return 0;
}

static void Text_LoadSplitFontGlyph(const struct TextWindowConfig *windowConfig, u16 startOffset, u8 glyph);

int Text_BeginSplitFontLoad(struct TextPrinterWindow *win, u16 startOffset)
{
    sSplitFontGlyphIndex = 0;
    sSplitWindowConfig = win->windowConfig;
    sSplitFontStartOffset = startOffset;
    win->tileDataStartOffset = startOffset;

    switch (win->windowConfig->textMode)
    {
    case 1:
        break;
    case 2:
    case 0:
        return 0;
    case 3:
        return Text_InitFixedScreenFont(win, startOffset);
    }

    switch (win->windowConfig->fontId)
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

int Text_RunSplitFontLoad(void)
{
    int glyph;

    switch (sSplitWindowConfig->textMode)
    {
    case 0:
    case 2:
    case 3:
        return TRUE;
    }

    for (glyph = sSplitFontGlyphIndex; glyph < sSplitFontGlyphIndex + 16; glyph++)
        Text_LoadSplitFontGlyph(sSplitWindowConfig, sSplitFontStartOffset, glyph);

    sSplitFontGlyphIndex += 16;
    if (sSplitFontGlyphIndex == 256)
        return TRUE;
    return FALSE;
}

static void Text_LoadSplitFontGlyph(const struct TextWindowConfig *windowConfig, u16 startOffset, u8 glyph)
{
    u32 dest;

    switch (windowConfig->fontId)
    {
    case 0:
    case 3:
        dest = windowConfig->tileDataAddress + startOffset * 32 + glyph * 64;
        Text_DrawGlyphTile(glyph, (u32)dest, windowConfig->fontId, windowConfig->foregroundColor, windowConfig->backgroundColor, windowConfig->shadowColor);
        break;
    case 1:
    case 2:
        dest = windowConfig->tileDataAddress + (glyph + startOffset) * 32;
        Text_SpreadTile(&sFont1JapaneseGlyphs[glyph * 8], (void *)dest, windowConfig->foregroundColor, windowConfig->backgroundColor);
        break;
    case 4:
    case 5:
        dest = windowConfig->tileDataAddress + (glyph + startOffset) * 32;
        Text_SpreadShadowTile(&sShadowFontGlyphs[glyph * 32], (void *)dest, windowConfig->foregroundColor, windowConfig->shadowColor, windowConfig->backgroundColor);
        break;
    }
}

static u16 Text_Load8x16Font(const struct TextWindowConfig *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + startOffset * 32 + glyph * 64);
        Text_DrawGlyphTile(glyph, (u32)dest, windowConfig->fontId, windowConfig->foregroundColor, windowConfig->backgroundColor, windowConfig->shadowColor);
    }
    return glyph * 2;
}

static u16 Text_Load8x8Font(const struct TextWindowConfig *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + (glyph + startOffset) * 32);
        Text_SpreadTile(&sFont1JapaneseGlyphs[glyph * 8], dest, windowConfig->foregroundColor, windowConfig->backgroundColor);
    }
    return glyph;
}

static u16 Text_LoadShadowFont(const struct TextWindowConfig *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + (glyph + startOffset) * 32);
        Text_SpreadShadowTile(&sShadowFontGlyphs[glyph * 32], dest, windowConfig->foregroundColor, windowConfig->shadowColor, windowConfig->backgroundColor);
    }
    return glyph;
}

static u16 Text_LoadBrailleFont(const struct TextWindowConfig *windowConfig, u16 startOffset)
{
    int glyph;

    for (glyph = 0; glyph < 256; glyph++)
    {
        void *dest = (void *)(windowConfig->tileDataAddress + (glyph + startOffset) * 32);
        Text_SpreadTile(&sBrailleGlyphs[glyph * 8], dest, windowConfig->foregroundColor, windowConfig->backgroundColor);
    }
    return glyph;
}

static u16 Text_InitFixedScreenFont(struct TextPrinterWindow *win, u16 startOffset)
{
    win->tileDataStartOffset = startOffset;
    CpuFastFill(0, (void *)(win->windowConfig->tileDataAddress + win->tileDataStartOffset * 32), 32);
    Text_SpreadTile(sBlankTile, (void *)(win->windowConfig->tileDataAddress + (win->tileDataStartOffset + 1) * 32), win->windowConfig->foregroundColor, win->windowConfig->backgroundColor);
    return win->tileDataStartOffset + 2 + 30 * 20;
}

void EmptyFunc(void)
{
}

void Text_InitMessageControl(struct TextPrinterWindow *win, int templateId)
{
    *win = sInitialPrinterWindow;
    win->windowConfig = Text_GetWindowConfig(templateId);
    win->textMode = win->windowConfig->textMode;
    win->fontId = win->windowConfig->fontId;
    win->foregroundColor = win->windowConfig->foregroundColor;
    win->backgroundColor = win->windowConfig->backgroundColor;
    win->shadowColor = win->windowConfig->shadowColor;
    win->paletteNum = win->windowConfig->paletteNum;
}

static void Text_SetupMessage(struct TextPrinterWindow *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    win->state = 1;
    win->downArrowCounter = 0;
    win->flags = 0;
    win->textMode = win->windowConfig->textMode;
    win->fontId = win->windowConfig->fontId;
    win->foregroundColor = win->windowConfig->foregroundColor;
    win->backgroundColor = win->windowConfig->backgroundColor;
    win->shadowColor = win->windowConfig->shadowColor;
    win->paletteNum = win->windowConfig->paletteNum;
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

void RenderTextHandleBold(u8 *tileData, const u8 *text)
{
    sBoldTextWindow.windowConfig = Text_GetWindowConfig(5);
    Text_SetupMessage(&sBoldTextWindow, text, 0, 0, 0);
    sBoldTextWindow.textMode = 2;
    sBoldTextWindow.tileData = tileData;
    Text_PutMessage(&sBoldTextWindow);
}

void Text_SetMessage(struct TextPrinterWindow *win, const u8 *text, u16 startOffset, u8 left, u8 top)
{
    Text_SetupMessage(win, text, startOffset, left, top);
}

#define TEXT_READ_BYTE(win) ((win)->text[(win)->textIndex++])
#define TEXT_SKIP_CODE(win) ((win)->textIndex++)

#define TEXT_BATTLE_WAIT 60

u8 PlayerCannotInterruptDelay(struct TextPrinterWindow *win);
u8 Text_GetSpeedDelay(struct TextPrinterWindow *win);
u8 Text_WaitForButton(struct TextPrinterWindow *win);
void Text_ClearMessage(struct TextPrinterWindow *win);
void Text_NewLine(struct TextPrinterWindow *win);
void Text_InitButtonWait(struct TextPrinterWindow *win);
static u8 PrintPlaceholderText(struct TextPrinterWindow *win, const u8 *text);
static u8 Text_RunMessagePrinter(struct TextPrinterWindow *win);
static u8 Text_ProcessControlCode(struct TextPrinterWindow *win);

void Text_StartMessage(struct TextPrinterWindow *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top)
{
    gMain.watchedKeysMask = A_BUTTON | B_BUTTON;
    gMain.watchedKeysPressed = 0;
    sWaitType = WAIT_TYPE_NORMAL;
    sTextLineWidth = 22;

    Text_SetupMessage(win, text, tileDataStartOffset, left, top);

    if (win->textMode == 0)
    {
        Text_SpreadTile(
            sBlankTile,
            (u32 *)(win->windowConfig->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * 32),
            win->backgroundColor,
            win->backgroundColor);
        Text_SpreadTile(
            &sFont1JapaneseGlyphs[8 * 110],
            (u32 *)(win->windowConfig->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * 32 + 32),
            win->foregroundColor,
            win->backgroundColor);
        win->tileDataOffset = 4;
    }
}

static u8 PrintPlaceholderText(struct TextPrinterWindow *win, const u8 *text)
{
    u8 retVal;
    const u8 *savedText = win->text;
    u16 savedTextIndex = win->textIndex;

    win->text = text;
    win->textIndex = 0;
    win->state = WIN_STATE_NORMAL;

    retVal = Text_PutMessage(win);

    win->text = savedText;
    win->textIndex = savedTextIndex;
    win->state = WIN_STATE_NORMAL;
    return retVal;
}

u8 Text_PutMessage(struct TextPrinterWindow *win)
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

        Text_PrintNextCharacter(win);
    }
    return 1;
}

void Text_ContinueMessage(struct TextPrinterWindow *win, const u8 *text)
{
    win->state = WIN_STATE_NORMAL;
    win->text = text;
    win->textIndex = 0;
    win->downArrowCounter = 0;
    win->flags = 0;
    win->delayCounter = 0;
}

u8 Text_PrintOneCharacter(struct TextPrinterWindow *win)
{
    while (win->state != WIN_STATE_END)
    {
        if (win->state == WIN_STATE_NEWLINE)
        {
            win->cursorX = 0;
            win->cursorY += 2;
            win->state = WIN_STATE_NORMAL;
        }
        if (Text_PrintNextCharacter(win) == TEXT_PRINT_PUT)
            return 0;
    }
    return 1;
}

static u8 Text_RunMessagePrinter(struct TextPrinterWindow *win)
{
    switch (win->state)
    {
    case WIN_STATE_END:
        return 1;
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
        return 0;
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
            return 0;
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_WAIT_CLEAR:
        if (Text_WaitForButton(win))
        {
            Text_ClearMessage(win);
            win->state = WIN_STATE_NORMAL;
        }
        return 0;
    case WIN_STATE_WAIT_SCROLL:
        if (Text_WaitForButton(win))
        {
            Text_NewLine(win);
            win->state = WIN_STATE_NORMAL;
        }
        return 0;
    case WIN_STATE_PAUSE:
        if (win->delayCounter != 0)
            win->delayCounter--;
        if (win->delayCounter != 0)
            return 0;
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_PLACEHOLDER:
        TEXT_SKIP_CODE(win);
        win->state = WIN_STATE_NORMAL;
        break;
    case WIN_STATE_NEWLINE:
        Text_NewLine(win);
        win->state = WIN_STATE_NORMAL;
        return 0;
    case WIN_STATE_BEGIN:
        Text_ClearMessage(win);
    case WIN_STATE_NORMAL:
        break;
    case WIN_STATE_WAIT_SOUND:
        if (IsSEPlaying())
            return 0;
        win->state = WIN_STATE_NORMAL;
        break;
    default:
        win->state = WIN_STATE_END;
        return 1;
    }

    Text_PrintNextCharacter(win);

    switch (win->state)
    {
    case WIN_STATE_NEWLINE:
    case WIN_STATE_WAIT_SOUND:
    case WIN_STATE_PAUSE:
        return 0;
    case WIN_STATE_WAIT_BUTTON:
    case WIN_STATE_WAIT_CLEAR:
    case WIN_STATE_WAIT_SCROLL:
        if (PlayerCannotInterruptDelay(win) == TRUE)
            win->delayCounter = TEXT_BATTLE_WAIT;
        return 0;
    case WIN_STATE_END:
        return 1;
    }

    win->state = WIN_STATE_CHAR_DELAY;
    win->delayCounter = Text_GetSpeedDelay(win);
    return 0;
}

u8 Text_UpdateMessage(void *window)
{
    struct TextPrinterWindow *win = window;
    sWaitType = WAIT_TYPE_NORMAL;
    return Text_RunMessagePrinter(win);
}

u8 Text_UpdateMessageInBattle(struct TextPrinterWindow *win)
{
    u8 retVal;

    sWaitType = WAIT_TYPE_BATTLE;
    sTextLineWidth = 26;
    retVal = Text_RunMessagePrinter(win);
    sTextLineWidth = 22;
    sWaitType = WAIT_TYPE_NORMAL;
    return retVal;
}

u8 Text_UpdateMessageNoSkip(struct TextPrinterWindow *win)
{
    u8 retVal;

    sWaitType = WAIT_TYPE_AUTOSCROLL;
    retVal = Text_RunMessagePrinter(win);
    sWaitType = WAIT_TYPE_NORMAL;
    return retVal;
}

u8 Text_UpdateMessageInContest(void *window)
{
    struct TextPrinterWindow *win = window;
    u8 retVal;

    sWaitType = WAIT_TYPE_CONTEST;
    sTextLineWidth = 16;
    retVal = Text_RunMessagePrinter(win);
    sTextLineWidth = 22;
    return retVal;
}

u8 Text_PrintMessage(void *window, const u8 *text, u16 startOffset, u8 left, u8 top)
{
    struct TextPrinterWindow *win = window;
    Text_SetMessage(win, text, startOffset, left, top);
    return Text_PutMessage(win);
}

u8 Text_PrintCharacter(struct TextPrinterWindow *win, u8 c, u16 startOffset, u8 left, u8 top)
{
    u8 text[2];

    text[0] = c;
    text[1] = EOS;
    Text_SetupMessage(win, text, startOffset, left, top);
    return Text_PrintNextCharacter(win);
}

static u8 Text_ProcessControlCode(struct TextPrinterWindow *win)
{
    u16 musicId = 0;

    switch (TEXT_READ_BYTE(win))
    {
    case EXT_CTRL_CODE_COLOR:
        win->foregroundColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_HIGHLIGHT:
        win->backgroundColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_SHADOW:
        win->shadowColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW:
        win->foregroundColor = TEXT_READ_BYTE(win);
        win->backgroundColor = TEXT_READ_BYTE(win);
        win->shadowColor = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_PALETTE:
        win->paletteNum = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_SIZE:
        win->fontId = TEXT_READ_BYTE(win);
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_RESET_SIZE:
        win->fontId = win->windowConfig->fontId;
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
        sGlyphPrintFuncs[win->textMode](win, TEXT_READ_BYTE(win));
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_SHIFT_TEXT:
        win->cursorX += TEXT_READ_BYTE(win);
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_SHIFT_DOWN:
        win->cursorY += TEXT_READ_BYTE(win);
        return TEXT_PRINT_PUT;
    case EXT_CTRL_CODE_FILL_WINDOW:
        Text_ClearMessage(win);
        return TEXT_PRINT_CONTROL;
    default:
        return TEXT_PRINT_CONTROL;
    }
}

static u8 Text_PrintNextCharacter(struct TextPrinterWindow *win)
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
        Text_InitButtonWait(win);
        win->state = WIN_STATE_WAIT_CLEAR;
        return TEXT_PRINT_CONTROL;
    case CHAR_PROMPT_SCROLL:
        Text_InitButtonWait(win);
        win->state = WIN_STATE_WAIT_SCROLL;
        return TEXT_PRINT_CONTROL;
    case EXT_CTRL_CODE_BEGIN:
        return Text_ProcessControlCode(win);
    default:
        sGlyphPrintFuncs[win->textMode](win, c);
        return TEXT_PRINT_PUT;
    }
}

static u8 sColorConversionBuffer[32];

#define TEXT_TILEMAP_ROW_SIZE 32
#define TEXT_DISPLAY_ROW_SIZE 30
#define TEXT_FIXED_SCREEN_FONT_OFFSET 2
#define TEXT_FIXED_SCREEN_CODE(win, x, y) \
    ((win)->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + (win)->tilemapLeft + (win)->cursorX + (x) \
     + ((win)->tilemapTop + (win)->cursorY + (y)) * TEXT_DISPLAY_ROW_SIZE)
#define TEXT_WAIT_CURSOR_SIZE (TILE_SIZE_4BPP * 2)
#define TEXT_CURSOR_FRAME_DELAY 6
#define TEXT_WAIT_CURSOR_PATTERN_COUNT 4

void Text_DrawGlyphToBuffer(struct TextPrinterWindow *win, int glyphId)
{
    Text_DrawGlyphTile(glyphId, (u32)win->tileData, win->fontId, win->foregroundColor, win->backgroundColor, win->shadowColor);
    win->tileData = (u8 *)win->tileData + TILE_SIZE_4BPP * 2;
}

static void Text_FillFixedScreenGlyph(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor)
{
    u32 upperTile;
    u32 lowerTile;

    Text_GetGlyphData(fontId, glyphId, &upperTile, &lowerTile);

    switch (fontId)
    {
    case 0:
    case 1:
    case 2:
    case 6:
        Text_ApplyColors1bpp(upperTile, dest, fgColor, bgColor);
        Text_ApplyColors1bpp(lowerTile, dest + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, fgColor, bgColor);
        break;
    case 3:
    case 4:
    case 5:
        Text_ApplyColors4bpp(upperTile, dest, fgColor, shadowColor, bgColor);
        Text_ApplyColors4bpp(lowerTile, dest + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, fgColor, shadowColor, bgColor);
        break;
    }
}

static void Text_DrawFixedScreenGlyph(struct TextPrinterWindow *win, int glyphId)
{
    vu32 tileDataAddress;

    tileDataAddress = Text_GetFixedScreenTileAddress(win);
    Text_FillFixedScreenGlyph(glyphId, tileDataAddress, win->fontId, win->foregroundColor, win->backgroundColor, win->shadowColor);
    Text_WriteFixedScreenTilemap(win);
}

void Text_PrintFixedScreenGlyph(struct TextPrinterWindow *win, int glyphId)
{
    Text_DrawFixedScreenGlyph(win, glyphId);
    win->cursorX++;
}

static void Text_WriteFixedScreenTilemap(struct TextPrinterWindow *win)
{
    u16 upperTile;
    u16 lowerTile;

    upperTile = TEXT_FIXED_SCREEN_CODE(win, 0, 0);
    lowerTile = TEXT_FIXED_SCREEN_CODE(win, 0, 1);
    Text_WriteTilemap(win, upperTile, lowerTile);
}

static u32 Text_GetFixedScreenTileAddress(struct TextPrinterWindow *win)
{
    u16 tileX;
    u16 tileY;

    tileX = win->tilemapLeft + win->cursorX;
    tileY = win->tilemapTop + win->cursorY;
    return Text_GetFixedScreenTileOffset(win, tileX, tileY);
}

static u32 Text_GetFixedScreenTileOffset(struct TextPrinterWindow *win, u8 tileX, u8 tileY)
{
    return win->windowConfig->tileDataAddress
         + TILE_SIZE_4BPP
         * (win->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + tileX + tileY * TEXT_DISPLAY_ROW_SIZE);
}

static void Text_DrawVariableGlyph(struct TextPrinterWindow *win, int glyphId)
{
    u32 tileDataAddress;
    u16 tile;

    tileDataAddress = win->windowConfig->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * TILE_SIZE_4BPP;
    Text_DrawGlyphTile(glyphId, tileDataAddress, win->fontId, win->foregroundColor, win->backgroundColor, win->shadowColor);
    tile = win->tileDataStartOffset + win->tileDataOffset;
    Text_WriteTilemap(win, tile, tile + 1);
}

void Text_PrintVariableGlyph(struct TextPrinterWindow *win, int glyphId)
{
    Text_DrawVariableGlyph(win, glyphId);
    win->tileDataOffset += 2;
    win->cursorX++;
}

static void Text_Write8x16Tilemap(struct TextPrinterWindow *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + glyphId * 2;
    lowerTileNum = upperTileNum + 1;
    Text_WriteTilemap(win, upperTileNum, lowerTileNum);
}

static void Text_Write8x8Tilemap(struct TextPrinterWindow *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + sFont1Map[glyphId].upperTile;
    lowerTileNum = win->tileDataStartOffset + sFont1Map[glyphId].lowerTile;
    Text_WriteTilemap(win, upperTileNum, lowerTileNum);
}

static void Text_WriteRaw8x8Tilemap(struct TextPrinterWindow *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + 212;
    lowerTileNum = win->tileDataStartOffset + glyphId;
    Text_WriteTilemap(win, upperTileNum, lowerTileNum);
}

static void Text_WriteBrailleTilemap(struct TextPrinterWindow *win, int glyphId)
{
    u16 upperTileNum;
    u16 lowerTileNum;

    upperTileNum = win->tileDataStartOffset + sBrailleMap[glyphId].upperTile;
    lowerTileNum = win->tileDataStartOffset + sBrailleMap[glyphId].lowerTile;
    Text_WriteTilemap(win, upperTileNum, lowerTileNum);
}

void Text_PrintFixedGlyph(struct TextPrinterWindow *win, int glyphId)
{
    sFixedGlyphWriteFuncs[win->fontId](win, glyphId);
    win->cursorX++;
}

void Text_DrawGlyphTile(int glyphId, u32 dest, u8 fontId, u8 fgColor, u8 bgColor, u8 shadowColor)
{
    u32 upperTile;
    u32 lowerTile;

    Text_GetGlyphData(fontId, glyphId, &upperTile, &lowerTile);

    switch (fontId)
    {
    case 0:
    case 1:
    case 2:
    case 6:
        Text_ApplyColors1bpp(upperTile, dest, fgColor, bgColor);
        Text_ApplyColors1bpp(lowerTile, dest + TILE_SIZE_4BPP, fgColor, bgColor);
        break;
    case 3:
    case 4:
    case 5:
        Text_ApplyColors4bpp(upperTile, dest, fgColor, shadowColor, bgColor);
        Text_ApplyColors4bpp(lowerTile, dest + TILE_SIZE_4BPP, fgColor, shadowColor, bgColor);
        break;
    }
}

static void Text_WriteTilemap(struct TextPrinterWindow *win, u16 upperTileNum, u16 lowerTileNum)
{
    u32 tilemapAddr;

    tilemapAddr = Text_GetTilemapAddress(win);
    *(u16 *)tilemapAddr = (win->paletteNum << 12) | upperTileNum;
    *(u16 *)(tilemapAddr + TILE_SIZE_4BPP * 2) = (win->paletteNum << 12) | lowerTileNum;
}

static u32 Text_GetTilemapAddress(struct TextPrinterWindow *win)
{
    u8 x;
    u8 y;

    x = win->tilemapLeft + win->cursorX;
    y = win->tilemapTop + win->cursorY;
    return win->windowConfig->tilemapAddress + 2 * (TEXT_TILEMAP_ROW_SIZE * y + x);
}

u16 Text_GetPrinterPaletteBits(struct TextPrinterWindow *win)
{
    return win->paletteNum << 12;
}

static void Text_GetGlyphData(u8 fontId, u16 glyphId, u32 *upperTilePtr, u32 *lowerTilePtr)
{
    switch (fontId)
    {
    case 0:
        *upperTilePtr = (u32)sFont0JapaneseGlyphs + glyphId * 16;
        *lowerTilePtr = *upperTilePtr + 8;
        break;
    case 1:
        *upperTilePtr = (u32)sFont1JapaneseGlyphs + sFont1Map[glyphId].upperTile * 8;
        *lowerTilePtr = (u32)sFont1JapaneseGlyphs + sFont1Map[glyphId].lowerTile * 8;
        break;
    case 2:
        *upperTilePtr = (u32)sFont1JapaneseGlyphs + 212 * 8;
        *lowerTilePtr = (u32)sFont1JapaneseGlyphs + glyphId * 8;
        break;
    case 3:
        *upperTilePtr = (u32)sFont3Glyphs + ((glyphId & 0xFFF0) * 64 + (glyphId & 0xF) * 32);
        *lowerTilePtr = *upperTilePtr + 512;
        break;
    case 4:
        *upperTilePtr = (u32)sShadowFontGlyphs + sFont1Map[glyphId].upperTile * 32;
        *lowerTilePtr = (u32)sShadowFontGlyphs + sFont1Map[glyphId].lowerTile * 32;
        break;
    case 5:
        *upperTilePtr = (u32)sShadowFontGlyphs + 212 * 32;
        *lowerTilePtr = (u32)sShadowFontGlyphs + glyphId * 32;
        break;
    case 6:
        *upperTilePtr = (u32)sBrailleGlyphs + sBrailleMap[glyphId].upperTile * 8;
        *lowerTilePtr = (u32)sBrailleGlyphs + sBrailleMap[glyphId].lowerTile * 8;
        break;
    }
}

static void Text_ApplyColors1bpp(u32 src, u32 dest, u8 fgColor, u8 bgColor)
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

static void Text_ApplyColors4bpp(u32 glyphSrc, u32 dest, u8 fgColor, u8 shadowColor, u8 bgColor)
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

u8 Text_GetSpeedDelay(struct TextPrinterWindow *win)
{
    if (PlayerCannotInterruptDelay(win))
        return 4;
    return sTextSpeedDelays[gSaveBlock2.optionsTextSpeed];
}

u8 PlayerCannotInterruptDelay(struct TextPrinterWindow *win)
{
    if (sWaitType == WAIT_TYPE_AUTOSCROLL)
        return TRUE;
    if (sWaitType == WAIT_TYPE_NORMAL)
        return FALSE;
    if (sWaitType == WAIT_TYPE_CONTEST)
    {
        if (gIsLinkContest)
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

void Text_NewLine(struct TextPrinterWindow *win)
{
    switch (win->textMode)
    {
    case 0:
        Text_NewLineVariable(win);
        break;
    case 1:
        Text_NewLineFixed(win);
        break;
    case 2:
        break;
    case 3:
        Text_NewLineFixedScreen(win);
        break;
    }
}

static void Text_NewLineVariable(struct TextPrinterWindow *win)
{
    if (win->cursorY == 0)
    {
        win->tileDataOffset = 4 + sTextLineWidth * 2;
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        if (win->flags & 2)
            win->tileDataOffset = 4 + sTextLineWidth * 2;
        else
            win->tileDataOffset = 4;

        win->flags ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedLines(win, sTextLineWidth);
    }
}

static void Text_NewLineFixed(struct TextPrinterWindow *win)
{
    if (win->cursorY == 0)
    {
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        win->flags ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedLines(win, sTextLineWidth);
    }
}

static void Text_NewLineFixedScreen(struct TextPrinterWindow *win)
{
    if (win->cursorY == 0)
    {
        win->cursorX = 0;
        win->cursorY += 2;
    }
    else
    {
        win->flags ^= 2;
        win->cursorX = 0;
        Text_ScrollFixedScreenLines(win, sTextLineWidth);
    }
}

static void Text_ScrollFixedLines(struct TextPrinterWindow *win, u16 lineLength)
{
    int column;
    u16 *buffer;
    u16 fill;

    fill = Text_GetPrinterPaletteBits(win) | GetPrinterBlankTileNum(win);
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

static void Text_ScrollFixedScreenLines(struct TextPrinterWindow *win, u8 lineLength)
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

void Text_ClearMessage(struct TextPrinterWindow *win)
{
    switch (win->textMode)
    {
    case 0:
        Text_ClearMessageLines(win, sTextLineWidth);
        win->tileDataOffset = 4;
        break;
    case 1:
        Text_ClearMessageLines(win, sTextLineWidth);
        break;
    case 3:
        Text_ClearMessageFixedScreen(win, sTextLineWidth);
        break;
    case 2:
        break;
    }
}

static void Text_ClearMessageLines(struct TextPrinterWindow *win, u8 lineLength)
{
    u16 *buffer;
    u16 fill;
    u8 x;
    u8 y;

    win->cursorX = 0;
    win->cursorY = 0;
    win->flags = 0;

    buffer = (u16 *)Text_GetTilemapAddress(win);
    fill = Text_GetPrinterPaletteBits(win) | GetPrinterBlankTileNum(win);

    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < lineLength; x++)
            buffer[TEXT_TILEMAP_ROW_SIZE * y + x] = fill;
    }
}

static void Text_ClearMessageFixedScreen(struct TextPrinterWindow *win, u8 lineLength)
{
    u32 tileDataAddress;

    win->cursorX = 0;
    win->cursorY = 0;
    win->flags = 0;

    Text_DrawFixedScreenGlyph(win, 0);
    tileDataAddress = Text_GetFixedScreenTileAddress(win);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP), (lineLength - 1) * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 1), lineLength * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 2), lineLength * TILE_SIZE_4BPP);
    CpuCopy32((void *)tileDataAddress, (void *)(tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE * 3), lineLength * TILE_SIZE_4BPP);

    Text_SetFixedScreenRect(win, win->tilemapLeft, win->tilemapTop, win->tilemapLeft + lineLength, win->tilemapTop + 4);
}

static void Text_SetFixedScreenRect(struct TextPrinterWindow *win, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 paletteBits;
    u16 firstTile;
    u16 *tilemap;

    paletteBits = Text_GetPrinterPaletteBits(win);
    tilemap = (u16 *)(win->windowConfig->tilemapAddress + 2 * (top * TEXT_TILEMAP_ROW_SIZE + left));
    firstTile = win->tileDataStartOffset + TEXT_FIXED_SCREEN_FONT_OFFSET + left + top * TEXT_DISPLAY_ROW_SIZE;

    for (row = 0; row < bottom - top; row++)
    {
        for (column = 0; column < right - left; column++)
            tilemap[row * TEXT_TILEMAP_ROW_SIZE + column] = (firstTile + column + TEXT_DISPLAY_ROW_SIZE * row) | paletteBits;
    }
}

static void Text_DrawWaitCursor(struct TextPrinterWindow *win)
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
    case 0:
        tileDataAddress = win->windowConfig->tileDataAddress + (win->tileDataStartOffset + win->tileDataOffset) * TILE_SIZE_4BPP;
        Text_ApplyColors4bpp(downArrowTiles, tileDataAddress, win->foregroundColor, win->shadowColor, win->backgroundColor);
        Text_ApplyColors4bpp(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP, win->foregroundColor, win->shadowColor, win->backgroundColor);
        tile = win->tileDataStartOffset + win->tileDataOffset;
        Text_WriteTilemap(win, tile, tile + 1);
        break;
    case 1:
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
        tileDataAddress = win->windowConfig->tileDataAddress + tile * TILE_SIZE_4BPP;
        Text_ApplyColors4bpp(downArrowTiles, tileDataAddress, win->foregroundColor, win->shadowColor, win->backgroundColor);
        Text_ApplyColors4bpp(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP, win->foregroundColor, win->shadowColor, win->backgroundColor);
        Text_WriteTilemap(win, tile, tile + 1);
        break;
    case 2:
        break;
    case 3:
        tileDataAddress = Text_GetFixedScreenTileAddress(win);
        Text_ApplyColors4bpp(downArrowTiles, tileDataAddress, win->foregroundColor, win->shadowColor, win->backgroundColor);
        Text_ApplyColors4bpp(downArrowTiles + TILE_SIZE_4BPP, tileDataAddress + TILE_SIZE_4BPP * TEXT_DISPLAY_ROW_SIZE, win->foregroundColor, win->shadowColor, win->backgroundColor);
        Text_WriteFixedScreenTilemap(win);
        break;
    }
}

static void Text_EraseWaitCursor(struct TextPrinterWindow *win)
{
    if (PlayerCannotInterruptDelay(win) == TRUE)
        return;

    switch (win->textMode)
    {
    case 0:
        Text_DrawVariableGlyph(win, 0);
        break;
    case 1:
        sFixedGlyphWriteFuncs[win->fontId](win, 0);
        break;
    case 2:
        break;
    case 3:
        Text_DrawFixedScreenGlyph(win, 0);
        break;
    }
}

void Text_InitButtonWait(struct TextPrinterWindow *win)
{
    win->downArrowCounter = 0;
    Text_DrawWaitCursor(win);
}

static void Text_FinishButtonWait(struct TextPrinterWindow *win)
{
    win->downArrowCounter = 0;
    Text_EraseWaitCursor(win);
}

static void Text_UpdateWaitCursor(struct TextPrinterWindow *win)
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
        Text_DrawWaitCursor(win);
    }
    win->downArrowCounter = wait | (downArrowPos << 8);
}

u8 Text_WaitForButton(struct TextPrinterWindow *win)
{
    if (PlayerCannotInterruptDelay(win))
    {
        win->delayCounter--;
        if (win->delayCounter == 0)
        {
            Text_FinishButtonWait(win);
            return TRUE;
        }
        Text_UpdateWaitCursor(win);
        return FALSE;
    }
    if (gMain.newKeys & (A_BUTTON | B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Text_FinishButtonWait(win);
        return TRUE;
    }
    Text_UpdateWaitCursor(win);
    return FALSE;
}

u16 Text_GetTilemapEntry(struct TextPrinterWindow *win, u8 x, u8 y)
{
    u16 *tilemap = (u16 *)win->windowConfig->tilemapAddress;
    return tilemap[x + y * TEXT_TILEMAP_ROW_SIZE];
}

void Text_DrawBoxOutlineRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 *tilemap = (u16 *)win->windowConfig->tilemapAddress;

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

void Text_DrawBoxOutline(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom)
{
    tileNum |= win->paletteNum << 12;
    Text_DrawBoxOutlineRaw(win, tileNum, left, top, right, bottom);
}

void Text_FillRectRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    u8 column;
    u8 row;
    u16 *tilemap = (u16 *)win->windowConfig->tilemapAddress;

    for (column = left; column <= right; column++)
    {
        for (row = top; row <= bottom; row++)
            tilemap[column + row * TEXT_TILEMAP_ROW_SIZE] = tilemapEntry;
    }
}

void Text_FillRect(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom)
{
    tileNum |= win->paletteNum << 12;
    Text_FillRectRaw(win, tileNum, left, top, right, bottom);
}

void Text_EraseWindowRectLocalized(struct Window *win, u8 left, u8 top, u8 right, u8 bottom)
{
    Text_FillRect((struct TextPrinterWindow *)win, 0, left, top, right, bottom);
}

void Text_BlankWindowRectLocalized(struct Window *win, u8 left, u8 top, u8 right, u8 bottom)
{
    u16 tileNum = GetPrinterBlankTileNum((struct TextPrinterWindow *)win);

    Text_FillRect((struct TextPrinterWindow *)win, tileNum, left, top, right, bottom);
}

static u16 GetPrinterBlankTileNum(struct TextPrinterWindow *win)
{
    switch (win->textMode)
    {
    case 0:
        return win->tileDataStartOffset;
    case 1:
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
    case 2:
        return 0;
    case 3:
        return win->tileDataStartOffset + 1;
    default:
        return 0;
    }
    return 0;
}

// Window configurations indexed by template ID.

static const struct TextWindowConfig sWindowConfigDefault =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 0,
    .textMode = 0,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigBattle =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 24,
    .priority = 0,
    .paletteNum = 0,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigTileData =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 0,
    .priority = 0,
    .paletteNum = 0,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 3,
    .fontId = 4,
    .textMode = 2,
    .tileDataAddress = 0x06010000,
    .tilemapAddress = 0x00000000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPartyList =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 30,
    .priority = 2,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 0,
    .textMode = 0,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPartyListAlt =
{
    .bgNum = 0,
    .charBaseBlock = 1,
    .screenBaseBlock = 30,
    .priority = 2,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 1,
    .fontId = 4,
    .textMode = 1,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigFieldMessage =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 12,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 3,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigFieldMenu =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 3,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPartyMenu =
{
    .bgNum = 2,
    .charBaseBlock = 2,
    .screenBaseBlock = 15,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPcBoxMenu =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPcBoxStatus =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 31,
    .priority = 1,
    .paletteNum = 1,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 14,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigDialogue =
{
    .bgNum = 3,
    .charBaseBlock = 0,
    .screenBaseBlock = 15,
    .priority = 3,
    .paletteNum = 2,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigDialogueDisabled =
{
    .bgNum = 3,
    .charBaseBlock = 0,
    .screenBaseBlock = 15,
    .priority = 3,
    .paletteNum = 3,
    .foregroundColor = 1,
    .backgroundColor = 3,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigDialogueAlt =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 14,
    .priority = 1,
    .paletteNum = 0,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06007000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPlayerStatus =
{
    .bgNum = 0,
    .charBaseBlock = 3,
    .screenBaseBlock = 23,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600B800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPlayerStatusAlt =
{
    .bgNum = 0,
    .charBaseBlock = 3,
    .screenBaseBlock = 23,
    .priority = 0,
    .paletteNum = 14,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600B800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigBag =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigBagAlt =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 1,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigBerryTag =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 1,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokeblockCase =
{
    .bgNum = 1,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 1,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokeblockCaseAlt =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 28,
    .priority = 0,
    .paletteNum = 13,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokemonStatus =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 30,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokemonStatusAlt =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 30,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 9,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingBg0 =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardHiraganaBg1 =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 16,
    .priority = 1,
    .paletteNum = 1,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardHiraganaBg2 =
{
    .bgNum = 2,
    .charBaseBlock = 0,
    .screenBaseBlock = 16,
    .priority = 2,
    .paletteNum = 1,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardKatakanaBg1 =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 17,
    .priority = 1,
    .paletteNum = 2,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardKatakanaBg2 =
{
    .bgNum = 2,
    .charBaseBlock = 0,
    .screenBaseBlock = 17,
    .priority = 2,
    .paletteNum = 2,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardSymbolsBg1 =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 17,
    .priority = 1,
    .paletteNum = 3,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingScreenKeyboardSymbolsBg2 =
{
    .bgNum = 2,
    .charBaseBlock = 0,
    .screenBaseBlock = 17,
    .priority = 2,
    .paletteNum = 3,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06008800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigNamingBg3 =
{
    .bgNum = 3,
    .charBaseBlock = 0,
    .screenBaseBlock = 18,
    .priority = 3,
    .paletteNum = 0,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x06009000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigBerryBlender =
{
    .bgNum = 0,
    .charBaseBlock = 3,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigTrade =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 1,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigCableClub =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigContestResult =
{
    .bgNum = 1,
    .charBaseBlock = 0,
    .screenBaseBlock = 24,
    .priority = 3,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigContestResultAlt =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 30,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigContest =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 24,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigContestDialogue =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 24,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600C000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigMoveList =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 30,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokedexMain =
{
    .bgNum = 3,
    .charBaseBlock = 2,
    .screenBaseBlock = 15,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokedexList =
{
    .bgNum = 2,
    .charBaseBlock = 2,
    .screenBaseBlock = 14,
    .priority = 2,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokenav =
{
    .bgNum = 3,
    .charBaseBlock = 0,
    .screenBaseBlock = 30,
    .priority = 3,
    .paletteNum = 2,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokenavAlt =
{
    .bgNum = 0,
    .charBaseBlock = 0,
    .screenBaseBlock = 31,
    .priority = 1,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokenavAlt2 =
{
    .bgNum = 2,
    .charBaseBlock = 0,
    .screenBaseBlock = 30,
    .priority = 2,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigPokenavAlt3 =
{
    .bgNum = 3,
    .charBaseBlock = 0,
    .screenBaseBlock = 30,
    .priority = 3,
    .paletteNum = 2,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06000000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigSlotMachine =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigSlotInfo =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 13,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigContestArtwork =
{
    .bgNum = 1,
    .charBaseBlock = 1,
    .screenBaseBlock = 10,
    .priority = 1,
    .paletteNum = 14,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x06005000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigTradeDemo =
{
    .bgNum = 0,
    .charBaseBlock = 3,
    .screenBaseBlock = 31,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x0600C000,
    .tilemapAddress = 0x0600F800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigLink =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 15,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 15,
    .backgroundColor = 0,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigLinkAlt =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 15,
    .priority = 0,
    .paletteNum = 15,
    .foregroundColor = 1,
    .backgroundColor = 15,
    .shadowColor = 8,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x06007800,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigLinkWindow =
{
    .bgNum = 1,
    .charBaseBlock = 1,
    .screenBaseBlock = 28,
    .priority = 0,
    .paletteNum = 5,
    .foregroundColor = 13,
    .backgroundColor = 14,
    .shadowColor = 15,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigLinkWindowAlt =
{
    .bgNum = 2,
    .charBaseBlock = 1,
    .screenBaseBlock = 30,
    .priority = 0,
    .paletteNum = 5,
    .foregroundColor = 13,
    .backgroundColor = 14,
    .shadowColor = 15,
    .fontId = 3,
    .textMode = 0,
    .tileDataAddress = 0x06004000,
    .tilemapAddress = 0x0600F000,
    .tilemap = NULL,
};

static const struct TextWindowConfig sWindowConfigCredits =
{
    .bgNum = 0,
    .charBaseBlock = 2,
    .screenBaseBlock = 28,
    .priority = 0,
    .paletteNum = 8,
    .foregroundColor = 1,
    .backgroundColor = 0,
    .shadowColor = 2,
    .fontId = 3,
    .textMode = 1,
    .tileDataAddress = 0x06008000,
    .tilemapAddress = 0x0600E000,
    .tilemap = NULL,
};

struct TextWindowConfigEntry
{
    const struct TextWindowConfig *windowConfig;
    int templateId;
};

static const struct TextWindowConfigEntry sTextWindowConfigs[] =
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

const struct TextWindowConfig *Text_GetWindowConfig(int templateId)
{
    const struct TextWindowConfigEntry *entry;

    for (entry = sTextWindowConfigs; entry->windowConfig != NULL; entry++)
    {
        if (entry->templateId == templateId)
            return entry->windowConfig;
    }

    return NULL;
}

u8 *Text_GetPrinterTilemap(struct TextPrinterWindow *win)
{
    return (u8 *)win->windowConfig->tilemapAddress;
}

u8 *Text_GetPrinterTileData(struct TextPrinterWindow *win)
{
    return (u8 *)win->windowConfig->tileDataAddress;
}
