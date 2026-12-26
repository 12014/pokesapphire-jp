#include "global.h"
#include "constants/easy_chat.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "graphics.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "scanline_effect.h"

extern const struct WindowTemplate gEasyChatMainWindowTemplate;
extern const struct WindowTemplate gEasyChatComparisonWindowTemplate;

extern void CB2_ReturnToFieldContinueScript(void);

const u16 gMysteryEventPhrase[] __attribute__((section(".rodata.gMysteryEventPhrase"))) = {EC_WORD_MYSTERY, EC_WORD_EVENT, EC_WORD_ANTICIPATION, EC_WORD_EXCITING};

const u16 gBerryMasterWifePhrases[][2] __attribute__((section(".rodata.gBerryMasterWifePhrases"))) =
{
    {EC_WORD_MUCH, EC_WORD_MATCH},
    {EC_WORD_CHALLENGE, EC_WORD_CONTEST},
    {EC_WORD_OVERWHELMING, EC_POKEMON(LATIAS)},
    {EC_WORD_COOL, EC_POKEMON(LATIOS)},
    {EC_WORD_OLD, EC_WORD_HASSLE},
};

// const pointer to gEasyChatStruct-> easy_chat might be two separate files.
struct Shared1000 *const gEasyChatStruct __attribute__((section(".rodata.gEasyChatStruct"))) = (struct Shared1000 *)(gSharedMem + 0x1000);

struct EasyChatWork
{
    u8 filler0[0x26];
    u8 inAlphabetMode;
    u8 selectedPhraseWordIndex;
    u16 numUnlockedGroups;
    u8 unlockedGroupIds[8][3];
    u8 alphabetGroupIds[4][14];
    u8 optionalGroupUnlocked[5];
    u8 restrictLongWords;
    u8 longWordCountsByRow[3];
    s8 numColumns;
    s8 numRows;
    s8 mainCursorColumn;
    s8 mainCursorRow;
    u8 mainCursorMoved;
    u16 phraseFrameLeft;
    u16 phraseFrameTop;
    u8 phraseWordSpacing[3][3];
    u8 keyboardCursorMoved;
    u8 filler2b[0x1C4 - 0x96];
    s8 keyboardRow;
    s8 keyboardColumn;
    s8 keyboardRowLengths[8];
    s8 keyboardScrollOffset;
    s8 numKeyboardRows;
    s8 inButtonWindow;
    u8 selectedGroupId;
    u8 wordSelectCursorMoved;
    u8 filler4[0x1D4 - 0x1D3];
    u16 scrollOffset;
    u8 filler5[0x1D8 - 0x1D6];
    u8 scrollSpeedMagnitude;
    u8 scrollSpeed;
    s8 scrollChange;
    u8 filler5b;
    void (*postScrollCallback)(void);
    u8 filler6[0x38D8 - 0x1E0];
    u16 numUnlockedAlphabetWords[45];
    u16 numUnlockedWordsByGroup[45];
    u8 filler7[0x9160 - 0x398C];
    s8 wordSelectRow;
    s8 wordSelectColumn;
    s8 wordSelectRowLengths[86];
    s8 numWordSelectRows;
    s8 wordSelectScrollOffset;
    u16 selectedGroupWords[86][3];
    u8 filler8[0x9408 - 0x93BE];
    u16 temporaryWords[2];
    u8 instructionsText1[0x17];
    u8 instructionsText2[0x17];
    u8 confirmText1[0x17];
    u8 confirmText2[0x17];
    u8 unusedBuffer[0x16];
    u8 filler9[0x9495 - 0x947E];
    u8 wordPrintBuffer[10];
    u8 wordCompareBuffer[10];
    u8 phrasePrintBuffer[64];
    u8 berryMasterWifePhraseBuffer[64];
    u8 fillBuffer[0x1C];
};

#define gEasyChatWork ((struct EasyChatWork *)(gSharedMem + 0x1000))

#define EASY_CHAT_CODE_R_START 39
#define EASY_CHAT_CODE_Y_START 36
#define EASY_CHAT_CODE_W_START 44

const u8 gEasyChatWindowTilemapOffsets[] __attribute__((section(".rodata.gEasyChatWindowTilemapOffsets"))) = {4, 0, 0, 0, 1, 5, 0, 2, 2, 3, 2, 2, 2, 3};

struct EasyChatPrompt
{
    const u8 *text1;
    const u8 *text2;
    bool8 unk8;
};

const struct EasyChatPrompt gEasyChatPromptTexts[] __attribute__((section(".rodata.gEasyChatPromptTexts"), aligned(4))) =
{
    {OtherText_MakeProfilePage1, OtherText_MakeProfilePage2, TRUE},
    {OtherText_MakeMessagePage1, OtherText_MakeMessagePage2, TRUE},
    {OtherText_CombineNinePhrasesPage1, OtherText_CombineNinePhrasesPage2, TRUE},
    {OtherText_DescribeFeelingsPage1, OtherText_DescribeFeelingsPage2, TRUE},
    {OtherText_ImproveBardSongPage1, OtherText_ImproveBardSongPage2, TRUE},
    {OtherText_CombineTwoPhrasesPage1, OtherText_CombineTwoPhrasesPage2, TRUE},
    {OtherText_YourProfile, OtherText_ConfirmTrendyPage2, FALSE},
    {OtherText_YourFeelingBattle, OtherText_ConfirmTrendyPage2, TRUE},
    {OtherText_SetWinMessage, OtherText_ConfirmTrendyPage2, TRUE},
    {OtherText_SetLossMessage, OtherText_ConfirmTrendyPage2, TRUE},
    {OtherText_MailMessage, OtherText_ConfirmTrendyPage2, TRUE},
    {OtherText_MailSalutation, OtherText_ConfirmTrendyPage2, TRUE},
    {OtherText_NewSong, OtherText_ConfirmTrendyPage2, FALSE},
    {OtherText_TheAnswer, OtherText_ConfirmTrendyPage2, FALSE},
    {OtherText_ConfirmTrendyPage1, OtherText_ConfirmTrendyPage2, FALSE},
    {OtherText_HipsterPage1, OtherText_HipsterPage2, TRUE},
    {OtherText_WithFourPhrases, OtherText_CombineNinePhrasesPage2, FALSE},
};

const u8 gEasyChatPromptIndices[][2] __attribute__((section(".rodata.gEasyChatData014"))) =
{
    { 0,  6},
    { 1,  7},
    { 1,  8},
    { 1,  9},
    { 2, 10},
    {16, 13},
    { 4, 12},
    { 3, 13},
    { 3, 13},
    { 5, 14},
    { 3, 13},
    { 3, 13},
    { 3, 13},
    {15, 13},
};

void EasyChat_Init(void);
void EasyChat_InitLayout(void);
void EasyChat_InitCategoryTable(void);
void EasyChat_InitCharcodeTable(void);
void EasyChat_InitPromptBuffers(void);
void EasyChat_SetCallback(void (*)(void));
void PrintEasyChatInstructions(void);
void EasyChat_VBlankCallback(void);
void EasyChat_MainCallback(void);
void EasyChat_FadeIn(void);
void EasyChat_InitMainMenu(void);
void EasyChat_MainMenu(void);
void EasyChat_ConfirmExit(void);
void EasyChat_CancelMenu(void);
void EasyChat_ConfirmSelection(void);
void EasyChat_InitGroupSelection(void);
void EasyChat_SelectGroup(void);
void EasyChat_ReturnToMainMenu(void);
void EasyChat_ToggleGroupMode(void);
void OpenWordSelect(void);
void HandleEasyChatInput_WordSelect(void);
void CloseWordSelect(void);
void ReturnToKeyboard(void);
void EasyChat_ScrollWindow(void);
void EasyChat_FadeOut(void);
void EasyChat_UpdateLimitFlag(void);
bool8 EasyChat_GetCursorPosition(void);
bool8 EasyChat_GetGroupCursorPosition(void);
void EasyChat_AdjustGroupColumn(void);
void EasyChat_CalcSelectedGroup(void);
bool8 EasyChat_GetWordCursorPosition(void);
void EasyChat_AdjustWordRow(void);
void EasyChat_ClearAllWords(void);
void EasyChat_CopyCodesToWork(void);
bool8 EasyChat_SetDecidedWord(void);
void InitPhraseWordBuffer(void);
void SetPhraseWord(u16, u16);
u8 EasyChat_CountChangedWords(void);
bool8 IsPhraseEmpty(void);
u8 EasyChat_CheckMysteryEventPhrase(void);
u8 EasyChat_GetBerryMasterWifePhrase(void);
void EasyChat_CopyPhraseToResult(void);
void EasyChat_ClearMenu(void);
void LoadSpriteSheetsUpdate(void);

void SetEasyChatStruct();
void HandleIndexOfSpritePaletteInitialize(void);
void DestroySpriteInitialize(void);
void SetEasyChatStructInitLink();

void SetEasyChatStructSetBattle(void);
void StartSpriteAnimCleanup();

void InitEasyChatInterviewFrame();
void LoadCompressedObjectPicInitialize(void);
void StartSpriteAnimInput(void);
void StartSpriteAnimState();
void LoadBerryFixGraphics(void);
void HandleEasyChatPrompt();
void EasyChat_PrintCaption(u8);
void EasyChat_DrawEditArea(void);
void EasyChat_DrawEditAreaConfirmation(void);
void ClearPhraseText(void);
void HandleBasicInitMenuWindowUpdate(void);
void SetEasyChatStructInitialize(void);
void HandleStateRawEditArea(void);
void HandleBasicInitMenuWindowWait(void);
void InitEasyChatStruct(void);
void InitEasyChatStructInitialize(void);
void HandleBasicInitMenuWindowFinish(void);
void SetEasyChatStructBattleController();
bool8 IsEasyChatStructState(void);
void SetEasyChatStructBattleGfx(void);
u8 IsEasyChatStructWait(void);
u8 IsEasyChatStructUpdate(void);
u8 IsEasyChatStructFinish(void);
u8 IsEasyChatStructPrepare(void);
u8 IsEasyChatStruct(void);
u8 IsEasyChatStructCleanup(void);
u8 IsEasyChatStructInput(void);
void SetEasyChatStructUpdate(void);
u8 IsEasyChatGroupUnlocked(u8);
void HandleAsmUnifiedWait(void);
void LoadEasyChatStrings(void);
void HandleAsmUnifiedPrepare(void);
u8 *HandleAsmUnifiedCleanup(u8 *, u16, u16);
u16 HandleGROUP();
bool8 HandleStateSpeciesNames(u16 *, u16, u16, u16);

void ShowEasyChatScreen(void)
{
    u8 r4 = 3;
    u16 *r1;

    switch (gSpecialVar_0x8004)
    {
    case 0:
        r1 = gSaveBlock1.easyChats.unk2B1C;
        break;
    case 1:
        r1 = gSaveBlock1.easyChats.unk2B28;
        break;
    case 2:
        r1 = gSaveBlock1.easyChats.unk2B34;
        break;
    case 3:
        r1 = gSaveBlock1.easyChats.unk2B40;
        break;
    case 4:
        r1 = gSaveBlock1.mail[gSpecialVar_0x8005].words;
        break;
    case 6:
        {
            struct MauvilleManBard *bard = &gSaveBlock1.mauvilleMan.bard;
            u16 i;
            for (i = 0; i < 6; i++)
                bard->temporaryLyrics[i] = bard->songLyrics[i];
            r1 = bard->temporaryLyrics;
        }
        break;
    case 5:
        // TODO: Is this the right TV show?
        r1 = gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubLetter.pad04;
        r4 = gSpecialVar_0x8006;
        break;
    case 7:
        // TODO: Is this the right TV show?
        r1 = &gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubOpinions.var1C[gSpecialVar_0x8006];
        r4 = 1;
        break;
    case 8:
        // TODO: Is this the right TV show?
        r1 = &gSaveBlock1.tvShows[gSpecialVar_0x8005].fanclubOpinions.var02;
        r4 = 0;
        break;
    case 9:
        r1 = NULL;
        break;
    case 10:
        r1 = &gSaveBlock1.gabbyAndTyData.quote;
        *r1 = 0xFFFF;
        r4 = 1;
        break;
    case 11:
        // TODO: Is this the right TV show?
        r1 = &gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainer.var04[gSpecialVar_0x8006];
        r4 = 0;
        break;
    case 12:
        // TODO: Is this the right TV show?
        r1 = gSaveBlock1.tvShows[gSpecialVar_0x8005].bravoTrainerTower.var18;
        r4 = 1;
        break;
    case 13:
        gEasyChatWork->temporaryWords[0] = 0xFFFF;
        gEasyChatWork->temporaryWords[1] = -1;
        r1 = gEasyChatWork->temporaryWords;
        break;
    default:
        return;
    }
    EasyChat_Start(gSpecialVar_0x8004, r1, CB2_ReturnToFieldContinueScript, r4);
}

void EasyChat_Start(u8 a, u16 *b, void (*c)(void), u8 d)
{
    gEasyChatStruct->unk0 = c;
    gEasyChatStruct->unk4 = b;
    gEasyChatStruct->unk8 = a;
    gEasyChatStruct->unkB = d;
    if (a == 9)
    {
        gEasyChatStruct->unk4 = gEasyChatWork->temporaryWords;
        gEasyChatWork->temporaryWords[0] = gSaveBlock1.easyChatPairs[0].words[0];
        gEasyChatWork->temporaryWords[1] = gSaveBlock1.easyChatPairs[0].words[1];
    }
    SetMainCallback2(EasyChat_Init);
}

void EasyChat_Init(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        REG_DISPCNT = 0;
        SetVBlankCallback(0);
        ResetPaletteFade();
        ResetSpriteData();
        FreeSpriteTileRanges();
        FreeAllSpritePalettes();
        break;
    case 1:
        Text_LoadWindowTemplate(8);
        break;
    case 2:
        InitMenuWindow(8);
        Menu_EraseScreen();
        break;
    case 3:
        EasyChat_InitLayout();
        break;
    case 4:
        LoadBerryFixGraphics();
        break;
    case 5:
        LoadSpriteSheetsUpdate();
        LoadCompressedObjectPicInitialize();
        break;
    case 6:
        PrintEasyChatInstructions();
        EasyChat_SetCallback(EasyChat_FadeIn);
        SetVBlankCallback(EasyChat_VBlankCallback);
        break;
    case 7:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        break;
    case 8:
        REG_DISPCNT = 0x1F40;
        SetMainCallback2(EasyChat_MainCallback);
        FlagSet(FLAG_SYS_CHAT_USED);
        break;
    }
    gMain.state++;
}

void EasyChat_InitLayout(void)
{
    gEasyChatStruct->unk9 = gEasyChatWindowTilemapOffsets[gEasyChatStruct->unk8];
    switch (gEasyChatStruct->unk9)
    {
    case 4:
        gEasyChatStruct->unk83 = 2;
        gEasyChatStruct->unk84 = 2;
        gEasyChatStruct->unk88 = 7;
        gEasyChatStruct->unk8A = 4;
        break;
    case 5:
        gEasyChatStruct->unk83 = 2;
        gEasyChatStruct->unk84 = 2;
        gEasyChatStruct->unk88 = 11;
        gEasyChatStruct->unk8A = 4;
        break;
    case 0:
        gEasyChatStruct->unk83 = 3;
        gEasyChatStruct->unk84 = 2;
        gEasyChatStruct->unk88 = 2;
        gEasyChatStruct->unk8A = 4;
        break;
    case 1:
        gEasyChatStruct->unk83 = 3;
        gEasyChatStruct->unk84 = 3;
        gEasyChatStruct->unk88 = 2;
        gEasyChatStruct->unk8A = 2;
        break;
    case 2:
        gEasyChatStruct->unk83 = 1;
        gEasyChatStruct->unk84 = 1;
        gEasyChatStruct->unk88 = 17;
        gEasyChatStruct->unk8A = 4;
        break;
    case 3:
        gEasyChatStruct->unk83 = 2;
        gEasyChatStruct->unk84 = 1;
        gEasyChatStruct->unk88 = 7;
        gEasyChatStruct->unk8A = 3;
        break;
    }
    {
        register u8 numPhraseWords asm("r0");
        numPhraseWords = gEasyChatStruct->unk83 * gEasyChatStruct->unk84;
        gEasyChatStruct->unkA = numPhraseWords;
    }
    gEasyChatStruct->unk86 = 0;
    gEasyChatStruct->unk85 = 0;
    gEasyChatStruct->unk87 = 0;
    gEasyChatStruct->unk26 = 0;
    gEasyChatWork->scrollOffset = 0;
    gEasyChatWork->scrollSpeedMagnitude = 2;
    EasyChat_InitCategoryTable();
    HandleAsmUnifiedWait();
    LoadEasyChatStrings();
    InitPhraseWordBuffer();
    EasyChat_InitCharcodeTable();
    EasyChat_InitPromptBuffers();
}

void EasyChat_InitCategoryTable(void)
{
    u16 row, column, i = 0;

    for (row = 0; ; row++)
    {
        for (column = 0; column < 3; column++)
        {
            gEasyChatWork->unlockedGroupIds[row][column] = i++;
            if (i == 17)
                break;
        }
        if (i == 17)
            break;
    }
    gEasyChatWork->numUnlockedGroups = 17;
    while (i < 22)
    {
        if (IsEasyChatGroupUnlocked(i) != 0)
        {
            column++;
            if (column > 2)
            {
                row++;
                column = 0;
            }
            gEasyChatWork->unlockedGroupIds[row][column] = i;
            gEasyChatWork->optionalGroupUnlocked[i - 17] = 1;
            gEasyChatWork->numUnlockedGroups++;
        }
        else
        {
            gEasyChatWork->optionalGroupUnlocked[i - 17] = 0;
        }
        i++;
    }
    gEasyChatWork->numKeyboardRows = (gEasyChatWork->numUnlockedGroups + 2) / 3;
}

void EasyChat_InitCharcodeTable(void)
{
    u16 row, column, charCode = 1;

    for (row = 0; row < 4; row++)
    {
        for (column = 0; column < 5; column++)
            gEasyChatWork->alphabetGroupIds[row][column] = charCode++;
    }
    for (row = 0; row < 4; row++)
    {
        if (row == 3)
            charCode = EASY_CHAT_CODE_R_START;
        for (column = 5; column < 10; column++)
            gEasyChatWork->alphabetGroupIds[row][column] = charCode++;
    }
    charCode = EASY_CHAT_CODE_Y_START;
    for (column = 10; column < 13; column++)
        gEasyChatWork->alphabetGroupIds[0][column] = charCode++;
    gEasyChatWork->alphabetGroupIds[0][13] = EASY_CHAT_CODE_W_START;
    gEasyChatWork->alphabetGroupIds[1][10] = 0;
}

void EasyChat_InitPromptBuffers(void)
{
    u8 *pointers[] =
    {
        gEasyChatWork->instructionsText1,
        gEasyChatWork->instructionsText2,
        gEasyChatWork->confirmText1,
        gEasyChatWork->confirmText2,
    };
    u8 *r3;
    u16 i;

    for (i = 0; i < 2; i++)
    {
        const struct EasyChatPrompt *prompt = &gEasyChatPromptTexts[gEasyChatPromptIndices[gEasyChatStruct->unk8][i]];

        r3 = StringCopy(pointers[i * 2 + 0], prompt->text1);
        if (prompt->unk8)
        {
            StringCopy(pointers[i * 2 + 1], prompt->text2);
        }
        else
        {
            *r3++ = CHAR_SPACE;
            StringCopy(r3, prompt->text2);
            *pointers[i * 2 + 1] = EOS;
        }
    }

    for (i = 0; i < 0x16; i++)
        gEasyChatWork->unusedBuffer[i] = 0;
    gEasyChatWork->unusedBuffer[i] = 0xFF;

    StringFill(gEasyChatWork->fillBuffer, 0, 0x1C);
}

// ResetDefaultEasyChatPhrases
void InitEasyChatPhrases(void)
{
    u16 i;
    u16 j;

    gSaveBlock1.easyChats.unk2B1C[0] = 0x020E;
    gSaveBlock1.easyChats.unk2B1C[1] = 0x1228;
    gSaveBlock1.easyChats.unk2B1C[2] = 0x020B;
    gSaveBlock1.easyChats.unk2B1C[3] = 0x101F;
    gSaveBlock1.easyChats.unk2B28[0] = 0x0603;
    gSaveBlock1.easyChats.unk2B28[1] = 0x1405;
    gSaveBlock1.easyChats.unk2B28[2] = 0x0C02;
    gSaveBlock1.easyChats.unk2B28[3] = 0x0E0E;
    gSaveBlock1.easyChats.unk2B28[4] = 0x0803;
    gSaveBlock1.easyChats.unk2B28[5] = 0x0C01;

    for (i = 0; i < 6; i++)
    {
        gSaveBlock1.easyChats.unk2B34[i] |= 0xFFFF;
        gSaveBlock1.easyChats.unk2B40[i] |= 0xFFFF;
    }

    for (i = 0; i < 16; i++)
    {
        for (j = 0; j < 9; j++)
            gSaveBlock1.mail[i].words[j] |= 0xFFFF;
    }

    for (i = 0; i < 64; i++)
        gSaveBlock1.unk2D8C[i] = 0;
}

void EasyChat_SetCallback(void (*func)(void))
{
    gEasyChatStruct->unk20 = func;
    gEasyChatStruct->unk24 = 0;
}

void EasyChat_InitGroupWindow(void)
{
    u16 i;

    if (gEasyChatWork->inAlphabetMode == 0)
    {
        for (i = 0; i < gEasyChatWork->numKeyboardRows; i++)
            gEasyChatWork->keyboardRowLengths[i] = 3;
        gEasyChatWork->keyboardRowLengths[i - 1] = gEasyChatWork->numUnlockedGroups % 3;
        if (gEasyChatWork->keyboardRowLengths[i - 1] == 0)
            gEasyChatWork->keyboardRowLengths[i - 1] = 3;
    }
    else
    {
        gEasyChatWork->keyboardRowLengths[0] = 14;
        gEasyChatWork->keyboardRowLengths[1] = 11;
        gEasyChatWork->keyboardRowLengths[2] = 10;
        gEasyChatWork->keyboardRowLengths[3] = 10;
    }
    gEasyChatWork->keyboardRow = 0;
    gEasyChatWork->keyboardColumn = 0;
    gEasyChatWork->keyboardScrollOffset = 0;
    gEasyChatWork->inButtonWindow = 0;
    HandleStateRawEditArea();
}

void EasyChat_InitWordWindow(void)
{
    u16 i;

    HandleAsmUnifiedPrepare();
    if (gEasyChatWork->inAlphabetMode == 0)
    {
        u8 group = gEasyChatWork->selectedGroupId;

        gEasyChatWork->numWordSelectRows = (gEasyChatWork->numUnlockedWordsByGroup[group] + 2) / 3;
        for (i = 0; i < gEasyChatWork->numWordSelectRows; i++)
            gEasyChatWork->wordSelectRowLengths[i] = 3;
        i--;
        gEasyChatWork->wordSelectRowLengths[i] = gEasyChatWork->numUnlockedWordsByGroup[group] % 3;
        if (gEasyChatWork->wordSelectRowLengths[i] == 0)
            gEasyChatWork->wordSelectRowLengths[i] = 3;
    }
    else
    {
        u8 group = gEasyChatWork->selectedGroupId;

        gEasyChatWork->numWordSelectRows = (gEasyChatWork->numUnlockedAlphabetWords[group] + 2) / 3;
        for (i = 0; i < gEasyChatWork->numWordSelectRows; i++)
            gEasyChatWork->wordSelectRowLengths[i] = 3;
        i--;
        gEasyChatWork->wordSelectRowLengths[i] = gEasyChatWork->numUnlockedAlphabetWords[group] % 3;
        if (gEasyChatWork->wordSelectRowLengths[i] == 0)
            gEasyChatWork->wordSelectRowLengths[i] = 3;
    }
    gEasyChatWork->wordSelectRow = 0;
    gEasyChatWork->wordSelectColumn = 0;
    gEasyChatWork->wordSelectScrollOffset = 0;
    HandleStateRawEditArea();
}

void PrintEasyChatInstructions(void)
{
    switch (gEasyChatStruct->unk8)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 9:
    case 13:
    default:
        EasyChat_PrintCaption(gEasyChatStruct->unk8);
        break;
    case 5:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
        EasyChat_PrintCaption(gEasyChatStruct->unk8);
        InitEasyChatInterviewFrame(gEasyChatStruct->unkB, gEasyChatStruct->unk9);
        break;
    }
}

void EasyChat_VBlankCallback(void)
{
    REG_BG3VOFS = gEasyChatWork->scrollOffset;
    LoadOam();
    ProcessSpriteCopyRequests();
    SetEasyChatStructUpdate();
    TransferPlttBuffer();
}

void EasyChat_MainCallback(void)
{
    gEasyChatStruct->unk20();
    AnimateSprites();
    BuildOamBuffer();
}

void EasyChat_FadeIn(void)
{
    if (!UpdatePaletteFade())
        EasyChat_SetCallback(EasyChat_InitMainMenu);
}

void EasyChat_InitMainMenu(void)
{
    SetEasyChatStructSetBattle();
    SetEasyChatStruct(0);
    HandleEasyChatPrompt(0);
    EasyChat_SetCallback(EasyChat_MainMenu);
}

void EasyChat_MainMenu(void)
{
    gEasyChatStruct->unk87 = EasyChat_GetCursorPosition();
    if (gEasyChatStruct->unk87)
        PlaySE(SE_SELECT);
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (gEasyChatStruct->unk86 == gEasyChatStruct->unk84)
        {
            switch (gEasyChatStruct->unk85)
            {
            case 0:
                EasyChat_SetCallback(EasyChat_ConfirmExit);
                return;
            case 1:
                EasyChat_SetCallback(EasyChat_CancelMenu);
                return;
            case 2:
                EasyChat_SetCallback(EasyChat_ConfirmSelection);
                return;
            }
        }
        else
        {
            gEasyChatStruct->unk27 = gEasyChatStruct->unk86 * gEasyChatStruct->unk83 + gEasyChatStruct->unk85;
            EasyChat_UpdateLimitFlag();
            EasyChat_SetCallback(EasyChat_InitGroupSelection);
            return;
        }
    }
    if (JOY_NEW(B_BUTTON))
    {
        EasyChat_SetCallback(EasyChat_CancelMenu);
    }
}

void EasyChat_ConfirmExit(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        SetEasyChatStruct(2);
        if (gEasyChatStruct->unk8 == 6)
        {
            HandleEasyChatPrompt(6);
            gEasyChatStruct->unk24 = 100;
        }
        else
        {
            HandleEasyChatPrompt(2);
            DisplayYesNoMenu(23, 8);
            Menu_MoveCursor(1);
            gEasyChatStruct->unk24++;
        }
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            EasyChat_ClearAllWords();
            ClearPhraseText();
            EasyChat_DrawEditArea();
            gEasyChatStruct->unk24++;
            break;
        case -1:
        case 1:
            gEasyChatStruct->unk24++;
            break;
        }
        break;
    case 2:
        EasyChat_ClearMenu();
        EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    case 100:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    }
}

void EasyChat_CancelMenu(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        SetEasyChatStruct(2);
        HandleEasyChatPrompt(3);
        DisplayYesNoMenu(23, 8);
        Menu_MoveCursor(1);
        if (gEasyChatStruct->unk8 == 9
         || gEasyChatStruct->unk8 == 4
         || gEasyChatStruct->unk8 == 7
         || gEasyChatStruct->unk8 == 8
         || gEasyChatStruct->unk8 == 10
         || gEasyChatStruct->unk8 == 11
         || gEasyChatStruct->unk8 == 12
         || gEasyChatStruct->unk8 == 5
         || gEasyChatStruct->unk8 == 13)
            gEasyChatStruct->unk24 = 2;
        else
            gEasyChatStruct->unk24++;
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            HandleEasyChatPrompt(4);
            DisplayYesNoMenu(23, 8);
            Menu_MoveCursor(1);
            gEasyChatStruct->unk24++;
            break;
        case -1:
        case 1:
            gEasyChatStruct->unk24 = 0xFF;
            break;
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            gSpecialVar_Result = 0;
            EasyChat_SetCallback(EasyChat_FadeOut);
            break;
        case -1:
        case 1:
            gEasyChatStruct->unk24 = 0xFF;
            break;
        }
        break;
    case 0xFF:
        EasyChat_ClearMenu();
        EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    }
}

void EasyChat_ConfirmSelection(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        SetEasyChatStruct(2);
        if (IsPhraseEmpty())
        {
            HandleEasyChatPrompt(5);
            gEasyChatStruct->unk24 = 10;
            break;
        }
        if (gEasyChatStruct->unk8 == 9)
        {
            if (EasyChat_CountChangedWords() == 0)
            {
                HandleEasyChatPrompt(8);
                gEasyChatStruct->unk24 = 10;
                break;
            }
            if (gEasyChatStruct->unkC[0] == 0xFFFF || gEasyChatStruct->unkC[1] == 0xFFFF)
            {
                HandleEasyChatPrompt(9);
                gEasyChatStruct->unk24 = 10;
                break;
            }
        }
        if (gEasyChatStruct->unk8 == 4 && EasyChat_CountChangedWords() == 0)
        {
            EasyChat_SetCallback(EasyChat_CancelMenu);
        }
        else
        {
            HandleEasyChatPrompt(1);
            EasyChat_DrawEditAreaConfirmation();
            DisplayYesNoMenu(23, 8);
            Menu_MoveCursor(0);
            gEasyChatStruct->unk24++;
        }
        break;
    case 1:
        switch (Menu_ProcessInputNoWrap_())
        {
        case 0:
            gSpecialVar_Result = (EasyChat_CountChangedWords() != 0);
            EasyChat_CopyCodesToWork();
            if (gEasyChatStruct->unk8 == 0)
                gSpecialVar_0x8004 = EasyChat_CheckMysteryEventPhrase();
            if (gEasyChatStruct->unk8 == 9)  // dewford trend?
            {
                EasyChat_CopyPhraseToResult();
                gSpecialVar_0x8004 = TrySetTrendyPhrase(gEasyChatWork->temporaryWords);
            }
            if (gEasyChatStruct->unk8 == 13)
            {
                if (gEasyChatStruct->unkC[0] == 0xFFFF || gEasyChatStruct->unkC[1] == 0xFFFF)
                    gSpecialVar_Result = 0;
                gSpecialVar_0x8004 = EasyChat_GetBerryMasterWifePhrase();
            }
            EasyChat_SetCallback(EasyChat_FadeOut);
            break;
        case -1:
        case 1:
            EasyChat_ClearMenu();
            if (gEasyChatStruct->unk8 == 6 && EasyChat_CountChangedWords() != 0)
            {
                gEasyChatStruct->unk24 = 100;
            }
            else
            {
                EasyChat_DrawEditArea();
                EasyChat_SetCallback(EasyChat_InitMainMenu);
            }
            break;
        }
        break;
    case 10:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
            EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    case 100:
        HandleEasyChatPrompt(7);
        gEasyChatStruct->unk24++;
        // fall through
    case 101:
        if (JOY_NEW(A_BUTTON))
            gEasyChatStruct->unk24++;
        break;
    case 102:
        InitPhraseWordBuffer();
        EasyChat_DrawEditArea();
        EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    }
}

void EasyChat_InitGroupSelection(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        SetEasyChatStruct(1);
        HandleEasyChatPrompt(10);
        EasyChat_InitGroupWindow();
        HandleBasicInitMenuWindowUpdate();
        SetEasyChatStructBattleGfx();
        gEasyChatStruct->unk24++;
        break;
    case 1:
        if (IsEasyChatStructWait() != 0)
        {
            StartSpriteAnimState(1);
            HandleIndexOfSpritePaletteInitialize();
            StartSpriteAnimCleanup(0);
            EasyChat_SetCallback(EasyChat_SelectGroup);
        }
        break;
    }
}

void EasyChat_SelectGroup(void)
{
    gEasyChatWork->keyboardCursorMoved = EasyChat_GetGroupCursorPosition();
    if (gEasyChatWork->scrollChange != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatWork->postScrollCallback = EasyChat_SelectGroup;
        EasyChat_SetCallback(EasyChat_ScrollWindow);
        return;
    }
    if (gEasyChatWork->keyboardCursorMoved)
        PlaySE(SE_SELECT);
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (gEasyChatWork->inButtonWindow)
        {
            switch (gEasyChatWork->keyboardRow)
            {
            case 1:
                EasyChat_SetCallback(EasyChat_ToggleGroupMode);
                break;
            case 2:
                if (gEasyChatStruct->unk8 != 6)
                {
                    SetPhraseWord(gEasyChatWork->selectedPhraseWordIndex, 0xFFFF);
                    EasyChat_UpdateLimitFlag();
                    EasyChat_DrawEditArea();
                }
                break;
            case 3:
                EasyChat_SetCallback(EasyChat_ReturnToMainMenu);
                break;
            }
        }
        else
        {
            EasyChat_CalcSelectedGroup();
            EasyChat_SetCallback(OpenWordSelect);
        }
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        EasyChat_SetCallback(EasyChat_ReturnToMainMenu);
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        EasyChat_SetCallback(EasyChat_ToggleGroupMode);
    }
}

void EasyChat_ReturnToMainMenu(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        DestroySpriteInitialize();
        SetEasyChatStructBattleGfx();
        SetEasyChatStructSetBattle();
        StartSpriteAnimState(0);
        gEasyChatStruct->unk24++;
        break;
    case 1:
    case 2:
        gEasyChatStruct->unk24++;
        break;
    case 3:
        if (IsEasyChatStructUpdate() != 0)
            gEasyChatStruct->unk24++;
        break;
    case 4:
        EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    }
}

void EasyChat_ToggleGroupMode(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        DestroySpriteInitialize();
        SetEasyChatStructBattleGfx();
        SetEasyChatStructSetBattle();
        gEasyChatStruct->unk24++;
        StartSpriteAnimInput();
        break;
    case 1:
        if (IsEasyChatStructFinish() != 0)
        {
            gEasyChatStruct->unk26 = !gEasyChatStruct->unk26;
            EasyChat_InitGroupWindow();
            HandleBasicInitMenuWindowUpdate();
            SetEasyChatStructBattleGfx();
            gEasyChatStruct->unk24++;
        }
        break;
    default:
        gEasyChatStruct->unk24++;
        break;
    case 8:
        if (IsEasyChatStructPrepare() != 0)
        {
            HandleIndexOfSpritePaletteInitialize();
            StartSpriteAnimCleanup(0);
            EasyChat_SetCallback(EasyChat_SelectGroup);
        }
        break;
    }
}

void OpenWordSelect(void)
{
    switch (gEasyChatStruct->unk24)
    {
    default:
        gEasyChatStruct->unk24++;
        break;
    case 8:
        StartSpriteAnimState(0);
        DestroySpriteInitialize();
        HandleBasicInitMenuWindowWait();
        EasyChat_InitWordWindow();
        SetEasyChatStructSetBattle();
        SetEasyChatStructBattleGfx();
        gEasyChatStruct->unk24++;
        break;
    case 9:
        if (IsEasyChatStruct() != 0)
        {
            InitEasyChatStruct();
            gEasyChatStruct->unk24++;
        }
        break;
    case 10:
        SetEasyChatStructInitLink(1);
        StartSpriteAnimCleanup(1);
        EasyChat_SetCallback(HandleEasyChatInput_WordSelect);
        break;
    case 11:
        break;
    }
}

void HandleEasyChatInput_WordSelect(void)
{
    gEasyChatWork->wordSelectCursorMoved = EasyChat_GetWordCursorPosition();
    if (gEasyChatWork->scrollChange != 0)
    {
        PlaySE(SE_SELECT);
        gEasyChatWork->postScrollCallback = HandleEasyChatInput_WordSelect;
        EasyChat_SetCallback(EasyChat_ScrollWindow);
        return;
    }
    if (gEasyChatWork->wordSelectCursorMoved)
        PlaySE(SE_SELECT);
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        EasyChat_SetCallback(CloseWordSelect);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        EasyChat_SetCallback(ReturnToKeyboard);
    }
}

void CloseWordSelect(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        if (!EasyChat_SetDecidedWord())
        {
            EasyChat_SetCallback(HandleEasyChatInput_WordSelect);
        }
        else
        {
            SetEasyChatStructSetBattle();
            SetEasyChatStructInitLink(0);
            gEasyChatStruct->unk24++;
        }
        break;
    case 1:
        gEasyChatStruct->unk24++;
        break;
    case 2:
        SetEasyChatStructBattleGfx();
        gEasyChatStruct->unk24++;
        break;
    case 3:
        if (IsEasyChatStructInput() != 0)
            gEasyChatStruct->unk24++;
        break;
    case 4:
        if (gEasyChatStruct->unk8 == 6 && EasyChat_CountChangedWords() != 0)
            EasyChat_SetCallback(EasyChat_ConfirmSelection);
        else
            EasyChat_SetCallback(EasyChat_InitMainMenu);
        break;
    }
}

void ReturnToKeyboard(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        SetEasyChatStructInitLink(0);
        SetEasyChatStructSetBattle();
        gEasyChatStruct->unk24++;
        break;
    case 1:
        HandleBasicInitMenuWindowWait();
        SetEasyChatStructBattleGfx();
        gEasyChatStruct->unk24++;
        break;
    case 2:
        if (IsEasyChatStructCleanup() != 0)
        {
            StartSpriteAnimState(1);
            SetEasyChatStructInitialize();
            gEasyChatStruct->unk24++;
        }
        break;
    case 3:
        HandleIndexOfSpritePaletteInitialize();
        StartSpriteAnimCleanup(0);
        gEasyChatStruct->unk24++;
        break;
    case 4:
        EasyChat_SetCallback(EasyChat_SelectGroup);
        break;
    }
}

void EasyChat_ScrollWindow(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        if (gEasyChatWork->postScrollCallback == EasyChat_SelectGroup)
            HandleBasicInitMenuWindowFinish();
        else
            InitEasyChatStructInitialize();
        SetEasyChatStructBattleController(gEasyChatWork->scrollSpeedMagnitude);
        gEasyChatStruct->unk24++;
        break;
    case 1:
        if (IsEasyChatStructState())
        {
            if (gEasyChatWork->postScrollCallback == EasyChat_SelectGroup)
            {
                HandleBasicInitMenuWindowFinish();
                gEasyChatWork->keyboardScrollOffset += gEasyChatWork->scrollChange;
                EasyChat_AdjustGroupColumn();
                gEasyChatWork->keyboardCursorMoved = TRUE;
            }
            else
            {
                InitEasyChatStructInitialize();
                gEasyChatWork->wordSelectScrollOffset += gEasyChatWork->scrollChange;
                EasyChat_AdjustWordRow();
                gEasyChatWork->wordSelectCursorMoved = 1;
            }
            gEasyChatWork->scrollSpeedMagnitude = 2;
            EasyChat_SetCallback(gEasyChatWork->postScrollCallback);
        }
        break;
    }
}

void EasyChat_FadeOut(void)
{
    switch (gEasyChatStruct->unk24)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gEasyChatStruct->unk24++;
        break;
    case 1:
        if (!UpdatePaletteFade())
            SetMainCallback2(gEasyChatStruct->unk0);
        break;
    }
}

void EasyChat_UpdateLimitFlag(void)
{
    if (gEasyChatStruct->unk8 == 1
     && gEasyChatWork->longWordCountsByRow[gEasyChatWork->mainCursorRow] == 2
     && HandleGROUP(gEasyChatStruct->unkC[gEasyChatWork->selectedPhraseWordIndex]) != 7)
        gEasyChatWork->restrictLongWords = 1;
    else
        gEasyChatWork->restrictLongWords = 0;
}

bool8 EasyChat_GetCursorPosition(void)
{
    u8 pressedUpDown = FALSE;

    if (JOY_NEW(START_BUTTON))
    {
        gEasyChatWork->mainCursorRow = gEasyChatWork->numRows;
        gEasyChatWork->mainCursorColumn = 2;
        return TRUE;
    }

    if (JOY_REPT(DPAD_UP))
    {
        if (--gEasyChatWork->mainCursorRow < 0)
            gEasyChatWork->mainCursorRow = gEasyChatWork->numRows;
        pressedUpDown = TRUE;
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (++gEasyChatWork->mainCursorRow > gEasyChatWork->numRows)
            gEasyChatWork->mainCursorRow = 0;
        pressedUpDown = TRUE;
    }

    if (pressedUpDown)
    {
        if (gEasyChatStruct->unk9 == 2)
        {
            if (gEasyChatWork->mainCursorRow == gEasyChatWork->numRows)
                gEasyChatWork->mainCursorColumn = 2;
            else
                gEasyChatWork->mainCursorColumn = 0;
            return TRUE;
        }
        if (gEasyChatWork->mainCursorColumn >= gEasyChatWork->numColumns)
            gEasyChatWork->mainCursorColumn = gEasyChatWork->numColumns - 1;
        return TRUE;
    }
    if (JOY_REPT(DPAD_LEFT))
    {
        if (--gEasyChatWork->mainCursorColumn < 0)
        {
            if (gEasyChatWork->mainCursorRow == gEasyChatWork->numRows)
                gEasyChatWork->mainCursorColumn = 2;
            else
                gEasyChatWork->mainCursorColumn = gEasyChatWork->numColumns - 1;
        }
        return TRUE;
    }
    if (JOY_REPT(DPAD_RIGHT))
    {
        if (gEasyChatWork->mainCursorRow == gEasyChatWork->numRows)
        {
            if (++gEasyChatWork->mainCursorColumn > 2)
                gEasyChatWork->mainCursorColumn = 0;
        }
        else
        {
            if (++gEasyChatWork->mainCursorColumn >= gEasyChatWork->numColumns)
                gEasyChatWork->mainCursorColumn = 0;
        }
        return TRUE;
    }
    return FALSE;
}

bool8 EasyChat_GetGroupCursorPosition(void)
{
    u8 pressedLeftRight = FALSE;
    u8 pressedUpDown;

    if (gEasyChatWork->inButtonWindow)
    {
        if (JOY_REPT(DPAD_UP))
        {
            if (--gEasyChatWork->keyboardRow < 1)
                gEasyChatWork->keyboardRow = 3;
            return TRUE;
        }
        if (JOY_REPT(DPAD_DOWN))
        {
            if (++gEasyChatWork->keyboardRow > 3)
                gEasyChatWork->keyboardRow = 1;
            return TRUE;
        }
    }
    else if (gEasyChatWork->inAlphabetMode == 1)
    {
        pressedUpDown = FALSE;
        if (JOY_REPT(DPAD_UP))
        {
            if (--gEasyChatWork->keyboardRow < 0)
                gEasyChatWork->keyboardRow = 3;
            pressedUpDown = TRUE;
        }
        else if (JOY_REPT(DPAD_DOWN))
        {
            if (++gEasyChatWork->keyboardRow > 3)
                gEasyChatWork->keyboardRow = 0;
            pressedUpDown = TRUE;
        }
        if (pressedUpDown)
        {
            EasyChat_AdjustGroupColumn();
            return TRUE;
        }
    }
    else
    {
        pressedUpDown = FALSE;
        gEasyChatWork->scrollChange = 0;
        if (JOY_REPT(DPAD_UP))
        {
            if (gEasyChatWork->keyboardRow)
                gEasyChatWork->keyboardRow--;
            else
                return FALSE;
            if (gEasyChatWork->keyboardRow < gEasyChatWork->keyboardScrollOffset)
                gEasyChatWork->scrollChange = -1;
            pressedUpDown = TRUE;
        }
        else if (JOY_REPT(DPAD_DOWN))
        {
            if (gEasyChatWork->keyboardRow < gEasyChatWork->numKeyboardRows - 1)
                gEasyChatWork->keyboardRow++;
            else
                return FALSE;
            if (gEasyChatWork->keyboardRow > gEasyChatWork->keyboardScrollOffset + 3)
                gEasyChatWork->scrollChange = 1;
            pressedUpDown = TRUE;
        }
        if (pressedUpDown)
        {
            if (gEasyChatWork->scrollChange)
                return FALSE;
            EasyChat_AdjustGroupColumn();
            return TRUE;
        }
    }

    if (JOY_REPT(DPAD_LEFT))
    {
        if (gEasyChatWork->keyboardColumn)
            gEasyChatWork->keyboardColumn--;
        else
            gEasyChatWork->keyboardColumn = gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow];
        pressedLeftRight = TRUE;
    }
    else if (JOY_REPT(DPAD_RIGHT))
    {
        if (gEasyChatWork->inButtonWindow
         || gEasyChatWork->keyboardColumn == gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow])
            gEasyChatWork->keyboardColumn = 0;
        else
            gEasyChatWork->keyboardColumn++;
        pressedLeftRight = TRUE;
    }

    if (pressedLeftRight)
    {
        u8 wasInButtonWindow = gEasyChatWork->inButtonWindow;

        gEasyChatWork->inButtonWindow =
            (gEasyChatWork->keyboardColumn == gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow]);
        if (gEasyChatWork->inButtonWindow)
        {
            gEasyChatWork->keyboardRow -= gEasyChatWork->keyboardScrollOffset;
            if (gEasyChatWork->keyboardRow == 0)
            {
                gEasyChatWork->keyboardRow = 1;
                gEasyChatWork->keyboardColumn = gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow];
            }
        }
        else if (wasInButtonWindow)
        {
            gEasyChatWork->keyboardRow += gEasyChatWork->keyboardScrollOffset;
            if (gEasyChatWork->keyboardColumn)
                gEasyChatWork->keyboardColumn = gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow] - 1;
        }
        return TRUE;
    }

    return FALSE;
}

void EasyChat_AdjustGroupColumn(void)
{
    if (gEasyChatWork->keyboardColumn >= gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow])
        gEasyChatWork->keyboardColumn = gEasyChatWork->keyboardRowLengths[gEasyChatWork->keyboardRow] - 1;
}

void EasyChat_CalcSelectedGroup(void)
{
    if (gEasyChatWork->inAlphabetMode == 0)
        gEasyChatWork->selectedGroupId = gEasyChatWork->unlockedGroupIds[gEasyChatWork->keyboardRow][gEasyChatWork->keyboardColumn];
    else
        gEasyChatWork->selectedGroupId = gEasyChatWork->alphabetGroupIds[gEasyChatWork->keyboardRow][gEasyChatWork->keyboardColumn];
}

bool8 EasyChat_GetWordCursorPosition(void)
{
    bool8 pressedUpDown = FALSE;

    gEasyChatWork->scrollChange = 0;
    if (JOY_REPT(DPAD_UP))
    {
        if (gEasyChatWork->wordSelectRow == 0)
            return FALSE;
        gEasyChatWork->wordSelectRow--;
        if (gEasyChatWork->wordSelectRow < gEasyChatWork->wordSelectScrollOffset)
        {
            gEasyChatWork->scrollChange = -1;
            return FALSE;
        }
        pressedUpDown = TRUE;
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        if (gEasyChatWork->wordSelectRow >= gEasyChatWork->numWordSelectRows - 1)
            return FALSE;
        gEasyChatWork->wordSelectRow++;
        if (gEasyChatWork->wordSelectRow >= gEasyChatWork->wordSelectScrollOffset + 4)
        {
            gEasyChatWork->scrollChange = 1;
            return FALSE;
        }
        pressedUpDown = TRUE;
    }

    if (pressedUpDown)
    {
        EasyChat_AdjustWordRow();
        return TRUE;
    }

    if (JOY_REPT(DPAD_LEFT))
    {
        if (--gEasyChatWork->wordSelectColumn < 0)
            gEasyChatWork->wordSelectColumn = gEasyChatWork->wordSelectRowLengths[gEasyChatWork->wordSelectRow] - 1;
        return TRUE;
    }
    else if (JOY_REPT(DPAD_RIGHT))
    {
        if (++gEasyChatWork->wordSelectColumn >= gEasyChatWork->wordSelectRowLengths[gEasyChatWork->wordSelectRow])
            gEasyChatWork->wordSelectColumn = 0;
        return TRUE;
    }

    if (JOY_NEW(START_BUTTON))
    {
        if (gEasyChatWork->wordSelectScrollOffset != 0)
        {
            gEasyChatWork->scrollChange = -gEasyChatWork->wordSelectScrollOffset;
            if (gEasyChatWork->scrollChange < -4)
                gEasyChatWork->scrollChange = -4;
        }
        gEasyChatWork->wordSelectRow += gEasyChatWork->scrollChange;
        gEasyChatWork->scrollSpeedMagnitude = 4;
        return FALSE;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        if (gEasyChatWork->wordSelectScrollOffset < gEasyChatWork->numWordSelectRows - 4)
        {
            gEasyChatWork->scrollChange =
                (gEasyChatWork->numWordSelectRows - 4) - gEasyChatWork->wordSelectScrollOffset;
            if (gEasyChatWork->scrollChange > 4)
                gEasyChatWork->scrollChange = 4;
        }
        gEasyChatWork->wordSelectRow += gEasyChatWork->scrollChange;
        gEasyChatWork->scrollSpeedMagnitude = 4;
        return FALSE;
    }

    return FALSE;
}

void EasyChat_AdjustWordRow(void)
{
    if (gEasyChatWork->wordSelectColumn >= gEasyChatWork->wordSelectRowLengths[gEasyChatWork->wordSelectRow])
        gEasyChatWork->wordSelectColumn = gEasyChatWork->wordSelectRowLengths[gEasyChatWork->wordSelectRow] - 1;
}

void EasyChat_ClearAllWords(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->unkA; i++)
        SetPhraseWord(i, 0xFFFF);
}

void EasyChat_CopyCodesToWork(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->unkA; i++)
        gEasyChatStruct->unk4[i] = gEasyChatStruct->unkC[i];
}

bool8 EasyChat_SetDecidedWord(void)
{
    u16 easyChatWord = gEasyChatWork->selectedGroupWords[gEasyChatWork->wordSelectRow][gEasyChatWork->wordSelectColumn];

    if (gEasyChatWork->restrictLongWords
     && gEasyChatWork->longWordCountsByRow[gEasyChatWork->mainCursorRow] >= 2
     && HandleGROUP(easyChatWord) == 7)
        return FALSE;

    SetPhraseWord(gEasyChatWork->selectedPhraseWordIndex, easyChatWord);
    EasyChat_DrawEditArea();
    return TRUE;
}

void InitPhraseWordBuffer(void)
{
    u16 wordIndex = 0;
    u16 i;
    u16 j;
    u16 extraWidth;

    for (i = 0; i < gEasyChatWork->numRows; i++)
    {
        gEasyChatWork->longWordCountsByRow[i] = 0;
        for (j = 0; j < gEasyChatWork->numColumns; j++)
        {
            gEasyChatStruct->unkC[wordIndex] = gEasyChatStruct->unk4[wordIndex];
            extraWidth = HandleGROUP(gEasyChatStruct->unkC[wordIndex]);
            extraWidth = (extraWidth > 5) ? extraWidth - 5 : 0;
            if (extraWidth == 2)
                gEasyChatWork->longWordCountsByRow[i]++;
            gEasyChatWork->phraseWordSpacing[i][j] = extraWidth;
            wordIndex++;
        }
    }
}

void SetPhraseWord(u16 index, u16 easyChatWord)
{
    u16 column, row, oldWordLength, newWordLength;

    row = index / gEasyChatWork->numColumns;
    column = index % gEasyChatWork->numColumns;

    oldWordLength = HandleGROUP(gEasyChatStruct->unkC[index]);
    newWordLength = HandleGROUP(easyChatWord);

    if (oldWordLength == 7 && newWordLength != 7)
        gEasyChatWork->longWordCountsByRow[row]--;
    if (oldWordLength != 7 && newWordLength == 7)
        gEasyChatWork->longWordCountsByRow[row]++;

    newWordLength = (newWordLength > 5) ? newWordLength - 5 : 0;
    gEasyChatWork->phraseWordSpacing[row][column] = newWordLength;
    gEasyChatStruct->unkC[index] = easyChatWord;
}

u8 EasyChat_CountChangedWords(void)
{
    u16 r8 = 0;
    u16 i;
    u8 *r1;
    u8 *r2;

    for (i = 0; i < gEasyChatStruct->unkA; i++)
    {
        HandleAsmUnifiedCleanup(gEasyChatWork->wordPrintBuffer, gEasyChatStruct->unk4[i], 0);
        HandleAsmUnifiedCleanup(gEasyChatWork->wordCompareBuffer, gEasyChatStruct->unkC[i], 0);
        r1 = gEasyChatWork->wordPrintBuffer;
        r2 = gEasyChatWork->wordCompareBuffer;
        while (*r1 == *r2 && *r1 != 0xFF)
        {
            r1++;
            r2++;
        }
        if (*r1 != *r2)
            r8++;
    }
    return r8;
}

bool8 IsPhraseEmpty(void)
{
    u16 i;

    for (i = 0; i < gEasyChatStruct->unkA; i++)
    {
        if (gEasyChatStruct->unkC[i] != 0xFFFF)
            return FALSE;
    }
    return TRUE;
}

// CheckMysteryEventPhrase
bool8 EasyChat_CheckMysteryEventPhrase(void)
{
    u16 i;
    u8 *r3;
    u8 *r4;

    for (i = 0; i < 4; i++)
    {
        HandleAsmUnifiedCleanup(gEasyChatWork->wordPrintBuffer, gEasyChatStruct->unkC[i], 0);
        HandleAsmUnifiedCleanup(gEasyChatWork->wordCompareBuffer, gMysteryEventPhrase[i], 0);
        r3 = gEasyChatWork->wordPrintBuffer;
        r4 = gEasyChatWork->wordCompareBuffer;
        while (*r3 != 0xFF && *r4 != 0xFF)
        {
            if (*r3++ != *r4++)
                return FALSE;
        }
        if (*r3 != 0xFF || *r4 != 0xFF)
            return FALSE;
    }
    return TRUE;
}

u8 EasyChat_GetBerryMasterWifePhrase(void)
{
    u16 i;

    for (i = 0; i < 5; i++)
    {
        u8 *ptr;
        u8 *r3;

        ptr = HandleAsmUnifiedCleanup(gEasyChatWork->phrasePrintBuffer, gEasyChatStruct->unkC[0], 0);
        *ptr++ = CHAR_SPACE;
        HandleAsmUnifiedCleanup(ptr, gEasyChatStruct->unkC[1], 0);

        ptr = HandleAsmUnifiedCleanup(gEasyChatWork->berryMasterWifePhraseBuffer, gBerryMasterWifePhrases[i][0], 0);
        *ptr++ = CHAR_SPACE;
        HandleAsmUnifiedCleanup(ptr, gBerryMasterWifePhrases[i][1], 0);

        ptr = gEasyChatWork->phrasePrintBuffer;
        r3 = gEasyChatWork->berryMasterWifePhraseBuffer;
        while (*ptr != EOS && *r3 != EOS)
        {
            if (*ptr++ != *r3++)
                break;
        }
        if (*ptr == EOS && *r3 == EOS)
            return i + 1;
    }
    return 0;
}

void EasyChat_CopyPhraseToResult(void)
{
    u8 *ptr;

    ptr = HandleAsmUnifiedCleanup(gStringVar2, gEasyChatWork->temporaryWords[0], 0);
    *ptr++ = CHAR_SPACE;
    HandleAsmUnifiedCleanup(ptr, gEasyChatWork->temporaryWords[1], 0);
}

void EasyChat_ClearMenu(void)
{
    PlaySE(SE_SELECT);
    Menu_EraseScreen();
}
