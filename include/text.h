#ifndef GUARD_TEXT_H
#define GUARD_TEXT_H

#include "constants/characters.h"
#include "window.h"
#include "string_util.h"

enum
{
    FONT_BRAILLE = 6,
};

extern struct Window gSharedTextWindow;

#define WINDOW_TEMPLATE_TRADE_AND_HATCH 23
#define WINDOW_TEMPLATE_IN_GAME_TRADE 44

extern vu16 *const gBGControlRegs[];
extern vu16 *const gBGHOffsetRegs[];
extern vu16 *const gBGVOffsetRegs[];

extern const u16 gBgLayerDisplayFlags[];

extern u16 gBGTilemapBuffers[NUM_BACKGROUNDS][BG_SCREEN_SIZE / sizeof(u16)];

extern u8 gTileBuffer[];

void Text_LoadWindowTemplate(int templateId);
void LoadFontDefaultPalette(int templateId);
u16 InitWindowTileData(struct Window *win, u16 startOffset);
u32 MultistepInitWindowTileData(struct Window *win, u16 startOffset);
bool32 MultistepLoadFont(void);
void Text_InitWindowWithTemplate(struct Window *win, int templateId);
void Text_InitWindow(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
void Text_StartPrinter(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 Text_PrintWindowToEnd(struct Window *win);
void Text_SetWindowText(struct Window *win, const u8 *text);
u8 Text_PrintWindowSimple(struct Window *win);
u8 Text_UpdateWindow(struct Window *win);
u8 Text_UpdateWindowInBattle(struct Window *win);
u8 Contest_RunTextPrinter(struct Window *win);
u8 Text_InitWindowAndPrintText(struct Window *win, const u8 *text, u16 tileDataStartOffset, u8 left, u8 top);
u8 Text_InitWindowAndPrintChar(struct Window *win, u8 c, u16 tileDataStartOffset, u8 left, u8 top);
u16 Text_GetWindowPaletteBits(struct Window *win);
void Text_ClearWindow(struct Window *win);
u16 Text_GetWindowTilemapEntry(struct Window *win, u8 x, u8 y);
void Text_FillWindowBorder(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Text_FillWindowRect(struct Window *win, u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
u8 *Text_GetWindowTilemap(struct Window *win);
u8 *Text_GetWindowTileData(struct Window *win);
void Text_InitBg(int templateId);
void Text_InitRegisters(int templateId);
void EmptyFunc(void);
u8 Text_UpdateWindowAutoscroll(struct Window *win);
void RenderTextHandleBold(u8 *pixels, const u8 *str);

void Text_FillWindowRectDefPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);
void Text_EraseWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
void Text_BlankWindowRect(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
const struct WindowTemplate *Text_GetWindowConfig(int templateId);
void DrawWindowRect_DefaultPalette(struct Window *win, u16 tileNum, u8 left, u8 top, u8 right, u8 bottom);

#endif // GUARD_TEXT_H
