#include "global.h"
#include "menu.h"
#include "main.h"
#include "event_object_lock.h"
#include "menu_cursor.h"
#include "script.h"
#include "constants/songs.h"
#include "sound.h"
#include "strings.h"
#include "text.h"
#include "text_window.h"
#include "string_util.h"

struct Menu
{
    u8 left;
    u8 top;
    s8 cursorPos;
    s8 minCursorPos;
    s8 maxCursorPos;
    u8 width;
    u8 height;
    u8 columnXCoords[7];
};

static void MultistepInitMenuWindowInternal(int, u16);
static void InitMenuWindowInternal(int, u16);
static bool8 IsGridCursorMovementClamped(void);
static u8 InitGridMenuInternal(u8, u8, u8, u8, u8);
static void DrawGridMenuFrame(u8, u8, u8, const struct MenuAction[], u8);
static void PrintGridMenuItems(u8, u8, u8, const struct MenuAction[], u8);
static struct Menu gMenu;

EWRAM_DATA u8 sStartMenuCursorPos = 0;
EWRAM_DATA u8 sNumStartMenuActions = 0;
EWRAM_DATA u8 sCurrentStartMenuActions[10] = {0};
EWRAM_DATA struct Window gMenuWindow = {0};
EWRAM_DATA u8 gMenuWork[0x60] = {0};
EWRAM_DATA struct Window *gMenuWindowPtr = NULL;
EWRAM_DATA u8 gMenuMultistepInitState = 0;
EWRAM_DATA u16 gMenuTextTileOffset = 0;
EWRAM_DATA u16 gMenuTextWindowTileOffset = 0;
EWRAM_DATA u16 gMenuTextWindowContentTileOffset = 0;
EWRAM_DATA u16 gMenuMessageBoxContentTileOffset = 0;

void CloseMenu(void)
{
    PlaySE(SE_SELECT);
    Menu_EraseScreen();
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
}

void AppendToList(u8 *list, u8 *pindex, u32 value)
{
    list[*pindex] = value;
    (*pindex)++;
}


void InitMenuWindow(int templateId)
{
    InitMenuWindowInternal(templateId, 1);
}


void MultistepInitMenuWindowBegin(int templateId)
{
    MultistepInitMenuWindowInternal(templateId, 1);
}

static void MultistepInitMenuWindowInternal(int templateId, u16 tileOffset)
{
    gMenuMultistepInitState = 0;
    gMenuTextTileOffset = tileOffset;
    gMenuWindowPtr = &gMenuWindow;
    Text_InitMessageControl((struct TextPrinterWindow *)gMenuWindowPtr, templateId);
}

bool32 MultistepInitMenuWindowContinue(void)
{
    switch (gMenuMultistepInitState)
    {
    case 0:
        gMenuMultistepInitState++;
        return 0;
    case 1:
        gMenuTextWindowTileOffset = Text_BeginSplitFontLoad((struct TextPrinterWindow *)gMenuWindowPtr, gMenuTextTileOffset);
        goto next;
    case 2:
        if (!Text_RunSplitFontLoad())
            goto fail;
        goto next;
    case 3:
        gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    next:
        gMenuMultistepInitState++;
        return 0;
    case 4:
        TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)gMenuWindowPtr);
        gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
        return 1;
    default:
    fail:
        return 0;
    }
}

static void InitMenuWindowInternal(int templateId, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitMessageControl((struct TextPrinterWindow *)gMenuWindowPtr, templateId);
    gMenuTextTileOffset = tileOffset;
    gMenuTextWindowTileOffset = Text_InitFont((struct TextPrinterWindow *)gMenuWindowPtr, gMenuTextTileOffset);
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)gMenuWindowPtr);
    gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
}

void Menu_InitWindowWithTileOffset(int templateId, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitMessageControl((struct TextPrinterWindow *)gMenuWindowPtr, templateId);
    gMenuTextWindowTileOffset = tileOffset;
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)gMenuWindowPtr);
    gMenuTextTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
    gMenuMessageBoxContentTileOffset = Text_InitFont((struct TextPrinterWindow *)gMenuWindowPtr, gMenuTextTileOffset);
}

void Menu_LoadStdFrameGraphicsOverrideStyle(u8 frameType)
{
    TextWindow_LoadStdFrameGraphicsOverrideStyle((struct TextPrinterWindow *)gMenuWindowPtr, frameType);
}

void Menu_LoadStdFrameGraphics(void)
{
    TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)gMenuWindowPtr);
}


void BasicInitMenuWindow(int templateId)
{
    Text_InitMessageControl((struct TextPrinterWindow *)gMenuWindowPtr, templateId);
}

void Menu_PrintText(const u8 *str, u8 left, u8 top)
{
    Text_InitWindowAndPrintText(gMenuWindowPtr, str, gMenuTextTileOffset, left, top);
}

void Menu_EraseWindowRect(u8 left, u8 top, u8 right, u8 bottom)
{
    Text_EraseWindowRect(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_BlankWindowRect(u8 left, u8 top, u8 right, u8 bottom)
{
    Text_BlankWindowRectLocalized(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_EraseScreen(void)
{
    Menu_EraseWindowRect(0, 0, 29, 19);
}

void Menu_DrawStdWindowFrame(u8 left, u8 top, u8 right, u8 bottom)
{
    TextWindow_DrawStdFrame((struct TextPrinterWindow *)gMenuWindowPtr, left, top, right, bottom);
}

void Menu_PrintMessageWithFrame(const u8 *str)
{
    Menu_DrawStdWindowFrame(2, 14, 28, 19);
    Menu_PrintText(str, 3, 15);
}

void Menu_PrintCharacter(u8 a1, u8 a2, u8 a3)
{
    Text_PrintCharacter((struct TextPrinterWindow *)gMenuWindowPtr, a1, gMenuTextTileOffset, a2, a3);
}

u16 Menu_GetTilemapEntry(u8 x, u8 y)
{
    return Text_GetTilemapEntry((struct TextPrinterWindow *)gMenuWindowPtr, x, y);
}

void Menu_DrawBoxOutline(u16 a1, u8 a2, u8 a3, u8 a4, u8 a5)
{
    Text_DrawBoxOutlineRawCompat((struct TextPrinterWindow *)gMenuWindowPtr, a1, a2, a3, a4, a5);
}

void Menu_DisplayDialogueFrame(void)
{
    TextWindow_DisplayDialogueFrame((struct TextPrinterWindow *)gMenuWindowPtr);
}

void MenuPrintMessage(const u8 *str, u8 left, u8 top)
{
    Text_StartMessage((struct TextPrinterWindow *)gMenuWindowPtr, str, gMenuTextTileOffset, left, top);
}

void MenuPrintMessageDefaultCoords(const u8 *str)
{
    Text_StartMessage((struct TextPrinterWindow *)gMenuWindowPtr, str, gMenuTextTileOffset, 4, 15);
}

void Menu_SetText(const u8 *str)
{
    Text_ContinueMessage((struct TextPrinterWindow *)gMenuWindowPtr, str);
}

u8 Menu_UpdateWindowText(void)
{
    return Text_UpdateWindow(gMenuWindowPtr);
}

u8 Menu_PrintOneCharacter(void)
{
    return Text_PrintOneCharacter((struct TextPrinterWindow *)gMenuWindowPtr);
}

void Menu_ClearWindowText(void)
{
    Text_ClearMessage((struct TextPrinterWindow *)gMenuWindowPtr);
}

u8 InitMenu(u8 left, u8 top, u8 numChoices, u8 cursorPos)
{
    gMenu.left = left;
    gMenu.top = top;
    gMenu.minCursorPos = 0;
    gMenu.maxCursorPos = numChoices - 1;

    if (cursorPos < gMenu.minCursorPos || cursorPos > gMenu.maxCursorPos)
        cursorPos = gMenu.minCursorPos;

    gMenu.cursorPos = cursorPos;
    Menu_MoveCursor(0);

    return cursorPos;
}

u8 Menu_MoveCursor(s8 delta)
{
    u8 cursorText[] = _("▶");

    Menu_BlankWindowRect(
        gMenu.left,
        gMenu.top + gMenu.cursorPos * 2,
        gMenu.left,
        gMenu.top + 1 + gMenu.cursorPos * 2);

    if (gMenu.cursorPos + delta < gMenu.minCursorPos)
        gMenu.cursorPos = gMenu.maxCursorPos;
    else if (gMenu.cursorPos + delta > gMenu.maxCursorPos)
        gMenu.cursorPos = gMenu.minCursorPos;
    else
        gMenu.cursorPos += delta;

    Menu_PrintText(cursorText, gMenu.left, gMenu.top + gMenu.cursorPos * 2);
    return gMenu.cursorPos;
}

u8 Menu_MoveCursorNoWrap(s8 delta)
{
    u8 cursorText[] = _("▶");

    Menu_BlankWindowRect(
        gMenu.left,
        gMenu.top + gMenu.cursorPos * 2,
        gMenu.left,
        gMenu.top + 1 + gMenu.cursorPos * 2);

    if (gMenu.cursorPos + delta < gMenu.minCursorPos)
        gMenu.cursorPos = gMenu.minCursorPos;
    else if (gMenu.cursorPos + delta > gMenu.maxCursorPos)
        gMenu.cursorPos = gMenu.maxCursorPos;
    else
        gMenu.cursorPos += delta;

    Menu_PrintText(cursorText, gMenu.left, gMenu.top + gMenu.cursorPos * 2);
    return gMenu.cursorPos;
}

u8 Menu_GetCursorPos(void)
{
    return gMenu.cursorPos;
}

s8 Menu_ProcessInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return gMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
        return -1;

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(-1);
        return -2;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(1);
        return -2;
    }

    return -2;
}

s8 Menu_ProcessInputNoWrap(void)
{
    u8 oldPos = gMenu.cursorPos;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return gMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
        return -1;

    if (JOY_NEW(DPAD_UP))
    {
        if (oldPos != Menu_MoveCursorNoWrap(-1))
            PlaySE(SE_SELECT);
        return -2;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (oldPos != Menu_MoveCursorNoWrap(1))
            PlaySE(SE_SELECT);
        return -2;
    }

    return -2;
}

u8 MoveMenuCursor3(s8 delta)
{
    u8 cursorText[] = _("▶");
    u8 menuHeight = (gMenu.maxCursorPos + 1) >> 1;

    Menu_BlankWindowRect(
        gMenu.left + 6 * (gMenu.cursorPos / menuHeight),
        gMenu.top + 2 * (gMenu.cursorPos % menuHeight),
        gMenu.left + 6 * (gMenu.cursorPos / menuHeight),
        gMenu.top + 1 + 2 * (gMenu.cursorPos % menuHeight));

    if (gMenu.cursorPos + delta < gMenu.minCursorPos)
        gMenu.cursorPos = gMenu.maxCursorPos;
    else if (gMenu.cursorPos + delta > gMenu.maxCursorPos)
        gMenu.cursorPos = gMenu.minCursorPos;
    else
        gMenu.cursorPos += delta;

    Menu_PrintText(
        cursorText,
        gMenu.left + 6 * (gMenu.cursorPos / menuHeight),
        gMenu.top + 2 * (gMenu.cursorPos % menuHeight));

    return gMenu.cursorPos;
}

static u8 MoveMenuCursorGridLayout(s8 delta)
{
    u8 cursorText[] = _("▶");

    if (gMenu.cursorPos + delta <= gMenu.maxCursorPos)
    {
        if (IsGridCursorMovementClamped() == TRUE)
            return gMenu.cursorPos;
    }
    else
    {
        return gMenu.cursorPos;
    }

    if ((gMenu.maxCursorPos + 1) / gMenu.width == 0)
    {
        Menu_BlankWindowRect(
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + ((gMenu.cursorPos / gMenu.width) % gMenu.height) * 2,
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + 1 + ((gMenu.cursorPos / gMenu.width) % gMenu.height) * 2);
    }
    else
    {
        Menu_BlankWindowRect(
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + ((gMenu.cursorPos / gMenu.width) % gMenu.height) * 2,
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + 1 + (gMenu.cursorPos / gMenu.width) * 2);
    }

    gMenu.cursorPos += delta;

    if ((gMenu.maxCursorPos + 1) / gMenu.width == 0)
    {
        Menu_PrintText(
            cursorText,
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + ((gMenu.cursorPos / gMenu.width) % gMenu.height) * 2);
    }
    else
    {
        Menu_PrintText(
            cursorText,
            gMenu.left + gMenu.columnXCoords[gMenu.cursorPos % gMenu.width],
            gMenu.top + (gMenu.cursorPos / gMenu.width) * 2);
    }

    return gMenu.cursorPos;
}

// Returns TRUE if the cursor is on an edge and cannot move in the pressed direction
static bool8 IsGridCursorMovementClamped(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        // is cursor on first row?
        if (gMenu.cursorPos < gMenu.width)
            return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        // is cursor on last row?
        if (gMenu.cursorPos >= gMenu.maxCursorPos + 1 - gMenu.width)
            return TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        // is cursor on first column?
        if ((gMenu.cursorPos - gMenu.cursorPos % gMenu.width) % gMenu.width == 1 // always false
         || gMenu.cursorPos == 0  // redundant
         || gMenu.cursorPos % gMenu.width == 0)
            return TRUE;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        // is cursor on last column?
        if (gMenu.cursorPos % gMenu.width == gMenu.width - 1)
            return TRUE;
    }

    return FALSE;
}

static u8 InitGridMenuInternal(u8 a1, u8 a2, u8 menuItemCount, u8 a4, u8 width)
{
    InitMenu(a1, a2, menuItemCount, a4);
    gMenu.width = width;
    gMenu.height = menuItemCount / width;
    return a4;
}

static void DrawGridMenuFrame(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 column, rowOffset, bottom;
    register s32 height asm("r0");
    register s32 sum asm("r1");
    u16 width = 0;

    for (column = 0; column < 7; column++)
        gMenu.columnXCoords[column] = 0;

    for (column = 0; column < columns; column++)
    {
        for (rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns)
        {
            width = StringLength(menuActions[column + rowOffset].text);
            if (gMenu.columnXCoords[column + 1] < width)
                gMenu.columnXCoords[column + 1] = width;
        }
    }

    for (column = 1; column < columns + 1; column++)
        gMenu.columnXCoords[column] += gMenu.columnXCoords[column - 1] + 2;

    gMenu.columnXCoords[columns] -= 2;

    if (((itemCount >> 1) >= columns && (itemCount & 1) == 0)
     || columns == 1
     || columns == itemCount)
        height = (itemCount / columns) * 2 + 1;
    else
        height = (itemCount / columns) * 2 + 3;
    sum = (s8)top + height;
    sum <<= 24;
    asm("" : : "r"(sum));
    bottom = (u8)(sum >> 24);

    Menu_DrawStdWindowFrame(left, top, left + gMenu.columnXCoords[columns] + 2, bottom);
}

static void PrintGridMenuItems(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 column, rowOffset, row;
    u16 width = 0;

    for (column = 0; column < 7; column++)
        gMenu.columnXCoords[column] = 0;

    for (column = 0; column < columns; column++)
    {
        for (rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns)
        {
            width = StringLength(menuActions[column + rowOffset].text);
            if (gMenu.columnXCoords[column + 1] < width)
                gMenu.columnXCoords[column + 1] = width;
        }
    }

    for (column = 1; column < columns + 1; column++)
        gMenu.columnXCoords[column] += gMenu.columnXCoords[column - 1] + 2;

    gMenu.columnXCoords[columns] -= 2;

    for (column = 0; column < columns; column++)
    {
        for (row = 0, rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns, row++)
            Menu_PrintText(menuActions[column + rowOffset].text, left + gMenu.columnXCoords[column % columns], top + 2 * row);
    }
}

void PrintGridMenu(u8 left, u8 top, u8 menuItemCount, u8 a4, const struct MenuAction menuItems[], u8 columnCount)
{
    DrawGridMenuFrame(left, top, menuItemCount, menuItems, columnCount);
    InitGridMenuInternal(left + 1, top + 1, menuItemCount, a4, columnCount);
    PrintGridMenuItems(left + 2, top + 1, menuItemCount, menuItems, columnCount);
}

s8 Menu_ProcessInputGridLayout(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return Menu_GetCursorPos();
    }

    if (JOY_NEW(B_BUTTON))
    {
        return -1;
    }

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        // Move up one whole row
        MoveMenuCursorGridLayout(-gMenu.width);
        return -2;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        // Move down one whole column
        MoveMenuCursorGridLayout(gMenu.width);
        return -2;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(-1);
        return -2;
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(1);
        return -2;
    }

    return -2;
}

u8 Menu_GetColumnXCoord(u8 column)
{
    return gMenu.columnXCoords[column];
}

void Menu_PrintItems(u8 left, u8 top, u8 menuItemCount, const void * menuItems)
{
    u8 i;

    for (i = 0; i < menuItemCount; i++)
        Menu_PrintText(((const struct MenuAction *)menuItems)[i].text, left, top + 2 * i);
}

void Menu_PrintItemsReordered(u8 left, u8 top, u8 menuItemCount, const void * menuItems, const u8 *order)
{
    u8 i;

    for (i = 0; i < menuItemCount; i++)
        Menu_PrintText(((const struct MenuAction *)menuItems)[order[i]].text, left, top + 2 * i);
}

void InitYesNoMenu(u8 left, u8 top)
{
    Menu_PrintItems(left + 2, top + 1, 2, gMenuYesNoItems);
    InitMenu(left + 1, top + 1, 2, 0);
}

void DisplayYesNoMenu(u8 left, u8 top)
{
    Menu_DrawStdWindowFrame(left, top, left + 6, top + 5);
    InitYesNoMenu(left, top);
}

s8 Menu_ProcessInputNoWrap_(void)
{
    return Menu_ProcessInputNoWrap();
}

static const u8 sMenuYesText[] = _("はい");
static const u8 sMenuNoText[] = _("いいえ");

const struct MenuAction gMenuYesNoItems[] =
{
    { sMenuYesText, NULL },
    { sMenuNoText, NULL },
};

