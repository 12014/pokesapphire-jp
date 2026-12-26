#ifndef GUARD_TEXT_H
#define GUARD_TEXT_H

#include "constants/characters.h"

struct WindowTemplate
{
    u8 bgNum;
    u8 charBaseBlock;
    u8 screenBaseBlock;
    u8 priority;
    u8 paletteNum;
    u8 foregroundColor;
    u8 backgroundColor;
    u8 shadowColor;
    u8 fontNum;
    u8 textMode;
    u8 spacing;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 width;
    u8 height;
    u8 *tileData;
    u16 *tilemap;
    u32 maybeUnused;
};

struct Window
{
 /*0x00*/ u8 textMode;
 /*0x01*/ u8 fontNum;
 /*0x02*/ u8 language;
 /*0x03*/ u8 foregroundColor;
 /*0x04*/ u8 backgroundColor;
 /*0x05*/ u8 shadowColor;
 /*0x06*/ u8 paletteNum;
 /*0x07*/ u8 tilemapLeft;
 /*0x08*/ u8 tilemapTop;
 /*0x09*/ u8 width;
 /*0x0A*/ u8 height;
 /*0x0B*/ u8 win_field_B;
 /*0x0C*/ u8 win_field_C;
 /*0x0D*/ u8 delayCounter;
 /*0x0E*/ u8 spacing;
 /*0x0F*/ u8 win_field_F;
 /*0x10*/ u8 cursorX;
 /*0x11*/ u8 cursorY;
 /*0x12*/ u8 left;
 /*0x14*/ u16 top; // padded to 0x14
 /*0x16*/ u16 state;
 /*0x18*/ u16 downArrowCounter;
 /*0x1A*/ u16 tileDataStartOffset;
 /*0x1C*/ u16 tileDataOffset;
 /*0x1E*/ u16 textIndex;
 /*0x20*/ const u8 *text;
 /*0x24*/ u8 *tileData;
 /*0x28*/ u16 *tilemap;
 /*0x2C*/ const struct WindowTemplate *template;
};

struct TextWindowConfig
{
    u8 bgNum;
    u8 charBaseBlock;
    u8 screenBaseBlock;
    u8 priority;
    u8 paletteNum;
    u8 foregroundColor;
    u8 backgroundColor;
    u8 shadowColor;
    u8 fontId;
    u8 textMode;
    u32 tileDataAddress;
    u32 tilemapAddress;
    u16 *tilemap;
};

struct TextPrinterWindow
{
    const struct TextWindowConfig *windowConfig;
    u16 state;
    u16 downArrowCounter;
    u8 flags;
    u8 delayCounter;
    u8 textMode;
    u8 fontId;
    u8 foregroundColor;
    u8 backgroundColor;
    u8 shadowColor;
    u8 paletteNum;
    const u8 *text;
    u16 textIndex;
    u16 tileDataStartOffset;
    u16 tileDataOffset;
    u8 tilemapLeft;
    u8 cursorX;
    u8 tilemapTop;
    u8 cursorY;
    void *tileData;
};

extern vu16 *const gBGControlRegs[];
extern vu16 *const gBGHOffsetRegs[];
extern vu16 *const gBGVOffsetRegs[];

extern const u16 sBgDisplayControlBits[];
extern const u16 sBgBlendControlBits[];
extern const u16 sBldCntFirstTarget[];

extern const struct WindowTemplate gTextData001;
extern const struct WindowTemplate gTextData003;
extern const struct WindowTemplate gTextData004;
extern const struct WindowTemplate gTextData005;
extern const struct WindowTemplate gTextData006;
extern const struct WindowTemplate gTextData007;
extern const struct WindowTemplate gMenuTextWindowTemplate;
extern const struct WindowTemplate gTextData008;
extern const struct WindowTemplate gTextData009;
extern const struct WindowTemplate gTextData010;
extern const struct WindowTemplate gEasyChatMainWindowTemplate;
extern const struct WindowTemplate gTextData011;
extern const struct WindowTemplate gTextData012;
extern const struct WindowTemplate gEasyChatComparisonWindowTemplate;
extern const struct WindowTemplate gWindowTemplate_TrainerCard_Back_Values;
extern const struct WindowTemplate gWindowTemplate_TrainerCard_Back_Labels;
extern const struct WindowTemplate gTextData013;
extern const struct WindowTemplate gTextData014;
extern const struct WindowTemplate gTextData015;
extern const struct WindowTemplate gTextData016;
extern const struct WindowTemplate gTextData017;
extern const struct WindowTemplate gTextData018;
extern const struct WindowTemplate gTextData019;
extern const struct WindowTemplate gTextData020;
extern const struct WindowTemplate gTextData021;
extern const struct WindowTemplate gTextData022;
extern const struct WindowTemplate gTextData023;
extern const struct WindowTemplate gTextData024;
extern const struct WindowTemplate gTextData025;
extern const struct WindowTemplate gBerryBlenderData001;
extern const struct WindowTemplate gTextData026;
extern const struct WindowTemplate gTextData027;
extern const struct WindowTemplate gTextData028;
extern const struct WindowTemplate gTextData029;
extern const struct WindowTemplate gTextData030;
extern const struct WindowTemplate gTextData031;
extern const struct WindowTemplate gTextData032;
extern const struct WindowTemplate gTextData033;
extern const struct WindowTemplate gTextData034;
extern const struct WindowTemplate gTextData035;
extern const struct WindowTemplate gTextData036;
extern const struct WindowTemplate gTextData037;
extern const struct WindowTemplate gTextData038;
extern const struct WindowTemplate gTextData039;
extern const struct WindowTemplate gTextData040;
extern const struct WindowTemplate gTextData041;
extern const struct WindowTemplate gTextData042;
extern const struct WindowTemplate gWindowTemplate_ContestPainting;
extern const struct WindowTemplate gTextData043;
extern const struct WindowTemplate gTextData044;
extern const struct WindowTemplate gTextData045;
extern const struct WindowTemplate gTextData046;
extern const struct WindowTemplate gTextData047;
extern const struct WindowTemplate gTextData048;
extern const struct WindowTemplate gTextData049;
extern const struct WindowTemplate gMenuTextWindowTemplate;
extern const struct WindowTemplate gTextData050;
extern const struct WindowTemplate gTextData051;
extern const struct WindowTemplate gTextData052;

extern u16 gBGTilemapBuffers[4][0x400];

extern u8 gStringVar1[];
extern u8 gStringVar2[];
extern u8 gStringVar3[];
extern u8 gStringVar4[];
extern u8 gTileBuffer[];

void LoadFontDefaultPalette(int templateId);
void Text_LoadWindowTemplate(int templateId);
void LoadFontDefaultPaletteFromTemplate(const struct WindowTemplate *winConfig);
void Text_LoadWindowTemplateFromTemplate(const struct WindowTemplate *winConfig);
void Text_InitScreen(int templateId);
void Text_InitBg(int templateId);
void Text_InitPalette(int templateId);
void Text_InitRegisters(int templateId);
u16 Text_InitFont(struct TextPrinterWindow *win, u16 startOffset);
int Text_BeginSplitFontLoad(struct TextPrinterWindow *win, u16 startOffset);
int Text_RunSplitFontLoad(void);
void EmptyFunc(void);
void Text_InitMessageControl(struct TextPrinterWindow *win, int templateId);
void Text_SetMessage(struct TextPrinterWindow *win, const u8 *text, u16 startOffset, u8 left, u8 top);
void Text_StartMessage(struct TextPrinterWindow *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
void Text_ContinueMessage(struct TextPrinterWindow *win, const u8 *text);
u8 Text_PutMessage(struct TextPrinterWindow *win);
u8 Text_PrintOneCharacter(struct TextPrinterWindow *win);
u8 Text_UpdateMessage(void *win);
u8 Text_UpdateMessageInBattle(struct TextPrinterWindow *win);
u8 Text_UpdateMessageNoSkip(struct TextPrinterWindow *win);
u8 Text_UpdateMessageInContest(void *win);
u8 Text_PrintMessage(void *win, const u8 *text, u16 startOffset, u8 left, u8 top);
u8 Text_PrintCharacter(struct TextPrinterWindow *win, u8 c, u16 startOffset, u8 left, u8 top);
u16 InitWindowTileData(struct Window *win, u16 startOffset);
u32 MultistepInitWindowTileData(struct Window *win, u16 startOffset);
u8 *Text_GetWindowTileData(struct Window *win);
u16 *Text_GetWindowTilemap(struct Window *win);
u16 Text_GetWindowPaletteBits(struct Window *win);
bool32 MultistepLoadFont(void);
void Text_InitWindowWithTemplate(struct Window *win, int templateId);
void Text_InitWindowWithTemplateFromTemplate(struct Window *win, const struct WindowTemplate *winConfig);
void Text_InitWindow(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
void Text_InitWindow8002E4C(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u16 top, u32 a6);
void Text_SetWindowText(struct Window *win, const u8 *text);
void Contest_StartTextPrinter(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 Text_PrintWindow8002F44(struct Window *win);
u8 Text_PrintWindowSimple(struct Window *win);
u8 Text_InitWindowAndPrintText(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 HandleStateTileStartOffset(struct Window *win, u8 c, u16 tileDataStartOffset, u8 left, u8 top);
void RenderTextHandleBold(u8 *tileData, const u8 *text);
u8 HandleStateTile(u8 *str);
u8 *HandleStateTileInitialize(u8 *dest, s32 value, u8 alignAmount, u8 alignType);

#ifndef TEXT_COMPAT_DEFINE_WRAPPERS
#define Text_InitWindowWithTemplate(win, templateId) \
    Text_InitMessageControl((struct TextPrinterWindow *)(win), (templateId))
#define Text_InitWindow(win, text, startOffset, left, top) \
    Text_SetMessage((struct TextPrinterWindow *)(win), (text), (startOffset), (left), (top))
#define Text_PrintWindow8002F44(win) \
    Text_PutMessage((struct TextPrinterWindow *)(win))
#define Contest_StartTextPrinter(win, text, startOffset, left, top) \
    Text_StartMessage((struct TextPrinterWindow *)(win), (text), (startOffset), (left), (top))
#endif
u8 *HandleStateStartOffset(u8 *dest, const u8 *src, u8 alignAmount, u8 alignType);
u8 Text_UpdateWindow(struct Window *win);
u8 Text_UpdateWindowInBattle(struct Window *win);
u8 Text_UpdateWindowAutoscroll(struct Window *win);
u8 Contest_RunTextPrinter(struct Window *win);
u32 Text_UpdateWindowOverrideLineLength(struct Window *win, u8 lineLength);
void Text_ClearWindow(struct Window *win);
u16 Text_GetWindowTilemapEntry(struct Window *win, u8 x, u8 y);
void Text_FillWindowBorder(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void DrawWindowRect_DefaultPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillWindowRect(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
#ifndef TEXT_COMPAT_DEFINE_WRAPPERS
void Text_FillRect(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
#endif
void Text_FillWindowRectDefPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_EraseWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_BlankWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_EraseWindowRectLocalized(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_BlankWindowRectLocalized(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_ClearMessage(struct TextPrinterWindow *win);
u16 Text_GetTilemapEntry(struct TextPrinterWindow *win, u8 x, u8 y);
u8 *Text_GetPrinterTilemap(struct TextPrinterWindow *win);
u8 *Text_GetPrinterTileData(struct TextPrinterWindow *win);
u16 Text_GetPrinterPaletteBits(struct TextPrinterWindow *win);
u16 Text_GetPrinterPaletteBits(struct TextPrinterWindow *win);
const struct TextWindowConfig *Text_GetWindowConfig(int templateId);
void Text_DrawBoxOutline(struct TextPrinterWindow *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_DrawBoxOutlineRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_DrawBoxOutlineRawCompat(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillRectRaw(struct TextPrinterWindow *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
#ifndef TEXT_COMPAT_DEFINE_WRAPPERS
#define Text_FillWindowRect(win, tilemapEntry, left, top, right, bottom) \
    Text_FillRectRaw((struct TextPrinterWindow *)(win), (tilemapEntry), (left), (top), (right), (bottom))
#endif
u8 GetExtCtrlCodeLength(u8 code);
u8 *AlignInt1(struct Window *win, u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignInt2(struct Window *win, u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignString(struct Window *win, u8 *dest, const u8 *src, u8 alignAmount, u8 alignType);
u8 GetStringWidth(struct Window *win, const u8 *s);
u8 Text_InitWindow8004D04(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u16 top, u32 a6);
u8 Text_InitWindow_RightAligned(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 right, u8 top);
u8 Text_InitWindow_Centered(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top, u16 a6);
u8 Text_GetWindowPaletteNum(struct Window *win);
void Text_GetTextColors(struct Window *win, u8 *foreground, u8 *background, u8 *shadow);
void Text_InitWindow8004E3C(const struct WindowTemplate *winConfig, u8 *tileData, const u8 *text);
u8 Text_GetStringWidthFromWindowTemplate(const struct WindowTemplate *winConfig, const u8 *s);
void ConvertInternationalString(u8 *s, u8 language);
void Text_StripExtCtrlCodes(u8 *str);
s32 StringCompareWithoutExtCtrlCodes(const u8 *str1, const u8 *str2);
u8 HandleStateStateBaseStats(struct Window *win, u8 *dest, const u8 *src, u16 tileDataStartOffset, u8 left, u16 top, u8 width, u32 a8);

extern const u16 sSummaryScreenPalette[];

#define Text_UpdateWindow(win) \
    Text_UpdateMessage((void *)(win))
#define Text_UpdateWindowInBattle(win) \
    Text_UpdateMessageInBattle((struct TextPrinterWindow *)(win))
#define Contest_RunTextPrinter(win) \
    Text_UpdateMessageInContest((void *)(win))
#define Text_PrintWindowSimple(win) \
    Text_PrintOneCharacter((struct TextPrinterWindow *)(win))
#define Text_InitWindowAndPrintText Text_PrintMessage
#ifndef Text_DrawBoxOutlineRawCompat
#define Text_DrawBoxOutlineRawCompat Text_DrawBoxOutlineRaw
#endif
#ifndef LoadFontDefaultPalette
#define LoadFontDefaultPalette Text_InitPalette
#endif
#define Text_FillWindowRectDefPalette(win, tileNum, left, top, right, bottom) \
    Text_FillRect((struct TextPrinterWindow *)(win), (tileNum), (left), (top), (right), (bottom))
#define Text_EraseWindowRect Text_EraseWindowRectLocalized
#define StringCompareWithoutExtCtrlCodes StringCompare

#endif // GUARD_TEXT_H
