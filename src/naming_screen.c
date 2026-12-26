#define STRING_UTIL_NEED_DECIMAL_HELPER

#include "global.h"
#include "naming_screen.h"
#include "data.h"
#include "graphics.h"
#include "field_effect.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "util.h"
#include "ewram.h"

#define KEYBOARD_BUTTON_COLUMN 0x13

const u32 sNamingScreenMenu_Gfx[] = INCBIN_U32("graphics/naming_screen/menu.4bpp");
const u32 sNamingScreenBackButtonTiles[] = INCBIN_U32("graphics/naming_screen/back_button.4bpp");
const u32 sNamingScreenRightPointingTriangleTiles[] = INCBIN_U32("graphics/naming_screen/right_pointing_triangle.4bpp");
const u32 sNamingScreenOkButtonTiles[] = INCBIN_U32("graphics/naming_screen/ok_button.4bpp");
const u32 sNamingScreenUnderscoreTiles[] = INCBIN_U32("graphics/naming_screen/underscore.4bpp");
const u32 sNamingScreenChangeKeyboardBoxTiles[] = INCBIN_U32("graphics/naming_screen/change_keyboard_box.4bpp");
const u32 sNamingScreenChangeKeyboardButtonTiles[] = INCBIN_U32("graphics/naming_screen/change_keyboard_button.4bpp");
const u32 sNamingScreenLowerTextTiles[] = INCBIN_U32("graphics/naming_screen/lower_text.4bpp");
const u32 sNamingScreenUpperTextTiles[] = INCBIN_U32("graphics/naming_screen/upper_text.4bpp");
const u32 sNamingScreenOthersTextTiles[] = INCBIN_U32("graphics/naming_screen/others_text.4bpp");
const u32 sNamingScreenCursorTiles[] = INCBIN_U32("graphics/naming_screen/cursor.4bpp");
const u32 sNamingScreenActiveCursorSmallTiles[] = INCBIN_U32("graphics/naming_screen/active_cursor_small.4bpp");
const u32 sNamingScreenActiveCursorBigTiles[] = INCBIN_U32("graphics/naming_screen/active_cursor_big.4bpp");
const u8 sNamingScreenTilesPadding[0x20] = {0};
const u8 sSpriteImage_PCIcon0[] = INCBIN_U8("graphics/naming_screen/pc_icon/0.4bpp");
const u8 sSpriteImage_PCIcon1[] = INCBIN_U8("graphics/naming_screen/pc_icon/1.4bpp");

static struct NamingScreenData *const sNamingScreenData =
    (struct NamingScreenData *)gSharedMem;

extern const u16 sNamingScreenPalettes[][16];
extern const u16 sNamingScreenExtraTilemap[];
extern const u16 sNamingScreenLowerKeyboardTilemap[];
extern const u16 sNamingScreenUpperKeyboardTilemap[];
extern const u16 sNamingScreenOthersKeyboardTilemap[];

#define namingScreenDataPtr sNamingScreenData

extern const struct SubspriteTable sSubspriteTables_PageSwapFrame[];
extern const struct SubspriteTable sSubspriteTables_PageSwapText[];
extern const struct SubspriteTable sSubspriteTables_BackOkButton[];
extern const struct SubspriteTable sSubspriteTables_PCIcon[];
extern const struct SpriteTemplate sSpriteTemplate_PageSwapFrame;
extern const struct SpriteTemplate sSpriteTemplate_PageSwapButton;
extern const struct SpriteTemplate sSpriteTemplate_PageSwapText;
extern const struct SpriteTemplate sSpriteTemplate_BackButton;
extern const struct SpriteTemplate sSpriteTemplate_OkButton;
extern const struct SpriteTemplate sSpriteTemplate_Cursor;
extern const struct SpriteTemplate sSpriteTemplate_InputArrow;
extern const struct SpriteTemplate sSpriteTemplate_Underscore;
extern const struct SpriteTemplate sSpriteTemplate_PCIcon;
extern const struct SpriteSheet gNamingScreenSpriteSheets[];
extern const struct SpritePalette gNamingScreenSpritePalettes[];
void LoadMonIconPalettes(void);

static void CB2_LoadNamingScreen(void);
static void CB2_NamingScreen(void);
static void StoreNamingScreenParameters(u8, u8 *, u16, u16, u32, MainCallback);
static void NamingScreen_TurnOffScreen(void);
static void NamingScreen_Init(void);
static void NamingScreen_ClearVram(void);
static void NamingScreen_ClearOam(void);
static void NamingScreen_SetUpVideoRegs(void);
static void NamingScreen_SetUpWindow(void);
static void NamingScreen_ResetObjects(void);
static void LoadGfx(void);
static void CreateSprites(void);
static void CreateHelperTasks(void);
static void NamingScreen_InitDisplayMode(void);
static void Task_DoNothing(u8);
static void LoadMenuGraphics(void);
static void LoadSpriteSheetsAndPalettes(void);
static void DrawMessageBoxTilemap(void);
static void LoadKeyboardTilemaps(void);
static void DrawKeyboardPages(void);
static void DrawTextEntryHeader(void);
static void DrawTextEntry(void);
static void CreateCursorSprite(void);
static void CreatePageSwapButtonSprites(void);
static void CreateBackOkSprites(void);
static void CreateTextEntrySprites(void);
static void CreateInputTargetIcon(void);
static void CreateInputHandlerTask(void);
static void CreateButtonFlashTask(void);
static void CreateNamingScreenTask(void);
static void Task_NamingScreen(u8);
static void SetInputState(u8);
static void SetCursorFlashing(u8);
static bool8 HandleKeyboardEvent(void);
static bool8 IsCursorAnimFinished(void);
static void MoveCursorToOKButton(void);
static void StartPageSwapButtonAnim(void);
static void StartPageSwapAnim(void);
static void SetCursorInvisibility(u8);
static void TryStartButtonFlash(u8, u8, u8);
static bool8 IsPageSwapAnimNotInProgress(void);
static void DrawNextKeyboardPage(void);
static void GetCursorPos(s16 *, s16 *);
static void SetCursorPos(s16, s16);
static void DrawNextKeyboardPageImmediately(void);
static void SaveInputText(void);
static void DisplaySentToPCMessage(void);
static u8 GetKeyRoleAtCursorPos(void);
static u8 SwapKeyboardPage(void);
static void DeleteTextCharacter(void);
static void CycleLastKanaDiacritics(void);
static u8 GetInputEvent(void);
static bool8 AddTextCharacter(void);
static void SquishCursor(void);
static void Task_HandlePageSwapAnim(u8);
static void SetPageSwapButtonGfx(u8, struct Sprite *, struct Sprite *);
static u8 GetTextCaretPosition(void);
static u8 GetCharAtKeyboardPos(s16, s16);
static bool8 TryApplyDakutenToLastCharacter(void);
static bool8 TryApplyHandakutenToLastCharacter(void);
static void BufferCharacter(u8);
static bool8 IsDakutenKana(u8);
static bool8 CanApplyHandakutenToKana(u8);
static void ApplyHandakutenToKana(u8, u8);
static void RemoveDakutenFromKana(u8, u8);
static bool8 IsHandakutenKana(u8);
static void RemoveHandakutenFromKana(u8, u8);
static void ApplyDakutenToKana(u8, u8);
static bool8 CanApplyDakutenToKana(u8);
static void LoadMenuTiles(void);
static void LoadMenuPalettes(void);
static void CopyKeyboardTilemap(u16 *, const u16 *);
static void NamingScreen_SetPageTilemap(u8, u8);
static void PrintKeyboardCharacters(u8);

void DoNamingScreen(u8 templateNum, u8 *destBuffer, u16 speciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    StoreNamingScreenParameters(templateNum, destBuffer, speciesOrPlayerGender, monGender, monPersonality, returnCallback);
    SetMainCallback2(CB2_LoadNamingScreen);
}

static void CB2_LoadNamingScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        NamingScreen_TurnOffScreen();
        NamingScreen_Init();
        gMain.state++;
        break;
    case 1:
        NamingScreen_ClearVram();
        gMain.state++;
        break;
    case 2:
        NamingScreen_ClearOam();
        gMain.state++;
        break;
    case 3:
        NamingScreen_SetUpVideoRegs();
        gMain.state++;
        break;
    case 4:
        NamingScreen_SetUpWindow();
        gMain.state++;
        break;
    case 5:
        NamingScreen_ResetObjects();
        gMain.state++;
        break;
    case 6:
        LoadGfx();
        gMain.state++;
        break;
    case 7:
        CreateSprites();
        CreateHelperTasks();
        NamingScreen_InitDisplayMode();
        SetMainCallback2(CB2_NamingScreen);
        break;
    }
}

static void CB2_NamingScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_NamingScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    REG_BG1VOFS = namingScreenDataPtr->bg1vOffset;
    REG_BG2VOFS = namingScreenDataPtr->bg2vOffset;
    REG_BG1CNT &= 0xFFF0;
    REG_BG1CNT |= namingScreenDataPtr->bg1Priority;
    REG_BG2CNT &= 0xFFF0;
    REG_BG2CNT |= namingScreenDataPtr->bg2Priority;
}

static void StoreNamingScreenParameters(u8 templateNum, u8 *destBuffer, u16 speciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    struct Task *task;

    //Create a task that does nothing, and use it as a temporary space to store parameters
    task = &gTasks[CreateTask(Task_DoNothing, 0xFF)];
    task->data[0] = templateNum;
    task->data[1] = speciesOrPlayerGender;
    task->data[2] = monGender;
    task->data[3] = monPersonality >> 16;
    task->data[4] = monPersonality;
    StoreWordInTwoHalfwords(&task->data[5], (u32)destBuffer);
    StoreWordInTwoHalfwords(&task->data[7], (u32)returnCallback);
}

static void GetNamingScreenParameters(void)
{
    u8 taskId;
    struct Task *task;

    taskId = FindTaskIdByFunc(Task_DoNothing);
    task = &gTasks[taskId];
    namingScreenDataPtr->templateNum = task->data[0];
    namingScreenDataPtr->speciesOrPlayerGender = task->data[1];
    namingScreenDataPtr->monGender = task->data[2];
    namingScreenDataPtr->monPersonality = (task->data[3] << 16) | (u16)task->data[4];
    LoadWordFromTwoHalfwords(&task->data[5], (u32 *)&namingScreenDataPtr->destBuffer);
    LoadWordFromTwoHalfwords(&task->data[7], (u32 *)&namingScreenDataPtr->returnCallback);
    DestroyTask(taskId);
}

static void Task_DoNothing(u8 taskId)
{
}

static void NamingScreen_TurnOffScreen(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    REG_DISPCNT = 0;
}

static void NamingScreen_InitDisplayMode(void)
{
    u16 savedIme;

    SetVBlankCallback(VBlankCB_NamingScreen);
    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

static void NamingScreen_ClearVram(void)
{
    DmaFill16Large(3, 0, (void *)VRAM, 0x10000, 0x1000);
}

static void NamingScreen_ClearOam(void)
{
    DmaClear16(3, (void *)OAM, 0x400);
}

static void NamingScreen_SetUpVideoRegs(void)
{
    REG_BG0CNT = 0;
    REG_BG1CNT = 0;
    REG_BG2CNT = 0;
    REG_BG3CNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(16) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(17) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(18) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BLDCNT = 0x640;
    REG_BLDALPHA = 0x80C;
}

static const struct NamingScreenTemplate *const sNamingScreenTemplates[];  //forward declaration

static void NamingScreen_Init(void)
{
    GetNamingScreenParameters();
    namingScreenDataPtr->state = 0;
    namingScreenDataPtr->bg1vOffset = 0;
    namingScreenDataPtr->bg2vOffset = 0;
    namingScreenDataPtr->bg1Priority = BGCNT_PRIORITY(1);
    namingScreenDataPtr->bg2Priority = BGCNT_PRIORITY(2);
    namingScreenDataPtr->bgToReveal = 0;
    namingScreenDataPtr->bgToHide = 1;
    namingScreenDataPtr->template = sNamingScreenTemplates[namingScreenDataPtr->templateNum];
    namingScreenDataPtr->currentPage = namingScreenDataPtr->template->initialPage;
    namingScreenDataPtr->nameLeftOffset = 14 - namingScreenDataPtr->template->maxChars / 2;
    namingScreenDataPtr->keyRepeatStartDelayCopy = gKeyRepeatStartDelay;
    memset(namingScreenDataPtr->textBuffer, 0xFF, sizeof(namingScreenDataPtr->textBuffer));
    if (namingScreenDataPtr->template->copyExistingString)
        StringCopy(namingScreenDataPtr->textBuffer, namingScreenDataPtr->destBuffer);
    gKeyRepeatStartDelay = 16;
}

static void NamingScreen_SetUpWindow(void)
{
    Text_LoadWindowTemplate(15);
    InitMenuWindow(15);
}

static void NamingScreen_ResetObjects(void)
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
}

static void LoadGfx(void)
{
    LoadMenuGraphics();
    LoadSpriteSheetsAndPalettes();
    DrawMessageBoxTilemap();
    LoadKeyboardTilemaps();
    DrawKeyboardPages();
    DrawTextEntryHeader();
    DrawTextEntry();
}

static void CreateSprites(void)
{
    CreateCursorSprite();
    CreatePageSwapButtonSprites();
    CreateBackOkSprites();
    CreateTextEntrySprites();
    CreateInputTargetIcon();
}

static void CreateHelperTasks(void)
{
    CreateInputHandlerTask();
    CreateButtonFlashTask();
    CreateNamingScreenTask();
}

//--------------------------------------------------
// Naming screen main
//--------------------------------------------------

static bool8 MainState_FadeIn(struct Task *);
static bool8 MainState_WaitFadeIn(struct Task *);
static bool8 MainState_HandleInput(struct Task *);
static bool8 MainState_MoveToOKButton(struct Task *);
static bool8 MainState_StartPageSwap(struct Task *);
static bool8 MainState_WaitPageSwap(struct Task *);
static bool8 MainState_PressedOKButton(struct Task *);
static bool8 MainState_WaitSentToPCMessage(struct Task *);
static bool8 MainState_FadeOut(struct Task *);
static bool8 MainState_Exit(struct Task *);

static bool8 (*const sMainStateFuncs[])(struct Task *) =
{
    MainState_FadeIn,
    MainState_WaitFadeIn,
    MainState_HandleInput,
    MainState_MoveToOKButton,
    MainState_StartPageSwap,
    MainState_WaitPageSwap,
    MainState_PressedOKButton,
    MainState_WaitSentToPCMessage,
    MainState_FadeOut,
    MainState_Exit,
};

static void CreateNamingScreenTask(void)
{
    u8 taskId;

    taskId = CreateTask(Task_NamingScreen, 2);
    Task_NamingScreen(taskId);
}

static void Task_NamingScreen(u8 taskId)
{
    while (sMainStateFuncs[namingScreenDataPtr->state](&gTasks[taskId]) != 0)
        ;
}

static bool8 MainState_FadeIn(struct Task *task)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
    namingScreenDataPtr->state++;
    return 0;
}

static bool8 MainState_WaitFadeIn(struct Task *task)
{
    if (!gPaletteFade.active)
    {
        SetInputState(INPUT_STATE_ENABLED);
        SetCursorFlashing(1);
        namingScreenDataPtr->state++;
    }
    return FALSE;
}

static bool8 MainState_HandleInput(struct Task *task)
{
    return HandleKeyboardEvent();
}

static bool8 MainState_MoveToOKButton(struct Task *task)
{
    if (IsCursorAnimFinished())
    {
        SetInputState(INPUT_STATE_ENABLED);
        MoveCursorToOKButton();
        namingScreenDataPtr->state = MAIN_STATE_HANDLE_INPUT;
    }
    return FALSE;
}

static bool8 MainState_StartPageSwap(struct Task *task)
{
    SetInputState(INPUT_STATE_DISABLED);
    StartPageSwapButtonAnim();
    StartPageSwapAnim();
    SetCursorInvisibility(1);
    TryStartButtonFlash(0, 0, 1);
    PlaySE(SE_WIN_OPEN);
    namingScreenDataPtr->state = MAIN_STATE_WAIT_PAGE_SWAP;
    return FALSE;
}

static bool8 MainState_WaitPageSwap(struct Task *task)
{
    if (IsPageSwapAnimNotInProgress())
    {
        namingScreenDataPtr->state = MAIN_STATE_HANDLE_INPUT;
        namingScreenDataPtr->currentPage++;
        namingScreenDataPtr->currentPage %= 3;
        DrawNextKeyboardPage();
        DrawNextKeyboardPageImmediately();
        SetInputState(INPUT_STATE_ENABLED);
        SetCursorInvisibility(0);
    }
    return FALSE;
}

static bool8 MainState_PressedOKButton(struct Task *task)
{
    SaveInputText();
    SetInputState(INPUT_STATE_DISABLED);
    SetCursorFlashing(0);
    TryStartButtonFlash(3, 0, 1);
    gKeyRepeatStartDelay = namingScreenDataPtr->keyRepeatStartDelayCopy;
    if (namingScreenDataPtr->templateNum == NAMING_SCREEN_TEMPLATE_MON_NAME
     && CalculatePlayerPartyCount() >= 6)
    {
        DisplaySentToPCMessage();
        namingScreenDataPtr->state = MAIN_STATE_UPDATE_SENT_TO_PC_MESSAGE;
        return FALSE;
    }
    else
    {
        namingScreenDataPtr->state = MAIN_STATE_BEGIN_FADE_OUT;
        return TRUE;  //Exit the naming screen
    }
}

static bool8 MainState_WaitSentToPCMessage(struct Task *task)
{
    if (Menu_UpdateWindowText())
        namingScreenDataPtr->state++;
    return FALSE;
}

static bool8 MainState_FadeOut(struct Task *task)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    namingScreenDataPtr->state++;
    return FALSE;
}

static bool8 MainState_Exit(struct Task *task)
{
    if (!gPaletteFade.active)
        SetMainCallback2(namingScreenDataPtr->returnCallback);
    return FALSE;
}

//--------------------------------------------------
// Keyboard handling
//--------------------------------------------------

enum
{
    KEY_ROLE_CHAR,
    KEY_ROLE_PAGE,
    KEY_ROLE_BACKSPACE,
    KEY_ROLE_OK,
};


static bool8 KeyboardKeyHandler_Character(u8);
static bool8 KeyboardKeyHandler_Page(u8);
static bool8 KeyboardKeyHandler_Backspace(u8);
static bool8 KeyboardKeyHandler_OK(u8);

static bool8 (*const sKeyboardKeyHandlers[])(u8) =
{
    KeyboardKeyHandler_Character,
    KeyboardKeyHandler_Page,
    KeyboardKeyHandler_Backspace,
    KeyboardKeyHandler_OK,
};

static bool8 HandleKeyboardEvent(void)
{
    u8 event = GetInputEvent();
    u8 keyRole = GetKeyRoleAtCursorPos();

    if (event == KBEVENT_PRESSED_SELECT)
        return SwapKeyboardPage();
    else if (event == KBEVENT_PRESSED_B)
    {
        DeleteTextCharacter();
        return FALSE;
    }
    else if (event == 7)
    {
        CycleLastKanaDiacritics();
        return FALSE;
    }
    return sKeyboardKeyHandlers[keyRole](event);
}

static bool8 KeyboardKeyHandler_Character(u8 event)
{
    TryStartButtonFlash(3, 0, 0);
    if (event == KBEVENT_PRESSED_A)
    {
        u8 var = AddTextCharacter();

        SquishCursor();
        if (var)
        {
            SetInputState(INPUT_STATE_DISABLED);
            namingScreenDataPtr->state = MAIN_STATE_MOVE_TO_OK_BUTTON;
        }
    }
    return FALSE;
}

static bool8 KeyboardKeyHandler_Page(u8 event)
{
    TryStartButtonFlash(0, 1, 0);
    if (event == KBEVENT_PRESSED_A)
        return SwapKeyboardPage();
    else
        return FALSE;
}

static bool8 KeyboardKeyHandler_Backspace(u8 event)
{
    TryStartButtonFlash(1, 1, 0);
    if (event == KBEVENT_PRESSED_A)
        DeleteTextCharacter();
    return FALSE;
}

static bool8 KeyboardKeyHandler_OK(u8 event)
{
    TryStartButtonFlash(2, 1, 0);
    if (event == KBEVENT_PRESSED_A)
    {
        PlaySE(SE_SELECT);
        namingScreenDataPtr->state = MAIN_STATE_6;
        return TRUE;
    }
    else
        return FALSE;
}

static bool8 SwapKeyboardPage(void)
{
    namingScreenDataPtr->state = MAIN_STATE_START_PAGE_SWAP;
    return TRUE;
}

//--------------------------------------------------
// Input handling
//--------------------------------------------------

enum
{
    FNKEY_CASE,
    FNKEY_BACK,
    FNKEY_OK,
};

#define tState data[0]
#define tKeyboardEvent data[1]
#define tKbFunctionKey data[2]

static void Input_Disabled(struct Task *);
static void Input_Enabled(struct Task *);

static void (*const sInputStateFuncs[])(struct Task *) =
{
    Input_Disabled,
    Input_Enabled,
};

static void Task_HandleInput(u8);
static void HandleDpadMovement(struct Task *);

static void CreateInputHandlerTask(void)
{
    CreateTask(Task_HandleInput, 1);
}

static u8 GetInputEvent(void)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    return gTasks[taskId].tKeyboardEvent;
}

static void SetInputState(u8 state)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    gTasks[taskId].tState = state;
}

static void Task_HandleInput(u8 taskId)
{
    sInputStateFuncs[gTasks[taskId].tState](&gTasks[taskId]);
}

static void Input_Disabled(struct Task *task)
{
    task->tKeyboardEvent = 0;
}

static void Input_Enabled(struct Task *task)
{
    task->tKeyboardEvent = 0;
    if (JOY_NEW(A_BUTTON))
    {
        task->tKeyboardEvent = KBEVENT_PRESSED_A;
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        task->tKeyboardEvent = KBEVENT_PRESSED_B;
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        task->tKeyboardEvent = KBEVENT_PRESSED_SELECT;
        return;
    }
    if (JOY_NEW(START_BUTTON))
    {
        task->tKeyboardEvent = KBEVENT_PRESSED_START;
        MoveCursorToOKButton();
        return;
    }
    if (JOY_NEW(R_BUTTON))
    {
        task->tKeyboardEvent = KBEVENT_PRESSED_R;
        return;
    }
    HandleDpadMovement(task);
}

static void HandleDpadMovement(struct Task *task)
{
    s16 dpadDeltaX[] = {0, 0, 0, -1, 1};
    s16 dpadDeltaY[] = {0, -1, 1, 0, 0};
    s16 rowMap4To3[] = {0, 1, 1, 2};
    s16 rowMap3To4[] = {0, 0, 3};
    s16 cursorX;
    s16 cursorY;
    u8 dpadDir;
    s16 prevCursorX;

    GetCursorPos(&cursorX, &cursorY);
    dpadDir = 0;
    if (JOY_REPT(DPAD_UP))
        dpadDir = 1;
    if (JOY_REPT(DPAD_DOWN))
        dpadDir = 2;
    if (JOY_REPT(DPAD_LEFT))
        dpadDir = 3;
    if (JOY_REPT(DPAD_RIGHT))
        dpadDir = 4;

    //Get new cursor position
    prevCursorX = cursorX;
    cursorX += dpadDeltaX[dpadDir];
    cursorY += dpadDeltaY[dpadDir];

    //Wrap cursor position in the X direction
    if (cursorX < 0)
        cursorX = KEYBOARD_BUTTON_COLUMN;
    if (cursorX > KEYBOARD_BUTTON_COLUMN)
        cursorX = 0;

    //Handle cursor movement in X direction
    if (dpadDeltaX[dpadDir] != 0)
    {
        if (namingScreenDataPtr->currentPage != PAGE_OTHERS)
        {
            if (cursorX == KEYBOARD_BUTTON_COLUMN - 1)
            {
                if (dpadDeltaX[dpadDir] > 0)
                    cursorX++;
                else
                    cursorX--;
            }
        }

        if (cursorX == KEYBOARD_BUTTON_COLUMN)
        {
            //We are now on the last column
            task->tKbFunctionKey = cursorY;
            cursorY = rowMap4To3[cursorY];
        }
        else if (prevCursorX == KEYBOARD_BUTTON_COLUMN)
        {
            if (cursorY == 1)
                cursorY = task->tKbFunctionKey;
            else
                cursorY = rowMap3To4[cursorY];
        }
    }

    if (cursorX == KEYBOARD_BUTTON_COLUMN)
    {
        //There are only 3 keys on the last column, unlike the others,
        //so wrap Y accordingly
        if (cursorY < 0)
            cursorY = 2;
        if (cursorY > 2)
            cursorY = 0;
        if (cursorY == 0)
            task->tKbFunctionKey = FNKEY_BACK;
        else if (cursorY == 2)
            task->tKbFunctionKey = FNKEY_OK;
    }
    else
    {
        if (cursorY < 0)
            cursorY = 3;
        if (cursorY > 3)
            cursorY = 0;
    }
    SetCursorPos(cursorX, cursorY);
}

#undef tState
#undef tKeyboardEvent
#undef tKbFunctionKey

//--------------------------------------------------
//
//--------------------------------------------------

static void Task_UpdateButtonFlash(u8);
static u16 GetButtonPalOffset(u8);
static void RestoreButtonColor(u8);
static void StartButtonFlash(struct Task *, u8, u8);

static void CreateButtonFlashTask(void)
{
    u8 taskId;

    taskId = CreateTask(Task_UpdateButtonFlash, 3);
    gTasks[taskId].data[0] = 3;
}

static void TryStartButtonFlash(u8 a, u8 b, u8 c)
{
    struct Task *task = &gTasks[FindTaskIdByFunc(Task_UpdateButtonFlash)];

    if (a == task->data[0] && c == 0)
    {
        task->data[1] = b;
        task->data[2] = 1;
        return;
    }
    if (a == 3 && task->data[1] == 0 && c == 0)
        return;
    if (task->data[0] != 3)
        RestoreButtonColor(task->data[0]);
    StartButtonFlash(task, a, b);
}

static void Task_UpdateButtonFlash(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (task->data[0] == 3 || task->data[2] == 0)
        return;
    MultiplyInvertedPaletteRGBComponents(GetButtonPalOffset(task->data[0]), task->data[3], task->data[3], task->data[3]);
    if (task->data[5] != 0)
    {
        task->data[5]--;
        if (task->data[5] != 0)
            return;
    }
    task->data[5] = 2;
    task->data[3] += task->data[4];
    if (task->data[3] == 16)
        task->data[4] = -task->data[4];
    else if (task->data[3] == 0)
    {
        task->data[2] = task->data[1];
        task->data[4] = -task->data[4];
    }
}

static u16 GetButtonPalOffset(u8 a)
{
    const u16 arr[] =
    {
        IndexOfSpritePaletteTag(4) * 16 + 0x10E,
        IndexOfSpritePaletteTag(6) * 16 + 0x10C,
        IndexOfSpritePaletteTag(6) * 16 + 0x10E,
    };

    return arr[a];
}

static void RestoreButtonColor(u8 a)
{
    u16 index = GetButtonPalOffset(a);

    gPlttBufferFaded[index] = gPlttBufferUnfaded[index];
}

static void StartButtonFlash(struct Task *task, u8 b, u8 c)
{
    task->data[0] = b;
    task->data[1] = c;
    task->data[2] = 1;
    task->data[3] = 15;
    task->data[4] = 1;
    task->data[5] = 0;
}

//--------------------------------------------------
// Page Swap
//--------------------------------------------------

#define tState data[0]
#define tFrameCount data[1]

static bool8 PageSwapAnimState_Init(struct Task *);
static bool8 PageSwapAnimState_1(struct Task *);
static bool8 PageSwapAnimState_2(struct Task *);
static bool8 PageSwapAnimState_Done(struct Task *);

static bool8 (*const sPageSwapAnimStateFuncs[])(struct Task *) =
{
    PageSwapAnimState_Init,
    PageSwapAnimState_1,
    PageSwapAnimState_2,
    PageSwapAnimState_Done,
};

static void StartPageSwapAnim(void)
{
    u8 taskId;

    taskId = CreateTask(Task_HandlePageSwapAnim, 0);
    Task_HandlePageSwapAnim(taskId);
}

static bool8 IsPageSwapAnimNotInProgress(void)
{
    if (FindTaskIdByFunc(Task_HandlePageSwapAnim) == 0xFF)
        return TRUE;
    else
        return FALSE;
}

static void Task_HandlePageSwapAnim(u8 taskId)
{
    while (sPageSwapAnimStateFuncs[gTasks[taskId].tState](&gTasks[taskId]) != 0)
        ;
}

static bool8 PageSwapAnimState_Init(struct Task *task)
{
    namingScreenDataPtr->bg1vOffset = 0;
    namingScreenDataPtr->bg2vOffset = 0;
    task->tState++;
    return 0;
}

static bool8 PageSwapAnimState_1(struct Task *task)
{
    u16 *const arr[] =
    {
        &namingScreenDataPtr->bg2vOffset,
        &namingScreenDataPtr->bg1vOffset
    };

    task->tFrameCount += 4;
    *arr[namingScreenDataPtr->bgToReveal] = Sin(task->tFrameCount, 40);
    *arr[namingScreenDataPtr->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 64)
    {
        u8 temp = namingScreenDataPtr->bg1Priority;
        namingScreenDataPtr->bg1Priority = namingScreenDataPtr->bg2Priority;
        namingScreenDataPtr->bg2Priority = temp;
        task->tState++;
    }
    return 0;
}

static bool8 PageSwapAnimState_2(struct Task *task)
{
    u16 *const arr[] = {&namingScreenDataPtr->bg2vOffset, &namingScreenDataPtr->bg1vOffset};

    task->tFrameCount += 4;
    *arr[namingScreenDataPtr->bgToReveal] = Sin(task->tFrameCount, 40);
    *arr[namingScreenDataPtr->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 128)
    {
        u8 temp = namingScreenDataPtr->bgToReveal;

        namingScreenDataPtr->bgToReveal = namingScreenDataPtr->bgToHide;
        namingScreenDataPtr->bgToHide = temp;
        task->tState++;
    }
    return 0;
}

static bool8 PageSwapAnimState_Done(struct Task *task)
{
    DestroyTask(FindTaskIdByFunc(Task_HandlePageSwapAnim));
    return 0;
}

#undef tState
#undef tFrameCount

//--------------------------------------------------
// Cursor
//--------------------------------------------------

static void CreateCursorSprite(void)
{
    namingScreenDataPtr->cursorSpriteId = CreateSprite(&sSpriteTemplate_Cursor, 0, 0, 0);
    gSprites[namingScreenDataPtr->cursorSpriteId].oam.priority = 1;
    gSprites[namingScreenDataPtr->cursorSpriteId].oam.objMode = 1;
    gSprites[namingScreenDataPtr->cursorSpriteId].data[6] = 1;
    gSprites[namingScreenDataPtr->cursorSpriteId].data[6] = 2;
    SetCursorPos(0, 0);
}

static void SetCursorPos(s16 x, s16 y)
{
    struct Sprite *cursorSprite = &gSprites[namingScreenDataPtr->cursorSpriteId];

    cursorSprite->x = x * 8 + 28;
    cursorSprite->y = y * 16 + 80;
    cursorSprite->data[2] = cursorSprite->data[0];
    cursorSprite->data[3] = cursorSprite->data[1];
    cursorSprite->data[0] = x;
    cursorSprite->data[1] = y;
}

static void GetCursorPos(s16 *x, s16 *y)
{
    struct Sprite *cursorSprite = &gSprites[namingScreenDataPtr->cursorSpriteId];

    *x = cursorSprite->data[0];
    *y = cursorSprite->data[1];
}

static void MoveCursorToOKButton(void)
{
    SetCursorPos(KEYBOARD_BUTTON_COLUMN, 2);
}

static void SetCursorInvisibility(u8 a)
{
    gSprites[namingScreenDataPtr->cursorSpriteId].data[4] &= -256;
    gSprites[namingScreenDataPtr->cursorSpriteId].data[4] |= a;
    StartSpriteAnim(&gSprites[namingScreenDataPtr->cursorSpriteId], 0);
}

static void SetCursorFlashing(u8 a)
{
    gSprites[namingScreenDataPtr->cursorSpriteId].data[4] &= 0xFF;
    gSprites[namingScreenDataPtr->cursorSpriteId].data[4] |= a << 8;
}

static void SquishCursor(void)
{
    StartSpriteAnim(&gSprites[namingScreenDataPtr->cursorSpriteId], 1);
}

static bool8 IsCursorAnimFinished(void)
{
    return gSprites[namingScreenDataPtr->cursorSpriteId].animEnded;
}

static u8 GetKeyRoleAtCursorPos(void)
{
    const u8 keyRoles[] = {KEY_ROLE_PAGE, KEY_ROLE_BACKSPACE, KEY_ROLE_OK};
    s16 cursorX;
    s16 cursorY;

    GetCursorPos(&cursorX, &cursorY);
    if (cursorX < KEYBOARD_BUTTON_COLUMN)
        return KEY_ROLE_CHAR;
    else
        return keyRoles[cursorY];
}

void SpriteCB_Cursor(struct Sprite *sprite)
{
    if (sprite->animEnded)
        StartSpriteAnim(sprite, 0);
    sprite->invisible = (sprite->data[4] & 0xFF);
    if (sprite->data[0] == KEYBOARD_BUTTON_COLUMN)
        sprite->invisible = TRUE;
    if (sprite->invisible || (sprite->data[4] & 0xFF00) == 0
     || sprite->data[0] != sprite->data[2] || sprite->data[1] != sprite->data[3])
    {
        sprite->data[5] = 0;
        sprite->data[6] = 1;
        sprite->data[7] = 2;
    }
    sprite->data[7]--;
    if (sprite->data[7] == 0)
    {
        sprite->data[5] += sprite->data[6];
        if (sprite->data[5] == 16 || sprite->data[5] == 0)
            sprite->data[6] = -sprite->data[6];
        sprite->data[7] = 2;
    }
    if ((sprite->data[4] & 0xFF00) != 0)
    {
        s8 gb = sprite->data[5];
        s8 r = sprite->data[5] >> 1;
        u16 index = IndexOfSpritePaletteTag(5) * 16 + 0x0101;

        MultiplyInvertedPaletteRGBComponents(index, r, gb, gb);
    }
}

static void CreatePageSwapButtonSprites(void)
{
    u8 spriteId1;
    u8 spriteId2;
    u8 spriteId3;

    spriteId1 = CreateSprite(&sSpriteTemplate_PageSwapFrame, 0xCC, 0x50, 0);
    namingScreenDataPtr->pageIndicatorSpriteId = spriteId1;
    SetSubspriteTables(&gSprites[spriteId1], sSubspriteTables_PageSwapFrame);

    spriteId2 = CreateSprite(&sSpriteTemplate_PageSwapText, 0xCC, 0x4C, 1);
    gSprites[spriteId1].data[6] = spriteId2;
    SetSubspriteTables(&gSprites[spriteId2], sSubspriteTables_PageSwapText);

    spriteId3 = CreateSprite(&sSpriteTemplate_PageSwapButton, 0xCC, 0x4B, 2);
    gSprites[spriteId3].oam.priority = 1;
    gSprites[spriteId1].data[7] = spriteId3;
}

static void StartPageSwapButtonAnim(void)
{
    struct Sprite *sprite = &gSprites[namingScreenDataPtr->pageIndicatorSpriteId];

    sprite->data[0] = 2;
    sprite->data[1] = namingScreenDataPtr->currentPage;
}

static u8 PageSwapSprite_Init(struct Sprite *);
static u8 PageSwapSprite_Idle(struct Sprite *);
static u8 PageSwapSprite_SlideOff(struct Sprite *);
static u8 PageSwapSprite_SlideOn(struct Sprite *);

static u8 (*const sPageSwapSpriteFuncs[])(struct Sprite *) =
{
    PageSwapSprite_Init,
    PageSwapSprite_Idle,
    PageSwapSprite_SlideOff,
    PageSwapSprite_SlideOn,
};

void SpriteCB_PageSwap(struct Sprite *sprite)
{
    while (sPageSwapSpriteFuncs[sprite->data[0]](sprite) != 0)
        ;
}

static u8 PageSwapSprite_Init(struct Sprite *sprite)
{
    struct Sprite *sprite1 = &gSprites[sprite->data[6]];
    struct Sprite *sprite2 = &gSprites[sprite->data[7]];

    SetPageSwapButtonGfx(namingScreenDataPtr->currentPage, sprite1, sprite2);
    sprite->data[0]++;
    return 0;
}

static u8 PageSwapSprite_Idle(struct Sprite *sprite)
{
    return 0;
}

static u8 PageSwapSprite_SlideOff(struct Sprite *sprite)
{
    struct Sprite *r4 = &gSprites[sprite->data[6]];
    struct Sprite *r5 = &gSprites[sprite->data[7]];

    r4->y2++;
    if (r4->y2 > 7)
    {
        sprite->data[0]++;
        r4->y2 = -4;
        r4->invisible = TRUE;
        SetPageSwapButtonGfx(((u8)sprite->data[1] + 1) % 3, r4, r5);
    }
    return 0;
}

static u8 PageSwapSprite_SlideOn(struct Sprite *sprite)
{
    struct Sprite *r2 = &gSprites[sprite->data[6]];

    r2->invisible = FALSE;
    r2->y2++;
    if (r2->y2 >= 0)
    {
        r2->y2 = 0;
        sprite->data[0] = 1;
    }
    return 0;
}

static const u16 sPageSwapPalTags[] = {1, 3, 2};
static const u16 sPageSwapGfxTags[] = {4, 6, 5};
const s16 sCursorXOffsets[] = {0, -4, -2, -1};
const s16 sCursorYOffsets[] = {2, 3, 2, 1};

static void SetPageSwapButtonGfx(u8 a, struct Sprite *b, struct Sprite *c)
{
    c->oam.paletteNum = IndexOfSpritePaletteTag(sPageSwapPalTags[a]);
    b->sheetTileStart = GetSpriteTileStartByTag(sPageSwapGfxTags[a]);
    b->subspriteTableNum = a;
}

//

static void CreateBackOkSprites(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_BackButton, 0xCC, 0x6C, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTables_BackOkButton);

    spriteId = CreateSprite(&sSpriteTemplate_OkButton, 0xCC, 0x84, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTables_BackOkButton);
}

static void CreateTextEntrySprites(void)
{
    u8 spriteId;
    s16 left;
    u8 i;

    left = (namingScreenDataPtr->nameLeftOffset - 1) * 8 + 4;
    spriteId = CreateSprite(&sSpriteTemplate_InputArrow, left, 0x28, 0);
    gSprites[spriteId].oam.priority = 3;
    left = namingScreenDataPtr->nameLeftOffset * 8 + 4;
    for (i = 0; i < namingScreenDataPtr->template->maxChars; i++, left += 8)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Underscore, left, 0x2C, 0);
        gSprites[spriteId].oam.priority = 3;
        gSprites[spriteId].data[0] = i;
    }
}

void SpriteCB_InputArrow(struct Sprite *sprite)
{
    s16 arr[ARRAY_COUNT(sCursorXOffsets)];

    memcpy(arr, sCursorXOffsets, sizeof(arr));
    if (sprite->data[0] == 0 || --sprite->data[0] == 0)
    {
        sprite->data[0] = 8;
        sprite->data[1] = (sprite->data[1] + 1) & 3;
    }
    sprite->x2 = arr[sprite->data[1]];
}

void SpriteCB_Underscore(struct Sprite *sprite)
{
    s16 y[ARRAY_COUNT(sCursorYOffsets)];
    u8 pos;

    memcpy(y, sCursorYOffsets, sizeof(y));
    pos = GetTextCaretPosition();
    if (pos != (u8)sprite->data[0])
    {
        sprite->y2 = 0;
        sprite->data[1] = 0;
        sprite->data[2] = 0;
    }
    else
    {
        sprite->y2 = y[sprite->data[1]];
        sprite->data[2]++;
        if (sprite->data[2] > 8)
        {
            sprite->data[1] = (sprite->data[1] + 1) & ((s32)ARRAY_COUNT(y) - 1);
            sprite->data[2] = 0;
        }
    }
}

//

static void NamingScreen_NoIcon(void);
static void NamingScreen_CreatePlayerIcon(void);
static void NamingScreen_CreatePCIcon(void);
static void NamingScreen_CreateMonIcon(void);

static void (*const sIconFunctions[])(void) =
{
    NamingScreen_NoIcon,
    NamingScreen_CreatePlayerIcon,
    NamingScreen_CreatePCIcon,
    NamingScreen_CreateMonIcon,
};

const u8 gOtherText_SentToPC[] = _("{STR_VAR_1}は　パソコンへ　てんそうされた！{PAUSE_UNTIL_PRESS}");

static void CreateInputTargetIcon(void)
{
    sIconFunctions[namingScreenDataPtr->template->iconFunction]();
}

static void NamingScreen_NoIcon(void)
{
}

static void NamingScreen_CreatePlayerIcon(void)
{
    u8 rivalGfxId;
    u8 spriteId;

    rivalGfxId = GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, namingScreenDataPtr->speciesOrPlayerGender);
    spriteId = AddPseudoObjectEvent(rivalGfxId, SpriteCallbackDummy, 0x38, 0x18, 0);
    gSprites[spriteId].oam.priority = 3;
    StartSpriteAnim(&gSprites[spriteId], 4);
}

static void NamingScreen_CreatePCIcon(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_PCIcon, 0x34, 0x18, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTables_PCIcon);
    gSprites[spriteId].oam.priority = 3;
}

static void NamingScreen_CreateMonIcon(void)
{
    u8 spriteId;

    LoadMonIconPalettes();
    spriteId = CreateMonIcon(namingScreenDataPtr->speciesOrPlayerGender, SpriteCallbackDummy, 0x34, 0x18, 0, namingScreenDataPtr->monPersonality);
    gSprites[spriteId].oam.priority = 3;
}

static u8 GetTextCaretPosition(void)
{
    u8 i;

    for (i = 0; i < namingScreenDataPtr->template->maxChars; i++)
    {
        if (namingScreenDataPtr->textBuffer[i] == EOS)
            return i;
    }
    return namingScreenDataPtr->template->maxChars - 1;
}

static u8 GetPreviousTextCaretPosition(void)
{
    s8 i;

    for (i = namingScreenDataPtr->template->maxChars - 1; i > 0; i--)
    {
        if (namingScreenDataPtr->textBuffer[i] != EOS)
            return i;
    }
    return 0;
}

static void DeleteTextCharacter(void)
{
    u8 index;
    u8 var2;

    index = GetPreviousTextCaretPosition();
    namingScreenDataPtr->textBuffer[index] = 0;
    DrawTextEntry();
    namingScreenDataPtr->textBuffer[index] = EOS;
    var2 = GetKeyRoleAtCursorPos();
    if (var2 == 0 || var2 == 2)
        TryStartButtonFlash(1, 0, 1);
    PlaySE(SE_BALL);
}

static bool8 AddTextCharacter(void)
{
    s16 x;
    s16 y;
    u8 ch;
    bool8 inputApplied;

    GetCursorPos(&x, &y);
    ch = GetCharAtKeyboardPos(x, y);
    inputApplied = 1;
    if (ch == 0xFF)
        inputApplied = TryApplyDakutenToLastCharacter();
    else if (ch == 0xFE)
        inputApplied = TryApplyHandakutenToLastCharacter();
    else
        BufferCharacter(ch);
    DrawTextEntry();
    PlaySE(SE_SELECT);
    if (inputApplied)
    {
        if (GetPreviousTextCaretPosition() == namingScreenDataPtr->template->maxChars - 1)
            return TRUE;
    }
    return FALSE;
}

static void CycleLastKanaDiacritics(void)
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = namingScreenDataPtr->textBuffer[lastCharIndex];
    if (IsDakutenKana(lastChar))
    {
        if (CanApplyHandakutenToKana(lastChar))
            ApplyHandakutenToKana(lastChar, lastCharIndex);
        else
            RemoveDakutenFromKana(lastChar, lastCharIndex);
    }
    else
    {
        if (IsHandakutenKana(lastChar))
            RemoveHandakutenFromKana(lastChar, lastCharIndex);
        else
            ApplyDakutenToKana(lastChar, lastCharIndex);
    }
    DrawTextEntry();
    PlaySE(SE_SELECT);
}

static bool8 TryApplyDakutenToLastCharacter(void)
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = namingScreenDataPtr->textBuffer[lastCharIndex];
    if (CanApplyDakutenToKana(lastChar))
    {
        ApplyDakutenToKana(lastChar, lastCharIndex);
        return TRUE;
    }
    return FALSE;
}

static bool8 TryApplyHandakutenToLastCharacter(void)
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = namingScreenDataPtr->textBuffer[lastCharIndex];
    if (CanApplyHandakutenToKana(lastChar))
    {
        ApplyHandakutenToKana(lastChar, lastCharIndex);
        return TRUE;
    }
    return FALSE;
}

static void BufferCharacter(u8 ch)
{
    u8 index = GetTextCaretPosition();

    namingScreenDataPtr->textBuffer[index] = ch;
}

static bool8 IsDakutenKana(u8 ch)
{
    if ((ch >= 55 && ch <= 74)
     || (ch >= 135 && ch <= 139)
     || (ch >= 140 && ch <= 144)
     || (ch >= 145 && ch <= 149)
     || (ch >= 150 && ch <= 154))
        return TRUE;
    else
        return FALSE;
}

static bool8 IsHandakutenKana(u8 ch)
{
    if ((ch >= 75 && ch <= 79)
     || (ch >= 155 && ch <= 159))
        return TRUE;
    else
        return FALSE;
}

static bool8 CanApplyDakutenToKana(u8 ch)
{
    if ((ch >= 6 && ch <= 20)
     || (ch >= 26 && ch <= 30)
     || (ch >= 75 && ch <= 79)
     || (ch >= 86 && ch <= 100)
     || (ch >= 106 && ch <= 110)
     || (ch >= 155 && ch <= 159))
        return TRUE;
    else
        return FALSE;
}

static bool8 CanApplyHandakutenToKana(u8 ch)
{
    if ((ch >= 26 && ch <= 30)
     || (ch >= 70 && ch <= 74)
     || (ch >= 106 && ch <= 110)
     || (ch >= 150 && ch <= 154))
        return TRUE;
    else
        return FALSE;
}

static void ApplyDakutenToKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 6 && ch <= 10)
        modifiedChar = ch + 0x31;
    else if (ch >= 11 && ch <= 15)
        modifiedChar = ch + 0x31;
    else if (ch >= 16 && ch <= 20)
        modifiedChar = ch + 0x31;
    else if (ch >= 26 && ch <= 30)
        modifiedChar = ch + 0x2C;
    else if (ch >= 75 && ch <= 79)
        modifiedChar = ch + 0xFB;
    else if (ch >= 86 && ch <= 90)
        modifiedChar = ch + 0x31;
    else if (ch >= 91 && ch <= 95)
        modifiedChar = ch + 0x31;
    else if (ch >= 96 && ch <= 100)
        modifiedChar = ch + 0x31;
    else if (ch >= 106 && ch <= 110)
        modifiedChar = ch + 0x2C;
    else if (ch >= 155 && ch <= 159)
        modifiedChar = ch + 0xFB;
    namingScreenDataPtr->textBuffer[textIndex] = modifiedChar;
}

static void ApplyHandakutenToKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 26 && ch <= 30)
        modifiedChar = ch + 0x31;
    else if (ch >= 70 && ch <= 74)
        modifiedChar = ch + 5;
    else if (ch >= 106 && ch <= 110)
        modifiedChar = ch + 0x31;
    else if (ch >= 150 && ch <= 154)
        modifiedChar = ch + 5;
    namingScreenDataPtr->textBuffer[textIndex] = modifiedChar;
}

static void RemoveDakutenFromKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 55 && ch <= 59)
        modifiedChar = ch + 0xCF;
    else if (ch >= 60 && ch <= 64)
        modifiedChar = ch + 0xCF;
    else if (ch >= 65 && ch <= 69)
        modifiedChar = ch + 0xCF;
    else if (ch >= 70 && ch <= 74)
        modifiedChar = ch + 0xD4;
    else if (ch >= 135 && ch <= 139)
        modifiedChar = ch + 0xCF;
    else if (ch >= 140 && ch <= 144)
        modifiedChar = ch + 0xCF;
    else if (ch >= 145 && ch <= 149)
        modifiedChar = ch + 0xCF;
    else if (ch >= 150 && ch <= 154)
        modifiedChar = ch + 0xD4;
    namingScreenDataPtr->textBuffer[textIndex] = modifiedChar;
}

static void RemoveHandakutenFromKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 75 && ch <= 79)
        modifiedChar = ch + 0xCF;
    else if (ch >= 155 && ch <= 159)
        modifiedChar = ch + 0xCF;
    namingScreenDataPtr->textBuffer[textIndex] = modifiedChar;
}

static void SaveInputText(void)
{
    u8 i;

    for (i = 0; i < namingScreenDataPtr->template->maxChars; i++)
    {
        if (namingScreenDataPtr->textBuffer[i] != 0 && namingScreenDataPtr->textBuffer[i] != 0xFF)
        {
            StringCopyN(namingScreenDataPtr->destBuffer, namingScreenDataPtr->textBuffer, namingScreenDataPtr->template->maxChars + 1);
            break;
        }
    }
}

static void DisplaySentToPCMessage(void)
{
    StringCopy(gStringVar1, namingScreenDataPtr->destBuffer);
    StringExpandPlaceholders(gStringVar4, gOtherText_SentToPC);
    BasicInitMenuWindow(15);
    Menu_DisplayDialogueFrame();
    MenuPrintMessageDefaultCoords(gStringVar4);
}

static void LoadSpriteSheetsAndPalettes(void)
{
    LoadSpriteSheets(gNamingScreenSpriteSheets);
    LoadSpritePalettes(gNamingScreenSpritePalettes);
}

static void LoadMenuGraphics(void)
{
    LoadMenuTiles();
    LoadMenuPalettes();
}

static void LoadMenuTiles(void)
{
    DmaCopy16Defvars(3, sNamingScreenMenu_Gfx, (void *)(VRAM + gMenuMessageBoxContentTileOffset * 32), 0x800);
}

static void LoadMenuPalettes(void)
{
    LoadPalette(sNamingScreenPalettes, 0, 0x80);
}

static void DrawLowerKeyboard(u16 *);
static void DrawUpperKeyboard(u16 *);
static void DrawSymbolKeyboard(u16 *);

static void (*const sKeyboardTilemapCopyFuncs[][2])(u16 *) =
{
    {DrawUpperKeyboard, DrawLowerKeyboard},
    {DrawLowerKeyboard, DrawSymbolKeyboard},
    {DrawSymbolKeyboard, DrawUpperKeyboard},
};

static void LoadKeyboardTilemaps(void)
{
    u16 *const arr[] =
    {
        (u16 *)(VRAM + 0x8000),
        (u16 *)(VRAM + 0x8800),
    };

    sKeyboardTilemapCopyFuncs[namingScreenDataPtr->currentPage][0](arr[namingScreenDataPtr->bgToReveal]);
    sKeyboardTilemapCopyFuncs[namingScreenDataPtr->currentPage][1](arr[namingScreenDataPtr->bgToHide]);
}

static void DrawNextKeyboardPage(void)
{
    u16 *const arr[] =
    {
        (u16 *)(VRAM + 0x8000),
        (u16 *)(VRAM + 0x8800),
    };

    sKeyboardTilemapCopyFuncs[namingScreenDataPtr->currentPage][1](arr[namingScreenDataPtr->bgToHide]);
}

static void DrawLowerKeyboard(u16 *vramBuffer)
{
    CopyKeyboardTilemap(vramBuffer, sNamingScreenLowerKeyboardTilemap);
}

static void DrawUpperKeyboard(u16 *vramBuffer)
{
    CopyKeyboardTilemap(vramBuffer, sNamingScreenUpperKeyboardTilemap);
}

static void DrawSymbolKeyboard(u16 *vramBuffer)
{
    CopyKeyboardTilemap(vramBuffer, sNamingScreenOthersKeyboardTilemap);
}

static void DrawMessageBoxTilemap(void)
{
    CopyKeyboardTilemap((u16 *)(VRAM + 0x9000), sNamingScreenExtraTilemap);
}

static void CopyKeyboardTilemap(u16 *vramBuffer, const u16 *src)
{
    s16 i;
    s16 j;

    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 30; j++, src++)
        {
            vramBuffer[i * 32 + j] = *src + gMenuMessageBoxContentTileOffset;
        }
    }
}

static void DrawCurrentKeyboardPageTilemap(void)
{
    NamingScreen_SetPageTilemap(namingScreenDataPtr->currentPage, namingScreenDataPtr->bgToReveal);
}

static void DrawNextKeyboardPageTilemap(void)
{
    NamingScreen_SetPageTilemap((namingScreenDataPtr->currentPage + 1) % 3, namingScreenDataPtr->bgToHide);
}

static void NamingScreen_SetPageTilemap(u8 page, u8 bg)
{
    u16 *bgMaps[] = {(u16 *)0x06008000, (u16 *)0x06008800};
    u16 tileOffsets[] = {2, 1};

    if (page != PAGE_OTHERS)
    {
        u16 *tilemap = bgMaps[bg];

        tilemap[0x134] = (gMenuMessageBoxContentTileOffset + 0x3B) | (tileOffsets[page] << 12);
        tilemap[0x154] = (gMenuMessageBoxContentTileOffset + 0x3C) | (tileOffsets[page] << 12);
    }
}

static void PrintHiraganaKeyboard(void);
static void PrintKatakanaKeyboard(void);
static void PrintSymbolKeyboard(void);

static void (*const sKeyboardTextDrawFuncs[][2])(void) =
{
    PrintKatakanaKeyboard,
    PrintHiraganaKeyboard,
    PrintHiraganaKeyboard,
    PrintSymbolKeyboard,
    PrintSymbolKeyboard,
    PrintKatakanaKeyboard,
};

static const u16 sKeyboardTilemapIds[][2][2] =
{
    {
        {0x12, 0x13},
        {0x10, 0x11},
    },
    {
        {0x10, 0x11},
        {0x14, 0x15},
    },
    {
        {0x14, 0x15},
        {0x12, 0x13},
    },
};

static void NamingScreen_NoSpeciesName(void);
static void BufferSpeciesNameForTitle(void);

static void (*const sTemplateTitleFuncs[])(void) =
{
    NamingScreen_NoSpeciesName,
    NamingScreen_NoSpeciesName,
    BufferSpeciesNameForTitle,
    BufferSpeciesNameForTitle,
};

static void NamingScreen_NoGenderIcon(void);
static void DrawGenderIcon(void);

static void (*const sGenderIconDrawFuncs[])(void) =
{
    NamingScreen_NoGenderIcon,
    DrawGenderIcon,
};

static const u8 sKeyboardCharacters[][4][20];  //forward declaration

static u8 GetCharAtKeyboardPos(s16 a, s16 b)
{
    return sKeyboardCharacters[namingScreenDataPtr->currentPage][b][a];
}

static void DrawKeyboardPages(void)
{
    BasicInitMenuWindow((u32)sKeyboardTilemapIds[namingScreenDataPtr->currentPage][0][namingScreenDataPtr->bgToReveal]);
    sKeyboardTextDrawFuncs[namingScreenDataPtr->currentPage][0]();
    BasicInitMenuWindow((u32)sKeyboardTilemapIds[namingScreenDataPtr->currentPage][1][namingScreenDataPtr->bgToHide]);
    sKeyboardTextDrawFuncs[namingScreenDataPtr->currentPage][1]();
    DrawCurrentKeyboardPageTilemap();
    DrawNextKeyboardPageTilemap();
}

static void DrawNextKeyboardPageImmediately(void)
{
    BasicInitMenuWindow((u32)sKeyboardTilemapIds[namingScreenDataPtr->currentPage][1][namingScreenDataPtr->bgToHide]);
    sKeyboardTextDrawFuncs[namingScreenDataPtr->currentPage][1]();
    DrawNextKeyboardPageTilemap();
}

static void PrintHiraganaKeyboard(void)
{
    PrintKeyboardCharacters(1);
}

static void PrintKatakanaKeyboard(void)
{
    PrintKeyboardCharacters(0);
}

static void PrintSymbolKeyboard(void)
{
    PrintKeyboardCharacters(2);
}

static void PrintKeyboardCharacters(u8 page)  //print letters on page
{
    s16 i;
    s16 r5;

    for (i = 0, r5 = 9; i < 4; i++, r5 += 2)
        Menu_PrintText(sKeyboardCharacters[page][i], 3, r5);
}

static void DrawTextEntryHeader(void)
{
    BasicInitMenuWindow(22);
    sTemplateTitleFuncs[namingScreenDataPtr->templateNum]();
    sGenderIconDrawFuncs[namingScreenDataPtr->template->addGenderIcon]();
    Menu_PrintText(namingScreenDataPtr->template->title, 9, 2);
}

static void NamingScreen_NoSpeciesName(void)
{
}

static void BufferSpeciesNameForTitle(void)
{
    StringCopy(gStringVar1, gSpeciesNames[(s16)namingScreenDataPtr->speciesOrPlayerGender]);
}

static void NamingScreen_NoGenderIcon(void)
{
}

static void DrawGenderIcon(void)
{
    u8 genderSymbol[2] = _("♂");

    if ((s16)namingScreenDataPtr->monGender != MON_GENDERLESS)
    {
        if ((s16)namingScreenDataPtr->monGender == MON_FEMALE)
            genderSymbol[0] = 0xB6;  //female symbol
        Menu_PrintText(genderSymbol, 0x12, 4);
    }
}

static void DrawTextEntry(void)
{
    BasicInitMenuWindow(22);
    Menu_PrintText(namingScreenDataPtr->textBuffer, namingScreenDataPtr->nameLeftOffset, 4);
}

//--------------------------------------------------
// Forward-declared variables
//--------------------------------------------------

static const u8 sNamingScreenHeroNamePrompt[] = _("あなた の なまえは？");
static const u8 sNamingScreenBoxNamePrompt[] = _("ボックス の なまえは？");
static const u8 sNamingScreenMonNamePrompt[] = _("{STR_VAR_1} の ニックネームは？");

static const struct NamingScreenTemplate playerNamingScreenTemplate =
{
    .copyExistingString = 0,
    .maxChars = 5,
    .iconFunction = 1,
    .addGenderIcon = 0,
    .initialPage = 0,
    .title = sNamingScreenHeroNamePrompt,
};

static const struct NamingScreenTemplate pcBoxNamingTemplate =
{
    .copyExistingString = 0,
    .maxChars = 8,
    .iconFunction = 2,
    .addGenderIcon = 0,
    .initialPage = 0,
    .title = sNamingScreenBoxNamePrompt,
};

static const struct NamingScreenTemplate monNamingScreenTemplate =
{
    .copyExistingString = 0,
    .maxChars = POKEMON_NAME_DISP_LENGTH,
    .iconFunction = 3,
    .addGenderIcon = 1,
    .initialPage = 0,
    .title = sNamingScreenMonNamePrompt,
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[] =
{
    &playerNamingScreenTemplate,
    &pcBoxNamingTemplate,
    &monNamingScreenTemplate,
    &monNamingScreenTemplate,
};

static const u8 sKeyboardCharacters[][4][20] =
{
    {
        _("アイウエオ　ナニヌネノ　ヤユヨ！？　　"),
        _("カキクケコ　ハヒフヘホ　ワヲン　$\n　"),
        _("サシスセソ　マミムメモ　ャュョッー　　"),
        _("タチツテト　ラリルレロ　ァィゥェォ　　"),
    },
    {
        _("あいうえお　なにぬねの　やゆよ！？　　"),
        _("かきくけこ　はひふへほ　わをん　$\n　"),
        _("さしすせそ　まみむめも　ゃゅょっー　　"),
        _("たちつてと　らりるれろ　ぁぃぅぇぉ　　"),
    },
    {
        _("ABCDEFGHIJKLMNOPQRS"),
        _("TUVWXYZ　0123456789　"),
        _("abcdefghijklmnopqrs"),
        _("tuvwxyz　。·‥『』「」／♂♀　"),
    },
};

const struct OamData gOamData_AffineOff_ObjNormal_8x8_12 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 0,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct OamData gOamData_AffineOff_ObjNormal_16x16_7 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 1,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct OamData gOamData_AffineOff_ObjNormal_32x16_5 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};


const struct Subsprite sSubspriteTable_PageSwapFrame[] = {
    { -20, -16, ST_OAM_H_RECTANGLE, 1,   0, 1 },
    {  12, -16, ST_OAM_SQUARE, 0,   4, 1 },
    { -20,  -8, ST_OAM_H_RECTANGLE, 1,   5, 1 },
    {  12,  -8, ST_OAM_SQUARE, 0,   9, 1 },
    { -20,   0, ST_OAM_H_RECTANGLE, 1,  10, 1 },
    {  12,   0, ST_OAM_SQUARE, 0,  14, 1 },
    { -20,   8, ST_OAM_H_RECTANGLE, 1,  15, 1 },
    {  12,   8, ST_OAM_SQUARE, 0,  19, 1 }
};

const struct Subsprite sSubspriteTable_PageSwapTextCompact[] = {
    { -12,  -4, ST_OAM_SQUARE, 0,   0, 1 },
    {   4,  -4, ST_OAM_SQUARE, 0,   1, 1 }
};

const struct Subsprite sSubspriteTable_PageSwapText[] = {
    { -12,  -4, ST_OAM_H_RECTANGLE, 0,   0, 1 },
    {   4,  -4, ST_OAM_SQUARE, 0,   2, 1 }
};

const struct Subsprite sSubspriteTable_BackOkButton[] = {
    { -20, -12, ST_OAM_H_RECTANGLE, 1,   0, 1 },
    {  12, -12, ST_OAM_SQUARE, 0,   4, 1 },
    { -20,  -4, ST_OAM_H_RECTANGLE, 1,   5, 1 },
    {  12,  -4, ST_OAM_SQUARE, 0,   9, 1 },
    { -20,   4, ST_OAM_H_RECTANGLE, 1,  10, 1 },
    {  12,   4, ST_OAM_SQUARE, 0,  14, 1 }
};

const struct Subsprite sSubspriteTable_PCIcon[] = {
    {  -8, -12, ST_OAM_H_RECTANGLE, 0,   0, 3 },
    {  -8,  -4, ST_OAM_H_RECTANGLE, 0,   2, 3 },
    {  -8,   4, ST_OAM_H_RECTANGLE, 0,   4, 3 }
};

const struct SubspriteTable sSubspriteTables_PageSwapFrame[] = {
    { 8, sSubspriteTable_PageSwapFrame }
};

const struct SubspriteTable sSubspriteTables_PageSwapText[] = {
    { 2, sSubspriteTable_PageSwapTextCompact },
    { 2, sSubspriteTable_PageSwapText },
    { 2, sSubspriteTable_PageSwapTextCompact }
};

const struct SubspriteTable sSubspriteTables_BackOkButton[] = {
    { 6, sSubspriteTable_BackOkButton }
};

const struct SubspriteTable sSubspriteTables_PCIcon[] = {
    { 3, sSubspriteTable_PCIcon }
};

const struct SpriteFrameImage sSpriteImageTable_PCIcon[] = {
    { sSpriteImage_PCIcon0, 0xc0 },
    { sSpriteImage_PCIcon1, 0xc0 }
};

const union AnimCmd sAnim_NamingScreenStatic[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sAnim_CursorBlink[] = {
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_END
};

const union AnimCmd sAnim_PCIcon[] = {
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const sAnims_NamingScreenStatic[] = {
    sAnim_NamingScreenStatic
};

const union AnimCmd *const sAnims_CursorBlink[] = {
    sAnim_NamingScreenStatic,
    sAnim_CursorBlink
};

const union AnimCmd *const sAnims_PCIcon[] = {
    sAnim_PCIcon
};

const struct SpriteTemplate sSpriteTemplate_PageSwapFrame = {
    2, 4, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCB_PageSwap
};

const struct SpriteTemplate sSpriteTemplate_PageSwapButton = {
    3, 1, &gOamData_AffineOff_ObjNormal_32x16_5, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
};

const struct SpriteTemplate sSpriteTemplate_PageSwapText = {
    4, 4, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
};

const struct SpriteTemplate sSpriteTemplate_BackButton = {
    0, 6, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
};

const struct SpriteTemplate sSpriteTemplate_OkButton = {
    1, 6, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
};

const struct SpriteTemplate sSpriteTemplate_Cursor = {
    7, 5, &gOamData_AffineOff_ObjNormal_16x16_7, sAnims_CursorBlink, NULL, gDummySpriteAffineAnimTable, SpriteCB_Cursor
};

const struct SpriteTemplate sSpriteTemplate_InputArrow = {
    10, 3, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCB_InputArrow
};

const struct SpriteTemplate sSpriteTemplate_Underscore = {
    11, 3, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_NamingScreenStatic, NULL, gDummySpriteAffineAnimTable, SpriteCB_Underscore
};

const struct SpriteTemplate sSpriteTemplate_PCIcon = {
    0xFFFF, 0, &gOamData_AffineOff_ObjNormal_8x8_12, sAnims_PCIcon, sSpriteImageTable_PCIcon, gDummySpriteAffineAnimTable, SpriteCallbackDummy
};

const struct SpriteSheet gNamingScreenSpriteSheets[] = {
    { (const u8 *)sNamingScreenBackButtonTiles, 0x1E0, 0 },
    { (const u8 *)sNamingScreenOkButtonTiles, 0x1E0, 1 },
    { (const u8 *)sNamingScreenChangeKeyboardBoxTiles, 0x280, 2 },
    { (const u8 *)sNamingScreenChangeKeyboardButtonTiles, 0x100, 3 },
    { (const u8 *)sNamingScreenLowerTextTiles, 0x40, 4 },
    { (const u8 *)sNamingScreenUpperTextTiles, 0x40, 5 },
    { (const u8 *)sNamingScreenOthersTextTiles, 0x60, 6 },
    { (const u8 *)sNamingScreenCursorTiles, 0x80, 7 },
    { (const u8 *)sNamingScreenActiveCursorSmallTiles, 0x80, 8 },
    { (const u8 *)sNamingScreenActiveCursorBigTiles, 0x80, 9 },
    { (const u8 *)sNamingScreenRightPointingTriangleTiles, 0x20, 10 },
    { (const u8 *)sNamingScreenUnderscoreTiles, 0x20, 11 },
    {}
};

const u16 sNamingScreenPalettes[][16] = INCBIN_U16("graphics/naming_screen/menu_palettes.gbapal");

const struct SpritePalette gNamingScreenSpritePalettes[] = {
    {sNamingScreenPalettes[0], 0},
    {sNamingScreenPalettes[1], 1},
    {sNamingScreenPalettes[2], 2},
    {sNamingScreenPalettes[3], 3},
    {sNamingScreenPalettes[4], 4},
    {sNamingScreenPalettes[5], 5},
    {sNamingScreenPalettes[4], 6},
    {}
};

const u16 sNamingScreenExtraTilemap[] = INCBIN_U16("graphics/unknown/unknown_E86258.bin");
const u16 sNamingScreenLowerKeyboardTilemap[] = INCBIN_U16("graphics/naming_screen/lower_keyboard_map.bin");
const u16 sNamingScreenUpperKeyboardTilemap[] = INCBIN_U16("graphics/naming_screen/upper_keyboard_map.bin");
const u16 sNamingScreenOthersKeyboardTilemap[] = INCBIN_U16("graphics/naming_screen/others_keyboard_map.bin");

