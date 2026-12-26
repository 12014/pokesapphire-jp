#include "global.h"
#include "contest.h"
#include "data.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "main.h"
#include "menu.h"
#include "menu_cursor.h"
#include "move_relearner.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "trig.h"
#include "constants/songs.h"

extern u16 gSpecialVar_0x8004;
extern u16 gSpecialVar_0x8005;
extern u8 gTileBuffer[];

extern const struct WindowTemplate gMenuTextWindowTemplate;
extern const struct WindowTemplate gMoveTutorMenuFramesWindowTemplate;
extern const u8 *const gContestEffectStrings[];
extern const u8 gMoveDescriptions[][56];
extern const u8 *const gContestCategoryNames[];

struct JapaneseContestEffect
{
    u8 effectType;
    u8 appeal;
    u8 jam;
    u8 padding;
};

extern const struct JapaneseContestEffect gJapaneseContestEffects[] asm("gContestEffects");

#define MOVE_TUTOR_WINDOW_TEMPLATE 6
#define MOVE_TUTOR_MOVE_NAME_SIZE 8
#define MOVE_TUTOR_LIST_ROWS 6

static void InitMoveTutorMenuWaitFade(u8);
static void CB2_InitMoveTutorMenu(void);
static void CB2_MoveTutorMenu(void);
static void MoveTutorMain(void);
static void DrawLearnMoveMenuWindow(void);
static void DrawBattleMoveInfoHeaders(bool8);
static void ChangeToContestMoveInfoWindow(void);
static void DrawContestMoveInfoHeaders(bool8);
static void ChangeToBattleMoveInfoWindow(void);
static void ResetMoveTutorMenu(void);
static void InitMoveTutorMenuSprites(void);
static void InitMoveTutorMenuStrings(void);
static void HandleMoveTutorMenuInput(void);
static void DrawMoveSelectionWindow(void);
static void DrawMoveInfoWindow(bool8);
static void UpdateMoveTutorMenuCursorPosition(struct Sprite *);

struct MoveTutorMenu
{
    u8 state;
    u8 filler1;
    u8 unk2;
    u8 spriteIDs[20];
    u8 filler17;
    u8 cursorPos;
    u8 curMenuChoice;
    u8 numMenuChoices;
    u8 menuSelection;
    u8 previousCursorPos;
    bool8 redrawCursor;
    bool8 redrawMoveSelectionWindow;
    u16 movesToLearn[25];
    u8 moveNames[25][8];
    bool8 redrawMoveInfoWindow;
    bool8 showContestInfo;
    u8 partyMonIndex;
    u8 forgetMoveIndex;
};

static struct MoveTutorMenu *sMoveTutorMenu;

const u16 gMoveTutorMenuArrows_Pal[] = INCBIN_U16("graphics/move_tutor_menu/arrows.gbapal");

const u8 gMoveTutorMenuArrows_Gfx[] = INCBIN_U8("graphics/move_tutor_menu/arrows.4bpp");

const u8 gMoveTutorMenuWindowFrameDimensions[][4] =
{
    { 0,  0, 19, 13},
    {20,  0, 29, 13},
    { 2, 14, 27, 19},
};

static const u8 sBattleMoveInfoHeaderText[] = _("たたかうわざ");
static const u8 sContestMoveInfoHeaderText[] = _("コンテストわざ");
static const u8 sTypeHeaderText[] = _("タイプ／");
static const u8 sPPHeaderText[] = _("PP／");
static const u8 sPowerHeaderText[] = _("いりょく／");
static const u8 sAccuracyHeaderText[] = _("めいちゅう／");
static const u8 sAppealHeaderText[] = _("アピール");
static const u8 sJamHeaderText[] = _("ぼうがい");

struct MoveTutorMoveInfoHeaders
{
    const u8 *text;
    u8 left;
    u8 right;
    u16 index; // unused
};

const struct MoveTutorMoveInfoHeaders gMoveTutorMoveInfoHeaders[][5] =
{
    {
        {sBattleMoveInfoHeaderText,   7, 1, 0},
        {sTypeHeaderText,             1, 4, 1},
        {sPowerHeaderText,           11, 4, 2},
        {sPPHeaderText,               2, 6, 3},
        {sAccuracyHeaderText,        10, 6, 4},
    },
    {
        {sContestMoveInfoHeaderText,  7, 1, 0},
        {sTypeHeaderText,             1, 4, 5},
        {sAppealHeaderText,           1, 6, 7},
        {sJamHeaderText,             11, 6, 8},
        {NULL,                        0, 0, 0},
    },
};

static const u8 sMoveTutorTeachMoveQuestion[] = _("{STR_VAR_1}に　どのわざを　おぼえさせる？");
static const u8 sMoveTutorLearnMoveQuestion[] = _("{STR_VAR_2}を　おぼえさせますか？");
static const u8 sMoveTutorLearnedMove[] = _("{STR_VAR_1}は　あたらしく\n{STR_VAR_2}を　おぼえた！");
static const u8 sMoveTutorMovesFull[] = _("{STR_VAR_1}は　あたらしく　\n{STR_VAR_2}を　おぼえたい…！\pしかし　{STR_VAR_1}は　わざを　4つ\nおぼえているので　せいいっぱいだ！\p{STR_VAR_2}の　かわりに　ほかの　わざを\nわすれさせますか？");
static const u8 sMoveTutorGiveUpQuestion[] = _("それでは……　{STR_VAR_2}を\nおぼえるのを　あきらめますか？");
static const u8 sMoveTutorForgetMoveSequence[] = _("{PAUSE 32}1　{PAUSE 15}2の　{PAUSE 15}…{PAUSE 15}…{PAUSE 15}…　{PAUSE 15}{PLAY_SE SE_BALL_BOUNCE_1}ポカン！\p");
static const u8 sMoveTutorForgotMove[] = _("{STR_VAR_1}は　{STR_VAR_3}の　つかいかたを\nきれいに　わすれた！\pそして…！\p{STR_VAR_1}は　あたらしく\n{STR_VAR_2}を　おぼえた！");
static const u8 sMoveTutorDidNotLearnMove[] = _("{STR_VAR_1}は　{STR_VAR_2}を　おぼえずに　おわった！");
static const u8 sMoveTutorCancelLearnQuestion[] = _("{STR_VAR_1}に　わざを　おぼえさせるのを\nあきらめますか？");
static const u8 sMoveTutorChooseForgetMove[] = _("どの　わざを\nわすれさせたい？\p");
static const u8 sMoveTutorBackText[] = _("もどる");

static const u8 sMoveTutorArrowText[2][2] = {
    _("▶"),
    _("　"),
};

const struct OamData gOamData_AffineOff_ObjNormal_8x8_20 = {.shape = 0};
const struct OamData gOamData_AffineOff_ObjNormal_8x16_8 = {.shape = 2};
const struct OamData gOamData_AffineOff_ObjNormal_16x8_8 = {.shape = 1};

const union AnimCmd gMoveTutorMenuSpriteAnim001[] =
{
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_END,
};

const union AnimCmd gMoveTutorMenuSpriteAnim002[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gMoveTutorMenuSpriteAnimTable001[] =
{
    gMoveTutorMenuSpriteAnim001,
    gMoveTutorMenuSpriteAnim002,
};

const struct SpriteSheet gMoveTutorMenuArrowsSpriteSheet = {gMoveTutorMenuArrows_Gfx, sizeof(gMoveTutorMenuArrows_Gfx), 5525};
const struct SpritePalette gMoveTutorMenuArrowsPalette = {gMoveTutorMenuArrows_Pal, 5526};

const struct SpriteTemplate gMoveTutorMenuSpriteTemplate001 =
{
    .tileTag = 5525,
    .paletteTag = 5526,
    .oam = &gOamData_AffineOff_ObjNormal_8x16_8,
    .anims = gMoveTutorMenuSpriteAnimTable001,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

const union AnimCmd gMoveTutorMenuSpriteAnim003[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd gMoveTutorMenuSpriteAnim004[] =
{
    ANIMCMD_FRAME(6, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gMoveTutorMenuSpriteAnimTable002[] =
{
    gMoveTutorMenuSpriteAnim003,
    gMoveTutorMenuSpriteAnim004,
};

const struct SpriteTemplate gMoveTutorMenuSpriteTemplate002 =
{
    .tileTag = 5525,
    .paletteTag = 5526,
    .oam = &gOamData_AffineOff_ObjNormal_16x8_8,
    .anims = gMoveTutorMenuSpriteAnimTable002,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

const union AnimCmd gMoveTutorMenuSpriteAnim005[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

const union AnimCmd gMoveTutorMenuSpriteAnim006[] =
{
    ANIMCMD_FRAME(9, 5),
    ANIMCMD_END,
};

const union AnimCmd gMoveTutorMenuSpriteAnim007[] =
{
    ANIMCMD_FRAME(10, 5),
    ANIMCMD_END,
};

const union AnimCmd gMoveTutorMenuSpriteAnim008[] =
{
    ANIMCMD_FRAME(11, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gMoveTutorMenuSpriteAnimTable003[] =
{
    gMoveTutorMenuSpriteAnim005,
    gMoveTutorMenuSpriteAnim006,
    gMoveTutorMenuSpriteAnim007,
    gMoveTutorMenuSpriteAnim008,
};

const struct SpriteTemplate gMoveTutorMenuSpriteTemplate003 =
{
    .tileTag = 5525,
    .paletteTag = 5526,
    .oam = &gOamData_AffineOff_ObjNormal_8x8_20,
    .anims = gMoveTutorMenuSpriteAnimTable003,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

const u8 gString_AkitoMori[] = _("あきと");  // programmer Akito Mori?

static void VBlankCB_MoveTutorMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void DisplayMoveTutorMenu(void)
{
    LockPlayerFieldControls();
    CreateTask(InitMoveTutorMenuWaitFade, 10);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
}

static void InitMoveTutorMenuWaitFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_InitMoveTutorMenu);
        gFieldCallback = HandleOverworldPlaySpecialMap;
        DestroyTask(taskId);
    }
}

static void CB2_InitMoveTutorMenu(void)
{
    REG_DISPCNT = 0;
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    sMoveTutorMenu = eMoveTutorMenu;
    ResetMoveTutorMenu();
    sMoveTutorMenu->partyMonIndex = gSpecialVar_0x8004;
    InitMoveTutorMenuStrings();
    SetVBlankCallback(VBlankCB_MoveTutorMenu);

    Text_LoadWindowTemplate(MOVE_TUTOR_WINDOW_TEMPLATE);
    InitMenuWindow(MOVE_TUTOR_WINDOW_TEMPLATE);
    Menu_EraseScreen();

    REG_BG0VOFS = 0;
    REG_BG0HOFS = 0;

    LoadSpriteSheet(&gMoveTutorMenuArrowsSpriteSheet);
    LoadSpritePalette(&gMoveTutorMenuArrowsPalette);
    InitMoveTutorMenuSprites();
    FillPalette(0, 0, 2);
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    SetMainCallback2(CB2_MoveTutorMenu);
}

void CB2_ReturnToMoveTutorMenu(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    sMoveTutorMenu = eMoveTutorMenu;
    InitMoveTutorMenuStrings();
    sMoveTutorMenu->forgetMoveIndex = gSpecialVar_0x8005;
    SetVBlankCallback(VBlankCB_MoveTutorMenu);

    Text_LoadWindowTemplate(MOVE_TUTOR_WINDOW_TEMPLATE);
    InitMenuWindow(MOVE_TUTOR_WINDOW_TEMPLATE);
    Menu_EraseScreen();

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP;
    REG_BG0VOFS = 0;
    REG_BG0HOFS = 0;

    LoadSpriteSheet(&gMoveTutorMenuArrowsSpriteSheet);
    LoadSpritePalette(&gMoveTutorMenuArrowsPalette);
    InitMoveTutorMenuSprites();
    FillPalette(0, 0, 2);
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    SetMainCallback2(CB2_MoveTutorMenu);
}

static void CB2_MoveTutorMenu(void)
{
    MoveTutorMain();
    if (sMoveTutorMenu->redrawCursor)
    {
        sMoveTutorMenu->redrawCursor = FALSE;
        Menu_PrintText(sMoveTutorArrowText[1], 21, sMoveTutorMenu->previousCursorPos * 2 + 1);
        Menu_PrintText(sMoveTutorArrowText[0], 21, sMoveTutorMenu->cursorPos * 2 + 1);
    }
    if (sMoveTutorMenu->redrawMoveSelectionWindow)
    {
        sMoveTutorMenu->redrawMoveSelectionWindow = 0;
        DrawMoveSelectionWindow();
    }
    if (sMoveTutorMenu->redrawMoveInfoWindow)
    {
        DrawMoveInfoWindow(sMoveTutorMenu->showContestInfo);
        sMoveTutorMenu->redrawMoveInfoWindow = FALSE;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void PrintMainMoveTutorMenuText(const u8 *str)
{
    StringExpandPlaceholders(gStringVar4, str);
    MenuPrintMessage(gStringVar4, 3, 15);
}

static void MoveTutorMain(void)
{
    switch (sMoveTutorMenu->state)
    {
    case 0:
        sMoveTutorMenu->state++;
        DrawLearnMoveMenuWindow();
        DrawBattleMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        gSprites[1].x = 0x70;
        sMoveTutorMenu->redrawMoveInfoWindow = TRUE;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP;
        break;
    case 1:
        if (!gPaletteFade.active)
            sMoveTutorMenu->state = 4;
        break;
    case 2:
        sMoveTutorMenu->state++;
        break;
    case 3:
        DrawBattleMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        sMoveTutorMenu->redrawMoveInfoWindow = TRUE;
        sMoveTutorMenu->state++;
        gSprites[1].x = 0x70;
        break;
    case 4:
        ChangeToContestMoveInfoWindow();
        HandleMoveTutorMenuInput();
        break;
    case 5:
        DrawContestMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        sMoveTutorMenu->redrawMoveInfoWindow = TRUE;
        gSprites[1].x = 0x78;
        sMoveTutorMenu->state++;
        break;
    case 6:
        ChangeToBattleMoveInfoWindow();
        HandleMoveTutorMenuInput();
        break;
    case 8:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7);
            sMoveTutorMenu->state++;
        }
        break;
    case 9:
        {
            s8 selection = Menu_ProcessInputNoWrap_();
            if (selection == 0)
            {
                if (GiveMoveToMon(&gPlayerParty[sMoveTutorMenu->partyMonIndex], sMoveTutorMenu->movesToLearn[sMoveTutorMenu->menuSelection]) != 0xFFFF)
                {
                    PrintMainMoveTutorMenuText(sMoveTutorLearnedMove);
                    gSpecialVar_0x8004 = 1;
                    sMoveTutorMenu->state = 31;
                }
                else
                {
                    DrawMoveSelectionWindow();
                    sMoveTutorMenu->state = 16;
                }
            }
            else if (selection == -1 || selection == 1)
            {
                if (sMoveTutorMenu->showContestInfo == FALSE)
                    sMoveTutorMenu->state = 3;
                if (sMoveTutorMenu->showContestInfo == TRUE)
                    sMoveTutorMenu->state = 5;
            }
        }
        break;
    case 12:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7);
            sMoveTutorMenu->state++;
        }
        break;
    case 13:
        {
            s8 selection = Menu_ProcessInputNoWrap_();

            if (selection == 0)
            {
                gSpecialVar_0x8004 = selection;
                sMoveTutorMenu->state = 14;
            }
            else if (selection == -1 || selection == 1)
            {
                if (sMoveTutorMenu->showContestInfo == FALSE)
                    sMoveTutorMenu->state = 3;
                if (sMoveTutorMenu->showContestInfo == TRUE)
                    sMoveTutorMenu->state = 5;
            }
        }
        break;
    case 16:
        PrintMainMoveTutorMenuText(sMoveTutorMovesFull);
        sMoveTutorMenu->state++;
        break;
    case 17:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7);
            sMoveTutorMenu->state = 18;
        }
        break;
    case 18:
        {
            s8 var = Menu_ProcessInputNoWrap_();

            if (var == 0)
            {
                PrintMainMoveTutorMenuText(sMoveTutorChooseForgetMove);
                sMoveTutorMenu->state = 19;
            }
            else if (var == -1 || var == 1)
            {
                DrawMoveSelectionWindow();
                sMoveTutorMenu->state = 24;
            }
        }
        break;
    case 24:
        PrintMainMoveTutorMenuText(sMoveTutorGiveUpQuestion);
        sMoveTutorMenu->state++;
        break;
    case 25:
        if (Menu_UpdateWindowText())
        {
            sMoveTutorMenu->state = 26;
            DisplayYesNoMenu(21, 7);
        }
        break;
    case 26:
        {
            s8 var = Menu_ProcessInputNoWrap_();

            if (var == 0)
            {
                sMoveTutorMenu->state = 27;
            }
            else if (var == -1 || var == 1)
            {
                DrawMoveSelectionWindow();
                // What's the point? It gets set to 16, anyway.
                if (sMoveTutorMenu->showContestInfo == FALSE)
                    sMoveTutorMenu->state = 3;
                if (sMoveTutorMenu->showContestInfo == TRUE)
                    sMoveTutorMenu->state = 5;
                sMoveTutorMenu->state = 16;
            }
        }
        break;
    case 27:
        if (Menu_UpdateWindowText())
        {
            if (sMoveTutorMenu->showContestInfo == FALSE)
                sMoveTutorMenu->state = 3;
            if (sMoveTutorMenu->showContestInfo == TRUE)
                sMoveTutorMenu->state = 5;
        }
        break;
    case 19:
        if (Menu_UpdateWindowText())
        {
            sMoveTutorMenu->state = 20;
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        }
        break;
    case 20:
        if (!gPaletteFade.active)
        {
            ShowSelectMovePokemonSummaryScreen(gPlayerParty, sMoveTutorMenu->partyMonIndex, gPlayerPartyCount - 1, CB2_ReturnToMoveTutorMenu, sMoveTutorMenu->movesToLearn[sMoveTutorMenu->menuSelection]);
            sMoveTutorMenu->state = 28;
        }
        break;
    case 21:
        if (Menu_UpdateWindowText())
            sMoveTutorMenu->state = 14;
        break;
    case 22:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        break;
    case 14:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        sMoveTutorMenu->state++;
        break;
    case 15:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_ReturnToField);
        break;
    case 28:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        sMoveTutorMenu->state++;
        DrawLearnMoveMenuWindow();
        DrawMoveSelectionWindow();
        if (sMoveTutorMenu->showContestInfo == FALSE)
            DrawBattleMoveInfoHeaders(TRUE);
        if (sMoveTutorMenu->showContestInfo == TRUE)
        {
            gSprites[1].x = 0x78;
            DrawContestMoveInfoHeaders(TRUE);
        }
        DrawMoveInfoWindow(sMoveTutorMenu->showContestInfo);
        break;
    case 29:
        if (!gPaletteFade.active)
        {
            if (sMoveTutorMenu->forgetMoveIndex == 4)
            {
                sMoveTutorMenu->state = 24;
            }
            else
            {
                u16 moveId = GetMonData(&gPlayerParty[sMoveTutorMenu->partyMonIndex], MON_DATA_MOVE1 + sMoveTutorMenu->forgetMoveIndex);

                StringCopy(gStringVar3, &gMoveNames[0][0] + moveId * MOVE_TUTOR_MOVE_NAME_SIZE);
                RemoveMonPPBonus(&gPlayerParty[sMoveTutorMenu->partyMonIndex], sMoveTutorMenu->forgetMoveIndex);
                SetMonMoveSlot(&gPlayerParty[sMoveTutorMenu->partyMonIndex], sMoveTutorMenu->movesToLearn[sMoveTutorMenu->menuSelection], sMoveTutorMenu->forgetMoveIndex);
                StringCopy(gStringVar2,
                           &gMoveNames[0][0]
                           + sMoveTutorMenu->movesToLearn[sMoveTutorMenu->menuSelection]
                           * MOVE_TUTOR_MOVE_NAME_SIZE);
                PrintMainMoveTutorMenuText(sMoveTutorForgetMoveSequence);
                sMoveTutorMenu->state = 30;
                gSpecialVar_0x8004 = 1;
            }
        }
        break;
    case 30:
        if (Menu_UpdateWindowText())
        {
            PrintMainMoveTutorMenuText(sMoveTutorForgotMove);
            sMoveTutorMenu->state = 31;
            PlayFanfare(MUS_LEVEL_UP);
        }
        break;
    case 31:
        if (Menu_UpdateWindowText())
        {
            PlayFanfare(MUS_LEVEL_UP);
            sMoveTutorMenu->state = 32;
        }
        break;
    case 32:
        if (IsFanfareTaskInactive())
            sMoveTutorMenu->state = 33;
        break;
    case 33:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sMoveTutorMenu->state = 14;
        }
        break;
    }
}

static void DrawLearnMoveMenuWindow(void)
{
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(gMoveTutorMenuWindowFrameDimensions); i++)
    {
        Menu_DrawStdWindowFrame(
          gMoveTutorMenuWindowFrameDimensions[i][0],
          gMoveTutorMenuWindowFrameDimensions[i][1],
          gMoveTutorMenuWindowFrameDimensions[i][2],
          gMoveTutorMenuWindowFrameDimensions[i][3]);
    }
}

static void DrawBattleMoveInfoHeaders(bool8 noTeachMoveText)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        Menu_DrawStdWindowFrame(
          gMoveTutorMenuWindowFrameDimensions[i][0],
          gMoveTutorMenuWindowFrameDimensions[i][1],
          gMoveTutorMenuWindowFrameDimensions[i][2],
          gMoveTutorMenuWindowFrameDimensions[i][3]);
    }

    gSprites[sMoveTutorMenu->spriteIDs[0]].invisible = FALSE;
    gSprites[sMoveTutorMenu->spriteIDs[1]].invisible = FALSE;

    for (i = 0; i < 16; i++)
        gSprites[sMoveTutorMenu->spriteIDs[i + 4]].invisible = TRUE;

    for (i = 0; i < 5; i++)
        Menu_PrintText(gMoveTutorMoveInfoHeaders[0][i].text,
                       gMoveTutorMoveInfoHeaders[0][i].left,
                       gMoveTutorMoveInfoHeaders[0][i].right);

    Menu_BlankWindowRect(1, 9, 18, 12);
    Menu_BlankWindowRect(3, 15, 26, 18);

    if (!noTeachMoveText)
    {
        StringExpandPlaceholders(gStringVar4, sMoveTutorTeachMoveQuestion);
        Menu_PrintText(gStringVar4, 3, 15);
    }
}

static void ChangeToContestMoveInfoWindow(void)
{
    u32 result = JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT);

    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR
     && (JOY_NEW(L_BUTTON) || JOY_NEW(R_BUTTON)))
        result++;

    if (result != 0)
    {
        PlaySE(SE_SELECT);
        sMoveTutorMenu->state = 5;
        sMoveTutorMenu->showContestInfo = TRUE;
    }
}

static void DrawContestMoveInfoHeaders(bool8 noTeachMoveText)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        Menu_DrawStdWindowFrame(
          gMoveTutorMenuWindowFrameDimensions[i][0],
          gMoveTutorMenuWindowFrameDimensions[i][1],
          gMoveTutorMenuWindowFrameDimensions[i][2],
          gMoveTutorMenuWindowFrameDimensions[i][3]);
    }

    gSprites[sMoveTutorMenu->spriteIDs[0]].invisible = FALSE;
    gSprites[sMoveTutorMenu->spriteIDs[1]].invisible = FALSE;

    for (i = 0; i < 16; i++)
        gSprites[sMoveTutorMenu->spriteIDs[i + 4]].invisible = FALSE;

    for (i = 0; i < 4; i++)
        Menu_PrintText(gMoveTutorMoveInfoHeaders[1][i].text,
                       gMoveTutorMoveInfoHeaders[1][i].left,
                       gMoveTutorMoveInfoHeaders[1][i].right);

    Menu_BlankWindowRect(1, 9, 18, 12);
    Menu_BlankWindowRect(3, 15, 26, 18);

    if (!noTeachMoveText)
    {
        StringExpandPlaceholders(gStringVar4, sMoveTutorTeachMoveQuestion);
        Menu_PrintText(gStringVar4, 3, 15);
    }
}

static void ChangeToBattleMoveInfoWindow(void)
{
    u32 result = JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT);

    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR
     && (JOY_NEW(L_BUTTON) || JOY_NEW(R_BUTTON)))
        result++;

    if (result != 0)
    {
        PlaySE(SE_SELECT);
        sMoveTutorMenu->state = 3;
        sMoveTutorMenu->showContestInfo = FALSE;
    }
}

static void ResetMoveTutorMenu(void)
{
    s32 i;

    sMoveTutorMenu->state = 0;
    sMoveTutorMenu->unk2 = 0;
    sMoveTutorMenu->curMenuChoice = 0;
    sMoveTutorMenu->cursorPos = 0;
    sMoveTutorMenu->previousCursorPos = 0;
    sMoveTutorMenu->numMenuChoices = 0;
    sMoveTutorMenu->menuSelection = 0;
    sMoveTutorMenu->redrawCursor = FALSE;
    sMoveTutorMenu->redrawMoveSelectionWindow = 0;
    sMoveTutorMenu->redrawMoveInfoWindow = FALSE;
    sMoveTutorMenu->showContestInfo = FALSE;
    for (i = 0; i < MAX_MOVE_TUTOR_MOVES; i++)
        sMoveTutorMenu->movesToLearn[i] = 0;
}

static void UpdateMoveTutorMenuCursorPosition(struct Sprite *sprite)
{
    s16 var = (sprite->data[1] * 10) & 0xFF;

    switch (sprite->data[0])
    {
    case 0:
        break;
    case 1:
        sprite->x2 = Sin(var, 3) * sprite->data[2];
        break;
    case 2:
        sprite->y2 = Sin(var, 1) * sprite->data[2];
        break;
    }
    sprite->data[1]++;
}

static void InitMoveTutorMenuSprites(void)
{
    s32 i;

    sMoveTutorMenu->spriteIDs[0] = CreateSprite(&gMoveTutorMenuSpriteTemplate001, 48, 16, 0);
    gSprites[sMoveTutorMenu->spriteIDs[0]].data[0] = 1;
    gSprites[sMoveTutorMenu->spriteIDs[0]].data[2] = -1;

    sMoveTutorMenu->spriteIDs[1] = CreateSprite(&gMoveTutorMenuSpriteTemplate001, 112, 16, 0);
    StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[1]], 1);
    gSprites[sMoveTutorMenu->spriteIDs[1]].data[0] = 1;
    gSprites[sMoveTutorMenu->spriteIDs[1]].data[2] = 1;

    sMoveTutorMenu->spriteIDs[2] = CreateSprite(&gMoveTutorMenuSpriteTemplate002, 200, 4, 0);
    StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[2]], 1);
    gSprites[sMoveTutorMenu->spriteIDs[2]].data[0] = 2;
    gSprites[sMoveTutorMenu->spriteIDs[2]].data[2] = -1;

    sMoveTutorMenu->spriteIDs[3] = CreateSprite(&gMoveTutorMenuSpriteTemplate002, 200, 108, 0);
    gSprites[sMoveTutorMenu->spriteIDs[3]].data[0] = 2;
    gSprites[sMoveTutorMenu->spriteIDs[3]].data[2] = 1;

    for (i = 0; i < 8; i++)
    {
        sMoveTutorMenu->spriteIDs[i + 4] = CreateSprite(&gMoveTutorMenuSpriteTemplate003, (i - (i / 4) * 4) * 8 + 0x2C, (i / 4) * 8 + 0x34, 0);
    }

    for (i = 0; i < 8; i++)
    {
        sMoveTutorMenu->spriteIDs[i + 12] = CreateSprite(&gMoveTutorMenuSpriteTemplate003, (i - (i / 4) * 4) * 8 + 0x7C, (i / 4) * 8 + 0x34, 0);
        StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[i + 12]], 2);
    }

    for (i = 0; i < 20; i++)
        gSprites[sMoveTutorMenu->spriteIDs[i]].invisible = TRUE;

}

static void InitMoveTutorMenuStrings(void)
{
    s32 i;
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    sMoveTutorMenu->numMenuChoices = GetMoveTutorMoves(&gPlayerParty[sMoveTutorMenu->partyMonIndex], sMoveTutorMenu->movesToLearn);
    for (i = 0; i < sMoveTutorMenu->numMenuChoices; i++)
        StringCopy(sMoveTutorMenu->moveNames[i],
                   &gMoveNames[0][0]
                   + sMoveTutorMenu->movesToLearn[i] * MOVE_TUTOR_MOVE_NAME_SIZE);
    GetMonData(&gPlayerParty[sMoveTutorMenu->partyMonIndex], MON_DATA_NICKNAME, nickname);
    StringCopy10(gStringVar1, nickname);
    StringCopy(sMoveTutorMenu->moveNames[sMoveTutorMenu->numMenuChoices], sMoveTutorBackText);
    sMoveTutorMenu->numMenuChoices++;
}

static void MoveCursorPos(s8 delta)
{
    sMoveTutorMenu->previousCursorPos = sMoveTutorMenu->cursorPos;
    sMoveTutorMenu->cursorPos += delta;
    sMoveTutorMenu->redrawCursor = TRUE;
}

static void HandleMoveTutorMenuInput(void)
{
    if (JOY_REPT(DPAD_UP))
    {
        if (sMoveTutorMenu->menuSelection != 0)
        {
            PlaySE(SE_SELECT);
            sMoveTutorMenu->menuSelection--;
            sMoveTutorMenu->redrawMoveInfoWindow = TRUE;
            if (sMoveTutorMenu->cursorPos != 0)
            {
                MoveCursorPos(-1);
            }
            else if (sMoveTutorMenu->curMenuChoice != 0)
            {
                sMoveTutorMenu->curMenuChoice--;
                sMoveTutorMenu->redrawMoveSelectionWindow++;
            }
        }
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (sMoveTutorMenu->menuSelection < sMoveTutorMenu->numMenuChoices - 1)
        {
            PlaySE(SE_SELECT);
            sMoveTutorMenu->menuSelection++;
            sMoveTutorMenu->redrawMoveInfoWindow = TRUE;
            if (sMoveTutorMenu->cursorPos != MOVE_TUTOR_LIST_ROWS - 1)
            {
                MoveCursorPos(1);
            }
            else if (sMoveTutorMenu->curMenuChoice != sMoveTutorMenu->numMenuChoices - MOVE_TUTOR_LIST_ROWS)
            {
                sMoveTutorMenu->curMenuChoice++;
                sMoveTutorMenu->redrawMoveSelectionWindow++;
            }
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sMoveTutorMenu->menuSelection != sMoveTutorMenu->numMenuChoices - 1)
        {
            sMoveTutorMenu->state = 8;
            StringCopy(gStringVar2, sMoveTutorMenu->moveNames[sMoveTutorMenu->menuSelection]);
            StringExpandPlaceholders(gStringVar4, sMoveTutorLearnMoveQuestion);
            MenuPrintMessage(gStringVar4, 3, 15);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, sMoveTutorCancelLearnQuestion);
            MenuPrintMessage(gStringVar4, 3, 15);
            sMoveTutorMenu->state = 12;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sMoveTutorMenu->state = 12;
        StringExpandPlaceholders(gStringVar4, sMoveTutorCancelLearnQuestion);
        MenuPrintMessage(gStringVar4, 3, 15);
    }
    if (sMoveTutorMenu->numMenuChoices > MOVE_TUTOR_LIST_ROWS)
    {
        gSprites[2].invisible = FALSE;
        gSprites[3].invisible = FALSE;
        if (sMoveTutorMenu->curMenuChoice == 0)
            gSprites[2].invisible = TRUE;
        else if (sMoveTutorMenu->curMenuChoice == sMoveTutorMenu->numMenuChoices - MOVE_TUTOR_LIST_ROWS)
            gSprites[3].invisible = TRUE;
    }
}

static void DrawMoveSelectionWindow(void)
{
    s32 i;
    u8 numRows;

    Menu_BlankWindowRect(
      gMoveTutorMenuWindowFrameDimensions[1][0] + 1,
      gMoveTutorMenuWindowFrameDimensions[1][1] + 1,
      gMoveTutorMenuWindowFrameDimensions[1][2] - 1,
      gMoveTutorMenuWindowFrameDimensions[1][3] - 1);

    if (sMoveTutorMenu->numMenuChoices < MOVE_TUTOR_LIST_ROWS)
        numRows = sMoveTutorMenu->numMenuChoices;
    else
        numRows = MOVE_TUTOR_LIST_ROWS;

    for (i = 0; i < numRows; i++)
        Menu_PrintText(sMoveTutorMenu->moveNames[i + sMoveTutorMenu->curMenuChoice], 22, 1 + i * 2);

    MoveCursorPos(0);
}

static const u8 sMoveInfoTextCoords[7][3] =
{
    { 5,  4,  1},
    {16,  4,  2},
    { 5,  6,  3},
    {16,  6,  4},
    { 5,  4,  5},
    { 8,  6,  6},
    {18,  6,  7},
};

static const u8 sBattleMoveInfoCoordIds[] = {0, 1, 2, 3};
static const u8 sContestMoveInfoCoordIds[] = {4, 5, 6};

void PrintMoveInfo(u16 moveId, const u8 *moveInfoCoords)
{
    u8 str[0x34];
    u8 numHearts;
    u8 i;

    StringCopy(str, gExpandedPlaceholder_Empty);
    switch (moveInfoCoords[2])
    {
    case 1:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0] + 4, moveInfoCoords[1] + 1);
        StringCopy(str, gTypeNames[gBattleMoves[moveId].type]);
        break;
    case 2:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0] + 2, moveInfoCoords[1] + 1);
        if (gBattleMoves[moveId].power < 2)
            StringCopy(str, gOtherText_ThreeDashes2);
        else
            ConvertIntToDecimalStringN(str, gBattleMoves[moveId].power, 0, 3);
        break;
    case 3:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0] + 1, moveInfoCoords[1] + 1);
        ConvertIntToDecimalStringN(str, gBattleMoves[moveId].pp, 0, 2);
        break;
    case 4:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0] + 2, moveInfoCoords[1] + 1);
        if (gBattleMoves[moveId].accuracy == 0)
            StringCopy(str, gOtherText_ThreeDashes2);
        else
            ConvertIntToDecimalStringN(str, gBattleMoves[moveId].accuracy, 0, 3);
        break;
    case 5:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0] + 4, moveInfoCoords[1] + 1);
        StringCopy(str, gContestCategoryNames[gContestMoves[moveId].contestCategory]);
        break;
    case 6:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0], moveInfoCoords[1] + 1);
        numHearts = gJapaneseContestEffects[gContestMoves[moveId].effect].appeal / 10;
        if (numHearts == 255)
            numHearts = 0;
        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[i + 4]], 1);
            else
                StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[i + 4]], 0);
        }
        break;
    case 7:
        Menu_BlankWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0], moveInfoCoords[1] + 1);
        numHearts = gJapaneseContestEffects[gContestMoves[moveId].effect].jam / 10;
        if (numHearts == 255)
            numHearts = 0;
        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[i + 12]], 3);
            else
                StartSpriteAnim(&gSprites[sMoveTutorMenu->spriteIDs[i + 12]], 2);
        }
        break;
    }
    Menu_PrintText(str, moveInfoCoords[0], moveInfoCoords[1]);
}

static void DrawMoveInfoWindow(bool8 contestInfo)
{
    u16 i;

    if (sMoveTutorMenu->menuSelection != sMoveTutorMenu->numMenuChoices - 1)
    {
        u16 moveId = sMoveTutorMenu->movesToLearn[sMoveTutorMenu->menuSelection];

        if (contestInfo)
        {
            for (i = 0; i < 16; i++)
                gSprites[sMoveTutorMenu->spriteIDs[i + 4]].invisible = FALSE;
            for (i = 0; i < 3; i++)
                PrintMoveInfo(moveId, sMoveInfoTextCoords[sContestMoveInfoCoordIds[i]]);
            Menu_BlankWindowRect(11, 4, 13, 5);
            Menu_BlankWindowRect(1, 9, 18, 12);
            Menu_PrintText(gContestEffectStrings[gContestMoves[moveId].effect], 1, 9);
        }
        else
        {
            for (i = 0; i < 4; i++)
                PrintMoveInfo(moveId, sMoveInfoTextCoords[sBattleMoveInfoCoordIds[i]]);
            Menu_BlankWindowRect(1, 9, 18, 12);
            Menu_PrintText(gMoveDescriptions[moveId - 1], 1, 9);
        }
    }
    else
    {
        if (contestInfo)
        {
            Menu_BlankWindowRect(11, 4, 13, 5);
            Menu_BlankWindowRect(sMoveInfoTextCoords[4][0], sMoveInfoTextCoords[4][1], sMoveInfoTextCoords[4][0] + 4, sMoveInfoTextCoords[4][1] + 1);
            Menu_BlankWindowRect(sMoveInfoTextCoords[5][0], sMoveInfoTextCoords[5][1], sMoveInfoTextCoords[5][0], sMoveInfoTextCoords[5][1] + 1);
            Menu_BlankWindowRect(sMoveInfoTextCoords[6][0], sMoveInfoTextCoords[6][1], sMoveInfoTextCoords[6][0], sMoveInfoTextCoords[6][1] + 1);
            for (i = 0; i < 16; i++)
                gSprites[sMoveTutorMenu->spriteIDs[i + 4]].invisible = TRUE;
        }
        else
        {
            Menu_BlankWindowRect(sMoveInfoTextCoords[0][0], sMoveInfoTextCoords[0][1], sMoveInfoTextCoords[0][0] + 4, sMoveInfoTextCoords[0][1] + 1);
            Menu_BlankWindowRect(sMoveInfoTextCoords[1][0], sMoveInfoTextCoords[1][1], sMoveInfoTextCoords[1][0] + 2, sMoveInfoTextCoords[1][1] + 1);
            Menu_BlankWindowRect(sMoveInfoTextCoords[2][0], sMoveInfoTextCoords[2][1], sMoveInfoTextCoords[2][0] + 2, sMoveInfoTextCoords[2][1] + 1);
            Menu_BlankWindowRect(sMoveInfoTextCoords[3][0], sMoveInfoTextCoords[3][1], sMoveInfoTextCoords[3][0] + 2, sMoveInfoTextCoords[3][1] + 1);
        }
        Menu_BlankWindowRect(1, 9, 18, 12);
    }
}
