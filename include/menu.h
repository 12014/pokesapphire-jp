#ifndef GUARD_MENU_H
#define GUARD_MENU_H

#include "task.h"
#include "text.h"

typedef bool8 (*MenuFunc)();

struct MenuAction
{
   const u8 *text;
   MenuFunc func;
};

struct MenuAction2
{
    const u8 *text;
    TaskFunc func;
};

extern const struct MenuAction gMenuYesNoItems[];

extern struct Window gMenuWindow;
extern struct Window *gMenuWindowPtr;
extern u16 gMenuTextTileOffset;
extern u16 gMenuTextWindowContentTileOffset;
extern u16 gMenuMessageBoxContentTileOffset;

void CloseMenu(void);
void AppendToList(u8 *list, u8 *pindex, u32 value);
void InitMenuWindow(int templateId);
void InitMenuWindowFromTemplate(const struct WindowTemplate *);
void MultistepInitMenuWindowBegin(int templateId);
void MultistepInitMenuWindowBeginFromTemplate(const struct WindowTemplate *);
bool32 MultistepInitMenuWindowContinue(void);
void Menu_InitWindowWithTileOffset(int, u16);
void Menu_LoadStdFrameGraphicsOverrideStyle(u8);
void Menu_LoadStdFrameGraphics(void);
void BasicInitMenuWindow(int templateId);
void BasicInitMenuWindowFromTemplate(const struct WindowTemplate *);
void Menu_PrintText(const u8 *, u8, u8);
void Menu_EraseWindowRect(u8, u8, u8, u8);
void Menu_BlankWindowRect(u8, u8, u8, u8);
void Menu_EraseScreen(void);
void Menu_DrawStdWindowFrame(u8, u8, u8, u8);
void Menu_PrintMessageWithFrame(const u8 *);
void Menu_PrintCharacter(u8, u8, u8);
u16 Menu_GetTilemapEntry(u8, u8);
void Menu_DrawBoxOutline(u16, u8, u8, u8, u8);
void Menu_DisplayDialogueFrame(void);
void MenuPrintMessage(const u8 *, u8, u8);
void MenuPrintMessageDefaultCoords(const u8 *);
void Menu_SetText(const u8 *);
u8 Menu_UpdateWindowText(void);
u8 Menu_PrintOneCharacter(void);
void Menu_ClearWindowText(void);
u8 Menu_MoveCursor(s8);
u8 Menu_MoveCursorNoWrap(s8);
u8 Menu_GetCursorPos(void);
s8 Menu_ProcessInput(void);
s8 Menu_ProcessInputNoWrap(void);
void PrintGridMenu(u8, u8, u8, u8, const struct MenuAction[], u8);
s8 Menu_ProcessInputGridLayout(void);
u8 Menu_GetColumnXCoord(u8);
void Menu_PrintItems(u8, u8, u8, const void *);
void Menu_PrintItemsReordered(u8 left, u8 top, u8 menuItemCount, const void * menuItems, const u8 *order);
void InitYesNoMenu(u8, u8);
void DisplayYesNoMenu(u8, u8);
s8 Menu_ProcessInputNoWrap_(void);
u8 Menu_PrintTextPixelCoords(const u8 *, u8, u16, u8);
u8 MenuPrint_LeftAligned(const u8 *, u8, u16, u8, u32);
u8 MenuPrint_LeftAlignedBuffer(u8 *, u8 *, u8, u16, u8, u32);
int MenuPrint_LeftAlignedMultiline(const u8 *, u8, u16, u8, u8, u32);
void MenuPrint_RightAligned(const u8 *, u8, u8);
void MenuPrint_AlignedToRightOfReferenceString(const u8 *, u8, u8, const u8 *);
void MenuPrint_Centered(const u8 *, u8, u8, u16);
u8 *AlignInt1InMenuWindow(u8 *, s32, u8, u8);
u8 *AlignInt2InMenuWindow(u8 *, s32, u8, u8);
u8 *AlignStringInMenuWindow(u8 *, const u8 *, u8, u8);
u8 GetStringWidthInMenuWindow(const u8 *);
u8 Menu_GetTextWindowPaletteNum(void);
void Menu_GetTextColors(u8 *, u8 *, u8 *);
u32 Menu_UpdateWindowTextOverrideLineLength(u8);
struct Window *Menu_GetWindow(void);
u8 InitMenu(u8, u8, u8, u8);
void Menu_DestroyCursor(void);
u8 MoveMenuCursor3(s8 delta);

#ifndef Menu_PrintTextPixelCoords
#define Menu_PrintTextPixelCoords(str, left, top, style) \
    ((void (*)(const u8 *, u8, u16, u8))(void *)Menu_PrintText)((str), (left), (top), (style))
#endif

#endif
