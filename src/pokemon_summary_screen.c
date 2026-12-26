#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "contest.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "decoration.h"
#include "battle_main.h"
#include "event_data.h"
#include "ewram.h"
#include "item.h"
#include "link.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "move_relearner.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokeball.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"

#include "task.h"
#include "tv.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/region_map_sections.h"

static void SummaryScreen_PrintPokemonInfoLabels(void);
static void SummaryScreen_PrintPokemonSkillsLabels(void);
static void HandleSummaryScreenPrintPokemon(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonInitialize(struct Pokemon *);
static void HandleStateOnPokemonSummary(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonUpdate(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonFinish(struct Pokemon *);

static void HandleCalculatePPWithBonus(struct Pokemon *);
static void CB2_InitSummaryScreen(void);
static void ShowCantForgetHMsWindow(u8);
static void Task_HandleInputCantForgetHMsMoves(void);
static void SummaryScreen_LoadPalettes(void);
static void CreateMonMarkingsSprite(struct Pokemon *);
static void HandleStateLoadedMon(void);
static bool8 LoadPokemonSummaryScreenGraphics(void);
static bool8 MonKnowsMultipleMoves(struct Pokemon *);
static void PrintSummaryWindowHeaderText(void);
static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *);
extern void HandleLink002(void);
static void HandleMenuEraseWindowRectState(void);
static void HandleMenuEraseWindowRectCallback(void);
static void PutPageWindowTilemaps(void);
extern u8 SummaryScreen_CreatePokemonSprite(struct Pokemon *);
static void HandleAsmWait(struct Pokemon *);
static void PokemonSummaryScreen_PrintTrainerMemo(struct Pokemon *, u8, u8);
static void PokemonSummaryScreen_PrintEggTrainerMemo(struct Pokemon *, u8, u8);
static void PrintHeldItemName(u16, u8, u8);
static void PrintNumRibbons(struct Pokemon *);
static void DrawExperienceProgressBar(struct Pokemon *, u8, u8);
static void SummaryScreen_DestroyTask(u8 taskId);
static void CreateMoveTypeIcons(void);
static void InitBattleBG(void);
extern const u8 gMoveDescriptions[][56];
static void SummaryScreenHandleAButton(u8);
void SummaryScreenHandleUpDownInput(u8, s8);
static bool8 SummaryScreen_CanForgetSelectedMove(u8);
static void HandleMenuPrintText(u8, u8);
static void SummaryScreen_MoveSelect_Cancel(u8);
static void Task_HandleInput_MovePositionSwitch(u8);
static void ExitMovePositionSwitchMode(u8, s8);
static void SwapMovesTypeSprites(u8);
static void SummaryScreen_MoveSelect_HandleInput(u8);
static void SummaryScreenHandleKeyInput(u8);
static void HandleStateEwramInitialize(u8);
static void HandleAsm(u8);
static void SetNewMoveTypeIcon(u8);
void DrawSummaryScreenNavigationDots(void);
static void PrintStringWithPaletteInitialize(u8);
static void HandleSummaryScreenDrawType(struct Pokemon *);
static void HandleMenuEraseWindowRectWait(void);
static void HandleDmaCopyLargeCheck(u8);
static void PrintMoveDetails(u8);
extern void HandleSummaryScreenLoadPokemon(u8);
extern s8 PositionStatusSlidingWindow(s8);
extern s8 InitDoubleBattleOrderInitialize(s8);
static bool8 IsSummaryPageEnterCallbacks(void);
static void CreateCaughtBallSprite(struct Pokemon *);
static u8 SummaryScreen_LoadPokemonSprite(struct Pokemon *, u8 *);
static void DrawPokerusSurvivorDot(struct Pokemon *);
static void Task_PrintContestMoves(s8);
static void PrintNotEggInfo(struct Pokemon *);
static void SummaryScreenHandleLeftRightInput(u8, s8);
static void Task_HandleReplaceMoveInput(u8 taskId, s8 direction, u8 *moveIndexPtr);
static void PositionAppealJamSlidingWindow(s8, u8);
static void PrintNewMoveDetailsOrCancelText(s8, u8);
static void SummaryScreen_PrintPokemonInfo(struct Pokemon *);
static void SummaryScreen_PrintPokemonSkills(struct Pokemon *);
static void SetSpriteInvisibility(u8, u8);
static void CreateMonSprite(u8 a);
static void SummaryScreen_DrawTypeIcon(u8, u8, u8, u8);
static u16 GetMonMove(struct Pokemon *, u8);
static void PrintNumberWithPaletteInitialize(u16);
void HandleStateBattleMoves(u16);
static void HandleMenuPrintTextInitialize(u16);
static void HandleMenuPrintTextFinish(u16);
static void SummaryScreen_GetPokemon(struct Pokemon *);
static void HandleStateEwram(struct Sprite *sprite);
static void SummaryScreen_SpritePlayCry(struct Sprite *);
static void ClearPageWindowTilemaps(struct Pokemon *, u8 *);
static void DestroySpriteInArray(u8);
void PrintGenderSymbol(struct Pokemon *, u8, u8);
static void PrintMetLevel(struct Pokemon *, u8, u8, u8, u8);

extern u8 StorageSystemGetNextMonIndex(struct BoxPokemon *, u8, u8, u8);

extern struct MusicPlayerInfo gMPlayInfo_BGM;
extern u8 gPPUpReadMasks[];
extern TaskFunc gSavedPokemonSummaryTaskCallback;
#define gSummaryEggText gOtherText_FiveQuestions
extern struct SpriteTemplate gCreatingSpriteTemplate;

extern const u8 gStatusPal_Icons[];
extern const u8 gStatusGfx_Icons[];
extern const u8 gMenuSummaryPal[];
extern const u8 gMenuSummaryGfx[];
extern const u8 gMoveTypes_Gfx[];
extern const u8 gMoveTypes_Pal[];
extern const u8 gStatusScreen_Pal[];
extern const u8 gStatusScreen_Tilemap[];
extern const u8 gStatusScreenContestMovesTilemap[];
extern const u8 gPokemonInfoTilemap[];
extern const u16 gStatusScreenTilemap[];
#define gExperienceBarTiles sSummaryScreenTextTilemap
extern const u8 gStatusScreen_Gfx[];
extern const u8 gFontDefaultPalette[];
extern const u8 * const gContestEffectStrings[];
extern const struct ContestMove gContestMoves[];
extern const struct ContestEffect gContestEffects[];
extern const u16 gUiExtraTilemap06[];
extern const u16 gUiExtraTilemap07[];
extern const u16 gWordgroupLayoutTilemap[];
extern const u8 gStatusScreenBattleMovesTilemap[];
extern const u16 gSummaryBattleMoveAnimationTilemap[][9];
extern const u16 gSummaryContestMoveAnimationTilemap[][9];

EWRAM_DATA u8 gLastViewedMonIndex = 0;
EWRAM_DATA struct Sprite *sSummaryMarkingsSprite = NULL;

#include "data/text/move_descriptions.h"

/* Summary-screen data follows the reference physical declaration order. */
const u8 gNatureName_Hardy[] = _("がんばりや");

const u8 gNatureName_Lonely[] = _("さみしがり");

const u8 gNatureName_Brave[] = _("ゆうかん");

const u8 gNatureName_Adamant[] = _("いじっぱり");

const u8 gNatureName_Naughty[] = _("やんちゃ");

const u8 gNatureName_Bold[] = _("ずぶとい");

const u8 gNatureName_Docile[] = _("すなお");

const u8 gNatureName_Relaxed[] = _("のんき");

const u8 gNatureName_Impish[] = _("わんぱく");

const u8 gNatureName_Lax[] = _("のうてんき");

const u8 gNatureName_Timid[] = _("おくびょう");

const u8 gNatureName_Hasty[] = _("せっかち");

const u8 gNatureName_Serious[] = _("まじめ");

const u8 gNatureName_Jolly[] = _("ようき");

const u8 gNatureName_Naive[] = _("むじゃき");

const u8 gNatureName_Modest[] = _("ひかえめ");

const u8 gNatureName_Mild[] = _("おっとり");

const u8 gNatureName_Quiet[] = _("れいせい");

const u8 gNatureName_Bashful[] = _("てれや");

const u8 gNatureName_Rash[] = _("うっかりや");

const u8 gNatureName_Calm[] = _("おだやか");

const u8 gNatureName_Gentle[] = _("おとなしい");

const u8 gNatureName_Sassy[] = _("なまいき");

const u8 gNatureName_Careful[] = _("しんちょう");

const u8 gNatureName_Quirky[] = _("きまぐれ");

const u8 *const gNatureNamePointers[] =
{
    gNatureName_Hardy,
    gNatureName_Lonely,
    gNatureName_Brave,
    gNatureName_Adamant,
    gNatureName_Naughty,
    gNatureName_Bold,
    gNatureName_Docile,
    gNatureName_Relaxed,
    gNatureName_Impish,
    gNatureName_Lax,
    gNatureName_Timid,
    gNatureName_Hasty,
    gNatureName_Serious,
    gNatureName_Jolly,
    gNatureName_Naive,
    gNatureName_Modest,
    gNatureName_Mild,
    gNatureName_Quiet,
    gNatureName_Bashful,
    gNatureName_Rash,
    gNatureName_Calm,
    gNatureName_Gentle,
    gNatureName_Sassy,
    gNatureName_Careful,
    gNatureName_Quirky,
};

const u8 gNatureName_Suffix[] = _("な");

static const u8 sNatureLabel[] = _("せいかく　　");
static const u8 sMetLevelSuffix[] = _("のとき");
static const u8 sNatureTradeRemainder[] =
    _("{PALETTE 0x0E}{STR_VAR_1}{PALETTE 0x0F}で　であった${PALETTE 0x0E}{STR_VAR_1}{PALETTE 0x0F}で　かえった$ケーブルこうかんに　よって　であった");

#define gOtherText_Met sNatureTradeRemainder
#define gOtherText_Egg2 (sNatureTradeRemainder + 0x0F)
#define gOtherText_ObtainedInTrade (sNatureTradeRemainder + 0x1E)




const u8 gOtherText_FatefulEncounter[] = _("うんめいてきな　であいを　した");


const u8 gOtherText_Met2[] = _("{PALETTE 0x0E}{STR_VAR_1}{PALETTE 0x0F}で　あったようだ");


const u8 gOtherText_EggDayCare[] = _("そだてや　ふうふ　から　もらった\nふしぎな　ポケモンのタマゴ");



const u8 gOtherText_EggNicePlace[] = _("ステキな　ばしょで　てにいれた\nふしぎな　ふしぎな　ポケモンのタマゴ");


const u8 gOtherText_EggObtainedInTrade[] = _("ケーブルこうかんで　てにいれた\nふしぎな　ポケモンのタマゴ");



const u8 gOtherText_EggHotSprings[] = _("おんせんばあさん　から　もらった\nふしぎな　ポケモンのタマゴ");


static void HandleSummaryScreenPrintPokemon(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonInitialize(struct Pokemon *);
static void HandleStateOnPokemonSummary(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonUpdate(struct Pokemon *);
static void HandleSummaryScreenPrintPokemonFinish(struct Pokemon *);

extern const u8 gNatureName_Suffix[];

static const u16 sSummaryScreenHeaderAlignment = 0;

static const u8 * const sPageHeaderTexts[] = {
    NULL,
    OtherText_PokeInfo,
    OtherText_PokeSkills,
    OtherText_BattleMoves,
    OtherText_ContestMoves,
    OtherText_Switch,
    OtherText_Info,
    gOtherText_CancelNoTerminator,
};

static const union AffineAnimCmd sUnusedSpriteAffineAnim[] = {
    AFFINEANIMCMD_FRAME(0xFF00, 0x100, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sUnsuedSpriteAffineAnimTable[] = {
    sUnusedSpriteAffineAnim,
};

#define TAG_MOVE_TYPES 30002

static const struct OamData sOamData_MoveTypes =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_TypeNormal[] = {
    ANIMCMD_FRAME(TYPE_NORMAL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFighting[] = {
    ANIMCMD_FRAME(TYPE_FIGHTING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFlying[] = {
    ANIMCMD_FRAME(TYPE_FLYING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePoison[] = {
    ANIMCMD_FRAME(TYPE_POISON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGround[] = {
    ANIMCMD_FRAME(TYPE_GROUND * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeRock[] = {
    ANIMCMD_FRAME(TYPE_ROCK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeBug[] = {
    ANIMCMD_FRAME(TYPE_BUG * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGhost[] = {
    ANIMCMD_FRAME(TYPE_GHOST * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeSteel[] = {
    ANIMCMD_FRAME(TYPE_STEEL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeMystery[] = {
    ANIMCMD_FRAME(TYPE_MYSTERY * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFire[] = {
    ANIMCMD_FRAME(TYPE_FIRE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeWater[] = {
    ANIMCMD_FRAME(TYPE_WATER * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGrass[] = {
    ANIMCMD_FRAME(TYPE_GRASS * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeElectric[] = {
    ANIMCMD_FRAME(TYPE_ELECTRIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePsychic[] = {
    ANIMCMD_FRAME(TYPE_PSYCHIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeIce[] = {
    ANIMCMD_FRAME(TYPE_ICE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDragon[] = {
    ANIMCMD_FRAME(TYPE_DRAGON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDark[] = {
    ANIMCMD_FRAME(TYPE_DARK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCool[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_COOL + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryBeauty[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_BEAUTY + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCute[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_CUTE + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategorySmart[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_SMART + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryTough[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_TOUGH + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_MoveTypes[NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT] = {
    sSpriteAnim_TypeNormal,
    sSpriteAnim_TypeFighting,
    sSpriteAnim_TypeFlying,
    sSpriteAnim_TypePoison,
    sSpriteAnim_TypeGround,
    sSpriteAnim_TypeRock,
    sSpriteAnim_TypeBug,
    sSpriteAnim_TypeGhost,
    sSpriteAnim_TypeSteel,
    sSpriteAnim_TypeMystery,
    sSpriteAnim_TypeFire,
    sSpriteAnim_TypeWater,
    sSpriteAnim_TypeGrass,
    sSpriteAnim_TypeElectric,
    sSpriteAnim_TypePsychic,
    sSpriteAnim_TypeIce,
    sSpriteAnim_TypeDragon,
    sSpriteAnim_TypeDark,
    sSpriteAnim_CategoryCool,
    sSpriteAnim_CategoryBeauty,
    sSpriteAnim_CategoryCute,
    sSpriteAnim_CategorySmart,
    sSpriteAnim_CategoryTough,
};

static const struct CompressedSpriteSheet sSpriteSheet_MoveTypes =
{
    .data = gMoveTypes_Gfx,
    .size = (NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT) * 0x100,
    .tag = TAG_MOVE_TYPES
};

static const struct SpriteTemplate sSpriteTemplate_MoveTypes =
{
    .tileTag = TAG_MOVE_TYPES,
    .paletteTag = TAG_MOVE_TYPES,
    .oam = &sOamData_MoveTypes,
    .anims = sSpriteAnimTable_MoveTypes,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const u8 sMoveTypeToOamPaletteNum[NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT] =
{
    [TYPE_NORMAL] = 13,
    [TYPE_FIGHTING] = 13,
    [TYPE_FLYING] = 14,
    [TYPE_POISON] = 14,
    [TYPE_GROUND] = 13,
    [TYPE_ROCK] = 13,
    [TYPE_BUG] = 15,
    [TYPE_GHOST] = 14,
    [TYPE_STEEL] = 13,
    [TYPE_MYSTERY] = 15,
    [TYPE_FIRE] = 13,
    [TYPE_WATER] = 14,
    [TYPE_GRASS] = 15,
    [TYPE_ELECTRIC] = 13,
    [TYPE_PSYCHIC] = 14,
    [TYPE_ICE] = 14,
    [TYPE_DRAGON] = 15,
    [TYPE_DARK] = 13,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_COOL] = 13,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_BEAUTY] = 14,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_CUTE] = 14,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_SMART] = 15,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_TOUGH] = 13,
};

static const struct OamData sOamData_SummaryMon =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_SummaryMonFrame0[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd sPokemonSummaryScreenSpriteAnim001[] = { ANIMCMD_FRAME(4, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim002[] = { ANIMCMD_FRAME(8, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim003[] = { ANIMCMD_FRAME(12, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim004[] = { ANIMCMD_FRAME(16, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim005[] = { ANIMCMD_FRAME(16, 0, .hFlip = TRUE), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim006[] = { ANIMCMD_FRAME(20, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim007[] = { ANIMCMD_FRAME(24, 0), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim008[] = { ANIMCMD_FRAME(24, 0, .hFlip = TRUE), ANIMCMD_END, };
static const union AnimCmd sPokemonSummaryScreenSpriteAnim009[] = { ANIMCMD_FRAME(28, 0), ANIMCMD_END, };

static const union AnimCmd *const sPokemonSummaryScreenSpriteAnimTable001[] = {
    sSpriteAnim_SummaryMonFrame0,
    sPokemonSummaryScreenSpriteAnim001,
    sPokemonSummaryScreenSpriteAnim002,
    sPokemonSummaryScreenSpriteAnim003,
    sPokemonSummaryScreenSpriteAnim004,
    sPokemonSummaryScreenSpriteAnim005,
    sPokemonSummaryScreenSpriteAnim006,
    sPokemonSummaryScreenSpriteAnim007,
    sPokemonSummaryScreenSpriteAnim008,
    sPokemonSummaryScreenSpriteAnim009,
};

static const struct CompressedSpriteSheet sSummaryMonSpriteSheet = { gMenuSummaryGfx, 0x400, 30000 };
static const struct CompressedSpritePalette sSummaryMonSpritePalette = { gMenuSummaryPal, 30000 };

static const struct SpriteTemplate sPokemonSummaryScreenSpriteTemplate001 = {
    .tileTag = 30000,
    .paletteTag = 30000,
    .oam = &sOamData_SummaryMon,
    .anims = sPokemonSummaryScreenSpriteAnimTable001,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOamData_StatusCondition =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 1,
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_StatusPoison[] = {
    ANIMCMD_FRAME(0, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusParalyzed[] = {
    ANIMCMD_FRAME(4, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusSleep[] = {
    ANIMCMD_FRAME(8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFrozen[] = {
    ANIMCMD_FRAME(12, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusBurn[] = {
    ANIMCMD_FRAME(16, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusPokerus[] = {
    ANIMCMD_FRAME(20, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFaint[] = {
    ANIMCMD_FRAME(24, 0, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_StatusCondition[] =
{
    sSpriteAnim_StatusPoison,
    sSpriteAnim_StatusParalyzed,
    sSpriteAnim_StatusSleep,
    sSpriteAnim_StatusFrozen,
    sSpriteAnim_StatusBurn,
    sSpriteAnim_StatusPokerus,
    sSpriteAnim_StatusFaint,
};

static const struct CompressedSpriteSheet sSummaryStatusIconsSpriteSheet =
{
    .data = gStatusGfx_Icons,
    .size = 0x380,
    .tag = 30001
};

static const struct CompressedSpritePalette sSummaryStatusIconsSpritePalette =
{
    .data = gStatusPal_Icons,
    .tag = 30001
};

static const struct SpriteTemplate sSpriteTemplate_StatusCondition =
{
    .tileTag = 30001,
    .paletteTag = 30001,
    .oam = &sOamData_StatusCondition,
    .anims = sSpriteAnimTable_StatusCondition,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const u16 sSummaryScreenMonMarkingsPalette[] = INCBIN_U16("graphics/summary_screen/mon_markings.gbapal");

static const u16 sSummaryScreenTextTilemap[] = INCBIN_U16("graphics/summary_screen/summary_screen_text_tilemap_base.bin");
const u16 gSummaryBattleMoveAnimationTilemap[][9] =
    INCBIN_U16("graphics/interface/summary_battle_move_animation.bin");
const u16 gSummaryContestMoveAnimationTilemap[][9] =
    INCBIN_U16("graphics/interface/summary_contest_move_animation.bin");
const u16 gUiExtraTilemap06[] = INCBIN_U16("graphics/unknown/unknown_E94510.bin");

static const u16 gSummaryScreenTextTiles[] = INCBIN_U16("graphics/summary_screen/text.4bpp");

static const u16 sSummaryScreenButtonTiles[] = INCBIN_U16("graphics/summary_screen/buttons.4bpp");

const u16 sSummaryScreenPalette[] = INCBIN_U16("graphics/summary_screen/summary_frames.gbapal");

static const u16 sSummaryScreenTextHighlightColor[] = { RGB(30, 30, 27) };

static void (*const sSummaryPageLoadCallbacks[])(void) = {
    SummaryScreen_PrintPokemonInfoLabels,
    SummaryScreen_PrintPokemonSkillsLabels,
};

static void (*const sSummaryPageEnterCallbacks[])(struct Pokemon *) = {
    HandleSummaryScreenPrintPokemon,
    HandleSummaryScreenPrintPokemonInitialize,
    HandleStateOnPokemonSummary,
    HandleStateOnPokemonSummary,
};

static void (*const sSummaryPageExitCallbacks[])(struct Pokemon *) = {
    HandleSummaryScreenPrintPokemonUpdate,
    HandleSummaryScreenPrintPokemonFinish,
    HandleCalculatePPWithBonus,
    HandleCalculatePPWithBonus,
};

const union DoubleBattleOrder {
    u8 order[6];
    struct {
        u8 identities[4];
        u8 second[4];
    } parts;
} sDoubleBattleOrder = {
    .order = {0, 2, 3, 1, 4, 5},
};


void ProcessSpriteCopyRequestsInitialize(void)
{
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void ShowPokemonSummaryScreen(struct Pokemon *party, u8 monIndex, u8 maxMonIndex, MainCallback callback, u8 mode)
{
    gPaletteFade.bufferTransferDisabled = 1;

    pssData.monList.partyMons = party;
    pssData.mode = mode;
    pssData.monIndex = monIndex;
    pssData.maxMonIndex = maxMonIndex;
    pssData.callback = callback;
    pssData.loadGfxState = 0;
    pssData.selectedMoveIndex = 4;
    pssData.moveToLearn = 0;
    pssData.bgToggle = 0;
    pssData.disableMoveOrderEditing = FALSE;

    if (mode >= PSS_MODE_PC_NORMAL)
        pssData.usingPC = TRUE;
    else
        pssData.usingPC = FALSE;

    switch (mode)
    {
    case PSS_MODE_NORMAL:
    case PSS_MODE_PC_NORMAL:
        pssData.firstPage = PSS_PAGE_INFO;
        pssData.lastPage = PSS_PAGE_CONTEST_MOVES;
        pssData.unk77 = 0;
        pssData.unk78 = 0;
        pssData.headerTextId = 1;
        pssData.headerActionTextId = 7;
        break;
    case PSS_MODE_NO_MOVE_ORDER_EDIT:
        pssData.firstPage = PSS_PAGE_INFO;
        pssData.lastPage = PSS_PAGE_CONTEST_MOVES;
        pssData.unk77 = 0;
        pssData.unk78 = 0;
        pssData.headerTextId = 1;
        pssData.headerActionTextId = 7;
        pssData.disableMoveOrderEditing = TRUE;
        break;
    case PSS_MODE_SELECT_MOVE:
        pssData.firstPage = PSS_PAGE_BATTLE_MOVES;
        pssData.lastPage = PSS_PAGE_CONTEST_MOVES;
        pssData.unk77 = 1;
        pssData.unk78 = 1;
        pssData.headerTextId = 3;
        pssData.headerActionTextId = 0;
        pssData.selectedMoveIndex = 0;
        break;
    case PSS_MODE_MOVES_ONLY:
    case PSS_MODE_PC_MOVES_ONLY:
        pssData.firstPage = PSS_PAGE_BATTLE_MOVES;
        pssData.lastPage = PSS_PAGE_CONTEST_MOVES;
        pssData.unk77 = 1;
        pssData.unk78 = 1;
        break;
    }

    pssData.page = pssData.firstPage;
    SetMainCallback2(CB2_InitSummaryScreen);
}

void ShowSelectMovePokemonSummaryScreen(struct Pokemon *party, u8 monIndex, u8 maxMonIndex, MainCallback callback, u16 move)
{
    ShowPokemonSummaryScreen(party, monIndex, maxMonIndex, callback, PSS_MODE_SELECT_MOVE);
    pssData.moveToLearn = move;
}

void CreateTaskInitialize(void)
{
    switch (pssData.mode)
    {
    case PSS_MODE_NORMAL:
    case PSS_MODE_PC_NORMAL:
        pssData.inputHandlingTaskId = CreateTask(SummaryScreenHandleKeyInput, 0);
        break;
    case PSS_MODE_NO_MOVE_ORDER_EDIT:
        pssData.inputHandlingTaskId = CreateTask(SummaryScreenHandleKeyInput, 0);
        break;
    case PSS_MODE_SELECT_MOVE:
    case PSS_MODE_MOVE_DELETER:
        pssData.inputHandlingTaskId = CreateTask(ShowCantForgetHMsWindow, 0);
        break;
    case PSS_MODE_MOVES_ONLY:
    case PSS_MODE_PC_MOVES_ONLY:
        pssData.inputHandlingTaskId = CreateTask(SummaryScreen_MoveSelect_HandleInput, 0);
        break;
    }
}

bool8 LoadGraphics(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ResetSpriteData();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 3:
        DmaClearLarge(3, (void *)(VRAM + 0x0), 0x10000, 0x1000, 32);
        gMain.state++;
        break;
    case 4:
        InitBattleBG();
        gMain.state++;
        break;
    case 5:
        Text_InitScreen(13);
        gMain.state++;
        break;
    case 6:
        MultistepInitMenuWindowBegin(13);
        gMain.state++;
        break;
    case 7:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 8:
        CreateTaskInitialize();
        gMain.state++;
        break;
    case 9:
        DmaCopy16Defvars(3, gSummaryScreenTextTiles, (void *)(VRAM + 0xC000), 320);
        DmaCopy16Defvars(3, sSummaryScreenButtonTiles, (void *)(VRAM + 0xC140), 256);
        pssData.loadGfxState = 0;
        gMain.state++;
        break;
    case 10:
        if (LoadPokemonSummaryScreenGraphics())
        {
            pssData.loadGfxState = 0;
            gMain.state++;
        }
        break;
    case 11:
        HandleStateLoadedMon();
        gMain.state++;
        break;
    case 12:
        SummaryScreen_GetPokemon(&pssData.loadedMon);
        if (!GetMonStatusAndPokerus(&pssData.loadedMon))
            Task_PrintContestMoves(0);
        else
            Task_PrintContestMoves(10);
        DrawPokerusSurvivorDot(&pssData.loadedMon);
        gMain.state++;
        break;
    case 13:
        CreateMoveTypeIcons();
        CreateMonMarkingsSprite(&pssData.loadedMon);
        gMain.state++;
        break;
    case 14:
        CreateCaughtBallSprite(&pssData.loadedMon);
        pssData.loadGfxState = 0;
        gMain.state++;
        break;
    case 15:
        if ((pssData.monSpriteId = SummaryScreen_LoadPokemonSprite(&pssData.loadedMon, &pssData.loadGfxState)) != 0xFF)
        {
            pssData.loadGfxState = 0;
            gMain.state++;
        }
        break;
    case 16:
        SummaryScreen_LoadPalettes();
        DrawSummaryScreenNavigationDots();
        gMain.state++;
        break;
    case 17:
        if (pssData.page <= PSS_PAGE_SKILLS)
            sSummaryPageLoadCallbacks[pssData.page]();
        gMain.state++;
        break;
    case 18:
        PrintNotEggInfo(&pssData.loadedMon);
        gMain.state++;
        break;
    case 19:
        sSummaryPageExitCallbacks[pssData.page](&pssData.loadedMon);
        gMain.state++;
        break;
    case 20:
        if (GetMonData(&pssData.loadedMon, MON_DATA_IS_EGG))
            gBattle_BG3_X = 256;
        else
            gBattle_BG3_X = 0;
        gMain.state++;
        break;
    case 21:
        Task_HandleInputCantForgetHMsMoves();
        if (pssData.selectedMoveIndex != 0)
        {
            PrintNewMoveDetailsOrCancelText(0, 0);
            PositionAppealJamSlidingWindow(0, 0);
        }
        else
        {
            PrintNewMoveDetailsOrCancelText(9, 0);
            PositionAppealJamSlidingWindow(9, 0);
        }
        PrintSummaryWindowHeaderText();
        gMain.state++;
        break;
    case 22:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
            gMain.state++;
        break;
    default:
        SetVBlankCallback(ProcessSpriteCopyRequestsInitialize);
        BeginHardwarePaletteFade(0xFF, 0, 16, 0, 1);
        SetMainCallback2(HandleLink002);
        gPaletteFade.bufferTransferDisabled = 0;
        return TRUE;
    }

    return FALSE;
}

static void CB2_InitSummaryScreen(void)
{
    while (LoadGraphics() != TRUE && MenuHelpers_IsLinkActive() != TRUE)
        ;
}

static void InitBattleBG(void)
{
    REG_BG0CNT = 0x1E08;
    REG_BG1CNT = 0x4801;
    REG_BG2CNT = 0x4A02;
    REG_BG3CNT = 0x5C03;

    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;

    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;

    REG_BLDCNT = 0;
    REG_DISPCNT = 0x1F40;
}

static bool8 LoadPokemonSummaryScreenGraphics(void)
{
    switch (pssData.loadGfxState)
    {
    case 0:
        LZDecompressVram(gStatusScreen_Gfx, (void *)VRAM + 0);
        break;
    case 1:
        LZDecompressVram(gStatusScreenTilemap, (void *)VRAM + 0xE000);
        break;
    case 2:
        LZDecompressVram(gPokemonInfoTilemap, (void *)VRAM + 0xE800);
        break;
    case 3:
        LZDecompressVram(gStatusScreen_Tilemap, (void *)VRAM + 0x4800);
        break;
    case 4:
        LZDecompressVram(gStatusScreenBattleMovesTilemap, (void *)VRAM + 0x5800);
        break;
    case 5:
        LZDecompressVram(gStatusScreenContestMovesTilemap, (void *)VRAM + 0x6800);
        break;
    case 6:
        LoadCompressedPalette(gStatusScreen_Pal, 0, 160);
        break;
    case 7:
        LoadCompressedObjectPic(&sSpriteSheet_MoveTypes);
        break;
    case 8:
        LoadCompressedObjectPic(&sSummaryMonSpriteSheet);
        break;
    case 9:
        LoadCompressedObjectPic(&sSummaryStatusIconsSpriteSheet);
        break;
    case 10:
        LoadCompressedObjectPalette(&sSummaryStatusIconsSpritePalette);
        break;
    case 11:
        LoadCompressedObjectPalette(&sSummaryMonSpritePalette);
        break;
    case 12:
        LoadCompressedPalette(gMoveTypes_Pal, 464, 96);
        pssData.loadGfxState = 0;
        return TRUE;
    }

    pssData.loadGfxState++;
    return FALSE;
}

static void SummaryScreen_LoadPalettes(void)
{
    LoadPalette(sSummaryScreenPalette + 0,  0xF9, 2);
    LoadPalette(sSummaryScreenPalette + 1,  0xE1, 2);
    LoadPalette(sSummaryScreenPalette + 2,  0xE8, 2);
    LoadPalette(sSummaryScreenPalette + 3,  0xD1, 2);
    LoadPalette(sSummaryScreenPalette + 0,  0xD8, 2);
    LoadPalette(sSummaryScreenPalette + 4,  0xB1, 2);
    LoadPalette(sSummaryScreenPalette + 5,  0xB8, 2);
    LoadPalette(sSummaryScreenPalette + 6,  0xC1, 2);
    LoadPalette(sSummaryScreenPalette + 7,  0xC8, 2);
    LoadPalette(sSummaryScreenPalette + 10, 0x91, 2);
    LoadPalette(sSummaryScreenPalette + 11, 0x98, 2);
    LoadPalette(sSummaryScreenPalette + 8,  0xA1, 2);
    LoadPalette(sSummaryScreenPalette + 9,  0xA8, 2);
    LoadPalette(sSummaryScreenPalette + 13, 0x81, 2);
    LoadPalette(sSummaryScreenPalette + 14, 0x88, 2);
    LoadPalette(sSummaryScreenPalette + 13, 0x8F, 2);
    LoadPalette(sSummaryScreenPalette + 14, 0x89, 2);
    LoadPalette(sSummaryScreenPalette + 12, 0xFE, 2);
}

static void SummaryScreenExit(u8 taskId)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskId].func = SummaryScreen_DestroyTask;
}

static void SummaryScreen_DestroyTask(u8 taskId)
{
    if (Overworld_IsRecvQueueAtMax() != TRUE && !gPaletteFade.active)
    {
        gLastViewedMonIndex = pssData.monIndex;

        ResetSpriteData();
        FreeAllSpritePalettes();
        StopCryAndClearCrySongs();
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, 0xFFFF, 0x100);
        SetMainCallback2(pssData.callback);
        DestroyTask(taskId);
    }
}

static void SummaryScreenHandleKeyInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        SummaryScreenHandleUpDownInput(taskId, -1);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        SummaryScreenHandleUpDownInput(taskId, 1);
    }
    else if (JOY_NEW(DPAD_LEFT) || MenuHelpers_GetLRKeysPressed() == 1)
    {
        SummaryScreenHandleLeftRightInput(taskId, -1);
    }
    else if (JOY_NEW(DPAD_RIGHT) || MenuHelpers_GetLRKeysPressed() == 2)
    {
        SummaryScreenHandleLeftRightInput(taskId, 1);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (pssData.page >= PSS_PAGE_BATTLE_MOVES)
            SummaryScreenHandleAButton(taskId);
        if (pssData.page == PSS_PAGE_INFO)
            SummaryScreenExit(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        SummaryScreenExit(taskId);
    }
}

static void SwitchToMoveSelection(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].data[0] = 4;
        Task_HandleReplaceMoveInput(taskId, -1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].data[0] = 4;
        Task_HandleReplaceMoveInput(taskId, 1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(DPAD_LEFT) || MenuHelpers_GetLRKeysPressed() == 1)
    {
        if (pssData.page == PSS_PAGE_CONTEST_MOVES && (pssData.selectedMoveIndex != 4 || pssData.moveToLearn != 0))
            Menu_EraseWindowRect(0, 14, 9, 18);
        SummaryScreenHandleLeftRightInput(taskId, -1);
    }
    else if (JOY_NEW(DPAD_RIGHT) || MenuHelpers_GetLRKeysPressed() == 2)
    {
        if (pssData.page != pssData.lastPage)
        {
            if (pssData.page == PSS_PAGE_BATTLE_MOVES && (pssData.selectedMoveIndex != 4 || pssData.moveToLearn != 0))
                Menu_EraseWindowRect(0, 14, 9, 18);
            SummaryScreenHandleLeftRightInput(taskId, 1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (SummaryScreen_CanForgetSelectedMove(taskId) == TRUE || pssData.selectedMoveIndex == 4)
        {
            pssData.switchMoveIndex = pssData.selectedMoveIndex;
            gSpecialVar_0x8005 = pssData.switchMoveIndex;
            SummaryScreenExit(taskId);
        }
        else
        {
            PlaySE(SE_FAILURE);
            HandleMenuPrintText(taskId, pssData.selectedMoveIndex);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        pssData.switchMoveIndex = 4;
        gSpecialVar_0x8005 = pssData.switchMoveIndex;
        SummaryScreenExit(taskId);
    }
}

static void SummaryScreen_MoveSelect_HandleInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].data[0] = 4;
        Task_HandleReplaceMoveInput(taskId, -1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].data[0] = 4;
        Task_HandleReplaceMoveInput(taskId, 1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (pssData.selectedMoveIndex != 4 && !pssData.disableMoveOrderEditing)
        {
            if (!MonKnowsMultipleMoves(&pssData.loadedMon))
            {
                PlaySE(SE_FAILURE);
            }
            else
            {
                PlaySE(SE_SELECT);

                pssData.switchMoveIndex = pssData.selectedMoveIndex;
                SwapMovesTypeSprites(1);
                SetNewMoveTypeIcon(19);

                gTasks[taskId].func = Task_HandleInput_MovePositionSwitch;
            }
        }
        else
        {
            PlaySE(SE_SELECT);
            SummaryScreen_MoveSelect_Cancel(taskId);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        SummaryScreen_MoveSelect_Cancel(taskId);
    }

}

static bool8 MonKnowsMultipleMoves(struct Pokemon *mon)
{
    u8 i;

    for (i = 1; i < 4; i++)
    {
        if (GetMonMove(mon, i))
            return TRUE;
    }

    return FALSE;
}

static void Task_HandleInput_MovePositionSwitch(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].data[0] = 3;
        Task_HandleReplaceMoveInput(taskId, -1, &pssData.switchMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].data[0] = 3;
        Task_HandleReplaceMoveInput(taskId, 1, &pssData.switchMoveIndex);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        ExitMovePositionSwitchMode(taskId, 1);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ExitMovePositionSwitchMode(taskId, -1);
    }
}

static void SummaryScreen_SwapMoves_Party(void)
{
    struct Pokemon *party = pssData.monList.partyMons;
    struct Pokemon *pkmn = &party[pssData.monIndex];
    u8 moveIndex1 = pssData.selectedMoveIndex;
    u8 moveIndex2 = pssData.switchMoveIndex;

    u16 move1 = GetMonData(pkmn, MON_DATA_MOVE1 + moveIndex1);
    u16 move2 = GetMonData(pkmn, MON_DATA_MOVE1 + moveIndex2);
    u8 move1pp = GetMonData(pkmn, MON_DATA_PP1 + moveIndex1);
    u8 move2pp = GetMonData(pkmn, MON_DATA_PP1 + moveIndex2);
    u8 ppBonuses = GetMonData(pkmn, MON_DATA_PP_BONUSES);

    // Swap PP bonuses
    u8 r9 = gPPUpReadMasks[moveIndex1];
    u8 r2 = (ppBonuses & r9) >> (moveIndex1 * 2);
    u8 r3 = gPPUpReadMasks[moveIndex2];
    u8 r1 = (ppBonuses & r3) >> (moveIndex2 * 2);
    ppBonuses &= ~r9;
    ppBonuses &= ~r3;
    ppBonuses |= (r2 << (moveIndex2 * 2)) + (r1 << (moveIndex1 * 2));

    // Swap the moves
    SetMonData(pkmn, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetMonData(pkmn, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetMonData(pkmn, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetMonData(pkmn, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetMonData(pkmn, MON_DATA_PP_BONUSES, &ppBonuses);
}

static void SummaryScreen_SwapMoves_Box(void)
{
    struct BoxPokemon *boxMons = pssData.monList.boxMons;
    struct BoxPokemon *pkmn = &boxMons[pssData.monIndex];
    u8 moveIndex1 = pssData.selectedMoveIndex;
    u8 moveIndex2 = pssData.switchMoveIndex;

    u16 move1 = GetBoxMonData(pkmn, MON_DATA_MOVE1 + moveIndex1);
    u16 move2 = GetBoxMonData(pkmn, MON_DATA_MOVE1 + moveIndex2);
    u8 move1pp = GetBoxMonData(pkmn, MON_DATA_PP1 + moveIndex1);
    u8 move2pp = GetBoxMonData(pkmn, MON_DATA_PP1 + moveIndex2);
    u8 ppBonuses = GetBoxMonData(pkmn, MON_DATA_PP_BONUSES);

    // Swap PP bonuses
    u8 r9 = gPPUpReadMasks[moveIndex1];
    u8 r2 = (ppBonuses & r9) >> (moveIndex1 * 2);
    u8 r3 = gPPUpReadMasks[moveIndex2];
    u8 r1 = (ppBonuses & r3) >> (moveIndex2 * 2);
    ppBonuses &= ~r9;
    ppBonuses &= ~r3;
    ppBonuses |= (r2 << (moveIndex2 * 2)) + (r1 << (moveIndex1 * 2));

    // Swap the moves
    SetBoxMonData(pkmn, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetBoxMonData(pkmn, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetBoxMonData(pkmn, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetBoxMonData(pkmn, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetBoxMonData(pkmn, MON_DATA_PP_BONUSES, &ppBonuses);
}

void SetPpBonuses(u8 taskId)
{
    if (IsSummaryPageEnterCallbacks())
    {
        pssData.loadGfxState = 0;
        ClearPageWindowTilemaps(&pssData.loadedMon, &pssData.selectedMoveIndex);
        gTasks[taskId].func = SummaryScreen_MoveSelect_HandleInput;
    }
}

static void ExitMovePositionSwitchMode(u8 taskId, s8 b)
{
    PlaySE(SE_SELECT);

    HandleStateEwramInitialize(19);
    SwapMovesTypeSprites(0);

    if (b == 1)
    {
        if (pssData.selectedMoveIndex != pssData.switchMoveIndex)
        {
            if (pssData.usingPC == FALSE)
                SummaryScreen_SwapMoves_Party();
            else
                SummaryScreen_SwapMoves_Box();

            pssData.selectedMoveIndex = pssData.switchMoveIndex;
            SummaryScreen_GetPokemon(&pssData.loadedMon);
            pssData.loadGfxState = 1;

            gTasks[taskId].func = SetPpBonuses;
            return;
        }
    }
    else
    {
        ClearPageWindowTilemaps(&pssData.loadedMon, &pssData.selectedMoveIndex);
    }

    gTasks[taskId].func = SummaryScreen_MoveSelect_HandleInput;
}

static void Task_HandleReplaceMoveInput(u8 taskId, s8 direction, u8 *moveIndexPtr)
{
    s8 i;
    s8 newMoveIndex;
    s8 var;

    PlaySE(SE_SELECT);
    newMoveIndex = *moveIndexPtr;
    var = (s8)gTasks[taskId].data[0];
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        newMoveIndex += direction;
        if (newMoveIndex > var)
            newMoveIndex = 0;
        else if (newMoveIndex < 0)
            newMoveIndex = var;

        if (GetMonMove(&pssData.loadedMon, newMoveIndex) != 0 || newMoveIndex == MAX_MON_MOVES)
            break;
    }

    if ((*moveIndexPtr == MAX_MON_MOVES
         && newMoveIndex != MAX_MON_MOVES
         && pssData.moveToLearn == 0)
         || gTasks[taskId].data[13] == 1)
    {
    	PrintNewMoveDetailsOrCancelText(3, newMoveIndex);
    	PositionAppealJamSlidingWindow(3, newMoveIndex);
        gTasks[taskId].data[13] = 0;
    }
    if (*moveIndexPtr != MAX_MON_MOVES
        && newMoveIndex == MAX_MON_MOVES
        && pssData.moveToLearn == 0)
    {
    	PrintNewMoveDetailsOrCancelText(-3, newMoveIndex);
    	PositionAppealJamSlidingWindow(-3, newMoveIndex);
    }

    *moveIndexPtr = newMoveIndex;
    // Get rid of the 'flicker' effect(while idle) when scrolling.
    if (moveIndexPtr == &pssData.selectedMoveIndex)
        CreateMonSprite(0);
    else
        CreateMonSprite(1);

    ClearPageWindowTilemaps(&pssData.loadedMon, moveIndexPtr);
}

static void SummaryScreenHandleAButton(u8 taskId)
{
    PlaySE(SE_SELECT);

    pssData.selectedMoveIndex = 0;
    PrintNewMoveDetailsOrCancelText(3, 0);
    PositionAppealJamSlidingWindow(3, 0);

    if (!pssData.disableMoveOrderEditing)
    {
        pssData.headerActionTextId = 5;
        PrintSummaryWindowHeaderText();
    }

    HandleAsm(0);
    HandleSummaryScreenDrawType(&pssData.loadedMon);
    SetNewMoveTypeIcon(9);

    gTasks[taskId].func = SummaryScreen_MoveSelect_HandleInput;
}

static void SummaryScreen_MoveSelect_Cancel(u8 taskId)
{
    if (pssData.selectedMoveIndex != 4)
    {
        PrintNewMoveDetailsOrCancelText(-3, 0);
        PositionAppealJamSlidingWindow(-3, 0);
    }

    HandleStateEwramInitialize(9);
    HandleAsm(1);

    Menu_EraseWindowRect(15, 12, 28, 13);
    Menu_EraseWindowRect(11, 15, 28, 18);

    pssData.headerActionTextId = 6;
    PrintSummaryWindowHeaderText();

    gTasks[taskId].func = SummaryScreenHandleKeyInput;
}

static void ShowCantForgetHMsWindow(u8 taskId)
{
    register struct Task *taskBase asm("r2");
    struct Task *task;

    taskBase = gTasks;
    task = (struct Task *)(taskId * sizeof(struct Task) + (u32)taskBase);
    if (task->data[0] == 5)
    {
        pssData.selectedMoveIndex = 0;
        if (pssData.moveToLearn != 0)
        {
            PrintNewMoveDetailsOrCancelText(9, 0);
            PositionAppealJamSlidingWindow(9, pssData.selectedMoveIndex);
        }

        HandleAsm(0);
        HandleSummaryScreenDrawType(&pssData.loadedMon);
        SetNewMoveTypeIcon(9);
        task->data[0] = 0;
        task->func = SwitchToMoveSelection;
    }
    else
    {
        task->data[0]++;
    }
}

static void Task_HandleInputCantForgetHMsMoves(void)
{
    if (pssData.page != PSS_PAGE_INFO)
    {
        DrawSummaryScreenNavigationDots();
        gBattle_BG1_X = 0x100;

        if (pssData.page == PSS_PAGE_SKILLS)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + 0x800;

        if (pssData.page == PSS_PAGE_BATTLE_MOVES)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + 0xA00;

        if (pssData.page == PSS_PAGE_CONTEST_MOVES)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + 0xC00;
    }
}

void PositionPowerAccSlidingWindow(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    switch (taskData[0])
    {
    case 0:
        if (pssData.bgToggle == 0)
        {
            if (pssData.page != PSS_PAGE_INFO)
                gBattle_BG2_X = 0x100;

            if (pssData.page == PSS_PAGE_SKILLS)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FF) + 0x800;

            if (pssData.page == PSS_PAGE_BATTLE_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FF) + 0xA00;
        }
        else
        {
            if (pssData.page != PSS_PAGE_INFO)
                gBattle_BG1_X = 0x100;

            if (pssData.page == PSS_PAGE_SKILLS)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + 0x800;

            if (pssData.page == PSS_PAGE_BATTLE_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + 0xA00;
        }

        taskData[0]++;
        break;
    case 1:
        if (pssData.bgToggle == 0)
        {
            int var2 = gBattle_BG1_X - 0x20;
            gBattle_BG1_X = var2;
            if (var2 << 16 == 0)
            {
                REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + 2;
                REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + 1;
                taskData[0]++;
            }
        }
        else
        {
            int var2 = gBattle_BG2_X - 0x20;
            gBattle_BG2_X = var2;
            if (var2 << 16 == 0)
            {
                REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + 1;
                REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + 2;
                taskData[0]++;
            }
        }
        break;
    case 2:
        pssData.headerTextId = pssData.page + 1;
        if ((u8)(pssData.mode - 2) < 2)
        {
            pssData.headerActionTextId = 0;
            HandleSummaryScreenDrawType(&pssData.loadedMon);
            ClearPageWindowTilemaps(&pssData.loadedMon, &pssData.selectedMoveIndex);
            PrintStringWithPaletteInitialize(pssData.selectedMoveIndex);
        }
        else
        {
            if (pssData.page >= PSS_PAGE_BATTLE_MOVES && (!pssData.disableMoveOrderEditing || pssData.mode == PSS_MODE_NO_MOVE_ORDER_EDIT))
                pssData.headerActionTextId = 6;
            else if (pssData.page == PSS_PAGE_INFO)
                pssData.headerActionTextId = 7;
            else
                pssData.headerActionTextId = 0;
        }
        taskData[0]++;
        break;
    case 3:
        DrawSummaryScreenNavigationDots();
        PrintSummaryWindowHeaderText();
        taskData[0]++;
        break;
    case 4:
        sSummaryPageExitCallbacks[pssData.page](&pssData.loadedMon);
        pssData.bgToggle ^= 1;
        taskData[0]++;
        break;
    case 5:
        gTasks[taskId].func = gSavedPokemonSummaryTaskCallback;
        break;
    }
}

void Task_SlidePowerAccWindow(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    switch (taskData[0])
    {
    case 0:
        if (pssData.bgToggle == 0)
        {
            gBattle_BG2_X = 0;
            taskData[0]++;
        }
        else
        {
            gBattle_BG1_X = 0;
            taskData[0]++;
        }
        break;
    case 1:
        if (pssData.bgToggle == 0)
        {
            if (pssData.page == PSS_PAGE_SKILLS)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + 0x801;

            if (pssData.page == PSS_PAGE_BATTLE_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + 0xA01;

            if (pssData.page == PSS_PAGE_CONTEST_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + 0xC01;

            REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + 2;
        }
        else
        {
            if (pssData.page == PSS_PAGE_SKILLS)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + 0x801;

            if (pssData.page == PSS_PAGE_BATTLE_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + 0xA01;

            if (pssData.page == PSS_PAGE_CONTEST_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + 0xC01;

            REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + 2;
        }

        taskData[0]++;
        break;
    case 2:
        if (pssData.bgToggle == 0)
        {
            gBattle_BG2_X += 32;
            if (gBattle_BG2_X == 0x100)
                taskData[0]++;
        }
        else
        {
            gBattle_BG1_X += 32;
            if (gBattle_BG1_X == 0x100)
                taskData[0]++;
        }
        break;
    case 3:
        pssData.headerTextId = pssData.page + 1;
        if (pssData.mode == 2 || pssData.mode == 3)
        {
            pssData.headerActionTextId = 0;
            HandleSummaryScreenDrawType(&pssData.loadedMon);
            ClearPageWindowTilemaps(&pssData.loadedMon, &pssData.selectedMoveIndex);
            PrintStringWithPaletteInitialize(pssData.selectedMoveIndex);
        }
        else
        {
            if (pssData.page >= PSS_PAGE_BATTLE_MOVES && (!pssData.disableMoveOrderEditing || pssData.mode == PSS_MODE_NO_MOVE_ORDER_EDIT))
                pssData.headerActionTextId = 6;
            else if (pssData.page == PSS_PAGE_INFO)
                pssData.headerActionTextId = 7;
            else
                pssData.headerActionTextId = 0;
        }
        taskData[0]++;
        break;
    case 4:
        DrawSummaryScreenNavigationDots();
        PrintSummaryWindowHeaderText();
        taskData[0]++;
        break;
    case 5:
        sSummaryPageExitCallbacks[pssData.page](&pssData.loadedMon);
        pssData.bgToggle ^= 1;
        taskData[0]++;
        break;
    case 6:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
            gTasks[taskId].func = gSavedPokemonSummaryTaskCallback;
        break;
    }
}

void HandleFuncUpdate(u8 taskId, s8 direction)
{
    pssData.page += direction;
    gSavedPokemonSummaryTaskCallback = gTasks[taskId].func;
    HandleMenuEraseWindowRectWait();
    gTasks[taskId].data[0] = 0;

    if (direction == -1)
    {
        gTasks[taskId].func = PositionPowerAccSlidingWindow;
    }
    else
    {
        gTasks[taskId].func = Task_SlidePowerAccWindow;
        gTasks[taskId].func(taskId);
    }
}

static void SummaryScreenHandleLeftRightInput(u8 taskId, s8 direction)
{
    if (!GetMonData(&pssData.loadedMon, MON_DATA_IS_EGG))
    {
        if (direction == -1 && pssData.page == pssData.firstPage)
            return;
        if (direction ==  1 && pssData.page == pssData.lastPage)
            return;
        PlaySE(SE_SELECT);
        HandleFuncUpdate(taskId, direction);
    }
}

void SummaryScreenHandleUpDownInput(u8 taskId, s8 direction)
{
    s8 var3;

    if (pssData.usingPC == TRUE)
    {
        if (pssData.page != PSS_PAGE_INFO)
        {
            if (direction == 1)
                direction = 0;
            else
                direction = 1;
        }
        else
        {
            if (direction == 1)
                direction = 2;
            else
                direction = 3;
        }

        var3 = StorageSystemGetNextMonIndex(pssData.monList.boxMons, pssData.monIndex, pssData.maxMonIndex, direction);
    }
    else
    {
        if (MenuHelpers_IsLinkActive() == TRUE && IsLinkDoubleBattle() == TRUE)
        {
            var3 = InitDoubleBattleOrderInitialize(direction);
        }
        else
        {
            var3 = PositionStatusSlidingWindow(direction);
        }
    }

    if (var3 != -1)
    {
        PlaySE(SE_SELECT);
        if (GetMonStatusAndPokerus(&pssData.loadedMon))
        {
            Task_PrintContestMoves(-2);
        }

        pssData.monIndex = var3;
        pssData.unk84 = gTasks[taskId].func;
        gTasks[taskId].func = HandleSummaryScreenLoadPokemon;
    }
}

s8 PositionStatusSlidingWindow(s8 a)
{
    s8 r6 = 0;

    if (pssData.page == PSS_PAGE_INFO)
    {
        if (a == -1 && pssData.monIndex == 0)
            return -1;
        if (a == 1 && pssData.monIndex >= pssData.maxMonIndex)
            return -1;
        return pssData.monIndex + a;
    }

    // unlike Emerald, the do while needs to be inversed in order to match
    while (1)
    {
        r6 += a;
        if (pssData.monIndex + r6 < 0 || pssData.monIndex + r6 > pssData.maxMonIndex)
            return -1;
        if (GetMonData(&gPlayerParty[pssData.monIndex + r6], MON_DATA_IS_EGG) == 0)
            return pssData.monIndex + r6;
    }
}

bool8 Task_SlideStatusWindow(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        if (pssData.page != PSS_PAGE_INFO || !GetMonData(mon, MON_DATA_IS_EGG))
            return TRUE;
    }
    return FALSE;
}

s8 InitDoubleBattleOrder(u8 partyIndex)
{
    while (1)
    {
        partyIndex++;
        if (partyIndex == PARTY_SIZE)
            return -1;
        if (Task_SlideStatusWindow(&gPlayerParty[sDoubleBattleOrder.order[partyIndex]]) == TRUE)
            return sDoubleBattleOrder.order[partyIndex];
    }
}

s8 LoadMonGfxAndSprite(u8 partyIndex)
{
    while (1)
    {
        if (partyIndex == 0)
            return -1;
        partyIndex--;
        if (Task_SlideStatusWindow(&gPlayerParty[sDoubleBattleOrder.order[partyIndex]]) == TRUE)
            return sDoubleBattleOrder.order[partyIndex];
    }
}

s8 InitDoubleBattleOrderInitialize(s8 direction)
{
    u8 i;
    u8 monIndex = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sDoubleBattleOrder.order[i] == pssData.monIndex)
        {
            monIndex = i;
            break;
        }
    }

    if ((direction == -1 && monIndex == 0) || (direction == 1 && monIndex == 5))
        return -1;
    if (direction != 1)
        return LoadMonGfxAndSprite(monIndex);
    else if (monIndex != 5)
        return InitDoubleBattleOrder(monIndex);

    return -1;
}

void HandleSummaryScreenLoadPokemon(u8 taskId)
{
    switch (gMain.state)
    {
    case 0:
        StopCryAndClearCrySongs();
        gMain.state++;
        break;
    case 1:
        DestroySpriteAndFreeResources(&gSprites[pssData.monSpriteId]);
        gMain.state++;
        break;
    case 2:
        DestroySpriteAndFreeResources(&gSprites[pssData.ballSpriteId]);
        gMain.state++;
        break;
    case 3:
        pssData.loadGfxState = 0;
        pssData.selectedMoveIndex = 0;
        gMain.state++;
        break;
    case 4:
        SummaryScreen_GetPokemon(&pssData.loadedMon);
        if (GetMonStatusAndPokerus(&pssData.loadedMon))
            Task_PrintContestMoves(2);
        DrawPokerusSurvivorDot(&pssData.loadedMon);
        gMain.state++;
        break;
    case 5:
        if ((pssData.monSpriteId = SummaryScreen_LoadPokemonSprite(&pssData.loadedMon, &pssData.loadGfxState)) != 0xFF)
        {
            pssData.loadGfxState = 0;
            if (GetMonData(&pssData.loadedMon, MON_DATA_IS_EGG))
                gBattle_BG3_X = 256;
            else
                gBattle_BG3_X = 0;
            gMain.state++;
        }
        break;
    case 6:
        RemoveAndCreateMonMarkingsSprite(&pssData.loadedMon);
        gMain.state++;
        break;
    case 7:
        CreateCaughtBallSprite(&pssData.loadedMon);
        gMain.state++;
        break;
    case 8:
        if (IsSummaryPageEnterCallbacks())
        {
            pssData.loadGfxState = 0;
            gMain.state++;
        }
        break;
    default:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
        {
            gMain.state = 0;
            gTasks[taskId].func = pssData.unk84;
        }
        break;
    }
}

static bool8 IsSummaryPageEnterCallbacks(void)
{
    if (pssData.loadGfxState == 0)
    {
        PrintNotEggInfo(&pssData.loadedMon);
        pssData.loadGfxState++;
        return FALSE;
    }
    else
    {
        sSummaryPageEnterCallbacks[pssData.page](&pssData.loadedMon);
        return TRUE;
    }
}

static void HandleSummaryScreenPrintPokemon(struct Pokemon *mon)
{
    HandleMenuEraseWindowRectState();
    SummaryScreen_PrintPokemonInfo(mon);
}

static void HandleSummaryScreenPrintPokemonInitialize(struct Pokemon *mon)
{
    HandleMenuEraseWindowRectCallback();
    SummaryScreen_PrintPokemonSkills(mon);
}

static void HandleStateOnPokemonSummary(struct Pokemon *mon)
{
    PutPageWindowTilemaps();
    HandleCalculatePPWithBonus(mon);
}

static void SummaryScreen_GetPokemon(struct Pokemon *mon)
{
    if (!pssData.usingPC)
    {
        struct Pokemon *mons = pssData.monList.partyMons;
        *mon = mons[pssData.monIndex];
    }
    else
    {
        struct BoxPokemon *mons = pssData.monList.boxMons;
        ExpandBoxMon(&mons[pssData.monIndex], mon);
    }
}

static u8 SummaryScreen_LoadPokemonSprite(struct Pokemon *mon, u8 *state)
{
    u16 species;
    u32 personality;
    u32 otId;
    const struct CompressedSpritePalette *palette;

    switch (*state)
    {
    default:
        return SummaryScreen_CreatePokemonSprite(mon);
    case 0:
        species = GetMonData(mon, MON_DATA_SPECIES2);
        personality = GetMonData(mon, MON_DATA_PERSONALITY);

        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].coords,
            gMonFrontPicCoords[species].y_offset,
            (void *)EWRAM,
            gMonSpriteGfx_Sprite_ptr[1],
            species,
            personality);
        *state += 1;
        return 0xFF;
    case 1:
        species = GetMonData(mon, MON_DATA_SPECIES2);
        personality = GetMonData(mon, MON_DATA_PERSONALITY);
        otId = GetMonData(mon, MON_DATA_OT_ID);

        palette = GetMonSpritePalStructFromOtIdPersonality(species, otId, personality);
        LoadCompressedObjectPalette(palette);
        SetMultiuseSpriteTemplateToPokemon(palette->tag, 1);
        *state += 1;
        return 0xFF;
    }
}

static u16 GetMonMove(struct Pokemon *mon, u8 moveId)
{
    switch (moveId)
    {
    case 0:
        return GetMonData(mon, MON_DATA_MOVE1);
    case 1:
        return GetMonData(mon, MON_DATA_MOVE2);
    case 2:
        return GetMonData(mon, MON_DATA_MOVE3);
    default:
        return GetMonData(mon, MON_DATA_MOVE4);
    }
}

static u16 GetMonMovePP(struct Pokemon *mon, u8 moveId)
{
    switch (moveId)
    {
    case 0:
        return GetMonData(mon, MON_DATA_PP1);
    case 1:
        return GetMonData(mon, MON_DATA_PP2);
    case 2:
        return GetMonData(mon, MON_DATA_PP3);
    default:
        return GetMonData(mon, MON_DATA_PP4);
    }
}

static bool8 SummaryScreen_CanForgetSelectedMove(u8 taskId)
{
    struct Pokemon mon;
    u16 move;

    SummaryScreen_GetPokemon(&mon);
    move = GetMonMove(&mon, pssData.selectedMoveIndex);
    if (IsHMMove(move) == TRUE && pssData.mode != PSS_MODE_MOVE_DELETER)
        return FALSE;
    return TRUE;
}

void DrawContestMoveHearts(u8 taskId)
{
    s16 *taskData = gTasks[taskId].data;

    if (taskData[14] < 4)
    {
        taskData[14]++;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].func = SwitchToMoveSelection;
        taskData[0] = 4;
        taskData[13] = 1;
        pssData.selectedMoveIndex = taskData[15];
        Task_HandleReplaceMoveInput(taskId, -1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].func = SwitchToMoveSelection;
        taskData[0] = 4;
        taskData[13] = 1;
        pssData.selectedMoveIndex = taskData[15];
        Task_HandleReplaceMoveInput(taskId, 1, &pssData.selectedMoveIndex);
    }
    else if (JOY_NEW(DPAD_LEFT) || MenuHelpers_GetLRKeysPressed() == 1)
    {
        if (pssData.page != PSS_PAGE_BATTLE_MOVES)
        {
            if (pssData.page == PSS_PAGE_CONTEST_MOVES && (pssData.selectedMoveIndex != 4 || pssData.moveToLearn != 0))
                Menu_EraseWindowRect(0, 14, 9, 18);

            gTasks[taskId].func = SwitchToMoveSelection;

            SummaryScreenHandleLeftRightInput(taskId, -1);
            PrintNewMoveDetailsOrCancelText(1, taskData[15]);
            PositionAppealJamSlidingWindow(1, taskData[15]);
        }
    }
    else if (JOY_NEW(DPAD_RIGHT) || MenuHelpers_GetLRKeysPressed() == 2)
    {
        if (pssData.page != pssData.lastPage)
        {
            if (pssData.page == PSS_PAGE_BATTLE_MOVES && (pssData.selectedMoveIndex != 4 || pssData.moveToLearn != 0))
                Menu_EraseWindowRect(0, 14, 9, 18);

            gTasks[taskId].func = SwitchToMoveSelection;

            SummaryScreenHandleLeftRightInput(taskId, 1);
            PrintNewMoveDetailsOrCancelText(1, taskData[15]);
            PositionAppealJamSlidingWindow(1, taskData[15]);
        }
    }
    else if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PrintNewMoveDetailsOrCancelText(3, taskData[15]);
        PositionAppealJamSlidingWindow(3, taskData[15]);

        gTasks[taskId].func = SwitchToMoveSelection;
    }
}

static void HandleMenuPrintText(u8 taskId, u8 moveIndex)
{
    s16 *taskData = gTasks[taskId].data;
    taskData[14] = 0;
    taskData[15] = moveIndex;

    PrintNewMoveDetailsOrCancelText(-3, 4);
    PositionAppealJamSlidingWindow(-3, 4);
    Menu_EraseWindowRect(11, 15, 28, 18);
    Menu_PrintText(gOtherText_CantForgetHMs, 11, 15);

    gTasks[taskId].func = DrawContestMoveHearts;
}

u8 GetMoveIndex(void)
{
    return pssData.switchMoveIndex;
}

static void SummaryScreen_PlaceTextTile(u8 tile, u8 palette, u8 x, u8 y)
{
    u16 *vramAddr = (u16 *)(VRAM + 0xF000) + x + y * 32;
    vramAddr[0] = (palette << 12) + 0x200 + tile * 2;
    vramAddr[32] = (palette << 12) + 0x200 + tile * 2 + 1;
}

static void SummaryScreen_PlaceTextTile_White(u8 tile, u8 x, u8 y)
{
    SummaryScreen_PlaceTextTile(tile, 15, x, y);
}

bool8 DecompressGraphics(struct Pokemon *mon)
{
    if (!IsShiny(mon))
    {
        LoadPalette(&sSummaryScreenPalette[15], 4, 2);
        return FALSE;
    }
    else
    {
        LoadPalette(sSummaryScreenTextHighlightColor, 4, 2);
        return TRUE;
    }
}

static void PrintNotEggInfo(struct Pokemon *mon)
{
    u16 dexNum;
    u8 monLevel;
    u8 shiny;

    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        Menu_EraseWindowRect(1, 2, 4, 3);
        Menu_EraseWindowRect(1, 12, 4, 13);
        Menu_EraseWindowRect(3, 12, 12, 15);
        GetMonNickname(mon, gStringVar1);
        PrintStringWithPalette(gStringVar1, 13, 1, 12);
        LoadPalette(&sSummaryScreenPalette[15], 4, 2);
    }
    else
    {
        dexNum = SpeciesToPokedexNum(GetMonData(mon, MON_DATA_SPECIES));
        monLevel = GetMonData(mon, MON_DATA_LEVEL);
        shiny = DecompressGraphics(mon);
        if (dexNum != 0xFFFF)
        {
            if (!shiny)
            {
                SummaryScreen_PlaceTextTile_White(2, 1, 2);
                PrintNumberWithPalette(dexNum, 13, 3, 2, 2, 2);
            }
            else
            {
                SummaryScreen_PlaceTextTile(2, 8, 1, 2);
                PrintNumberWithPalette(dexNum, 8, 3, 2, 2, 2);
            }
        }
        else
        {
            Menu_EraseWindowRect(1, 2, 4, 3);
        }

        SummaryScreen_PlaceTextTile_White(3, 1, 12);
        Menu_EraseWindowRect(2, 12, 4, 13);
        PrintNumberWithPalette(monLevel, 13, 3, 0, 2, 12);
        GetMonNickname(mon, gStringVar1);
        Menu_EraseWindowRect(5, 12, 9, 15);
        if (monLevel < 10)
            PrintStringWithPalette(gStringVar1, 13, 4, 12);
        else
            PrintStringWithPalette(gStringVar1, 13, 5, 12);

        HandleAsmWait(mon);
    }
}

static void HandleMenuEraseWindowRectWait(void)
{
    u8 i;

    for (i = 0; i < 28; i++)
        SetSpriteInvisibility(i, 1);

    Menu_EraseWindowRect(11, 4, 28, 18);
}

static void SummaryScreen_PrintPokemonInfoLabels(void)
{
    PrintStringWithPalette(gOtherText_OriginalTrainer, 13, 11, 4);
    Menu_PrintText(gOtherText_Type2, 11, 6);
    SummaryScreen_PlaceTextTile_White(0, 22, 4);
    SummaryScreen_PlaceTextTile_White(2, 23, 4);
}

static void SummaryScreen_PrintPokemonInfo(struct Pokemon *mon)
{
    u8 i;
    register u8 *buffer asm("r4");
    u16 friendship;
    u16 species;
    u8 ability;

    for (i = 0; i < 5; i++)
        SetSpriteInvisibility(i, 1);

    Menu_EraseWindowRect(14, 4, 20, 5);
    Menu_EraseWindowRect(11, 9, 28, 12);
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        buffer = (u8 *)gSummaryEggText;
        PrintStringWithPalette(buffer, 13, 14, 4);
        PrintStringWithPalette(buffer, 13, 24, 4);
        SummaryScreen_DrawTypeIcon(TYPE_MYSTERY, 120, 48, 0);

        friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
        if (friendship <= 5)
            Menu_PrintText(gOtherText_EggAbout, 11, 9);
        else if (friendship <= 10)
            Menu_PrintText(gOtherText_EggSoon, 11, 9);
        else if (friendship <= 40)
            Menu_PrintText(gOtherText_EggSomeTime, 11, 9);
        else
            Menu_PrintText(gOtherText_EggLongTime, 11, 9);

        PokemonSummaryScreen_PrintEggTrainerMemo(mon, 11, 14);
    }
    else
    {
        GetMonData(mon, MON_DATA_OT_NAME, gStringVar1);

        if (GetMonData(mon, MON_DATA_OT_GENDER) == MALE)
            PrintStringWithPalette(gStringVar1, 9, 14, 4);
        else
            PrintStringWithPalette(gStringVar1, 10, 14, 4);

        PrintNumberWithPalette(GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF, 13, 5, 2, 24, 4);

        species = GetMonData(mon, MON_DATA_SPECIES);
        SummaryScreen_DrawTypeIcon(gBaseStats[species].type1, 120, 48, 0);
        if (gBaseStats[species].type1 != gBaseStats[species].type2)
            SummaryScreen_DrawTypeIcon(gBaseStats[species].type2, 160, 48, 1);

        ability = GetAbilityBySpecies(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_ALT_ABILITY));
        PrintStringWithPalette(gAbilityNames[ability], 13, 11, 9);
        Menu_PrintText(gAbilityDescriptions[ability], 11, 11);

        PokemonSummaryScreen_PrintTrainerMemo(mon, 11, 14);
    }
}

static void HandleSummaryScreenPrintPokemonUpdate(struct Pokemon *mon)
{
    SummaryScreen_PrintPokemonInfoLabels();
    SummaryScreen_PrintPokemonInfo(mon);
}

static void HandleMenuEraseWindowRectState(void)
{
    Menu_EraseWindowRect(14, 4, 18, 5);
    Menu_EraseWindowRect(25, 4, 30, 5);
    Menu_EraseWindowRect(11, 9, 28, 12);
    Menu_EraseWindowRect(11, 14, 28, 17);
}

static void SummaryScreen_PrintPokemonSkillsLabels(void)
{
    PrintStringWithPalette(gOtherText_ExpPoints, 13, 11, 14);
    PrintStringWithPalette(gOtherText_NextLv, 13, 11, 16);
    Menu_PrintText(gOtherText_Terminator18, 21, 16);

    PrintStringWithPalette(gOtherText_HP, 13, 12, 7);
    PrintStringWithPalette(gOtherText_SpAtk, 13, 22, 7);
    PrintStringWithPalette(gOtherText_Attack, 13, 11, 9);
    PrintStringWithPalette(gOtherText_SpDef, 13, 22, 9);
    PrintStringWithPalette(gOtherText_Defense, 13, 11, 11);
    PrintStringWithPalette(gOtherText_Speed, 13, 22, 11);
}

static void SummaryScreen_PrintPokemonSkills(struct Pokemon *mon)
{
    u8 i;
    u16 heldItem;

    for (i = 0; i < 5; i++)
        SetSpriteInvisibility(i, 1);

    heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
    PrintHeldItemName(heldItem, 11, 4);
    PrintNumRibbons(mon);

    PrintNumberWithPalette(GetMonData(mon, MON_DATA_EXP), 0xFF, 7, 1, 22, 14);
    DrawExperienceProgressBar(mon, 23, 16);

    PrintNumberWithPalette(GetMonData(mon, MON_DATA_HP), 0xFF, 3, 1, 15, 7);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_MAX_HP), 0xFF, 3, 1, 19, 7);
    Menu_PrintText(gOtherText_Slash, 18, 7);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_SPATK), 0xFF, 3, 1, 26, 7);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_ATK), 0xFF, 3, 1, 15, 9);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_SPDEF), 0xFF, 3, 1, 26, 9);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_DEF), 0xFF, 3, 1, 15, 11);
    PrintNumberWithPalette(GetMonData(mon, MON_DATA_SPEED), 0xFF, 3, 1, 26, 11);
}

static void HandleSummaryScreenPrintPokemonFinish(struct Pokemon *mon)
{
    SummaryScreen_PrintPokemonSkillsLabels();
    SummaryScreen_PrintPokemonSkills(mon);
}

static void HandleMenuEraseWindowRectCallback(void)
{
    Menu_EraseWindowRect(11, 4, 18, 5);
    Menu_EraseWindowRect(15, 7, 21, 12);
    Menu_EraseWindowRect(26, 7, 28, 12);
    Menu_EraseWindowRect(22, 14, 28, 15);
    Menu_EraseWindowRect(23, 16, 28, 17);
}

static void PrintStringWithPaletteInitialize(u8 a)
{
    if (pssData.moveToLearn != 0 || a != 4)
    {
        if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        {
            PrintStringWithPalette(gOtherText_Power2, 13, 3, 15);
            PrintStringWithPalette(gOtherText_Accuracy2, 13, 2, 17);
        }
        else
        {
            PrintStringWithPalette(gOtherText_Appeal2, 13, 2, 15);
            PrintStringWithPalette(gOtherText_Jam2, 13, 2, 17);
        }
    }
}

static void HandleCalculatePPWithBonus(struct Pokemon *mon)
{
    u8 i;
    u16 move;
    u16 curPP;

    for (i = 0; i < 4; i++)
    {
        move = GetMonMove(mon, i);
        curPP = GetMonMovePP(mon, i);

        if (move == 0)
        {
            PrintStringWithPalette(gOtherText_OneDash, 13, 15, (2 * i) + 4);
            Menu_PrintText(gOtherText_TwoDashes, 24, (2 * i) + 4);
            SetSpriteInvisibility(i, 1);
        }
        else
        {
            PrintStringWithPalette(gMoveNames[move], 13, 15, (2 * i) + 4);
            SummaryScreen_PlaceTextTile_White(1, 23, (2 * i) + 4);
            PrintNumberWithPalette(curPP, 0xFF, 2, 1, 24, (2 * i) + 4);
            Menu_PrintText(gOtherText_Slash, 26, (2 * i) + 4);
            PrintNumberWithPalette(
                CalculatePPWithBonus(move, GetMonData(mon, MON_DATA_PP_BONUSES), i),
                0xFF,
                2,
                1,
                27,
                (2 * i) + 4);

            if (pssData.page == PSS_PAGE_BATTLE_MOVES)
                SummaryScreen_DrawTypeIcon(gBattleMoves[move].type, 87, ((2 * i) + 4) * 8, i);
            else
                SummaryScreen_DrawTypeIcon(gContestMoves[move].contestCategory + 18, 87, ((2 * i) + 4) * 8, i);
        }
    }
}

static void HandleSummaryScreenDrawType(struct Pokemon *mon)
{
    u16 move;
    u8 pp;

    if (pssData.moveToLearn == 0)
    {
        PrintStringWithPalette(gOtherText_Exit, 13, 15, 12);
        return;
    }

    move = pssData.moveToLearn;

    if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        PrintStringWithPalette(gMoveNames[move], 10, 15, 12);
    else
        PrintStringWithPalette(gMoveNames[move], 9, 15, 12);

    SummaryScreen_PlaceTextTile_White(1, 23, 12);

    pp = gBattleMoves[move].pp;
    PrintNumberWithPalette(pp, 0xFF, 2, 1, 24, 12);
    Menu_PrintText(gOtherText_Slash, 26, 12);
    PrintNumberWithPalette(pp, 0xFF, 2, 1, 27, 12);

    if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        SummaryScreen_DrawTypeIcon(gBattleMoves[move].type, 87, 96, 4);
    else
        SummaryScreen_DrawTypeIcon(gContestMoves[move].contestCategory + 18, 87, 96, 4);
}

static void PutPageWindowTilemaps(void)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        Menu_EraseWindowRect(15, (i * 2) + 4, 28, (i * 2) + 5);
}

static void ClearPageWindowTilemaps(struct Pokemon *mon, u8 *selectedMoveIndex)
{
    u16 move;

    if (*selectedMoveIndex != MAX_MON_MOVES)
        move = GetMonMove(mon, *selectedMoveIndex);
    else if (pssData.moveToLearn != 0)
        move = pssData.moveToLearn;
    else
        move = 0xFFFF;

    Menu_EraseWindowRect(11, 15, 28, 18);

    if (pssData.page == PSS_PAGE_BATTLE_MOVES)
    {
        HandleMenuPrintTextFinish(move);
        PrintNumberWithPaletteInitialize(move);
        HandleStateBattleMoves(0xFFFF);
    }
    else
    {
        HandleMenuPrintTextInitialize(move);
        HandleStateBattleMoves(move);
    }
}

static void HandleMenuPrintTextFinish(u16 move)
{
    if (move != 0xFFFF)
        Menu_PrintText(gMoveDescriptions[move - 1], 11, 15);
}

static void HandleMenuPrintTextInitialize(u16 move)
{
    if (move != 0xFFFF)
        Menu_PrintText(gContestEffectStrings[gContestMoves[move].effect], 11, 15);
}

static void PrintNumberWithPaletteInitialize(u16 move)
{
    if (move != 0xFFFF)
    {
        if (gBattleMoves[move].power <= 1)
            Menu_PrintText(gOtherText_ThreeDashes2, 7, 15);
        else
            PrintNumberWithPalette(gBattleMoves[move].power, 0xFF, 3, 1, 7, 15);

        if (gBattleMoves[move].accuracy == 0)
            Menu_PrintText(gOtherText_ThreeDashes2, 7, 17);
        else
            PrintNumberWithPalette(gBattleMoves[move].accuracy, 0xFF, 3, 1, 7, 17);
    }
}

void HandleStateBattleMoves(u16 move)
{
    u8 i;
    u8 effectValue;
    u16 *tilemap = (u16 *)(VRAM + 0x6800);
    u16 tile;

    // The function didn't change much between Ruby and Emerald, but unlike
    // Emerald, shifts are oddly an absolute requirement to match.
    if (move != 0xFFFF)
    {
        effectValue = gContestEffects[gContestMoves[move].effect].appeal;
        if (effectValue != 0xFF)
            effectValue /= 10;

        for (i = 0; i < 8; i++)
        {
            if (effectValue != 0xFF && i < effectValue)
                tile = 0x103A;
            else
                tile = 0x1039;

            // The offset number has to go first, or else, r1 gets swapped with r0.
            tilemap[0x1E6 + ((i >> 2) << 5) + (i & 3)] = tile;
        }
    }

    if (move != 0xFFFF)
    {
        effectValue = gContestEffects[gContestMoves[move].effect].jam;
        if (effectValue != 0xFF)
            effectValue /= 10;

        for (i = 0; i < 8; i++)
        {
            if (effectValue != 0xFF && i < effectValue)
                tile = 0x103C;
            else
                tile = 0x103D;

            // match order above
            tilemap[0x226 + ((i >> 2) << 5) + (i & 3)] = tile;
        }
    }
}

bool8 PokemonSummaryScreen_CheckOT(struct Pokemon *mon)
{
    u8 i;
    u32 trainerId;

    if (pssData.monList.partyMons == gEnemyParty)
    {
        u8 enemyId = GetMultiplayerId() ^ 1;
        trainerId = gLinkPlayers[enemyId].trainerId & 0xFFFF;
        StringCopy(gStringVar1, gLinkPlayers[enemyId].name);
    }
    else
    {
        trainerId = GetPlayerTrainerId() & 0xFFFF;
        StringCopy(gStringVar1, gSaveBlock2.playerName);
    }

    if (trainerId != (GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF))
        return FALSE;

    GetMonData(mon, MON_DATA_OT_NAME, gStringVar2);

    for (i = 0; i < 20; i++)
    {
        if (gStringVar1[i] == EOS && gStringVar2[i] == EOS)
            return TRUE;
        if (gStringVar1[i] != gStringVar2[i])
            return FALSE;
    }

    return FALSE;
}

static void PokemonSummaryScreen_PrintEggTrainerMemo(struct Pokemon *mon, u8 left, u8 top)
{
    u8 locationMet;
    u8 gameMet = GetMonData(mon, MON_DATA_MET_GAME);

    if (!(gameMet == VERSION_RUBY || gameMet == VERSION_SAPPHIRE || gameMet == VERSION_EMERALD))
    {
        Menu_PrintText(gOtherText_EggObtainedInTrade, left, top);
        return;
    }

    locationMet = GetMonData(mon, MON_DATA_MET_LOCATION);

    if (locationMet == METLOC_FATEFUL_ENCOUNTER)
    {
        // Eggs received from Pokemon Box.
        Menu_PrintText(gOtherText_EggNicePlace, left, top);
        return;
    }

    if (!PokemonSummaryScreen_CheckOT(mon))
    {
        Menu_PrintText(gOtherText_EggObtainedInTrade, left, top);
        return;
    }

    asm(""); // needed to match for some reason

    if (locationMet == METLOC_SPECIAL_EGG)
    {
        Menu_PrintText(gOtherText_EggHotSprings, left, top);
        return;
    }

    Menu_PrintText(gOtherText_EggDayCare, left, top);
}

static void PrintMetLevel(struct Pokemon *mon, u8 position, u8 labelLength, u8 left, u8 top)
{
    u8 metLevel;

    position = position + labelLength - 1;
    SummaryScreen_PlaceTextTile_White(4, left + position, top);

    metLevel = GetMonData(mon, MON_DATA_MET_LEVEL);
    if (metLevel == 0)
        metLevel = EGG_HATCH_LEVEL;

    PrintNumberWithPalette(metLevel, 14, 3, 0, left + position + 1, top);
    if (metLevel < 10)
        Menu_PrintText(sMetLevelSuffix, left + position + 2, top);
    else if (metLevel < 100)
        Menu_PrintText(sMetLevelSuffix, left + position + 3, top);
    else
        Menu_PrintText(sMetLevelSuffix, left + position + 4, top);
}

static void PokemonSummaryScreen_PrintTrainerMemo(struct Pokemon *mon, u8 left, u8 top)
{
    u8 nature;
    u8 gameMet;
    u8 locationMet;
    u8 natureLength = 0;
    u8 labelLength = 0;

    nature = GetNature(mon);
    PrintStringWithPalette(gNatureNamePointers[nature], 14, left, top);

    while (gStringVar4[natureLength] != EOS)
        natureLength++;
    natureLength -= 6;
    if (nature != 5 && nature != 21)
    {
        Menu_PrintText(gNatureName_Suffix, left + natureLength, top);
        natureLength++;
    }

    Menu_PrintText(sNatureLabel, left + natureLength, top);
    while (sNatureLabel[labelLength] != EOS)
        labelLength++;

    if (PokemonSummaryScreen_CheckOT(mon) == TRUE)
    {
        locationMet = GetMonData(mon, MON_DATA_MET_LOCATION);

        if (GetMonData(mon, MON_DATA_MET_LEVEL) == 0)
        {
            natureLength = natureLength + labelLength - 1;
            SummaryScreen_PlaceTextTile_White(4, left + natureLength, top);
            PrintNumberWithPalette(5, 14, 3, 0, left + natureLength + 1, top);
            CopyLocationName(gStringVar1, locationMet);
            Menu_PrintText(sMetLevelSuffix, left + natureLength + 2, top);
            Menu_PrintText(gOtherText_Egg2, left, top + 2);
            return;
        }

        if (locationMet >= MAPSEC_NONE)
        {
            Menu_PrintText(gOtherText_ObtainedInTrade, left, top + 2);
            return;
        }

        PrintMetLevel(mon, natureLength, labelLength, left, top);
        CopyLocationName(gStringVar1, locationMet);
        Menu_PrintText(gOtherText_Met, left, top + 2);
        return;
    }

    gameMet = GetMonData(mon, MON_DATA_MET_GAME);
    if (!(gameMet == VERSION_RUBY || gameMet == VERSION_SAPPHIRE || gameMet == VERSION_EMERALD))
    {
        Menu_PrintText(gOtherText_ObtainedInTrade, left, top + 2);
        return;
    }

    locationMet = GetMonData(mon, MON_DATA_MET_LOCATION);
    if (locationMet == METLOC_FATEFUL_ENCOUNTER)
    {
        PrintMetLevel(mon, natureLength, labelLength, left, top);
        Menu_PrintText(gOtherText_FatefulEncounter, left, top + 2);
        return;
    }

    if (locationMet == METLOC_IN_GAME_TRADE)
    {
        Menu_PrintText(gOtherText_ObtainedInTrade, left, top + 2);
        return;
    }

    if (locationMet >= MAPSEC_NONE)
    {
        Menu_PrintText(gOtherText_ObtainedInTrade, left, top + 2);
        return;
    }

    PrintMetLevel(mon, natureLength, labelLength, left, top);
    CopyLocationName(gStringVar1, locationMet);
    Menu_PrintText(gOtherText_Met2, left, top + 2);
}

NAKED
static void HandleAsmWait(struct Pokemon *mon)
{
    asm(".syntax unified\n\
    push {r4, r5, lr}\n\
    adds r5, r0, #0\n\
    movs r1, #11\n\
    bl GetMonData\n\
    lsls r0, r0, #16\n\
    lsrs r0, r0, #16\n\
    lsls r4, r0, #1\n\
    adds r4, r4, r0\n\
    lsls r4, r4, #1\n\
    ldr r0, .Lpokemonsummaryscreen_003\n\
    adds r4, r4, r0\n\
    adds r0, r4, #0\n\
    movs r1, #13\n\
    movs r2, #4\n\
    movs r3, #14\n\
    bl PrintStringWithPalette\n\
    adds r0, r4, #0\n\
    bl StringLength\n\
    adds r1, r0, #0\n\
    lsls r1, r1, #24\n\
    movs r0, #128\n\
    lsls r0, r0, #19\n\
    adds r1, r1, r0\n\
    lsrs r1, r1, #24\n\
    adds r0, r5, #0\n\
    movs r2, #14\n\
    bl PrintGenderSymbol\n\
    pop {r4, r5}\n\
    pop {r0}\n\
    bx r0\n\
    .align 2, 0\n\
.Lpokemonsummaryscreen_003: .4byte gSpeciesNames\n\
    .syntax divided\n");
}

void PrintGenderSymbol(struct Pokemon *mon, u8 left, u8 top)
{
    const u8 *genderSymbol;
    u8 color;
    u8 bottom;
    u16 species = GetMonData(mon, MON_DATA_SPECIES2);

    if (species != SPECIES_NIDORAN_M && species != SPECIES_NIDORAN_F)
    {
        u8 gender = GetMonGender(mon);
        switch (gender)
        {
        default:
            bottom = top + 1;
            Menu_EraseWindowRect(left, top, left, bottom);
            return;
        case MON_MALE:
            genderSymbol = gOtherText_MaleSymbol2;
            color = 11;
            break;
        case MON_FEMALE:
            genderSymbol = gOtherText_FemaleSymbol2;
            color = 12;
            break;
        }

        PrintStringWithPalette(genderSymbol, color, left, top);
    }
}

u8 GetNumRibbons(struct Pokemon *mon)
{
    u8 numRibbons = 0;
    numRibbons += GetMonData(mon, MON_DATA_COOL_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_BEAUTY_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_CUTE_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_SMART_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_TOUGH_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_CHAMPION_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_WINNING_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_VICTORY_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_ARTIST_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_EFFORT_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_MARINE_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_LAND_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_SKY_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_COUNTRY_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_NATIONAL_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_EARTH_RIBBON);
    numRibbons += GetMonData(mon, MON_DATA_WORLD_RIBBON);

    return numRibbons;
}

static void PrintNumRibbons(struct Pokemon *mon)
{
    u8 numRibbons = GetNumRibbons(mon);

    Menu_EraseWindowRect(21, 4, 28, 6);

    if (numRibbons == 0)
    {
        Menu_PrintText(gOtherText_None, 21, 4);
    }
    else
    {
        StringCopy(gStringVar1, gOtherText_Ribbons00);
        if (numRibbons >= 10)
            gStringVar1[5] += numRibbons / 10;
        else
            gStringVar1[5] = CHAR_SPACE;

        gStringVar1[6] += numRibbons % 10;
        Menu_PrintText(gStringVar1, 21, 4);
    }
}

static void PrintHeldItemName(u16 itemId, u8 left, u8 top)
{
    if (itemId == 0)
    {
        Menu_PrintText(gOtherText_None, left, top);
        return;
    }
    else
        CopyItemName(itemId, gStringVar1);

    Menu_PrintText(gStringVar1, left, top);
}

static void DrawExperienceProgressBar(struct Pokemon *mon, u8 left, u8 top)
{
    u32 curExperience;
    u8 level;
    u16 species;
    u8 i;
    u16 *vramAddr;
    u32 expToNextLevel = 0;
    s64 numExpProgressBarTicks = 0;

    curExperience = GetMonData(mon, MON_DATA_EXP);
    level = GetMonData(mon, MON_DATA_LEVEL);
    species = GetMonData(mon, MON_DATA_SPECIES);

    // The experience progress bar is shown as empty when the Pokemon is already level 100.
    if (level < 100)
    {
        u32 nextLevelExp;
        u32 expSinceLastLevel;
        u32 expBetweenLevels;
        u32 curLevelExperience;

        nextLevelExp = gExperienceTables[gBaseStats[species].growthRate][level + 1];
        expToNextLevel = nextLevelExp - curExperience;
        curLevelExperience = gExperienceTables[gBaseStats[species].growthRate][level];
        expBetweenLevels = (nextLevelExp - curLevelExperience);
        expSinceLastLevel = curExperience - curLevelExperience;

        // Calculate the number of 1-pixel "ticks" to illuminate in the experience progress bar.
        // There are 8 tiles that make up the bar, and each tile has 8 "ticks". Hence, the numerator
        // is multiplied by 64.
        numExpProgressBarTicks = (expSinceLastLevel * 64) / expBetweenLevels;
        if (numExpProgressBarTicks == 0 && expSinceLastLevel != 0)
        {
            // Ensure sure some exp. gain is visible in the progress bar.
            numExpProgressBarTicks = 1;
        }
    }

    PrintNumberWithPalette(expToNextLevel, 0xFF, 6, 1, left, top);

    // Draw each of the 8 tiles that make up the experience progress bar.
    vramAddr = (u16 *)(VRAM + 0x4CAA);
    for (i = 0; i < 8; i++)
    {
        u16 tile;

        if (numExpProgressBarTicks >= 8)
            tile = 0x2062 + 8; // full exp. bar block
        else
            tile = 0x2062 + (numExpProgressBarTicks % 8);

        vramAddr[i] = tile;

        numExpProgressBarTicks -= 8;
        if (numExpProgressBarTicks < 0)
        {
            numExpProgressBarTicks = 0;
        }
    }
}

// Prints the text displayed in the top-left or top-right of the screen.
// Each of the 4 summary screens displays different text.
static void PrintSummaryWindowHeaderText(void)
{
    Menu_EraseWindowRect(0, 0, 29, 1);

    if (pssData.headerTextId != 0)
        PrintStringWithPalette(sPageHeaderTexts[pssData.headerTextId], 13, 1, 0);

    if (pssData.headerActionTextId != 0)
    {
        SummaryScreen_PlaceTextTile_White(5, 24, 0);
        SummaryScreen_PlaceTextTile_White(6, 25, 0);
        Menu_PrintText(sPageHeaderTexts[pssData.headerActionTextId], 26, 0);
    }
}

// If the given pokemon previously had the pokerus virus, a small
// dot will be drawn in between the pokeball and the mon's level.
static void DrawPokerusSurvivorDot(struct Pokemon *mon)
{
    u16 *vram1 = (u16 *)(VRAM + 0xE3C6);
    u16 *vram2 = (u16 *)(VRAM + 0xEBC6);

    if (!CheckPartyPokerus(mon, 0) && CheckPartyHasHadPokerus(mon, 0))
    {
        *vram1 = 0x2C;
        *vram2 = 0x2C;
    }
    else
    {
        *vram1 = 0x081A;
        *vram2 = 0x081A;
    }
}

// Draws the 4 small navigation circles at the top of the pokemon summary screen.
void DrawSummaryScreenNavigationDots(void)
{
    u16 arr[8];
    u8 i;

    // Shifting 1 bit instead of multiplying by 2 is required to match.
    for (i = 0; i < 4; i++)
    {
        if (i < pssData.firstPage)
        {
            arr[i << 1] = 0x4040;
            arr[(i << 1) + 1] = 0x4040;
        }
        else if (i > pssData.lastPage)
        {
            arr[i << 1] = 0x404A;
            arr[(i << 1) + 1] = 0x404A;
        }
        else
        {
            if (i < pssData.page)
            {
                arr[i << 1] = 0x4046;
                arr[(i << 1) + 1] = 0x4046 + 1;
            }

            if (i == pssData.page)
            {
                if (i != pssData.lastPage)
                {
                    arr[i << 1] = 0x4041;
                    arr[(i << 1) + 1] = 0x4041 + 1;
                }
                else
                {
                    arr[i << 1] = 0x404B;
                    arr[(i << 1) + 1] = 0x404B + 1;
                }
            }

            if (i > pssData.page)
            {
                if (i != pssData.lastPage)
                {
                    arr[i << 1] = 0x4043;
                    arr[(i << 1) + 1] = 0x4043 + 1;
                }
                else
                {
                    arr[i << 1] = 0x4048;
                    arr[(i << 1) + 1] = 0x4048 + 1;
                }
            }
        }
    }

    DmaCopy16Defvars(3, arr, (void *)(VRAM + 0xE016), 16);

    for (i = 0; i < 8; i++)
    {
        arr[i] += 0x10;
    }

    DmaCopy16Defvars(3, arr, (void *)(VRAM + 0xE056), 16);
}

// Like DmaCopyLarge16 but the size check is up top
#define DmaCopyLargeCheckFirst16(_src,_dest,_size) { \
    u32 srcAddress, dstAddress, remainingSize;       \
    srcAddress = (u32)(_src);                        \
    dstAddress = (u32)(_dest);                       \
    remainingSize = (u32)(_size);                    \
    while (TRUE)                                     \
    {                                                \
        if (remainingSize <= 0x1000)                 \
        {                                            \
            DmaCopy16(3, srcAddress, dstAddress, remainingSize); \
            break;                                   \
        }                                            \
        else                                         \
        {                                            \
            DmaCopy16(3, srcAddress, dstAddress, 0x1000); \
            srcAddress += 0x1000;                    \
            dstAddress += 0x1000;                    \
            remainingSize -= 0x1000;                 \
        }                                            \
    }                                                \
}

void IsMonAnimationFinished(void);

void Task_PrintBattleMoves(u8 taskId)
{
    s16 * data = gTasks[taskId].data;
    u8 i;

    data[1] += data[0];
    if (data[1] != 0)
    {
        DmaCopyLargeCheckFirst16(&gExperienceBarTiles[10 - data[1]], (void *)(VRAM + 0xE440), data[1] * 2);
        DmaCopyLargeCheckFirst16(&gExperienceBarTiles[20 - data[1]], (void *)(VRAM + 0xE480), data[1] * 2);
        DmaCopyLargeCheckFirst16(&gExperienceBarTiles[10 - data[1]], (void *)(VRAM + 0xEC40), data[1] * 2);
        DmaCopyLargeCheckFirst16(&gExperienceBarTiles[20 - data[1]], (void *)(VRAM + 0xEC80), data[1] * 2);
    }
    for (i = data[1]; i < 10; i++)
    {
        DmaCopy16Defvars(3, &data[2], (void *)(VRAM + 0xE440 + 2 * i), 2);
        DmaCopy16Defvars(3, &data[2], (void *)(VRAM + 0xE480 + 2 * i), 2);
        DmaCopy16Defvars(3, &data[2], (void *)(VRAM + 0xEC40 + 2 * i), 2);
        DmaCopy16Defvars(3, &data[2], (void *)(VRAM + 0xEC80 + 2 * i), 2);
    }
    if (data[0] == 0 || data[1] <= 0 || data[1] >= 10)
    {
        if (data[1] >= 10)
            PrintStringWithPalette(gOtherText_Status, 13, 1, 17);
        IsMonAnimationFinished();
        DestroyTask(taskId);
    }
}

static void Task_PrintContestMoves(s8 a)
{
    u8 newTaskId;

    Menu_EraseWindowRect(1, 17, 5, 18);
    DestroySpriteInArray(29);

    newTaskId = CreateTask(Task_PrintBattleMoves, 0);
    gTasks[newTaskId].data[0] = a;

    if (a < 0)
        gTasks[newTaskId].data[1] = 10;
    else
        gTasks[newTaskId].data[1] = 0;

    gTasks[newTaskId].data[2] = 1;
}

// {
//     u8 i;
//     s16 var1;

//     gTasks[taskId].data[1] += gTasks[taskId].data[0];

//     var1 = 0;
//     if (gTasks[taskId].data[1] >= 0)
//     {
//         var1 = 10;
//         if (gTasks[taskId].data[1] < 10)
//         {
//             var1 = gTasks[taskId].data[1];
//         }
//     }

//     if (var1 > 0)
//     {
//         u8 *vramAddr = (u8 *)(VRAM + 0x5B40);
//         for (i = 0; i < 7; i++)
//         {
//             CpuSet(&gStatusScreenBattleMovesTilemap[(i + 13) * 64], vramAddr, var1 & 0x1FFFFF);
//             vramAddr += 64;
//         }
//     }

//     if (var1 <= 9)
//     {
//         u8 *vramAddr = (u8 *)(VRAM + 0x5B40);
//         for (i = 0; i < 64; i++)
//         {
//             u16 val = gTasks[taskId].data[2];
//             CpuSet(&val, vramAddr, ((10 - var1) & 0x1FFFFF) | 0x800000);
//         }
//     }
//     else
//     {
//         Menu_EraseWindowRect(0, 19, 9, 19);
//     }

//     if (gTasks[taskId].data[0] == 0 || gTasks[taskId].data[1] < 0)
//     {
//         if (pssData.page == PSS_PAGE_BATTLE_MOVES)
//         {
//             Menu_EraseWindowRect(0, 14, 9, 18);

//             if (GetMonStatusAndPokerus(pssData.loadedMon))
//             {
//                 PrintStringWithPalette(gOtherText_Status, 13, 1, 18);
//             }

//             DestroyTask(taskId);
//         }
//     }

//     if (gTasks[taskId].data[1] > 9)
//     {
//         if (pssData.page == PSS_PAGE_BATTLE_MOVES)
//         {
//         }

//         DestroyTask(taskId);
//     }
// }
static void PrintMoveDetails(u8 taskId)
{
    u8 i, j;
    s16 *data = gTasks[taskId].data;

    data[1] += data[0];

    if (data[1] != 0)
    {
        for (i = 0; i < 7; i++)
        {
            DmaCopyLargeCheckFirst16(gSummaryBattleMoveAnimationTilemap[i],
                (void *)(VRAM + 0x5B42 + 0x40 * i + ((9 - data[1]) << 1)),
                data[1] << 1);
        }
    }

    for (i = 0; i < 9 - data[1]; i++)
    {
        for (j = 0; j < 7; j++)
            DmaCopyLargeCheckFirst16(&data[2],
                (void *)(VRAM + 0x5B42 + 0x40 * j + (i << 1)),
                2);
    }

    if (data[0] == 0 || data[1] <= 0)
    {
        if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        {
            HandleAsmWait(&pssData.loadedMon);

            if (GetMonStatusAndPokerus(&pssData.loadedMon))
                PrintStringWithPalette(gOtherText_Status, 13, 1, 17);
        }

        DestroyTask(taskId);
    }

    if (data[1] > 8)
    {
        if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        {
            Menu_EraseWindowRect(0, 14, 6, 18);
            PrintStringWithPaletteInitialize(data[3]);
        }

        DestroyTask(taskId);
    }
}

// Related to re-drawing the summary area underneath the pokemon's picture
// in all of the summary screen tabs.
static void PrintNewMoveDetailsOrCancelText(s8 a, u8 b)
{
    u8 taskId;

    if (pssData.page == PSS_PAGE_BATTLE_MOVES)
        Menu_EraseWindowRect(0, 14, 9, 18);

    taskId = FindTaskIdByFunc(PrintMoveDetails);
    if (taskId == 0xFF)
        taskId = CreateTask(PrintMoveDetails, 0);

    gTasks[taskId].data[0] = a;

    if (a < 0)
        gTasks[taskId].data[1] = 9;
    else
        gTasks[taskId].data[1] = 0;

    gTasks[taskId].data[2] = 0;
    gTasks[taskId].data[3] = b;
}

static void HandleDmaCopyLargeCheck(u8 taskId)
{
    u8 i, j;
    s16 *data = gTasks[taskId].data;

    data[1] += data[0];

    if (data[1] != 0)
    {
        for (i = 0; i < 7; i++)
        {
            DmaCopyLargeCheckFirst16(gSummaryContestMoveAnimationTilemap[i],
                (void *)(VRAM + 0x6B42 + 0x40 * i + ((9 - data[1]) << 1)),
                data[1] << 1);
        }
    }

    for (i = 0; i < 9 - data[1]; i++)
    {
        for (j = 0; j < 7; j++)
            DmaCopyLargeCheckFirst16(&data[2],
                (void *)(VRAM + 0x6B42 + 0x40 * j + (i << 1)),
                2);
    }

    if (data[0] == 0 || data[1] <= 0)
    {
        if (pssData.page == PSS_PAGE_CONTEST_MOVES)
        {
            HandleAsmWait(&pssData.loadedMon);

            if (GetMonStatusAndPokerus(&pssData.loadedMon))
                PrintStringWithPalette(gOtherText_Status, 13, 1, 17);
        }

        DestroyTask(taskId);
    }

    if (data[1] >= 9)
    {
        if (pssData.page == PSS_PAGE_CONTEST_MOVES)
        {
            Menu_EraseWindowRect(0, 14, 6, 18);
            PrintStringWithPaletteInitialize(data[3]);
        }

        ClearPageWindowTilemaps(&pssData.loadedMon, (u8 *)&data[3]);
        DestroyTask(taskId);
    }
}

static void PositionAppealJamSlidingWindow(s8 a, u8 b)
{
    u8 taskId;

    if (pssData.page == PSS_PAGE_CONTEST_MOVES)
        Menu_EraseWindowRect(0, 14, 9, 18);

    taskId = FindTaskIdByFunc(HandleDmaCopyLargeCheck);
    if (taskId == 0xFF)
        taskId = CreateTask(HandleDmaCopyLargeCheck, 0);

    gTasks[taskId].data[0] = a;

    if (a < 0)
        gTasks[taskId].data[1] = 9;
    else
        gTasks[taskId].data[1] = 0;

    gTasks[taskId].data[2] = 0;
    gTasks[taskId].data[3] = b;
}

static void HandleAsm(u8 a)
{
    u8 i;
    u16 *vramAddr = (u16 *)(VRAM + 0x6AD4);

    if (a == 0)
    {
        for (i = 0; i < 20; i++)
        {
            vramAddr[i] = gUiExtraTilemap06[i] + 0x1000;
            vramAddr[i + 0x20] = gUiExtraTilemap06[i] + 0x1000;
            vramAddr[i + 0x40] = gUiExtraTilemap06[i + 20] + 0x1000;
        }
    }
    else
    {
        i = 0;
        for (i = 0; i < 20; i++)
        {
            vramAddr[i] = gUiExtraTilemap06[i + 20] + 0x1000;
            vramAddr[i + 0x20] = gUiExtraTilemap06[i + 40] + 0x1000;
            vramAddr[i + 0x40] = gUiExtraTilemap06[i + 40] + 0x1000;
        }
    }

    vramAddr = (u16 *)(VRAM + 0x5AD4);

    if (a == 0)
    {
        for (i = 0; i < 20; i++)
        {
            vramAddr[i] = gUiExtraTilemap06[i] + 0x3000;
            vramAddr[i + 0x20] = gUiExtraTilemap06[i] + 0x3000;
            vramAddr[i + 0x40] = gUiExtraTilemap06[i + 20] + 0x3000;
        }
    }
    else
    {
        for (i = 0; i < 20; i++)
        {
            vramAddr[i] = gUiExtraTilemap06[i + 20] + 0x3000;
            vramAddr[i + 0x20] = gUiExtraTilemap06[i + 40] + 0x3000;
            vramAddr[i + 0x40] = gUiExtraTilemap06[i + 40] + 0x3000;
        }
    }
}

u8 SummaryScreen_CreatePokemonSprite(struct Pokemon *mon)
{
    u16 species;
    u8 spriteId;

    species = GetMonData(mon, MON_DATA_SPECIES2);
    spriteId = CreateSprite(&gCreatingSpriteTemplate, 40, 64, 5);

    FreeSpriteOamMatrix(&gSprites[spriteId]);

    gSprites[spriteId].data[0] = species;
    gSprites[spriteId].callback = SummaryScreen_SpritePlayCry;

    if (!IsPokeSpriteNotFlipped(species))
        gSprites[spriteId].hFlip = TRUE;
    else
        gSprites[spriteId].hFlip = FALSE;

    return spriteId;
}

static void SummaryScreen_SpritePlayCry(struct Sprite *sprite)
{
    if (!gPaletteFade.active)
    {
        sprite->callback = SpriteCallbackDummy;

        if (!GetMonData(&pssData.loadedMon, MON_DATA_IS_EGG))
            PlayCry_Normal(sprite->data[0], 0);
    }
}

static void HandleStateLoadedMon(void)
{
    u8 i;

    for (i = 0; i < 30; i++)
        ewram1A000[i] = 0xFF;
}

static void DestroySpriteInArray(u8 a)
{
    if (ewram1A000[a] != 0xFF)
    {
        DestroySprite(&gSprites[ewram1A000[a]]);
        ewram1A000[a] = 0xFF;
    }
}

static void SetSpriteInvisibility(u8 a, u8 invisible)
{
    gSprites[ewram1A000[a]].invisible = invisible;
}

static void CreateMoveTypeIcons(void)
{
    u8 i;

    for (i = 0; i < 5; i++)
    {
        if (ewram1A000[i] == 0xFF)
            ewram1A000[i] = CreateSprite(&sSpriteTemplate_MoveTypes, 0, 0, 2);

        SetSpriteInvisibility(i, 1);
    }
}

static void SummaryScreen_DrawTypeIcon(u8 animNum, u8 x, u8 y, u8 d)
{
    StartSpriteAnim(&gSprites[ewram1A000[d]], animNum);

    gSprites[ewram1A000[d]].oam.paletteNum = sMoveTypeToOamPaletteNum[animNum];
    gSprites[ewram1A000[d]].x = x + 16;
    gSprites[ewram1A000[d]].y = y + 8;

    SetSpriteInvisibility(d, 0);
}

static void SetNewMoveTypeIcon(u8 a)
{
    u8 i;
    s16 x;
    u8 subPriority = 0;

    if (pssData.page >= PSS_PAGE_BATTLE_MOVES)
    {
        if (a == 9)
            subPriority = 1;

        for (i = 0; i < 10; i++)
        {
            x = (i * 16) + 0x58;
            ewram1A000[a + i] = CreateSprite(&sPokemonSummaryScreenSpriteTemplate001, x, 40, subPriority);

            if (i == 0)
                StartSpriteAnim(&gSprites[ewram1A000[a]], 4);
            else if (i == 9)
                StartSpriteAnim(&gSprites[ewram1A000[a + i]], 5);
            else
                StartSpriteAnim(&gSprites[ewram1A000[a + i]], 6);

            gSprites[ewram1A000[a + i]].callback = HandleStateEwram;
            gSprites[ewram1A000[a + i]].data[0] = a;
            gSprites[ewram1A000[a + i]].data[1] = 0;
        }
    }
}

static void HandleStateEwramInitialize(u8 a)
{
    u8 i;

    for (i = 0; i < 10; i++)
        DestroySpriteInArray(a + i);
}

static void SwapMovesTypeSprites(u8 a)
{
    u8 i;
    a *= 3;

    StartSpriteAnim(&gSprites[ewram1A000[9]], a + 4);

    for (i = 0; i < 8; i++)
        StartSpriteAnim(&gSprites[ewram1A000[10 + i]], a + 6);

    StartSpriteAnim(&gSprites[ewram1A000[18]], a + 5);
}

static void HandleStateEwram(struct Sprite *sprite)
{
    if (sprite->animNum == 4 || sprite->animNum == 5 || sprite->animNum == 6)
    {
        sprite->data[1] = (sprite->data[1] + 1) & 0x1F;

        if (sprite->data[1] > 24)
            sprite->invisible = TRUE;
        else
            sprite->invisible = FALSE;
    }
    else
    {
        sprite->data[1] = 0;
        sprite->invisible = FALSE;
    }

    if (sprite->data[0] == 9)
        sprite->y2 = pssData.selectedMoveIndex * 16;
    else
        sprite->y2 = pssData.switchMoveIndex * 16;
}

#define shared1A009 ((u8 *)(gSharedMem + 0x1A009))

static void CreateMonSprite(u8 a)
{
    u8 r3;

    a *= 10;
    for (r3 = a; r3 < a + 10; r3++)
    {
        gSprites[shared1A009[r3]].data[1] = 0;
        gSprites[shared1A009[r3]].invisible = FALSE;
    }
}

u8 GetPrimaryStatus(u32 status)
{
    if (status & (STATUS1_POISON | STATUS1_TOXIC_POISON))
        return STATUS_PRIMARY_POISON;
    if (status & STATUS1_PARALYSIS)
        return STATUS_PRIMARY_PARALYSIS;
    if (status & STATUS1_SLEEP)
        return STATUS_PRIMARY_SLEEP;
    if (status & STATUS1_FREEZE)
        return STATUS_PRIMARY_FREEZE;
    if (status & STATUS1_BURN)
        return STATUS_PRIMARY_BURN;

    return STATUS_PRIMARY_NONE;
}

u8 GetMonStatusAndPokerus(struct Pokemon *mon)
{
    u8 statusAilment;

    if (GetMonData(mon, MON_DATA_HP) == 0)
        return STATUS_PRIMARY_FAINTED;

    statusAilment = GetPrimaryStatus(GetMonData(mon, MON_DATA_STATUS));
    if (statusAilment == STATUS_PRIMARY_NONE)
    {
        if (!CheckPartyPokerus(mon, 0))
            return STATUS_PRIMARY_NONE;
        else
            return STATUS_PRIMARY_POKERUS;
    }

    return statusAilment;
}

void IsMonAnimationFinished(void)
{
    struct Pokemon mon;
    u8 statusAndPkrs;
    u8 statusAndPkrs2;

    SummaryScreen_GetPokemon(&mon);
    statusAndPkrs = GetMonStatusAndPokerus(&mon);

    if (statusAndPkrs)
    {
        statusAndPkrs2 = statusAndPkrs - 1;
    }
    else
    {
        DestroySpriteInArray(29);
        return;
    }

    if (ewram1A000[29] == 0xFF)
        ewram1A000[29] = CreateSprite(&sSpriteTemplate_StatusCondition, 64, 144, 0);
    StartSpriteAnim(&gSprites[ewram1A000[29]], statusAndPkrs2);
}

static void CreateMonMarkingsSprite(struct Pokemon *mon)
{
    struct Sprite *sprite;

    sprite = InitMonMarkingsMenuPaletteInitialize(30003, 30003, sSummaryScreenMonMarkingsPalette);
    sSummaryMarkingsSprite = sprite;

    if (sprite != NULL)
    {
        u8 markings = GetMonData(mon, MON_DATA_MARKINGS);
        StartSpriteAnim(sprite, markings);

        sSummaryMarkingsSprite->x = 60;
        sSummaryMarkingsSprite->y = 26;
    }
}

static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *mon)
{
    DestroySprite(sSummaryMarkingsSprite);
    CreateMonMarkingsSprite(mon);
}

static void CreateCaughtBallSprite(struct Pokemon *mon)
{
    u8 ball = ball_number_to_ball_processing_index(GetMonData(mon, MON_DATA_POKEBALL));
    LoadBallGraphics(ball);

    pssData.ballSpriteId = CreateSprite(&gBallSpriteTemplates[ball], 16, 120, 0);
    gSprites[pssData.ballSpriteId].callback = SpriteCallbackDummy;
    gSprites[pssData.ballSpriteId].oam.priority = 3;
}
