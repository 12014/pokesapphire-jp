#ifndef GUARD_MENU_H
#define GUARD_MENU_H

#include "task.h"
#include "text.h"
#include "window.h"

#define MENU_NOTHING_CHOSEN -2
#define MENU_B_PRESSED -1

#define MENU_CURSOR_DELTA_NONE   0
#define MENU_CURSOR_DELTA_UP    -1
#define MENU_CURSOR_DELTA_DOWN   1
#define MENU_CURSOR_DELTA_LEFT  -1
#define MENU_CURSOR_DELTA_RIGHT  1

typedef bool8 (*MenuFunc)();

struct MenuAction
{
    const u8 *text;
    union {
        void (*void_u8)(u8);
        u8 (*u8_void)(void);
    } func;
};

extern const struct MenuAction gMenuYesNoItems[];

extern struct Window gMenuWindow;
extern struct Window *gMenuWindowPtr;
extern u16 gMenuTextTileOffset;
extern u16 gMenuTextWindowContentTileOffset;
extern u16 gMenuMessageBoxContentTileOffset;

void CloseMenu(void);
void InitMenuWindow(int templateId);
void MultistepInitMenuWindowBegin(int templateId);
bool32 MultistepInitMenuWindowContinue(void);
void InitMenuWindowWithCustomTileOffsets(int templateId, u16 tileOffset);
void Menu_LoadStdFrameGraphicsOverrideStyle(u8 frameType);
void Menu_LoadStdFrameGraphics(void);
void BasicInitMenuWindow(int templateId);
void Menu_PrintText(const u8 *str, u8 left, u8 top);
void Menu_EraseWindowRect(u8 left, u8 top, u8 right, u8 bottom);
void Menu_BlankWindowRect(u8 left, u8 top, u8 right, u8 bottom);
void Menu_EraseScreen(void);
void Menu_DrawStdWindowFrame(u8 left, u8 top, u8 right, u8 bottom);
void Menu_PrintTextWithStdFrame(const u8 *str);
void Menu_PrintChar(u8 c, u8 left, u8 top);
u16 Menu_GetWindowTilemapEntry(u8 x, u8 y);
void Menu_FillWindowBorder(u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Menu_DisplayDialogueFrame(void);
void MenuPrintMessage(const u8 *str, u8 left, u8 top);
void MenuPrintMessageDefaultCoords(const u8 *str);
void Menu_SetText(const u8 *str);
u8 Menu_UpdateWindowText(void);
u8 Menu_PrintWindowSimple(void);
void Menu_ClearWindowText(void);
u8 Menu_GetCursorPos(void);
s8 Menu_ProcessInput(void);
s8 Menu_ProcessInputNoWrap(void);
void InitYesNoMenu(u8 left, u8 top);
s8 Menu_ProcessYesNoInputNoWrap(void);
void PrintMenuActionTexts(u8 left, u8 top, u8 itemCount, const struct MenuAction *menuActions, const u8 *actionIds);
void DrawMenuActionGrid(u8 left, u8 top, u8 itemCount, u8 initialCursorPos, const struct MenuAction menuActions[], u8 columns);
u8 Menu_GetColumnXCoord(u8 column);
u8 Menu_MoveCursor(s8 cursorDelta);
u8 Menu_MoveCursorNoWrapAround(s8 cursorDelta);
void DisplayYesNoMenu(u8 left, u8 top);
s8 Menu_ProcessGridInput(void);
void PrintMenuActionTextsAtPos(u8 left, u8 top, u8 itemCount, const void *menuActions);
u8 InitMenu(u8 left, u8 top, u8 numChoices, u8 initialCursorPos);
u8 MoveMenuCursorInTwoColumns(s8 delta);

#endif // GUARD_MENU_H
