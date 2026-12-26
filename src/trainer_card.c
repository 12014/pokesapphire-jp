#include "global.h"
const u8 gMenuTrainerCard_Gfx[] =
    INCBIN_U8("graphics/trainer_card/trainer_card.4bpp");

const u8 gTrainerCardBadgesGfx[] =
    INCBIN_U8("graphics/trainer_card/badges.4bpp");

#define gBadgesTiles (gMenuTrainerCard_Gfx + 0x1400)

#include "trainer_card.h"
#include "constants/songs.h"
#include "contest_util.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "field_effect.h"
#include "graphics.h"
#include "link.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "util.h"
typedef void (*Callback)(void);

#define CHAR_POKEDEX_SUFFIX_HI 0x1B /* Long-vowel suffix character. */
#define CHAR_POKEDEX_SUFFIX_KI 0x07 /* Ki suffix character. */

struct Struct2000000
{
    /*0x00*/ u8 current_state;
    /*0x01*/ bool8 isShowingLinkCard;
    /*0x02*/ u8 starCount;
    /*0x03*/ bool8 backSideShown;
    /*0x04*/ u8 var_4;
    /*0x05*/ bool8 showColon;
    /*0x06*/ u8 frameCounter; /* Used to flash colon */
    /*0x07*/ bool8 showPokedexCount;
    /*0x08*/ bool8 showHallOfFame;
    /*0x09*/ bool8 showLinkBattleStatus;
    /*0x0A*/ bool8 showBattleTowerStatus;
    /*0x0B*/ bool8 showContestRecord;
    /*0x0C*/ bool8 showMixingRecord;
    /*0x0D*/ bool8 showTradingRecord;
    /*0x0E*/ bool8 ownedBadges[8];
    /*0x16*/ u8 filler_16[10];
    /*0x20*/ u8 easyChatPhrase[4][8];
    /*0x60*/ Callback *var_60;
    /*0x64*/ struct TrainerCard displayedCard;
};

extern struct LinkPlayerObjectEvent gLinkPlayerObjectEvents[];

EWRAM_DATA struct TrainerCard gTrainerCards[4] = {0};

struct Struct2000000 *const gTrainerCardPtr = (struct Struct2000000 *)gSharedMem;


bool8 TrainerCard_Init(struct Task *);
bool8 TrainerCard_WaitForFadeInToFinish(struct Task *);
bool8 TrainerCard_WaitForKeys(struct Task *);
bool8 TrainerCard_StartFlipAntimation(struct Task *);
bool8 TrainerCard_WaitForFlipToFinish(struct Task *);
bool8 TrainerCard_FadeOut(struct Task *);
bool8 TrainerCard_WaitForFadeOutToFinishAndQuit(struct Task *);

bool8 (*const TrainerCard_StateMachine[])(struct Task *) =
{
    TrainerCard_Init,
    TrainerCard_WaitForFadeInToFinish,
    TrainerCard_WaitForKeys,
    TrainerCard_StartFlipAntimation,
    TrainerCard_WaitForFlipToFinish,
    TrainerCard_FadeOut,
    TrainerCard_WaitForFadeOutToFinishAndQuit,
};

static const u8 sTrainerCardPlayTimeSeparators[4] =
{
    CHAR_COLON, EOS, CHAR_SPACE, EOS
};

bool8 TrainerCard_InitFlipAnimation(struct Task *);
bool8 TrainerCard_ScaleDownFlipAnimation(struct Task *);
bool8 TrainerCard_SwitchToNewSide(struct Task *);
bool8 TrainerCard_ScaleUpFlipAnimation(struct Task *);
bool8 TrainerCard_FinishFlipAnimation(struct Task *);

bool8 (*const TrainerCard_FlipAnimationStateMachine[])(struct Task *) =
{
    TrainerCard_InitFlipAnimation,
    TrainerCard_ScaleDownFlipAnimation,
    TrainerCard_SwitchToNewSide,
    TrainerCard_ScaleUpFlipAnimation,
    TrainerCard_FinishFlipAnimation,
};

extern const u8 gMenuTrainerCardFront_Tilemap[];
extern const u8 gMenuTrainerCardFront2_Tilemap[];

const void *const sTrainerCardTilemaps[] =
{
    gMenuTrainerCardFront_Tilemap,
    gMenuTrainerCardFront2_Tilemap,
};

const u8 gTrainerCardBackNameLabel[] = _("のトレーナーカード");
const u8 gTrainerCardBackHallOfFameLabel[] = _("はじめての　でんどういり");
const u8 gTrainerCardBackHallOfFameTimeColon[] = _("：");
const u8 gTrainerCardBackLinkBattlesLabel[] = _("ケーブルたいせん　かち　　　　　　まけ");
const u8 gTrainerCardBackBattleTowerLabel[] = _("バトルタワー　かち　　　　　　かちぬき");
const u8 gTrainerCardBackLinkContestsLabel[] = _("ともだちとコンテスト　ゆうしょう");
const u8 gTrainerCardBackLinkPokeblocksLabel[] = _("ともだちと　つくった　ポロック　　　　　　こ");
const u8 gTrainerCardBackPokemonTradesLabel[] = _("ポケモンを　こうかん");
const u8 gTrainerCardMaleSymbol[] = _("おとこ");
const u8 gTrainerCardFemaleSymbol[] = _("おんな");
const u8 gTrainerCardBadgeCountInitial[] = _("$");
const u8 gSaveMenuPlayerNameLabel[] = _("しゅじんこう");
const u8 gSaveMenuBadgesLabel[] = _("もっているバッジ");
const u8 gSaveMenuBadgesSuffix[] = _("こ");
const u8 gSaveMenuPokedexLabel[] = _("ポケモンずかん");
const u8 gSaveMenuPlayTimeLabel[] = _("プレイじかん");

const u8 gMenuTrainerCard0Star_Pal[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_0star_fixed.gbapal");
const u8 gMenuTrainerCard1Star_Pal[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_1star_fixed.gbapal");
const u8 gMenuTrainerCard2Star_Pal[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_2star_fixed.gbapal");
const u8 gMenuTrainerCard3Star_Pal[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_3star_fixed.gbapal");
const u8 gMenuTrainerCard4Star_Pal[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_4star_fixed.gbapal");

const u16 *const gTrainerCardPalettes[] =
{
    (const u16 *)(gMenuTrainerCard0Star_Pal + 1),
    (const u16 *)(gMenuTrainerCard1Star_Pal + 1),
    (const u16 *)(gMenuTrainerCard2Star_Pal + 1),
    (const u16 *)(gMenuTrainerCard3Star_Pal + 1),
    (const u16 *)(gMenuTrainerCard4Star_Pal + 1),
};

const u16 gTrainerCardFemalePalette[] =
    INCBIN_U16("graphics/trainer_card/trainer_card_female.gbapal");
const u16 gBadgesPalette[] =
    INCBIN_U16("graphics/trainer_card/badges.gbapal");
const u16 gTrainerCardTextPalette[] =
    INCBIN_U16("graphics/trainer_card/trainer_card_text.gbapal");
const u16 gTrainerCardFooterPalette[] =
    INCBIN_U16("graphics/trainer_card/trainer_palette_6c.gbapal");
const u16 gTrainerCardBadgesMap[][4] =
    INCBIN_U16("graphics/trainer_card/83B5F8C_map.bin");

const u8 gMenuTrainerCardFront_Tilemap[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_front.map.bin");
const u8 gMenuTrainerCardBack_Tilemap[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_back.map.bin");
const u8 gMenuTrainerCardFront2_Tilemap[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_front_2.map.bin");
const u8 gMenuTrainerCardBackground_Tilemap[] =
    INCBIN_U8("graphics/trainer_card/trainer_card_background.map.bin");

u16 GetPokedexSeenCount(void);

enum
{
    TD_SHOWING_LINK_CARD,
    TD_CARD_INDEX,
    TD_CALLBACK,
};

static void MainCallbackPlayerIndex(void);
static void CB2_TrainerCard(void);
static void VblankCb_TrainerCard(void);
static void TrainerCard_InitScreenForPlayer(Callback callBack);
static void TrainerCard_InitScreenForLinkPlayer(u8 arg1, Callback callBack);
void TrainerCard_FillTrainerCardStruct(void);
static void nullsub_60(u8);
static u32 sav12_xor_get_clamped_above(u8 index, u32 maxVal);
static u8 TrainerCard_GetStarCount(struct TrainerCard *);
static void ResetGpuRegs(void);
static void InitGpuRegs(void);
static void HandleDmaFill16Large(void);
static void HandleDmaFill16Defvars(void);
static void HandleCHARBASE(void);
static void HandleTrainerCardFillTrainer(void);
static void TrainerCard_FillFlags(void);
static void CB2_InitTrainerCard(void);
static void HandleMultistepInitMenuWindow(void);
static void HandleTrainerCardResetOffset(void);
static void HandleTrainerCardLoadTrainer(void);
static void nullsub_15(void);
static void HandleTrainerCardCreateState(void);
static void TrainerCard_CreateStateMachine(void);
static void TrainerCard_RunStateMachine(u8 taskId);
static void TrainerCard_CreatePrintPlayTimeTask(void);
static void TrainerCard_DestoryPlayTimeTask(void);
static void TrainerCard_Front_PrintPlayTime(u8 taskId);
static void TrainerCard_CreateFlipAnimationTask(void);
static u8 TrainerCard_HasFlipAnimationFinished(void);
static void TrainerCard_RunFlipAnimationStateMachine(u8 taskId);
static void TrainerCard_FlipAnimationHBlankCallback(void);
static void TrainerCard_DrawCard(void);
static void TrainerCard_DrawCardFront(void);
static void TrainerCard_DrawCardBack(void);
static void TrainerCard_ResetOffsetRegisters(void);
static void TrainerCard_CopyGraphics(void);
static void TrainerCard_LoadPalettes(void);
static void TrainerCard_LoadTrainerGraphics(void);
static void TrainerCard_LoadCardTileMap(void);
static void HandleTrainerCardCopyTilemap(void);
static void HandleTrainerCardCopyTilemapInitialize(void);
static void TrainerCard_CopyTilemap(u16 *dest, const u16 *src);
static void TrainerCard_LoadTrainerTilemap(void);
static void TrainerCard_DrawStars(void);
static void TrainerCard_DisplayBadges(void);
static void TrainerCard_ClearTrainerGraphics(void);
static void TrainerCard_ClearPokedexLabel(void);
static void TrainerCard_Front_PrintTexts(void);
static void TrainerCard_Back_PrintTexts(void);
static void TrainerCard_Front_PrintTrainerID(void);
static void TrainerCard_Front_PrintMoney(void);
static void TrainerCard_Front_PrintPokedexCount(void);
static void TrainerCard_Front_PrintPlayTimeDigits(void);
static void TrainerCard_PrintEasyChatPhrase(void);
static void TrainerCard_Back_PrintName(void);
static void TrainerCard_Back_PrintHallOfFameTime_Label(void);
static void TrainerCard_Back_PrintHallOfFameTime(void);
static void TrainerCard_Back_PrintLinkBattlesLabel(void);
static void TrainerCard_Back_PrintLinkBattles(void);
static void TrainerCard_Back_PrintBattleTower_Label(void);
static void TrainerCard_Back_PrintBattleTower(void);
static void TrainerCard_Back_PrintLinkContests_Label(void);
static void TrainerCard_Back_PrintLinkContests(void);
static void TrainerCard_Back_PrintLinkPokeblocks_Label(void);
static void TrainerCard_Back_PrintLinkPokeblocks(void);
static void TrainerCard_Back_PrintPokemonTrades_Label(void);
static void TrainerCard_Back_PrintPokemonTrades(void);
void PrintPlayerSexAt(s16 left, s16 top);


void TrainerCard_ShowPlayerCard(Callback arg1)
{
    TrainerCard_InitScreenForPlayer(arg1);
    SetMainCallback2(MainCallbackPlayerIndex);
}

void TrainerCard_ShowLinkCard(u8 playerIndex, Callback arg2)
{
    TrainerCard_InitScreenForLinkPlayer(playerIndex, arg2);
    SetMainCallback2(MainCallbackPlayerIndex);
}


static void MainCallbackPlayerIndex(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetGpuRegs();
        HandleTrainerCardFillTrainer();
        gMain.state++;
        break;
    case 1:
        HandleDmaFill16Large();
        gMain.state++;
        break;
    case 2:
        HandleDmaFill16Defvars();
        gMain.state++;
        break;
    case 3:
        HandleCHARBASE();
        CB2_InitTrainerCard();
        gMain.state++;
        break;
    case 4:
        HandleMultistepInitMenuWindow();
        gMain.state++;
    case 5:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 6:
        HandleTrainerCardLoadTrainer();
        gMain.state++;
        break;
    case 7:
        HandleTrainerCardResetOffset();
        gMain.state++;
        break;
    case 8:
        nullsub_15();
        HandleTrainerCardCreateState();
        InitGpuRegs();
        SetMainCallback2(CB2_TrainerCard);
        break;
    }
}

static void CB2_TrainerCard(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VblankCb_TrainerCard(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    gTrainerCardPtr->frameCounter++;
    if (gTrainerCardPtr->frameCounter >= 60)
    {
        gTrainerCardPtr->frameCounter = 0;
        gTrainerCardPtr->showColon ^= 1;
    }
    if (gTrainerCardPtr->var_4)
        DmaCopy16(3, &gScanlineEffectRegBuffers[0], &gScanlineEffectRegBuffers[1], 0x140);
}

static void TrainerCard_InitScreenForPlayer(Callback callBack)
{
    u8 taskId = CreateTask(nullsub_60, 0xFF);
    struct Task *task = &gTasks[taskId];
    task->data[TD_SHOWING_LINK_CARD] = FALSE;
    StoreWordInTwoHalfwords(&task->data[TD_CALLBACK], (u32)callBack);
}

static void TrainerCard_InitScreenForLinkPlayer(u8 arg1, Callback callBack)
{
    u8 taskId = CreateTask(nullsub_60, 0xFF);

    struct Task *task = &gTasks[taskId];
    task->data[TD_SHOWING_LINK_CARD] = TRUE;
    task->data[TD_CARD_INDEX] = arg1;
    StoreWordInTwoHalfwords(&task->data[TD_CALLBACK], (u32)callBack);
}

void TrainerCard_FillTrainerCardStruct(void)
{
    u8 taskId = FindTaskIdByFunc(nullsub_60);
    struct Task *task = &gTasks[taskId];
    gTrainerCardPtr->isShowingLinkCard = task->data[TD_SHOWING_LINK_CARD];

    LoadWordFromTwoHalfwords((u16 *)&task->data[TD_CALLBACK], (u32 *)&gTrainerCardPtr->var_60);

    if (gTrainerCardPtr->isShowingLinkCard)
    {
        gTrainerCardPtr->displayedCard = gTrainerCards[task->data[TD_CARD_INDEX]];
    }
    else
    {
        TrainerCard_GenerateCardForPlayer(&gTrainerCardPtr->displayedCard);
    }
}

static void nullsub_60(u8 taskid)
{
}

void TrainerCard_GenerateCardForPlayer(struct TrainerCard *trainerCard)
{
    u32 playTime;
    bool32 enteredHallOfFame;
    bool8 r4;
    u8 i;

    trainerCard->gender = gSaveBlock2.playerGender;
    trainerCard->playTimeHours = gSaveBlock2.playTimeHours;
    trainerCard->playTimeMinutes = gSaveBlock2.playTimeMinutes;

    playTime = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    enteredHallOfFame = GetGameStat(GAME_STAT_ENTERED_HOF);
    if (!enteredHallOfFame)
    {
        playTime = 0;
    }
    trainerCard->firstHallOfFameA = playTime >> 16;
    trainerCard->firstHallOfFameB = (playTime >> 8) & 0xFF;
    trainerCard->firstHallOfFameC = playTime & 0xFF;

    trainerCard->hasPokedex = FlagGet(FLAG_SYS_POKEDEX_GET);
    trainerCard->var_3 = CompletedHoennPokedex();
    trainerCard->pokedexSeen = GetPokedexSeenCount();

    trainerCard->trainerId = (gSaveBlock2.playerTrainerId[1] << 8) | gSaveBlock2.playerTrainerId[0];

    // Link Cable Battles
    trainerCard->linkBattleWins = sav12_xor_get_clamped_above(GAME_STAT_LINK_BATTLE_WINS, 9999);
    trainerCard->linkBattleLosses = sav12_xor_get_clamped_above(GAME_STAT_LINK_BATTLE_LOSSES, 9999);

    // Contests w/ Friends
    trainerCard->contestsWithFriends = sav12_xor_get_clamped_above(GAME_STAT_WON_LINK_CONTEST, 999);

    // Pokéblocks w/ Friends
    trainerCard->pokeblocksWithFriends = sav12_xor_get_clamped_above(GAME_STAT_POKEBLOCKS_WITH_FRIENDS, 0xFFFF);

    // Pokémon Trades
    trainerCard->pokemonTrades = sav12_xor_get_clamped_above(GAME_STAT_POKEMON_TRADES, 0xFFFF);

    // Battle Tower
    trainerCard->battleTowerWins = gSaveBlock2.battleTower.totalBattleTowerWins;
    trainerCard->battleTowerLosses = gSaveBlock2.battleTower.bestBattleTowerWinStreak;
    if (trainerCard->battleTowerWins > 9999)
    {
        trainerCard->battleTowerWins = 9999;
    }
    if (trainerCard->battleTowerLosses > 9999)
    {
        trainerCard->battleTowerLosses = 9999;
    }

    r4 = FALSE;
    if (CountPlayerMuseumPaintings() > 4)
    {
        r4 = TRUE;
    }
    trainerCard->var_4 = r4;

    trainerCard->money = gSaveBlock1.money;

    for (i = 0; i < 4; i++)
    {
        trainerCard->var_28[i] = gSaveBlock1.easyChats.unk2B1C[i];
    }

    for (i = 0; i < 8; i++)
    {
        trainerCard->playerName[i] = gSaveBlock2.playerName[i];
    }

    trainerCard->stars = TrainerCard_GetStarCount(trainerCard);
}

u8 GetTrainerCards(u8 id)
{
    return gTrainerCards[id].stars;
}

static u32 sav12_xor_get_clamped_above(u8 index, u32 maxVal)
{
    u32 value = GetGameStat(index);

    if (value > maxVal)
    {
        value = maxVal;
    }

    return value;
}

static u8 TrainerCard_GetStarCount(struct TrainerCard *trainerCard)
{
    u8 value = 0;

    if (trainerCard->firstHallOfFameA != 0 || trainerCard->firstHallOfFameB != 0 || trainerCard->firstHallOfFameC != 0)
    {
        value++;
    }

    if (trainerCard->var_3)
    {
        value++;
    }

    if (trainerCard->battleTowerLosses > 49)
    {
        value++;
    }

    if (trainerCard->var_4)
    {
        value++;
    }

    return value;
}

static void ResetGpuRegs(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    REG_DISPCNT = 0;
}

static void InitGpuRegs(void)
{
    u16 backup;

    SetVBlankCallback(VblankCb_TrainerCard);

    backup = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK | INTR_FLAG_HBLANK;
    REG_IME = backup;

    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR | DISPSTAT_HBLANK_INTR;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

void HandleDmaFill16Large(void)
{
    DmaFill16Large(3, 0, (void *)VRAM, 0x10000, 0x1000);
}

void HandleDmaFill16Defvars(void)
{
    DmaFill16Defvars(3, 0, (void *)OAM, 0x400);
}

void HandleCHARBASE(void)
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

    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(23) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(9)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(10) | BGCNT_16COLOR | BGCNT_TXT256x256;
}

static void HandleTrainerCardFillTrainer(void)
{
    u8 i;

    TrainerCard_FillTrainerCardStruct();
    gTrainerCardPtr->current_state = 0;
    gTrainerCardPtr->backSideShown = FALSE;
    gTrainerCardPtr->var_4 = FALSE;
    gTrainerCardPtr->starCount = gTrainerCardPtr->displayedCard.stars;
    gTrainerCardPtr->showColon = 0;
    gTrainerCardPtr->frameCounter = 0;
    for (i = 0; i < 4; i++)
        EasyChat_GetWordText(gTrainerCardPtr->easyChatPhrase[i], gTrainerCardPtr->displayedCard.var_28[i]);
    TrainerCard_FillFlags();
}

static void TrainerCard_FillFlags(void)
{
    gTrainerCardPtr->showPokedexCount = 0;
    gTrainerCardPtr->showHallOfFame = 0;
    gTrainerCardPtr->showLinkBattleStatus = 0;
    gTrainerCardPtr->showBattleTowerStatus = 0;
    gTrainerCardPtr->showContestRecord = 0;
    gTrainerCardPtr->showMixingRecord = 0;
    gTrainerCardPtr->showTradingRecord = 0;
    memset(gTrainerCardPtr->ownedBadges, 0, sizeof(gTrainerCardPtr->ownedBadges));

    if (gTrainerCardPtr->displayedCard.hasPokedex)
        gTrainerCardPtr->showPokedexCount++;

    if (gTrainerCardPtr->displayedCard.firstHallOfFameA != 0
     || gTrainerCardPtr->displayedCard.firstHallOfFameB != 0
     || gTrainerCardPtr->displayedCard.firstHallOfFameC != 0)
        gTrainerCardPtr->showHallOfFame++;

    if (gTrainerCardPtr->displayedCard.linkBattleWins != 0 || gTrainerCardPtr->displayedCard.linkBattleLosses != 0)
        gTrainerCardPtr->showLinkBattleStatus++;

    if (gTrainerCardPtr->displayedCard.battleTowerWins != 0 || gTrainerCardPtr->displayedCard.battleTowerLosses != 0)
        gTrainerCardPtr->showBattleTowerStatus++;

    if (gTrainerCardPtr->displayedCard.contestsWithFriends != 0)
        gTrainerCardPtr->showContestRecord++;

    if (gTrainerCardPtr->displayedCard.pokeblocksWithFriends != 0)
        gTrainerCardPtr->showMixingRecord++;

    if (gTrainerCardPtr->displayedCard.pokemonTrades != 0)
        gTrainerCardPtr->showTradingRecord++;

    if (!gTrainerCardPtr->isShowingLinkCard)
    {
        u32 badgeFlag;
        int i = 0;

        badgeFlag = FLAG_BADGE01_GET;
        while (1)
        {
            if (FlagGet(badgeFlag))
                gTrainerCardPtr->ownedBadges[i]++;
            badgeFlag++;
            i++;
            if (badgeFlag > FLAG_BADGE08_GET)
            {
                break;
            }
        }
    }

}

void CB2_InitTrainerCard()
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
}

void HandleMultistepInitMenuWindow()
{
    Text_InitScreen(9);
    MultistepInitMenuWindowBegin(9);
}

static void HandleTrainerCardResetOffset()
{
    TrainerCard_ResetOffsetRegisters();
    TrainerCard_CopyGraphics();
    HandleTrainerCardCopyTilemapInitialize();
    TrainerCard_DrawCard();
}

static void HandleTrainerCardLoadTrainer()
{
    TrainerCard_LoadTrainerGraphics();
}

static void nullsub_15(void)
{
}

static void HandleTrainerCardCreateState()
{
    TrainerCard_CreateStateMachine();
}

static void TrainerCard_CreateStateMachine(void)
{
    u8 taskId;

    taskId = CreateTask(TrainerCard_RunStateMachine, 0);
    TrainerCard_RunStateMachine(taskId);
}

static void TrainerCard_RunStateMachine(u8 taskId)
{
    while (TrainerCard_StateMachine[gTrainerCardPtr->current_state](&gTasks[taskId]) != 0)
        ;
}

bool8 TrainerCard_Init(struct Task *task)
{
    gTrainerCardPtr->showColon = gSaveBlock2.playTimeSeconds & 1;
    gTrainerCardPtr->frameCounter = gSaveBlock2.playTimeVBlanks;
    TrainerCard_CreatePrintPlayTimeTask();
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
    gTrainerCardPtr->current_state++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFadeInToFinish(struct Task *task)
{
    if (!gPaletteFade.active)
        gTrainerCardPtr->current_state++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForKeys(struct Task *task)
{
    if (JOY_NEW(B_BUTTON))
    {
        gTrainerCardPtr->current_state = 5; /* Jump to fadeout state */
        return TRUE;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        /* It appears that it was previously possible to return the the front side
           after viewing the back side. This was probably removed due to being
           unintuitive. */
        if (gTrainerCardPtr->backSideShown)
        {
            gTrainerCardPtr->current_state = 5; /* Jump to fadeout state */
        }
        else
        {
            gTrainerCardPtr->backSideShown ^= 1; /* Switch to back side  */
            gTrainerCardPtr->current_state = 3; /* Jump to start flip animation state */
        }
        return TRUE;
    }

    return FALSE;
}

bool8 TrainerCard_StartFlipAntimation(struct Task *task)
{
    TrainerCard_CreateFlipAnimationTask();
    PlaySE(SE_CARD);
    gTrainerCardPtr->current_state++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFlipToFinish(struct Task *task)
{
    if (TrainerCard_HasFlipAnimationFinished())
        gTrainerCardPtr->current_state = 2; /* Return to wait for keys state */
    return FALSE;
}

bool8 TrainerCard_FadeOut(struct Task *task)
{
    TrainerCard_DestoryPlayTimeTask();
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTrainerCardPtr->current_state++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFadeOutToFinishAndQuit(struct Task *task)
{
    if (!gPaletteFade.active)
        SetMainCallback2((MainCallback)gTrainerCardPtr->var_60);
    return FALSE;
}

static void TrainerCard_CreatePrintPlayTimeTask(void)
{
    CreateTask(TrainerCard_Front_PrintPlayTime, 0);
    BasicInitMenuWindow(9);
}

static void TrainerCard_DestoryPlayTimeTask(void)
{
    u8 taskId = FindTaskIdByFunc(TrainerCard_Front_PrintPlayTime);

    if (taskId != 0xFF)
        DestroyTask(taskId);
}

static void TrainerCard_Front_PrintPlayTime(u8 taskId)
{
    u8 buffer[4];
    struct Task *task;

    memcpy(buffer, sTrainerCardPlayTimeSeparators, sizeof(buffer));
    task = &gTasks[taskId];
    TrainerCard_Front_PrintPlayTimeDigits();
    if (gTrainerCardPtr->showColon != task->data[TD_CARD_INDEX])
    {
        task->data[TD_CARD_INDEX] = gTrainerCardPtr->showColon;
        task->data[TD_SHOWING_LINK_CARD] ^= TRUE;
    }
    Menu_PrintText(&buffer[task->data[TD_SHOWING_LINK_CARD] * 2], 13, 12);
}

static void TrainerCard_CreateFlipAnimationTask(void)
{
    u8 taskId;

    taskId = CreateTask(TrainerCard_RunFlipAnimationStateMachine, 0);
    TrainerCard_RunFlipAnimationStateMachine(taskId);
}

static u8 TrainerCard_HasFlipAnimationFinished(void)
{
    if (FindTaskIdByFunc(TrainerCard_RunFlipAnimationStateMachine) == 0xFF)
        return TRUE;
    else
        return FALSE;
}

static void TrainerCard_RunFlipAnimationStateMachine(u8 taskId)
{
    while (TrainerCard_FlipAnimationStateMachine[gTasks[taskId].data[0]](&gTasks[taskId]) != 0)
        ;
}

bool8 TrainerCard_InitFlipAnimation(struct Task *task)
{
    u32 i;

    gTrainerCardPtr->var_4 = FALSE;
    ScanlineEffect_Clear();
    for (i = 0; i < 0xA0; i++)
        gScanlineEffectRegBuffers[1][i] = -4;
    SetHBlankCallback(TrainerCard_FlipAnimationHBlankCallback);
    gTrainerCardPtr->var_4 = TRUE;
    task->data[0]++;
    return FALSE;
}

bool8 TrainerCard_ScaleDownFlipAnimation(struct Task *task)
{
    s16 i;
    u32 r4, r5, r10, r7, r6, var_24, r9, var;

    gTrainerCardPtr->var_4 = FALSE;
    task->data[1] += 3;
    if (task->data[1] > 79)
        task->data[1] = 79;

    r7 = task->data[1];
    r9 = 160 - r7;
    r4 = r9 - r7;
    r6 = -r7 << 16;
    r5 = 0xA00000 / r4;
    r5 += 0xFFFF0000;
    var_24 = r6 + r5 * r4;
    r10 = r5 / r4;
    r5 *= 2;

    for (i = 0; i < r7;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = (u32)-i + -4,
        i++);
    for (; i < (s16)r9; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 -= r10;
        gScanlineEffectRegBuffers[0][i] = var + -4;
    }
    for (var = var_24 >> 16; i < 160;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = var + -4,
        i++);

    gTrainerCardPtr->var_4 = TRUE;
    if (task->data[1] > 74)
        task->data[0]++;

    return FALSE;
}

bool8 TrainerCard_SwitchToNewSide(struct Task *task)
{
    TrainerCard_DestoryPlayTimeTask();
    TrainerCard_DrawCard();
    if (!gTrainerCardPtr->backSideShown) {
        /* This code never runs because it is impossible to flip the back side back to the front side */
        TrainerCard_CreatePrintPlayTimeTask();
    }
    task->data[0]++;
    return TRUE;
}

bool8 TrainerCard_ScaleUpFlipAnimation(struct Task *task)
{
    s16 i;
    u32 r4, r5, r10, r7, r6, var_24, r9, var;

    gTrainerCardPtr->var_4 = FALSE;
    task->data[1] -= 3;
    if (task->data[1] <= 0)
        task->data[1] = 0;

    r7 = task->data[1];
    r9 = 160 - r7;
    r4 = r9 - r7;
    r6 = -r7 << 16;
    r5 = 0xA00000 / r4;
    r5 += 0xFFFF0000;
    var_24 = r6 + r5 * r4;
    r10 = r5 / r4;
    r5 /= 2;

    for (i = 0; i < r7;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = (u32)-i + -4,
        i++);
    for (; i < (s16)r9; i++)
    {
        var = r6 >> 16;
        r6 += r5;
        r5 += r10;
        gScanlineEffectRegBuffers[0][i] = var + -4;
    }
    for (var = var_24 >> 16; i < 160;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = var + -4,
        i++);

    gTrainerCardPtr->var_4 = TRUE;
    if (task->data[1] <= 0)
        task->data[0]++;

    return FALSE;
}

bool8 TrainerCard_FinishFlipAnimation(struct Task *task)
{
    u8 taskId;

    gTrainerCardPtr->var_4 = FALSE;
    SetHBlankCallback(NULL);
    TrainerCard_ResetOffsetRegisters();
    taskId = FindTaskIdByFunc(TrainerCard_RunFlipAnimationStateMachine);
    DestroyTask(taskId);
    return FALSE;
}

static void TrainerCard_FlipAnimationHBlankCallback(void)
{
    u16 bgVOffset = gScanlineEffectRegBuffers[1][REG_VCOUNT & 0xFF];

    REG_BG0VOFS = bgVOffset;
    REG_BG1VOFS = bgVOffset;
    REG_BG2VOFS = bgVOffset;
}

static void TrainerCard_DrawCard(void)
{
    if (gTrainerCardPtr->backSideShown)
        TrainerCard_DrawCardBack();
    else
        TrainerCard_DrawCardFront();
}

static void TrainerCard_DrawCardFront(void)
{
    Menu_EraseScreen();
    TrainerCard_ClearTrainerGraphics();
    TrainerCard_LoadCardTileMap();
    TrainerCard_LoadTrainerTilemap();
    TrainerCard_DrawStars();
    TrainerCard_DisplayBadges();
    TrainerCard_Front_PrintTexts();
}

static void TrainerCard_DrawCardBack(void)
{
    Menu_EraseScreen();
    TrainerCard_ClearTrainerGraphics();
    HandleTrainerCardCopyTilemap();
    TrainerCard_Back_PrintTexts();
}

static void TrainerCard_ResetOffsetRegisters(void)
{
    REG_BG0VOFS = -4;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = -4;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = -4;
}

static void TrainerCard_CopyGraphics(void)
{
    TrainerCard_LoadPalettes();
    LoadPalette(gTrainerCardFooterPalette, 0xE0, 32);
    DmaCopyLarge16(3, gMenuTrainerCard_Gfx, (void *)VRAM, 0x1480, 0x1000);
    DmaCopy16Defvars(3, gBadgesTiles, (void *)(VRAM + 0x1480), 0x400);
}

extern const u16 *const gTrainerCardPalettes[];

static void TrainerCard_LoadPalettes(void)
{
    LoadPalette(gTrainerCardPalettes[gTrainerCardPtr->starCount], 0, 48 * 2);
    LoadPalette(gBadgesPalette, 48, 16 * 2);
    LoadPalette(gTrainerCardTextPalette, 64, 16 * 2);
    if (gTrainerCardPtr->displayedCard.gender != MALE)
        LoadPalette(gTrainerCardFemalePalette, 16, 16 * 2);
}

static void TrainerCard_LoadTrainerGraphics(void)
{
    LoadTrainerGfx_TrainerCard(gTrainerCardPtr->displayedCard.gender, 80, (void *)(VRAM + 0x1880));
}

static void TrainerCard_LoadCardTileMap(void)
{
    const void *second = sTrainerCardTilemaps[1];
    const void *first = sTrainerCardTilemaps[0];
    const void *arr[] = {first, second};

    TrainerCard_CopyTilemap((u16 *)(VRAM + 0x4800), (const u16 *)arr[gTrainerCardPtr->isShowingLinkCard]);
}

static void HandleTrainerCardCopyTilemap(void)
{
    TrainerCard_CopyTilemap((u16 *)(VRAM + 0x4800), (const u16 *)gMenuTrainerCardBack_Tilemap);
}

static void HandleTrainerCardCopyTilemapInitialize(void)
{
    TrainerCard_CopyTilemap((u16 *)(VRAM + 0x5000), (const u16 *)gMenuTrainerCardBackground_Tilemap);
}

static void TrainerCard_CopyTilemap(u16 *dest, const u16 *src)
{
    s16 i, j;

    for (i = 0; i < 20; i++)
        for (j = 0; j < 30; j++, src++)
            dest[i * 32 + j] = *src;
}

static void TrainerCard_LoadTrainerTilemap(void)
{
    u16 r5 = 0xC4;
    u16 *ptr = (u16 *)(VRAM + 0x4000);
    s16 i;
    s16 j;

    for (i = 5; i < 13; i++)
    {
        for (j = 19; j < 27; j++, r5++)
            ptr[i * 32 + j] = r5 | 0x5000;
    }
}

static void TrainerCard_DrawStars(void)
{
    u16 *ptr = (u16 *)(VRAM + 0x4000);
    s16 i = 15;
    s16 var = 15 + gTrainerCardPtr->starCount;

    while (i < var)
    {
        ptr[6 * 32 + i] = 0x408F;
        i++;
    }
    while (i < 0x13)
    {
        ptr[6 * 32 + i] = 0;
        i++;
    }
}

static void TrainerCard_DisplayBadges(void)
{
    if (!gTrainerCardPtr->isShowingLinkCard)
    {
        u16 *ptr = (u16 *)(VRAM + 0x4000);
        s16 i;
        s16 r2;

        for (i = 0, r2 = 4; i < 8; i++, r2 += 3)
        {
            if (gTrainerCardPtr->ownedBadges[i] != 0)
            {
                ptr[15 * 32 + r2 + 0] = gTrainerCardBadgesMap[i][0] | 0x3000;
                ptr[15 * 32 + r2 + 1] = gTrainerCardBadgesMap[i][1] | 0x3000;
                ptr[16 * 32 + r2 + 0] = gTrainerCardBadgesMap[i][2] | 0x3000;
                ptr[16 * 32 + r2 + 1] = gTrainerCardBadgesMap[i][3] | 0x3000;
            }
        }
    }
}

static void TrainerCard_ClearTrainerGraphics(void)
{
    s16 i;
    u16 *ptr;

    for (i = 0, ptr = (u16 *)(VRAM + 0x4000); i < 0x400; i++, ptr++)
        *ptr = 0;
}

void TrainerCard_DrawMapLabelTilesA(s16 tileX, s16 tileY)
{
    u16 *tilemap = (u16 *)(VRAM + 0x4000);

    tilemap[(tileY << 5) + tileX] = 0x8C;
    tilemap[((tileY + 1) << 5) + tileX] = 0x9C;
}

void TrainerCard_DrawMapLabelTilesB(s16 tileX, s16 tileY)
{
    u16 *tilemap = (u16 *)(VRAM + 0x4000);

    tilemap[(tileY << 5) + tileX] = 0x8D;
    tilemap[((tileY + 1) << 5) + tileX] = 0x9D;
}

static void TrainerCard_ClearPokedexLabel(void)
{
    u16 *ptr = (u16 *)(VRAM + 0x4800);
    u16 i;

    for (i = 3; i < 17; i++)
    {
        ptr[10 * 32 + i] = 1;
        ptr[11 * 32 + i] = 1;
    }
}

static void TrainerCard_Front_PrintTexts(void)
{
    BasicInitMenuWindow(9);
    Menu_PrintText(gTrainerCardPtr->displayedCard.playerName, 7, 5);

    TrainerCard_Front_PrintTrainerID();
    TrainerCard_Front_PrintMoney();
    TrainerCard_Front_PrintPokedexCount();
    TrainerCard_PrintEasyChatPhrase();
}

static void TrainerCard_Back_PrintTexts(void)
{
    BasicInitMenuWindow(9);
    TrainerCard_Back_PrintName();
    TrainerCard_Back_PrintHallOfFameTime_Label();
    TrainerCard_Back_PrintLinkBattlesLabel();
    TrainerCard_Back_PrintBattleTower_Label();
    TrainerCard_Back_PrintLinkContests_Label();
    TrainerCard_Back_PrintLinkPokeblocks_Label();
    TrainerCard_Back_PrintPokemonTrades_Label();

    BasicInitMenuWindow(10);
    TrainerCard_Back_PrintHallOfFameTime();
    TrainerCard_Back_PrintLinkBattles();
    TrainerCard_Back_PrintBattleTower();
    TrainerCard_Back_PrintLinkContests();
    TrainerCard_Back_PrintLinkPokeblocks();
    TrainerCard_Back_PrintPokemonTrades();
}

static void TrainerCard_Front_PrintTrainerID(void)
{
    u8 buffer[8];

    ConvertIntToDecimalStringN(buffer, gTrainerCardPtr->displayedCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
    Menu_PrintText(buffer, 20, 2);
}

static void TrainerCard_Front_PrintMoney(void)
{
    u8 buffer[16];
    u16 length;

    ConvertIntToDecimalStringN(buffer, gTrainerCardPtr->displayedCard.money, STR_CONV_MODE_LEFT_ALIGN, 6);
    length = StringLength(buffer) - 1;
    Menu_PrintText(buffer, 14 - length, 8);
}

static void TrainerCard_Front_PrintPokedexCount(void)
{
    u8 buffer[16];
    u16 length;

    if (
     !gTrainerCardPtr->showPokedexCount)
    {
        TrainerCard_ClearPokedexLabel();
    }
    else
    {
        ConvertIntToDecimalStringN(buffer, gTrainerCardPtr->displayedCard.pokedexSeen, STR_CONV_MODE_LEFT_ALIGN, 3);
        length = StringLength(buffer) - 1;
        Menu_PrintText(buffer, 14 - length, 10);
    }
}

static void TrainerCard_Front_PrintPlayTimeDigits(void)
{
    u8 buffer[16];
    u16 playTimeHours;
    u16 playTimeMinutes;

    playTimeHours = gSaveBlock2.playTimeHours;
    playTimeMinutes = gSaveBlock2.playTimeMinutes;
    if (gTrainerCardPtr->isShowingLinkCard != 0)
    {
        playTimeHours = gTrainerCardPtr->displayedCard.playTimeHours;
        playTimeMinutes = gTrainerCardPtr->displayedCard.playTimeMinutes;
    }
    ConvertIntToDecimalStringN(buffer, playTimeHours, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(buffer, 10, 12);
    ConvertIntToDecimalStringN(buffer, playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(buffer, 14, 12);
}

static void TrainerCard_PrintEasyChatPhrase(void)
{
    s16 left;
    s16 top;
    s16 wordIndex;

    if (gTrainerCardPtr->isShowingLinkCard != 0)
    {
        for (wordIndex = 0, left = 2, top = 14; top < 18; top += 2, left = 2)
        {
            Menu_PrintText(gTrainerCardPtr->easyChatPhrase[wordIndex], left, top);
            left += StringLength(gTrainerCardPtr->easyChatPhrase[wordIndex]) + 1;
            wordIndex++;
            Menu_PrintText(gTrainerCardPtr->easyChatPhrase[wordIndex], left, top);
            wordIndex++;
        }
    }
}

static void TrainerCard_Back_PrintName(void)
{
    u16 length;
    u8 label[10];

    memcpy(label, gTrainerCardBackNameLabel, sizeof(label));
    length = StringLength(gTrainerCardPtr->displayedCard.playerName);
    Menu_PrintText(label, 19, 2);
    Menu_PrintText(gTrainerCardPtr->displayedCard.playerName, 19 - length, 2);
}

static void TrainerCard_Back_PrintHallOfFameTime_Label(void)
{
    u8 label[13];

    memcpy(label, gTrainerCardBackHallOfFameLabel, sizeof(label));
    if (gTrainerCardPtr->showHallOfFame != 0)
        Menu_PrintText(label, 3, 5);
}

static void TrainerCard_Back_PrintHallOfFameTime(void)
{
    u8 buffer[4];
    u8 timeSeparator[2];

    memcpy(timeSeparator, gTrainerCardBackHallOfFameTimeColon, sizeof(timeSeparator));

    if (gTrainerCardPtr->showHallOfFame != 0)
    {
        u16 hours = gTrainerCardPtr->displayedCard.firstHallOfFameA;
        u16 minutes = gTrainerCardPtr->displayedCard.firstHallOfFameB;
        u16 seconds = gTrainerCardPtr->displayedCard.firstHallOfFameC;

        ConvertIntToDecimalStringN(buffer, hours, STR_CONV_MODE_RIGHT_ALIGN, 3);
        Menu_PrintText(buffer, 16, 5);
        ConvertIntToDecimalStringN(buffer, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
        Menu_PrintText(buffer, 20, 5);
        ConvertIntToDecimalStringN(buffer, seconds, STR_CONV_MODE_LEADING_ZEROS, 2);
        Menu_PrintText(buffer, 23, 5);
        Menu_PrintText(timeSeparator, 19, 5);
        Menu_PrintText(timeSeparator, 22, 5);
    }
}

static void TrainerCard_Back_PrintLinkBattlesLabel(void)
{
    u8 label[20];

    memcpy(label, gTrainerCardBackLinkBattlesLabel, sizeof(label));

    if (gTrainerCardPtr->showLinkBattleStatus != 0)
    {
        Menu_PrintText(label, 3, 7);
        TrainerCard_DrawMapLabelTilesB(18, 7);
        TrainerCard_DrawMapLabelTilesB(26, 7);
    }
}

static void TrainerCard_Back_PrintLinkBattles(void)
{
    u8 buffer[8];

    if (gTrainerCardPtr->showLinkBattleStatus != 0)
    {
        u16 wins = gTrainerCardPtr->displayedCard.linkBattleWins;
        u16 losses = gTrainerCardPtr->displayedCard.linkBattleLosses;

        ConvertIntToDecimalStringN(buffer, wins, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(buffer, 14, 7);
        ConvertIntToDecimalStringN(buffer, losses, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(buffer, 22, 7);
    }
}

static void TrainerCard_Back_PrintBattleTower_Label(void)
{
    u8 label[20];

    memcpy(label, gTrainerCardBackBattleTowerLabel, sizeof(label));

    if (gTrainerCardPtr->showBattleTowerStatus != 0)
    {
        Menu_PrintText(label, 3, 15);
        TrainerCard_DrawMapLabelTilesB(16, 15);
        TrainerCard_DrawMapLabelTilesA(26, 15);
    }
}

static void TrainerCard_Back_PrintBattleTower(void)
{
    u8 buffer[8];

    if (gTrainerCardPtr->showBattleTowerStatus != 0)
    {
        u16 wins = gTrainerCardPtr->displayedCard.battleTowerWins;
        u16 streak = gTrainerCardPtr->displayedCard.battleTowerLosses;

        ConvertIntToDecimalStringN(buffer, wins, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(buffer, 12, 15);
        ConvertIntToDecimalStringN(buffer, streak, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(buffer, 22, 15);
    }
}

static void TrainerCard_Back_PrintLinkContests_Label(void)
{
    u8 label[17];

    memcpy(label, gTrainerCardBackLinkContestsLabel, sizeof(label));

    if (gTrainerCardPtr->showContestRecord != 0)
    {
        Menu_PrintText(label, 3, 13);
        TrainerCard_DrawMapLabelTilesB(23, 13);
    }
}

static void TrainerCard_Back_PrintLinkContests(void)
{
    u16 contests;
    u8 buffer[8];

    if (gTrainerCardPtr->showContestRecord != 0)
    {
        contests = gTrainerCardPtr->displayedCard.contestsWithFriends;
        ConvertIntToDecimalStringN(buffer, contests, STR_CONV_MODE_RIGHT_ALIGN, 3);
        Menu_PrintText(buffer, 20, 13);
    }
}

static void TrainerCard_Back_PrintLinkPokeblocks_Label(void)
{
    u8 label[23];

    memcpy(label, gTrainerCardBackLinkPokeblocksLabel, sizeof(label));

    if (gTrainerCardPtr->showMixingRecord != 0)
        Menu_PrintText(label, 3, 11);
}

static void TrainerCard_Back_PrintLinkPokeblocks(void)
{
    u16 pokeblocks;
    u8 buffer[8];

    if (gTrainerCardPtr->showMixingRecord != 0)
    {
        pokeblocks = gTrainerCardPtr->displayedCard.pokeblocksWithFriends;
        ConvertIntToDecimalStringN(buffer, pokeblocks, STR_CONV_MODE_RIGHT_ALIGN, 5);
        Menu_PrintText(buffer, 19, 11);
    }
}

static void TrainerCard_Back_PrintPokemonTrades_Label(void)
{
    u8 label[11];

    memcpy(label, gTrainerCardBackPokemonTradesLabel, sizeof(label));

    if (gTrainerCardPtr->showTradingRecord != 0)
    {
        Menu_PrintText(label, 3, 9);
        TrainerCard_DrawMapLabelTilesB(19, 9);
    }
}

static void TrainerCard_Back_PrintPokemonTrades(void)
{
    u8 buffer[8];

    if (gTrainerCardPtr->showTradingRecord != 0)
    {
        ConvertIntToDecimalStringN(buffer, gTrainerCardPtr->displayedCard.pokemonTrades, STR_CONV_MODE_RIGHT_ALIGN, 5);
        Menu_PrintText(buffer, 14, 9);
    }
}

void PrintPlayerNameAt(s16 left, s16 top)
{
    Menu_PrintText(gSaveBlock2.playerName, left, top);
}

void PrintPlayerSexAt(s16 left, s16 top)
{
    u8 boyText[4];
    u8 girlText[4];
    u8 *text;

    memcpy(boyText, gTrainerCardMaleSymbol, sizeof(boyText));
    memcpy(girlText, gTrainerCardFemaleSymbol, sizeof(girlText));
    text = boyText;
    if (gSaveBlock2.playerGender == FEMALE)
        text = girlText;
    Menu_PrintText(text, left, top);
}

void PrintPokedexCountAt(s16 left, s16 top)
{
    u8 text[8];
    u8 *ptr;

    ptr = ConvertIntToDecimalStringN(text, GetPokedexSeenCount(), 0, 3);
    ptr[0] = CHAR_POKEDEX_SUFFIX_HI;
    ptr[1] = CHAR_POKEDEX_SUFFIX_KI;
    ptr[2] = EOS;
    Menu_PrintText(text, left, top);
}

void PrintPokedexCountBackAt(s16 right, s16 top)
{
    u8 text[8];
    u8 *ptr;
    u16 length;

    ptr = ConvertIntToDecimalStringN(text, GetPokedexSeenCount(), 0, 3);
    ptr[0] = CHAR_POKEDEX_SUFFIX_HI;
    ptr[1] = CHAR_POKEDEX_SUFFIX_KI;
    ptr[2] = EOS;
    length = StringLength(text) - 1;
    right -= length;
    Menu_PrintText(text, right, top);
}

void PrintPokedexCountOpAt(s16 left, s16 top)
{
    u8 text[8];
    u8 *ptr;

    ptr = ConvertIntToDecimalStringN(text, GetPokedexSeenCount(), 0, 3);
    if (StringLength(text) <= 2)
        left++;
    ptr[0] = CHAR_POKEDEX_SUFFIX_HI;
    ptr[1] = CHAR_POKEDEX_SUFFIX_KI;
    ptr[2] = EOS;
    Menu_PrintText(text, left, top);
}

void PrintPlayTimeAt(s16 x, s16 y)
{
    u8 timeSeparator[2];
    u8 text[16];

    memcpy(timeSeparator, gTrainerCardBackHallOfFameTimeColon, sizeof(timeSeparator));
    ConvertIntToDecimalStringN(text, gSaveBlock2.playTimeHours, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(text, x, y);
    Menu_PrintText(timeSeparator, x + 3, y);
    ConvertIntToDecimalStringN(text, gSaveBlock2.playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(text, x + 4, y);
}

void PrintPlayTimeOpAt(s16 left, s16 top)
{
    u8 colonText[2];
    u8 timeDigits[16];
    u16 hoursWidth;

    memcpy(colonText, gTrainerCardBackHallOfFameTimeColon, sizeof(colonText));
    ConvertIntToDecimalStringN(timeDigits, gSaveBlock2.playTimeHours, STR_CONV_MODE_LEFT_ALIGN, 3);
    hoursWidth = StringLength(timeDigits);
    if (hoursWidth <= 2)
        left++;
    Menu_PrintText(timeDigits, left, top);
    Menu_PrintText(colonText, left + hoursWidth, top);
    ConvertIntToDecimalStringN(timeDigits, gSaveBlock2.playTimeMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(timeDigits, left + hoursWidth + 1, top);
}

void PrintBadgeCountAt(s16 left, s16 top)
{
    u32 badgeFlag;
    u32 badgeCount;
    u8 text[2];

    memcpy(text, gTrainerCardBadgeCountInitial, sizeof(text));
    for (badgeFlag = FLAG_BADGE01_GET, badgeCount = 0; badgeFlag <= FLAG_BADGE08_GET; badgeFlag++)
        if (FlagGet(badgeFlag))
            badgeCount++;

    text[0] = CHAR_0 + badgeCount;
    Menu_PrintText(text, left, top);
}

u16 GetPokedexSeenCount(void)
{
    u16 pokedexSeenCount;

    if (!IsNationalPokedexEnabled())
        pokedexSeenCount = GetHoennPokedexCount(1);
    else
        pokedexSeenCount = GetNationalPokedexCount(1);

    return pokedexSeenCount;
}
