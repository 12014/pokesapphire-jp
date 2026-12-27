#include "global.h"
#include "event_object_lock.h"
#include "main.h"
#include "menu.h"
#include "script.h"
#include "sound.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "text_window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

struct Menu
{
    u8 left;
    u8 top;
    s8 cursorPos;
    s8 minCursorPos;
    s8 maxCursorPos;
    u8 columns;
    u8 rows;
    u8 columnXCoords[7];
};

static void MultistepInitMenuWindowInternal(int, u16);
static void InitMenuWindowInternal(int, u16);
static bool8 IsGridCursorMovementClamped(void);
static u8 InitMenuGrid(u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 columns);
static void DrawMenuActionGridWindow(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns);
static void PrintMenuActionGridText(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns);
static struct Menu sMenu;

EWRAM_DATA struct Window gMenuWindow = {0};
EWRAM_DATA u8 gFiller_202E67C[0x6C] = {0};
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

void AppendToList(u8 *list, u8 *pos, u8 newEntry)
{
    list[*pos] = newEntry;
    (*pos)++;
}

void InitMenuWindow(int winTemplate)
{
    InitMenuWindowInternal(winTemplate, 1);
}

void MultistepInitMenuWindowBegin(int winTemplate)
{
    MultistepInitMenuWindowInternal(winTemplate, 1);
}

static void MultistepInitMenuWindowInternal(int templateId, u16 tileOffset)
{
    gMenuMultistepInitState = 0;
    gMenuTextTileOffset = tileOffset;
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(gMenuWindowPtr, templateId);
}

bool32 MultistepInitMenuWindowContinue(void)
{
    switch (gMenuMultistepInitState)
    {
    case 0:
        gMenuMultistepInitState++;
        return FALSE;
    case 1:
        gMenuTextWindowTileOffset = MultistepInitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
        goto next;
    case 2:
        if (!MultistepLoadFont())
            goto fail;
        goto next;
    case 3:
        gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    next:
        gMenuMultistepInitState++;
        return FALSE;
    case 4:
        TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
        gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
        return TRUE;
    default:
    fail:
        return FALSE;
    }
}

static void InitMenuWindowInternal(int winTemplate, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(gMenuWindowPtr, winTemplate);
    gMenuTextTileOffset = tileOffset;
    gMenuTextWindowTileOffset = InitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
    gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
}

void InitMenuWindowWithCustomTileOffsets(int winTemplate, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(gMenuWindowPtr, winTemplate);
    gMenuTextWindowTileOffset = tileOffset;
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
    gMenuTextTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
    gMenuMessageBoxContentTileOffset = InitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
}

void Menu_LoadStdFrameGraphicsOverrideStyle(u8 frameType)
{
    TextWindow_LoadStdFrameGraphicsOverrideStyle(gMenuWindowPtr, frameType);
}

void Menu_LoadStdFrameGraphics(void)
{
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
}

void BasicInitMenuWindow(int templateId)
{
    Text_InitWindowWithTemplate(gMenuWindowPtr, templateId);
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
    Text_BlankWindowRect(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_EraseScreen(void)
{
    Menu_EraseWindowRect(0, 0, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
}

void Menu_DrawStdWindowFrame(u8 left, u8 top, u8 right, u8 bottom)
{
    TextWindow_DrawStdFrame(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_PrintTextWithStdFrame(const u8 *str)
{
    Menu_DrawStdWindowFrame(2, 14, 28, DISPLAY_TILE_HEIGHT - 1);
    Menu_PrintText(str, 3, 15);
}

void Menu_PrintChar(u8 c, u8 left, u8 top)
{
    Text_InitWindowAndPrintChar(gMenuWindowPtr, c, gMenuTextTileOffset, left, top);
}

u16 Menu_GetWindowTilemapEntry(u8 x, u8 y)
{
    return Text_GetWindowTilemapEntry(gMenuWindowPtr, x, y);
}

void Menu_FillWindowBorder(u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    Text_FillWindowBorder(gMenuWindowPtr, tilemapEntry, left, top, right, bottom);
}

void Menu_DisplayDialogueFrame(void)
{
    TextWindow_DisplayDialogueFrame(gMenuWindowPtr);
}

void MenuPrintMessage(const u8 *str, u8 left, u8 top)
{
    Text_StartPrinter(gMenuWindowPtr, str, gMenuTextTileOffset, left, top);
}

void MenuPrintMessageDefaultCoords(const u8 *str)
{
    Text_StartPrinter(gMenuWindowPtr, str, gMenuTextTileOffset, 4, 15);
}

void Menu_SetText(const u8 *str)
{
    Text_SetWindowText(gMenuWindowPtr, str);
}

u8 Menu_UpdateWindowText(void)
{
    return Text_UpdateWindow(gMenuWindowPtr);
}

u8 Menu_PrintWindowSimple(void)
{
    return Text_PrintWindowSimple(gMenuWindowPtr);
}

void Menu_ClearWindowText(void)
{
    Text_ClearWindow(gMenuWindowPtr);
}

u8 InitMenu(u8 left, u8 top, u8 numChoices, u8 initialCursorPos)
{
    sMenu.left = left;
    sMenu.top = top;
    sMenu.minCursorPos = 0;
    sMenu.maxCursorPos = numChoices - 1;

    if (initialCursorPos < sMenu.minCursorPos || initialCursorPos > sMenu.maxCursorPos)
        initialCursorPos = sMenu.minCursorPos;

    sMenu.cursorPos = initialCursorPos;
    Menu_MoveCursor(MENU_CURSOR_DELTA_NONE);

    return initialCursorPos;
}

u8 Menu_MoveCursor(s8 cursorDelta)
{
    u8 cursorText[] = _("▶");

    Menu_BlankWindowRect(
        sMenu.left,
        sMenu.top + sMenu.cursorPos * 2,
        sMenu.left,
        sMenu.top + 1 + sMenu.cursorPos * 2);

    if (sMenu.cursorPos + cursorDelta < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else if (sMenu.cursorPos + cursorDelta > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else
        sMenu.cursorPos += cursorDelta;

    Menu_PrintText(cursorText, sMenu.left, sMenu.top + sMenu.cursorPos * 2);
    return sMenu.cursorPos;
}

u8 Menu_MoveCursorNoWrapAround(s8 cursorDelta)
{
    u8 cursorText[] = _("▶");

    Menu_BlankWindowRect(
        sMenu.left,
        sMenu.top + sMenu.cursorPos * 2,
        sMenu.left,
        sMenu.top + 1 + sMenu.cursorPos * 2);

    if (sMenu.cursorPos + cursorDelta < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else if (sMenu.cursorPos + cursorDelta > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else
        sMenu.cursorPos += cursorDelta;

    Menu_PrintText(cursorText, sMenu.left, sMenu.top + sMenu.cursorPos * 2);
    return sMenu.cursorPos;
}

u8 Menu_GetCursorPos(void)
{
    return sMenu.cursorPos;
}

s8 Menu_ProcessInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
        return MENU_B_PRESSED;

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        return MENU_NOTHING_CHOSEN;
    }

    return MENU_NOTHING_CHOSEN;
}

s8 Menu_ProcessInputNoWrap(void)
{
    u8 oldPos = sMenu.cursorPos;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
        return MENU_B_PRESSED;

    if (JOY_NEW(DPAD_UP))
    {
        if (oldPos != Menu_MoveCursorNoWrapAround(MENU_CURSOR_DELTA_UP))
            PlaySE(SE_SELECT);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (oldPos != Menu_MoveCursorNoWrapAround(MENU_CURSOR_DELTA_DOWN))
            PlaySE(SE_SELECT);
        return MENU_NOTHING_CHOSEN;
    }

    return MENU_NOTHING_CHOSEN;
}

u8 MoveMenuCursorInTwoColumns(s8 delta)
{
    u8 cursorText[] = _("▶");
    u8 menuHeight = (sMenu.maxCursorPos + 1) >> 1;

    Menu_BlankWindowRect(
        sMenu.left + 6 * (sMenu.cursorPos / menuHeight),
        sMenu.top + 2 * (sMenu.cursorPos % menuHeight),
        sMenu.left + 6 * (sMenu.cursorPos / menuHeight),
        sMenu.top + 1 + 2 * (sMenu.cursorPos % menuHeight));

    if (sMenu.cursorPos + delta < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else if (sMenu.cursorPos + delta > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else
        sMenu.cursorPos += delta;

    Menu_PrintText(
        cursorText,
        sMenu.left + 6 * (sMenu.cursorPos / menuHeight),
        sMenu.top + 2 * (sMenu.cursorPos % menuHeight));

    return sMenu.cursorPos;
}

static u8 MoveMenuCursorGridLayout(s8 delta)
{
    u8 cursorText[] = _("▶");

    if (sMenu.cursorPos + delta <= sMenu.maxCursorPos)
    {
        if (IsGridCursorMovementClamped() == TRUE)
            return sMenu.cursorPos;
    }
    else
    {
        return sMenu.cursorPos;
    }

    if ((sMenu.maxCursorPos + 1) / sMenu.columns == 0)
    {
        Menu_BlankWindowRect(
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + ((sMenu.cursorPos / sMenu.columns) % sMenu.rows) * 2,
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + 1 + ((sMenu.cursorPos / sMenu.columns) % sMenu.rows) * 2);
    }
    else
    {
        Menu_BlankWindowRect(
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + ((sMenu.cursorPos / sMenu.columns) % sMenu.rows) * 2,
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + 1 + (sMenu.cursorPos / sMenu.columns) * 2);
    }

    sMenu.cursorPos += delta;

    if ((sMenu.maxCursorPos + 1) / sMenu.columns == 0)
    {
        Menu_PrintText(
            cursorText,
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + ((sMenu.cursorPos / sMenu.columns) % sMenu.rows) * 2);
    }
    else
    {
        Menu_PrintText(
            cursorText,
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            sMenu.top + (sMenu.cursorPos / sMenu.columns) * 2);
    }

    return sMenu.cursorPos;
}

// Returns TRUE if the cursor is on an edge and cannot move in the pressed direction
static bool8 IsGridCursorMovementClamped(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        // is cursor on first row?
        if (sMenu.cursorPos < sMenu.columns)
            return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        // is cursor on last row?
        if (sMenu.cursorPos >= sMenu.maxCursorPos + 1 - sMenu.columns)
            return TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        // is cursor on first column?
        if ((sMenu.cursorPos - sMenu.cursorPos % sMenu.columns) % sMenu.columns == 1 // always false
         || sMenu.cursorPos == 0  // redundant
         || sMenu.cursorPos % sMenu.columns == 0)
            return TRUE;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        // is cursor on last column?
        if (sMenu.cursorPos % sMenu.columns == sMenu.columns - 1)
            return TRUE;
    }

    return FALSE;
}

static u8 InitMenuGrid(u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 columns)
{
    InitMenu(left, top, numChoices, initialCursorPos);
    sMenu.columns = columns;
    sMenu.rows = numChoices / columns;
    return initialCursorPos;
}

static void DrawMenuActionGridWindow(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 column, rowOffset, bottom;
    register s32 height asm("r0");
    register s32 sum asm("r1");
    u16 width = 0;

    for (column = 0; column < 7; column++)
        sMenu.columnXCoords[column] = 0;

    for (column = 0; column < columns; column++)
    {
        for (rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns)
        {
            width = StringLength(menuActions[column + rowOffset].text);
            if (sMenu.columnXCoords[column + 1] < width)
                sMenu.columnXCoords[column + 1] = width;
        }
    }

    for (column = 1; column < columns + 1; column++)
        sMenu.columnXCoords[column] += sMenu.columnXCoords[column - 1] + 2;

    sMenu.columnXCoords[columns] -= 2;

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

    Menu_DrawStdWindowFrame(left, top, left + sMenu.columnXCoords[columns] + 2, bottom);
}

static void PrintMenuActionGridText(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 column, rowOffset, row;
    u16 width = 0;

    for (column = 0; column < 7; column++)
        sMenu.columnXCoords[column] = 0;

    for (column = 0; column < columns; column++)
    {
        for (rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns)
        {
            width = StringLength(menuActions[column + rowOffset].text);
            if (sMenu.columnXCoords[column + 1] < width)
                sMenu.columnXCoords[column + 1] = width;
        }
    }

    for (column = 1; column < columns + 1; column++)
        sMenu.columnXCoords[column] += sMenu.columnXCoords[column - 1] + 2;

    sMenu.columnXCoords[columns] -= 2;

    for (column = 0; column < columns; column++)
    {
        for (row = 0, rowOffset = 0; column + rowOffset < itemCount; rowOffset += columns, row++)
            Menu_PrintText(menuActions[column + rowOffset].text, left + sMenu.columnXCoords[column % columns], top + 2 * row);
    }
}

void DrawMenuActionGrid(u8 left, u8 top, u8 itemCount, u8 initialCursorPos, const struct MenuAction menuActions[], u8 columns)
{
    DrawMenuActionGridWindow(left, top, itemCount, menuActions, columns);
    InitMenuGrid(left + 1, top + 1, itemCount, initialCursorPos, columns);
    PrintMenuActionGridText(left + 2, top + 1, itemCount, menuActions, columns);
}

s8 Menu_ProcessGridInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return Menu_GetCursorPos();
    }

    if (JOY_NEW(B_BUTTON))
    {
        return MENU_B_PRESSED;
    }

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        // Move up one whole row
        MoveMenuCursorGridLayout(-sMenu.columns);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        // Move down one whole column
        MoveMenuCursorGridLayout(sMenu.columns);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(MENU_CURSOR_DELTA_LEFT);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(MENU_CURSOR_DELTA_RIGHT);
        return MENU_NOTHING_CHOSEN;
    }

    return MENU_NOTHING_CHOSEN;
}

u8 Menu_GetColumnXCoord(u8 column)
{
    return sMenu.columnXCoords[column];
}

void PrintMenuActionTextsAtPos(u8 left, u8 top, u8 itemCount, const void *menuActions)
{
    u8 i;
    for (i = 0; i < itemCount; i++)
        Menu_PrintText(((const struct MenuAction *)menuActions)[i].text, left, top + 2 * i);
}

void PrintMenuActionTexts(u8 left, u8 top, u8 itemCount, const struct MenuAction *menuActions, const u8 *actionIds)
{
    u8 i;

    for (i = 0; i < itemCount; i++)
        Menu_PrintText(menuActions[actionIds[i]].text, left, top + 2 * i);
}

void InitYesNoMenu(u8 left, u8 top)
{
    PrintMenuActionTextsAtPos(left + 2, top + 1, 2, gMenuYesNoItems);
    InitMenu(left + 1, top + 1, 2, 0);
}

void DisplayYesNoMenu(u8 left, u8 top)
{
    Menu_DrawStdWindowFrame(left, top, left + 6, top + 5);
    InitYesNoMenu(left, top);
}

s8 Menu_ProcessYesNoInputNoWrap(void)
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
