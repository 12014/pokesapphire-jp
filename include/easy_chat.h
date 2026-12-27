#ifndef GUARD_EASYCHAT_H
#define GUARD_EASYCHAT_H

#include "main.h"

struct Sprite;

enum {
    FRAMEID_GENERAL_3x2,
    FRAMEID_MAIL,
    FRAMEID_INTERVIEW_SHOW_PERSON,
    FRAMEID_COMBINE_TWO_WORDS,
    FRAMEID_GENERAL_2x2,
    FRAMEID_INTERVIEW,
};

struct EasyChatWindowAnimSource
{
    u16 tilemapX;
    u16 tilemapY;
    u16 tilemapXStep;
    u16 tilemapYStep;
    void *tilemap;
    u16 tilemapWidth;
};

struct EasyChatScreen
{
    MainCallback exitCallback;  // main cb 2
    u16 *savedPhrase;
    u8 type;
    u8 frameId;
    u8 maxWords;
    u8 displayedPersonType;
    u16 currentPhrase[9];
    void (*screenCallback)(void);
    u16 funcState;
    bool8 inAlphabetMode;
    u8 selectedPhraseWordIndex;
    u16 numUnlockedGroups;
    u8 unlockedGroupIds[8][NUM_GROUP_NAME_COLUMNS];
    u8 alphabetGroupIds[NUM_ALPHABET_ROWS][NUM_ALPHABET_COLUMNS];
    u8 optionalGroupUnlocked[EC_NUM_GROUPS - EC_GROUP_EVENTS];
    u8 restrictLongWords;
    u8 longWordCountsByRow[3];
    s8 numColumns;
    s8 numRows;
    s8 mainCursorColumn;
    s8 mainCursorRow;
    bool8 mainCursorMoved;
    u16 phraseFrameLeft;
    u16 phraseFrameTop;
    u8 phraseWordSpacing[3][3];
    u8 keyboardCursorMoved;
    u8 filler96;
    struct Sprite *mainCursorSprite;
    struct Sprite *rectangleCursorPrimarySprite;
    struct Sprite *rectangleCursorMiddleSprite;
    struct Sprite *wordSelectCursorSprite;
    struct Sprite *scrollIndicatorSprites[2];
    struct Sprite *startSelectButtonSprites[2];
    u8 lowerWindowAnimDirty;
    u8 fillerB9;
    u16 lowerWindowAnimState;
    u8 fillerBC[2];
    u16 lowerWindowAnimRectCount;  // length of lowerWindowAnimRects and lowerWindowAnimSources arrays
    u16 lowerWindowAnimFramesRemaining;
    u8 fillerC2[2];
    u16 lowerWindowAnimRects[8][8];
    struct EasyChatWindowAnimSource lowerWindowAnimSources[8];
    s8 keyboardRow;
    s8 keyboardColumn;
    s8 keyboardRowLengths[8];
    s8 keyboardScrollOffset;
    s8 keyboardLastRow;
    s8 inButtonWindow;
    u8 selectedGroupId;
    u8 wordSelectCursorMoved;
    u8 filler1D3;
    u16 scrollOffset;
    u16 scrollDest;
    u8 scrollSpeedMagnitude;
    s8 scrollSpeed;
    s8 scrollChange;
    u8 filler1DB;
    void (*postScrollCallback)(void);
    u16 wordGroupTilemapBuffer[30 * 20];
    u16 frame2x2TilemapBuffer[20 * 6];
    u16 frame3x2TilemapBuffer[30 * 6];
    u16 frame3x3TilemapBuffer[30 * 8];
    u16 frame2x1TilemapBuffer[20 * 4];
    u16 frame1x1TilemapBuffer[11 * 4];
    u16 inputSelectTilemapBuffer[30 * 10];
    u16 buttonTilemapBuffer[6 * 8];
    u32 fillerE78;
    u16 wordSortCounts[EC_NUM_GROUPS];
    u16 unlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS][EC_MAX_WORDS_IN_GROUP];
    u16 numUnlockedAlphabetWords[EC_NUM_ALPHABET_GROUPS];
    u16 numUnlockedWordsByGroup[EC_NUM_GROUPS];
    const u8 *ecWordStrings[EC_NUM_GROUPS][0x100];
    s8 wordSelectRow;
    s8 wordSelectColumn;
    s8 wordSelectRowLengths[86];
    s8 numWordSelectRows;
    s8 wordSelectScrollOffset;
    u16 selectedGroupWords[86][NUM_WORD_SELECT_COLUMNS];
    u8 framePaletteBlendIndex;
    u8 filler93BF;
    u16 framePaletteBlendColors[3][9];
    s8 *indicatorScrollOffsetPtr;
    u8 scrollIndicatorsActive;
    s8 indicatorScrollOffsetMax;
    u8 filler93FE[2];
    struct Sprite *modeWindowSprite;
    u8 filler9404[4];
    u16 temporaryPhrase[2];
    u8 instructionsText1[23];
    u8 instructionsText2[23];
    u8 confirmText1[23];
    u8 confirmText2[23];
    u8 unusedBuffer[23];
    u8 groupNamePrintBuffer[22];
    u8 wordPrintBuffer[10];
    u8 wordCompareBuffer[10];
    u8 phrasePrintBuffer[64];
    u8 berryMasterWifePhraseBuffer[64];
    u8 wordSelectClearText[32];
    u8 titlePrintBuffer[48];
    u8 filler9579[3];
};

// The display and word routines in easy_chat_2.c load this pointer from ROM.
// In the same compilation unit, agbcc folds it into a direct gSharedMem address.
extern struct EasyChatScreen *const gEasyChatScreen;

void InitEasyChatPhrases(void);
void ShowEasyChatScreen(void);
u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord);
u16 GetEasyChatWordStringLength(u16 easyChatWord);
void InitializeEasyChatWordArray(u16 *words, u16 length);
u8 *ConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows);
u16 GetRandomEasyChatWordFromGroup(u16 groupId);
u16 UnlockRandomTrendySaying(void);
bool8 IsEasyChatGroupUnlocked(u8 groupId);
u16 EasyChat_GetNumWordsInGroup(u8 groupId);
u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId);
void DoEasyChatScreen(u8 type, u16 *words, MainCallback exitCallback, u8 displayedPersonType);
void UnlockTrendySaying(u8 wordIndex);


// easy_chat_2.c
void LoadEasyChatGfx(void);
void SetMainCursorState(u8 state);
void CreateRectangleCursorSprites(void);
void DestroyRectangleCursorSprites(void);
void SetWordSelectCursorVisibility(u8 visible);
void HideScrollAndPageIndicators(void);
void SetScrollAndPageIndicatorMode(u8 animNum);
void CreateInterviewSceneSprites(u8 displayedPersonType, u8 frameId);
void CreateModeWindowSprite(void);
void UpdateModeWindowAnim(void);
void SetModeWindowAnimForVisibility(u8 visible);
void InitEasyChatBgs(void);
void PrintEasyChatStdMessage(u8 msgId);
void PrintTitle(u8 type);
void PrintCurrentPhrase(void);
void PrintCurrentPhraseAsText(void);
void ClearPhraseWindow(void);
void PrintKeyboardText(void);
void RestoreKeyboardScrollOffset(void);
void ResetLowerWindowScroll(void);
void ClearWordSelectWindow(void);
void PrintInitialWordSelectText(void);
void PrintWordSelectRowsDuringScroll(void);
void PrintKeyboardRowsDuringScroll(void);
void InitLowerWindowScroll(u8 speed);
bool8 UpdateLowerWindowScroll(void);
void ResetLowerWindowAnimState(void);
bool8 RunKeyboardOpenAnimation(void);
bool8 RunKeyboardCloseAnimation(void);
bool8 RunKeyboardModeSwitchCloseAnimation(void);
bool8 RunKeyboardModeSwitchOpenAnimation(void);
bool8 RunWordSelectOpenAnimation(void);
bool8 RunReturnToKeyboardAnimation(void);
bool8 RunWordSelectCloseAnimation(void);
void CopyLowerWindowAnimToVram(void);
bool8 DoesEasyChatPhraseExceedWidth(const u16 *words, u8 numColumns, u8 numRows, u16 maxLength);
void SetUnlockedWordsByAlphabet(void);
void LoadEasyChatStrings(void);
void SetSelectedWordGroup(void);
u8 *CopyEasyChatWordPadded(u8 *dest, u16 easyChatWord, u16 totalChars);

#endif // GUARD_EASYCHAT_H
