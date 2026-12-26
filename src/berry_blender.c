#define STRING_UTIL_NEED_DECIMAL_HELPER

#include "global.h"
#include "item_menu_icons.h"
#include "berry.h"
#include "decompress.h"
#include "event_data.h"
#include "ewram.h"
#include "item.h"
#include "link.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "menu_cursor.h"
#include "overworld.h"
#include "palette.h"
#include "pokeblock.h"
#include "random.h"
#include "save.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "trig.h"
#include "constants/songs.h"
#include "constants/items.h"

#define BLENDER_SCORE_BEST      0
#define BLENDER_SCORE_GOOD      1
#define BLENDER_SCORE_MISS      2

#define BLENDER_MAX_PLAYERS 4
#define BLENDER_SCORES_NO   3

#define FLAVOUR_SPICY       0
#define FLAVOUR_DRY         1
#define FLAVOUR_SWEET       2
#define FLAVOUR_BITTER      3
#define FLAVOUR_SOUR        4

struct BlenderBerry
{
    u16 itemID;
    u8 name[7];
    u8 flavours[5];
    u8 smoothness;
};

struct BlenderTextWindow
{
    u8 data[0x24];
};

struct BerryBlenderData
{
    u8 field_0;
    u8 field_1;
    u8 padding[2];
    struct BlenderTextWindow field_4;
    u8 field_35;
    u8 unused29[0x42 - 0x29];
    u16 field_4E;
    u16 field_44;
    u8 scoreIconIDs[3];
    u16 arrowPos;
    s16 field_56;
    s16 field_58;
    u16 max_RPM;
    u8 SyncArrowSpriteID[BLENDER_MAX_PLAYERS];
    u8 SyncArrowSprite2ID[BLENDER_MAX_PLAYERS];
    u8 unused1[11];
    u8 field_6F;
    u16 field_70[BLENDER_MAX_PLAYERS];
    u16 field_78;
    u16 field_7A;
    u16 field_7C;
    u8 field_7E;
    u16 chosenItemID[BLENDER_MAX_PLAYERS];
    u8 playersNo;
    u16 unused2[2 * BLENDER_MAX_PLAYERS];
    u16 field_9A[BLENDER_MAX_PLAYERS];
    u16 field_A2[BLENDER_MAX_PLAYERS];
    u8 field_AA;
    u8 stringVar[50];
    u32 gameFrameTime;
    s32 framesToWait;
    u32 field_134;
    u8 unused3[4];
    u8 field_13C;
    u16 field_13E;
    u16 field_140;
    u16 field_142;
    s16 field_144;
    s16 field_146;
    u8 field_148[3];
    u8 field_14B;
    u16 scores[BLENDER_MAX_PLAYERS][3];
    u8 playerPlaces[BLENDER_MAX_PLAYERS];
    struct BgAffineDstData field_168;
    u16 field_178;
    struct BlenderBerry blendedBerries[BLENDER_MAX_PLAYERS];
    u32 field_1BC;
    u16 field_1C0;
    u16 field_1C2;
    u32 field_1C4;
};

struct BlenderDebug
{
    s8 cursorPos;
    s8 berries[4];
    struct Pokeblock pokeblock;
    u8 field_10;
    u8 spicy;
    u8 dry;
    u8 sweet;
    u8 bitter;
    u8 sour;
    u8 feel;
    s8 field_17;
    s8 field_18;
    s8 field_19;
    s16 BPM;
};

// other files functions
void m4aMPlayPitchControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch);
void m4aMPlayTempoControl(struct MusicPlayerInfo *mplayInfo, u16 tempo);
void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo);
void MainCallbackReturnLocation(void);
void MenuCursor_SetOutlinePosition(u8 a1, u8 a2);
u8 MenuCursor_CreateOutline(u8 a1, u16 a2, u8 a3, u16 a4, u8 a5);
s8 GetFirstFreePokeblockSlot(void);

extern struct MusicPlayerInfo gMPlayInfo_SE2;
extern struct MusicPlayerInfo gMPlayInfo_BGM;
extern u16 gSpecialVar_ItemId;
extern u8 gDebugModeEnabled;
extern u8 sLinkDisconnectRequested;

extern const u8 gBerryBlenderCenterGfx[];
extern const u8 gBerryBlenderOuterGfx[];
extern const u8 gBerryBlenderOuterTilemap[];
extern const struct WindowTemplate gBerryBlenderWindowTemplate;
extern const u8 *const gPokeblockNames[];
extern const struct Berry gBerries[];

extern const u8 gBerryBlenderArrowTiles[];
extern const u8 gBerryBlenderMarubatsuTiles[];
extern const u8 gBerryBlenderParticlesTiles[];
extern const u8 gBerryBlenderCountdownNumbersTiles[];
extern const u8 gBerryBlenderStartTiles[];
extern const u16 gBerryBlenderMiscPalette[];
extern const u16 gBerryBlenderArrowPalette[];

// ewram
static EWRAM_DATA u8 sBerryBlenderDebugState = 0;
static EWRAM_DATA u32 sBerryBlenderDebugRun = 0;
static EWRAM_DATA u32 sBerryBlenderDebugRunIndex = 0;
static EWRAM_DATA u8 sBerryBlenderDebugExpectedBit = 0;

// iwram common
u16 gBerryBlenderDebugRandomSeed;
u8 gInGameOpponentsNo;
u16 gBerryBlenderDebugRunLengths[10];
struct BerryBlenderData* gBerryBlenderData;

// iwram bss
static s16 sPokeblockFlavors[8];
static s16 sPokeblockPresentFlavors[6];
static s16 sDebugMaxRPMStage;
static s16 sDebugGameTimeStage;
static s32 sDebugPokeblockFactorFlavors[6];
static s32 sDebugPokeblockFactorFlavorsAfterRPM[5];
static u32 sDebugPokeblockFactorRPM;
static struct BlenderDebug sBlenderDebug;

// this file's functions
void Blender_SetBankBerryData(u8 bank, u16 itemID);

static void Blender_PrintMessage(const u8 *text, u16 glyphOffset, u8 left, u8 top);
static void Blender_PrintMessageInstant(const u8 *text, u16 glyphOffset, u8 left, u8 top);
static void Blender_DrawWindowAndPrintMessage(const u8 *text, u16 glyphOffset, u8 left, u8 top, u8 right, u8 bottom);
static u8 Blender_UpdateWindowText(void);

static void InitGlyphOffset(void);
static void InitField146(void);
static void CB2_LoadBerryBlender(void);
static void Blender_SetPlayerNamesLocal(u8 NoOfOpponents);
static void SetAffineSrc(void);
static void CB2_StartBlenderLink(void);
static void CB2_StartBlenderLocal(void);
static void HandleBgAffineSet(struct BgAffineDstData *dest);
static void SetPlayerIdMaps(void);
static void HandleGameFrameTime(void);
static bool8 UpdateBlenderLandScreenShake(void);
static void PrintPlayerNames(void);
static void ResetLinkCmds(void);
static void CreateParticleSprites(void);
void SpriteCB_ScoreSymbolBest(struct Sprite* sprite);
static void ShakeBgCoordForHit(s16* a0, u16 a1);
static void InitField140(u16 a0, u16 a1);
static void SetMaxRPM(u16 a0);
static void RestoreBgCoords(void);
static void UpdateBlenderCenter(void);
static void HandleStateRyBlender(void);
static bool8 Blender_PrintBlendingRanking(void);
bool8 Blender_PrintBlendingResults(void);
static void MainCallbackBlenderTextOutOf(void);
static void CB2_CheckPlayAgainLocal(void);
static void HandleStateLendingResults(u16 a0, u16 a1);
static void Blender_PrintMadePokeblockString(struct Pokeblock* pokeblock, u8* dst);
static void Task_PlayPokeblockFanfare(u8 taskID);
static void HandleRunTasks(void);
static void Task_HandleOpponent1(u8 taskID);
static void Task_HandleOpponent2(u8 taskID);
static void Task_HandleOpponent3(u8 taskID);
static void SetDummyAffineAnimTableInitialize(struct Sprite* sprite);
static void SpriteCB_ScoreSymbol(struct Sprite* sprite);
static void SpriteCB_CountdownNumber(struct Sprite* sprite);
static void SpriteCB_Start(struct Sprite* sprite);

const u16 sBlenderCenterPal[] = INCBIN_U16("graphics/berry_blender/center.gbapal");

const u32 sBlenderCenterMap[] = INCBIN_U32("graphics/berry_blender/center_map.bin");

const u16 sBlenderOuterPal[] = INCBIN_U16("graphics/berry_blender/outer.gbapal");

const u8 sBlenderOuterData[] =
    INCBIN_U8("graphics/berry_blender/outer_tiles.4bpp");

const u16 gBerryBlenderMiscPalette[] =
    INCBIN_U16("graphics/berry_blender/misc.gbapal");

const u16 gBerryBlenderArrowPalette[] =
    INCBIN_U16("graphics/berry_blender/arrow.gbapal");

const u8 gBerryBlenderOuterTileData[] =
    INCBIN_U8("graphics/berry_blender/outer_tiles_extra.4bpp");

const u8 gBerryBlenderMarubatsuTiles[] =
    INCBIN_U8("graphics/berry_blender/score_tiles.4bpp");

const u8 gBerryBlenderParticlesTiles[] =
    INCBIN_U8("graphics/berry_blender/particles_tiles.4bpp");

const u8 gBerryBlenderCountdownNumbersTiles[] =
    INCBIN_U8("graphics/berry_blender/countdown_tiles.4bpp");

const u8 gBerryBlenderStartTiles[] =
    INCBIN_U8("graphics/berry_blender/start_tiles.4bpp");

const u8 gBerryBlenderArrowTiles[] =
    INCBIN_U8("graphics/berry_blender/arrow_tiles.4bpp");

const u8 sBlenderTextYesNoTerminating[8] = _("はい　\nいいえ");

const u8 sBlenderYesNoCursor[2] = _("▶");

const u8 sBlenderYesNoBlank[16] = _(" $しゅうりょうまちです   ");

const u8 sBlenderTextLinkNotFound[32] = _("あいてがみつからないようです\nもういちどやりなおしてください\p");

const u8 sBlenderTextChooseBerry[77] = _("きのみブレンダーを　きどうします\pバッグから　きのみブレンダーに　いれる\nきのみを　えらんでください\p$カッコイ$カワイイ$ウツクシ$カシコイ$タクマシ");

const u8 sBlenderTextSeparator[2] = _("\p");

const u8 sBlenderTextPokeBlockMade[7] = _(" ができた！");
const u8 sBlenderDebugTeamMember1[10] = _("てつじ");
const u8 sBlenderDebugTeamMember2[10] = _("あきと");
const u8 sBlenderDebugTeamMember3[10] = _("シゲル");
const u8 sBlenderDebugTeamMember4[10] = _("ヨシノリ");

const u8 sBlenderResultsText[34] = _("2Pok$ 3Pok$ 4Pok$ 1P$ 2P$ 3P$ 4P");

const u8 sBlenderOpponentsNames[18] = _("おじさん$ おとこのこ$おんなのこ");

const u8 sBlenderRedColor[4] = _("{COLOR RED}");

const u8 sBlenderTextPressAToStart[14] = _("Aボタンで　スタートします");

const u8 sBlenderTextPleaseWait[14] = _("しょうしょうおまちください");

const u8 sBlenderTextLinkStandby[13] = _("つうしんたいきちゅうです");

const u8 sBlenderTextBlendAnotherBerryPrompt[23] = _("もういちど　きのみを　まぜますか？\n    ");

const u8 sBlenderTextOutOfBerries[38] = _("きのみブレンダーに　いれる　きのみが\nないので　これいじょう　できません\p");

const u8 sBlenderTextCaseIsFull[21] = _("ポロックケースが　いっぱいの　ようです\p");

const u8 sBlenderTextNoBerriesForBlend[27] = _("は　きのみブレンダーに\nいれる　きのみがないようです");

const u8 sBlenderTextOtherCaseIsFull[23] = _("は　ポロックケースが\nいっぱいの　ようです\p");

const u8 sBlenderTextResultsOfBlending[14] = _("まぜたけっか$いれた　たね");

const u8 sBlenderBerrySuffix[3] = _("のみ");

const u8 sBlenderTextRequiredTime[4] = _("じかん");

const u8 sBlenderTextMin[3] = _("ふん");

const u8 sBlenderTextSec[4] = _("びょう");

const u8 sBlenderTextMaxSpeed[8] = _("さいこうそくど");

const u8 sBlenderTextRPM[4] = _("rpm");

const u8 sBlenderComma[2] = _("、");

const u8 sBlenderNewLine0[4] = _("\n$ ");

const u8 sBlenderTextRanking[6] = _("ランキング");

const u8 sBlenderTextBlockLevelIs[4] = _("レベル");

const u8 sBlenderTextBlockFeelIs[9] = _("で　なめらかさは");

const u8 sBlenderTextPeriod[2] = _("だ");

const s8 sPlayerArrowQuadrants[4][2] =
{
    {-1, -1},
    { 1, -1},
    {-1,  1},
    { 1,  1},
};

const u8 sBlenderOpponentNamePositions[2][4][2] =
{
    0x02, 0x06, 0x17, 0x06, 0x02, 0x0C, 0x17, 0x0C, 0x01, 0x06, 0x16, 0x06, 0x01, 0x0C, 0x16, 0x0C,
};

const u8 sPlayerArrowPos[4][2] =
{
    { 72,  32},
    {168,  32},
    { 72, 128},
    {168, 128},
};

const u8 sPlayerIdMap[3][4] =
{
    {0xFF, 0x00, 0x01, 0xFF},
    {0xFF, 0x00, 0x01, 0x02},
    {0x00, 0x01, 0x02, 0x03},
};

const u16 sArrowStartPos[] = {0, 0xC000, 0x4000, 0x8000};

const u8 sArrowStartPosIds[] = {1, 1, 0};

const u8 sArrowHitRangeStart[] = {32, 224, 96, 160, 0};

const TaskFunc sLocalOpponentTasks[] =
{
    Task_HandleOpponent1, Task_HandleOpponent2, Task_HandleOpponent3
};

const struct OamData sBlenderArrowOam =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sAnim_BlenderArrowTopLeft[] =
{
    ANIMCMD_FRAME(16, 5, 1, 1),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowTopRight[] =
{
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomLeft[] =
{
    ANIMCMD_FRAME(16, 5, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomRight[] =
{
    ANIMCMD_FRAME(16, 5, 0, 0),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowTopLeftFlash[] =
{
    ANIMCMD_FRAME(48, 2, 1, 1),
    ANIMCMD_FRAME(32, 5, 1, 1),
    ANIMCMD_FRAME(48, 3, 1, 1),
    ANIMCMD_FRAME(16, 5, 1, 1),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowTopRightFlash[] =
{
    ANIMCMD_FRAME(48, 2, .vFlip = TRUE),
    ANIMCMD_FRAME(32, 5, .vFlip = TRUE),
    ANIMCMD_FRAME(48, 3, .vFlip = TRUE),
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomLeftFlash[] =
{
    ANIMCMD_FRAME(48, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(32, 5, .hFlip = TRUE),
    ANIMCMD_FRAME(48, 3, .hFlip = TRUE),
    ANIMCMD_FRAME(16, 5, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomRightFlash[] =
{
    ANIMCMD_FRAME(48, 2, 0, 0),
    ANIMCMD_FRAME(32, 5, 0, 0),
    ANIMCMD_FRAME(48, 3, 0, 0),
    ANIMCMD_FRAME(16, 5, 0, 0),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowTopLeftOff[] =
{
    ANIMCMD_FRAME(0, 5, 1, 1),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowTopRightOff[] =
{
    ANIMCMD_FRAME(0, 5, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomLeftOff[] =
{
    ANIMCMD_FRAME(0, 5, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderArrowBottomRightOff[] =
{
    ANIMCMD_FRAME(0, 5, 0, 0),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_BlenderArrow[] =
{
    sAnim_BlenderArrowTopLeft,
    sAnim_BlenderArrowTopRight,
    sAnim_BlenderArrowBottomLeft,
    sAnim_BlenderArrowBottomRight,
    sAnim_BlenderArrowTopLeftFlash,
    sAnim_BlenderArrowTopRightFlash,
    sAnim_BlenderArrowBottomLeftFlash,
    sAnim_BlenderArrowBottomRightFlash,
    sAnim_BlenderArrowTopLeftOff,
    sAnim_BlenderArrowTopRightOff,
    sAnim_BlenderArrowBottomLeftOff,
    sAnim_BlenderArrowBottomRightOff
};

const struct SpriteSheet sBlenderArrowSpriteSheet =
{
    gBerryBlenderArrowTiles, 0x800, 46545
};

const struct SpritePalette sBlenderMiscSpritePalette =
{
    gBerryBlenderMiscPalette, 46546
};

const struct SpritePalette sBlenderArrowSpritePalette =
{
    gBerryBlenderArrowPalette, 12312
};

const struct SpriteTemplate sBlenderArrowSpriteTemplate =
{
    .tileTag = 46545,
    .paletteTag = 12312,
    .oam = &sBlenderArrowOam,
    .anims = sAnims_BlenderArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SetDummyAffineAnimTableInitialize
};

const struct OamData sBlenderScoreSymbolsOam =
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

const union AnimCmd sAnim_BlenderScoreSymbolsGood[] =
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderScoreSymbolsMiss[] =
{
    ANIMCMD_FRAME(4, 20, 1, 0),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderScoreSymbolsBestFlash[] =
{
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderScoreSymbolsBestStatic[] =
{
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_BlenderScoreSymbols[] =
{
    sAnim_BlenderScoreSymbolsGood,
    sAnim_BlenderScoreSymbolsMiss,
    sAnim_BlenderScoreSymbolsBestFlash,
    sAnim_BlenderScoreSymbolsBestStatic,
};

const struct SpriteSheet sBlenderScoreSymbolsSpriteSheet =
{
    gBerryBlenderMarubatsuTiles, 0x200, 48888
};

const struct SpriteTemplate sBlenderScoreSymbolsSpriteTemplate =
{
    .tileTag = 48888,
    .paletteTag = 46546,
    .oam = &sBlenderScoreSymbolsOam,
    .anims = sAnims_BlenderScoreSymbols,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_ScoreSymbol
};

const struct OamData sBlenderParticlesOam =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sAnim_BlenderParticlesCrossToX[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderParticlesXToCross[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderParticlesFull[] =
{
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(3, 3),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderParticlesArrow[] =
{
    ANIMCMD_FRAME(5, 5, 1, 1),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderParticlesDot[] =
{
    ANIMCMD_FRAME(6, 5, 1, 1),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_BlenderParticles[] =
{
    sAnim_BlenderParticlesCrossToX,
    sAnim_BlenderParticlesXToCross,
    sAnim_BlenderParticlesFull,
    sAnim_BlenderParticlesArrow,
    sAnim_BlenderParticlesDot,
};

const struct SpriteSheet sBlenderParticlesSpriteSheet =
{
    gBerryBlenderParticlesTiles, 0xE0, 23456
};

const struct SpriteTemplate sBlenderParticlesSpriteTemplate =
{
    .tileTag = 23456,
    .paletteTag = 46546,
    .oam = &sBlenderParticlesOam,
    .anims = sAnims_BlenderParticles,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

const struct OamData sBlenderCountdownOam =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sAnim_BlenderCountdown3[] =
{
    ANIMCMD_FRAME(32, 30),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderCountdown2[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

const union AnimCmd sAnim_BlenderCountdown1[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_BlenderCountdown[] =
{
    sAnim_BlenderCountdown3,
    sAnim_BlenderCountdown2,
    sAnim_BlenderCountdown1,
};

const struct SpriteSheet sBlenderCountdownSpriteSheet =
{
    gBerryBlenderCountdownNumbersTiles, 0x600, 12345
};

const struct SpriteTemplate sBlenderCountdownSpriteTemplate =
{
    .tileTag = 12345,
    .paletteTag = 46546,
    .oam = &sBlenderCountdownOam,
    .anims = sAnims_BlenderCountdown,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CountdownNumber
};

const struct OamData sBlenderStartOam =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sAnim_BlenderStart[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_BlenderStart[] =
{
    sAnim_BlenderStart,
};

const struct SpriteSheet sBlenderStartSpriteSheet =
{
    gBerryBlenderStartTiles, 0x400, 12346
};

const struct SpriteTemplate sBlenderStartSpriteTemplate =
{
    .tileTag = 12346,
    .paletteTag = 46546,
    .oam = &sBlenderStartOam,
    .anims = sAnims_BlenderStart,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Start
};

const s16 sBerrySpriteData[4][5] =
{
    {-10,  20,  10,   2,   1},
    {250,  20,  10,  -2,   1},
    {-10, 140,  10,   2,  -1},
    {250, 140,  10,  -2,  -1},
};

const u8 sOpponentBerrySets[10][3] =
{
    0x04, 0x03, 0x02, 0x00, 0x04, 0x03, 0x01, 0x00, 0x04, 0x02, 0x01, 0x00, 0x03, 0x02, 0x01, 0x00,
    0x02, 0x03, 0x01, 0x03, 0x04, 0x02, 0x04, 0x00, 0x03, 0x00, 0x01, 0x04, 0x01, 0x02,
};

const u8 sNumPlayersToSpeedDivisor[] = {1, 1, 2, 3, 4};

const u8 sBlackPokeblockFlavorFlags[16] =
{
    0x1C, 0x16, 0x13, 0x1A, 0x19, 0x0E, 0x0D, 0x0B, 0x07, 0x15, 0x0B, 0x0A, 0x03, 0x0F, 0x08, 0xFF,
};

const u8 sBlenderTextSaving[46] = _("ポケモンレポートに　かきこんでいます    \nでんげんを　きらないで　ください      ");

const u8 sBlenderResultRowStart[]
     = {
    0x06, 0x06, 0x06, 0x06, 0x05,
};

const u8 sBlenderResultRowStep[]
     = {
    0x03, 0x03, 0x03, 0x02, 0x02,
};

const u8 sBlenderRankRowStep[]
     = {
    0x03, 0x03, 0x03, 0x03, 0x02,
};

const u8 sBlenderTextSpace[2] = _(" ");

const u8 sBlenderTextBPM[4] = _("BPM");

const u8 sBlenderTextDash[2] = _("ー");

const u8 sBlenderNewLine1[2] = _("\n");

const u8 sBlenderNewLine2[2] = _("\n");

const u8 sBlenderTextMaxSpeedRecord[24] = _("きのみブレンダー\nさいこうそくど　ランキング！");

const u8 sBlenderPlayerCountLabels[16] = _("ふたり\nさんにん\nよにん");

// Runtime code.

static void Blender_ControlHitPitch(void)
{
    m4aMPlayPitchControl(&gMPlayInfo_SE2, 0xFFFF, (gBerryBlenderData->field_56 - 128) * 2);
}

static void VBlankCB0_BerryBlender(void)
{
    InitGlyphOffset();
    InitField146();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void VBlankCB1_BerryBlender(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool8 LoadBerryBlenderGfx(void)
{
    switch (gBerryBlenderData->field_1)
    {
    case 0:
        LZDecompressWram(gBerryBlenderCenterGfx, eBerryBlenderGfxBuffer);
        gBerryBlenderData->field_1++;
        break;
    case 1:
        DmaCopy16Defvars(3, sBlenderCenterMap, (void *)(VRAM + 0x4000), 0x400);
        LoadPalette(sBlenderCenterPal, 0, 0x100);
        gBerryBlenderData->field_1++;
        break;
    case 2:
        DmaCopyLarge16(3, eBerryBlenderGfxBuffer, (void *)(VRAM + 0x0), 0x2000, 0x1000);
        gBerryBlenderData->field_1++;
        break;
    case 3:
        LZDecompressWram(gBerryBlenderOuterGfx, eBerryBlenderGfxBuffer);
        gBerryBlenderData->field_1++;
        break;
    case 4:
        LZDecompressWram(gBerryBlenderOuterTilemap, eBerryBlenderGfxBuffer + 0x3000);
        gBerryBlenderData->field_1++;
        break;
    case 5:
        DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x0000, (void *)(VRAM + 0x8000), 0x1000);
        gBerryBlenderData->field_1++;
        break;
    case 6:
		DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x1000, (void *)(VRAM + 0x9000), 0x1000);
        gBerryBlenderData->field_1++;
        break;
    case 7:
        DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x3000, (void *)(VRAM + 0x6000), 0x500);
        LoadPalette(sBlenderOuterPal, 0x80, 0x20);
        gBerryBlenderData->field_1++;
        break;
    case 8:
        LoadSpriteSheet(&sBlenderArrowSpriteSheet);
        LoadSpriteSheet(&sBlenderParticlesSpriteSheet);
        LoadSpriteSheet(&sBlenderScoreSymbolsSpriteSheet);
        gBerryBlenderData->field_1++;
        break;
    case 9:
        LoadSpriteSheet(&sBlenderCountdownSpriteSheet);
        LoadSpriteSheet(&sBlenderStartSpriteSheet);
        LoadSpritePalette(&sBlenderArrowSpritePalette);
        LoadSpritePalette(&sBlenderMiscSpritePalette);
        gBerryBlenderData->field_1 = 0;
        return TRUE;
    }
    return FALSE;
}

static void HandleStateState(void)
{
    REG_DISPCNT = 0x1341;
    REG_BG2CNT = 0x4880;
    REG_BG1CNT = 0xC09;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
}

void DoBerryBlending(void)
{
    u8* field6F; //this temp value is needed to match

    gBerryBlenderData = eBerryBlenderData;

    field6F = &gBerryBlenderData->field_6F;
    gBerryBlenderData->field_0 = 0;
    *field6F = 0;

    Blender_SetPlayerNamesLocal(gSpecialVar_0x8004);
    SetMainCallback2(CB2_LoadBerryBlender);
}

static void CB2_LoadBerryBlender(void)
{
    s32 i;
    switch (gBerryBlenderData->field_0)
    {
    case 0:
        REG_DISPCNT = 0;
        ResetSpriteData();
        FreeAllSpritePalettes();
        SetVBlankCallback(NULL);
        Text_InitScreen(0x23);
        Text_InitMessageControl((struct TextPrinterWindow *)&gBerryBlenderData->field_4, 0x23);
        gBerryBlenderData->field_35 = TextWindow_SetBaseTileNum(0x100);
        Menu_InitWindowWithTileOffset(0x23, 1);
        gBerryBlenderData->field_0++;
        gBerryBlenderData->field_140 = 0;
        gBerryBlenderData->field_13E = 0;
        gBerryBlenderData->field_142 = 0x50;
        gBerryBlenderData->field_144 = 0;
        gBerryBlenderData->field_146 = 0;
        gBerryBlenderData->field_1 = 0;
        SetAffineSrc();
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
            {
                gBerryBlenderData->SyncArrowSpriteID[i] = CreateSprite(&sBlenderArrowSpriteTemplate, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
                StartSpriteAnim(&gSprites[gBerryBlenderData->SyncArrowSpriteID[i]], i + 8);
            }
            SetVBlankCallback(VBlankCB0_BerryBlender);
            gBerryBlenderData->field_0++;
        }
        break;
    case 2:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        SetAffineSrc();
        gBerryBlenderData->field_0++;
        break;
    case 3:
        HandleStateState();
        if (!gPaletteFade.active)
        {
            gBerryBlenderData->field_0++;
        }
        break;
    case 4:
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Blender_PrintMessage(sBlenderTextChooseBerry, 100, 2, 15);
        gBerryBlenderData->field_0++;
        break;
    case 5:
        if (Blender_UpdateWindowText())
        {
            gBerryBlenderData->field_0++;
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        }
        break;
    case 6:
        if (!gPaletteFade.active)
        {
            MainCallbackReturnLocation();
            gBerryBlenderData->field_0 = 0;
        }
        break;
    }
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void SpriteCB_Berry(struct Sprite* sprite)
{
    sprite->data[1] += sprite->data[6];
    sprite->data[2] -= sprite->data[4];
    sprite->data[2] += sprite->data[7];
    sprite->data[0] += sprite->data[7];
    sprite->data[4]--;

    if (sprite->data[0] < sprite->data[2])
    {
        sprite->data[3] = sprite->data[4] = sprite->data[3] - 1;
        if (++sprite->data[5] > 3)
            DestroySprite(sprite);
        else
            PlaySE(SE_BALL_TRAY_EXIT);
    }
    sprite->x = sprite->data[1];
    sprite->y = sprite->data[2];
}

void SetSpriteCallbackBerryBlender(struct Sprite* sprite, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6)
{
    sprite->data[0] = a3;
    sprite->data[1] = a2;
    sprite->data[2] = a3;
    sprite->data[3] = a4;
    sprite->data[4] = 10;
    sprite->data[5] = 0;
    sprite->data[6] = a5;
    sprite->data[7] = a6;
    sprite->callback = SpriteCB_Berry;
}

static void InitBerry(u16 a0, u8 a1)
{
    u8 spriteID = CreateSpinningBerrySprite(a0 + 123, 0, 80, a1 & 1);
    SetSpriteCallbackBerryBlender(&gSprites[spriteID], sBerrySpriteData[a1][0], sBerrySpriteData[a1][1], sBerrySpriteData[a1][2], sBerrySpriteData[a1][3], sBerrySpriteData[a1][4]);
}

static void Blender_CopyBerryData(struct BlenderBerry* berry, u16 itemID)
{
    const struct Berry *berryInfo = GetBerryInfo(itemID + 124);
    berry->itemID = itemID;
    StringCopy(berry->name, berryInfo->name);
    berry->flavours[FLAVOUR_SPICY] = berryInfo->spicy;
    berry->flavours[FLAVOUR_DRY] = berryInfo->dry;
    berry->flavours[FLAVOUR_SWEET] = berryInfo->sweet;
    berry->flavours[FLAVOUR_BITTER] = berryInfo->bitter;
    berry->flavours[FLAVOUR_SOUR] = berryInfo->sour;
    berry->smoothness = berryInfo->smoothness;
}

static void Blender_SetPlayerNamesLocal(u8 NoOfOpponents)
{
    switch (NoOfOpponents)
    {
    case 0:
        gInGameOpponentsNo = 0;
        break;
    case 1:
        gInGameOpponentsNo = 1;
        gBerryBlenderData->playersNo = 2;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames);
        break;
    case 2:
        gInGameOpponentsNo = 2;
        gBerryBlenderData->playersNo = 3;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames);
        StringCopy(gLinkPlayers[2].name, sBlenderOpponentsNames + 6);
        break;
    case 3:
        gInGameOpponentsNo = 3;
        gBerryBlenderData->playersNo = 4;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames);
        StringCopy(gLinkPlayers[2].name, sBlenderOpponentsNames + 6);
        StringCopy(gLinkPlayers[3].name, sBlenderOpponentsNames + 12);
        break;
    }
}

void StartBlender(void)
{
    s32 i;

    REG_DISPCNT = 0;
    gBerryBlenderData = eBerryBlenderData;
    gBerryBlenderData->field_0 = 0;
    gBerryBlenderData->field_134 = 0;
    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        gBerryBlenderData->chosenItemID[i] = 0;
    }
    Blender_SetPlayerNamesLocal(gSpecialVar_0x8004);
    if (gSpecialVar_0x8004 == 0)
        SetMainCallback2(CB2_StartBlenderLink);
    else
        SetMainCallback2(CB2_StartBlenderLocal);
}

static void CB2_StartBlenderLink(void)
{
    int i, j;
    switch (gBerryBlenderData->field_0)
    {
    case 0:
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        SetVBlankCallback(VBlankCB0_BerryBlender);
        Text_InitScreen(0x23);
        Text_InitMessageControl((struct TextPrinterWindow *)&gBerryBlenderData->field_4, 0x23);
        gBerryBlenderData->field_35 = TextWindow_SetBaseTileNum(0x100);
        TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)&gBerryBlenderData->field_4);
        Menu_InitWindowWithTileOffset(0x23, 1);
        gLinkType = 0x4422;
        gBerryBlenderData->field_0++;
        gBerryBlenderData->field_44 = 0;
        gBerryBlenderData->field_7E = 0;
        gBerryBlenderData->field_144 = 0;
        gBerryBlenderData->field_146 = 0;
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlenderData->field_70[i] = 0;
            for (j = 0; j < 3; j++)
            {
                gBerryBlenderData->scores[i][j] = 0;
            }
        }
        gBerryBlenderData->field_7C = 0;
        gBerryBlenderData->field_56 = 0;
        gBerryBlenderData->arrowPos = 0;
        gBerryBlenderData->max_RPM = 0;
        gBerryBlenderData->field_1 = 0;
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            gBerryBlenderData->field_0++;
            SetAffineSrc();
        }
        break;
    case 2:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlenderData->SyncArrowSprite2ID[i] = CreateSprite(&sBlenderArrowSpriteTemplate, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
            StartSpriteAnim(&gSprites[gBerryBlenderData->SyncArrowSprite2ID[i]], i + 8);
        }
        gBerryBlenderData->field_0++;
        break;
    case 3:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gBerryBlenderData->field_0++;
        break;
    case 4:
        HandleStateState();
        if (!gPaletteFade.active)
        {
            gBerryBlenderData->field_0++;
        }
        break;
    case 5:
        Blender_DrawWindowAndPrintMessage(sBlenderTextLinkStandby, 100, 0, 13, 29, 19);
        gBerryBlenderData->field_0 = 8;
        gBerryBlenderData->framesToWait = 0;
        break;
    case 8:
        gBerryBlenderData->field_0++;
        gBerryBlenderData->field_13C = 0;
        Blender_CopyBerryData(&gBerryBlenderData->blendedBerries[0], gSpecialVar_ItemId);
        memcpy(gBlockSendBuffer, &gBerryBlenderData->blendedBerries[0], sizeof(struct BlenderBerry));
        Link_SetSendBlockCallback();
        gBerryBlenderData->framesToWait = 0;
        break;
    case 9:
        if (IsLinkTaskFinished())
        {
            ResetBlockReceivedFlags();
            if (GetMultiplayerId() == 0)
                Link_RequestBlock(4);
            gBerryBlenderData->field_0++;
        }
        break;
    case 10:
        if (++gBerryBlenderData->framesToWait > 20)
        {
            Menu_EraseScreen();
            if (GetBlockReceivedStatus() == Link_GetSavedPlayerMask())
            {
                for (i = 0; i < GetLinkPlayerCount(); i++)
                {
                    memcpy(&gBerryBlenderData->blendedBerries[i], &gBlockRecvBuffer[i][0], sizeof(struct BlenderBerry));
                    gBerryBlenderData->chosenItemID[i] = gBerryBlenderData->blendedBerries[i].itemID;
                }
                ResetBlockReceivedFlags();
                gBerryBlenderData->field_0++;
            }
        }
        break;
    case 11:
        gBerryBlenderData->playersNo = GetLinkPlayerCount();
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlenderData->field_13C == sPlayerIdMap[gBerryBlenderData->playersNo - 2][i])
            {
                InitBerry(gBerryBlenderData->chosenItemID[gBerryBlenderData->field_13C], i);
                break;
            }
        }
        gBerryBlenderData->framesToWait = 0;
        gBerryBlenderData->field_0++;
        gBerryBlenderData->field_13C++;
        break;
    case 12:
        if (++gBerryBlenderData->framesToWait > 60)
        {
            if (gBerryBlenderData->field_13C >= gBerryBlenderData->playersNo)
            {
                gBerryBlenderData->field_0++;
                gBerryBlenderData->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlenderData->playersNo - 2]] - 22528;
            }
            else
                gBerryBlenderData->field_0--;
            gBerryBlenderData->framesToWait = 0;
        }
        break;
    case 13:
        if (IsLinkTaskFinished())
        {
            gBerryBlenderData->field_0++;
            HandleBgAffineSet(&gBerryBlenderData->field_168);
        }
        break;
    case 14:
        REG_DISPCNT |= 0x400;
        gBerryBlenderData->arrowPos += 0x200;
        gBerryBlenderData->field_142 += 4;
        if (gBerryBlenderData->field_142 > 255)
        {
            gBerryBlenderData->field_0++;
            gBerryBlenderData->field_142 = 256;
            gBerryBlenderData->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlenderData->playersNo - 2]];
            REG_BG2CNT = 0x4882;
            gBerryBlenderData->framesToWait = 0;
            SetPlayerIdMaps();
            PrintPlayerNames();
        }
        HandleBgAffineSet(&gBerryBlenderData->field_168);
        break;
    case 15:
        if (UpdateBlenderLandScreenShake())
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        HandleBgAffineSet(&gBerryBlenderData->field_168);
        break;
    case 16:
        CreateSprite(&sBlenderCountdownSpriteTemplate, 120, -16, 3);
        gBerryBlenderData->field_0++;
        break;
    case 18:
        gBerryBlenderData->field_0++;
        break;
    case 19:
        Link_SetSendBlockCallback();
        gBerryBlenderData->field_0++;
        break;
    case 20:
        if (IsLinkTaskFinished())
        {
            Link_StartSendingHeldKeys();
            gBerryBlenderData->field_0++;
        }
        break;
    case 21:
        gBerryBlenderData->field_56 = 128;
        gBerryBlenderData->gameFrameTime = 0;
        SetMainCallback2(HandleGameFrameTime);
        if (GetCurrentMapMusic() != 403)
        {
            gBerryBlenderData->field_178 = GetCurrentMapMusic();
        }
        PlayBGM(MUS_CYCLING);
        break;
    case 100:
        Menu_DrawStdWindowFrame(0, 13, 29, 19);
        Blender_PrintMessage(sBlenderTextLinkNotFound, 100, 2, 15);
        gBerryBlenderData->field_0++;
        break;
    case 101:
        if (Blender_UpdateWindowText())
            gBerryBlenderData->field_0++;
        break;
    case 102:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void InitBlenderBgs(void)
{
    REG_DISPCNT = 0;

    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();

    SetVBlankCallback(VBlankCB0_BerryBlender);

    Text_InitScreen(0x23);
    Text_InitMessageControl((struct TextPrinterWindow *)&gBerryBlenderData->field_4, 0x23);
    gBerryBlenderData->field_35 = TextWindow_SetBaseTileNum(0x100);
    TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)&gBerryBlenderData->field_4);
    Menu_InitWindowWithTileOffset(0x23, 1);

    gLinkType = 0x4422;

    gBerryBlenderData->field_44 = 0;
    gBerryBlenderData->field_56 = 0;
    gBerryBlenderData->arrowPos = 0;
    gBerryBlenderData->max_RPM = 0;
    gBerryBlenderData->field_144 = 0;
    gBerryBlenderData->field_146 = 0;
    gBerryBlenderData->field_0++;
}

static u8 GetArrowProximity(u16 arrowPos, u8 a1)
{
    u32 var1 = (arrowPos / 256) + 24;
    u8 arrID = gBerryBlenderData->field_A2[a1];
    u32 var2 = sArrowHitRangeStart[arrID];

    if (var1 >= var2 && var1 < var2 + 48)
    {
        if (var1 >= var2 + 20 && var1 < var2 + 28)
            return 2;
        else
            return 1;
    }
    else
        return 0;
}

static void SetOpponentsBerryData(u16 itemID, u8 a1, struct BlenderBerry* berry)
{
    u16 r4 = 0;
    u16 i;
    if (itemID == ITEM_ENIGMA_BERRY)
    {
        for (i = 0; i < 5; i++)
        {
            if (berry->flavours[r4] > berry->flavours[i])
                r4 = i;
        }
        r4 += 5;
    }
    else
    {
        r4 = itemID - 133;
        if (r4 >= 5)
            r4 = (r4 % 5) + 5;
    }
    for (i = 0; i < a1 - 1; i++)
    {
        Blender_SetBankBerryData(i + 1, sOpponentBerrySets[r4][i] + 133);
    }
}

static void SetPlayerIdMaps(void)
{
    s32 i, j;
    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        gBerryBlenderData->field_A2[i] = 0xFF;
        gBerryBlenderData->field_9A[i] = sPlayerIdMap[gBerryBlenderData->playersNo - 2][i];
    }
    for (j = 0; j < BLENDER_MAX_PLAYERS; j++)
    {
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlenderData->field_9A[i] == j)
                gBerryBlenderData->field_A2[j] = i;
        }
    }
}

static void PrintPlayerNames(void)
{
    u8 playerName[20];
    bool8 isLongName;
    s32 i;

    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        if (gBerryBlenderData->field_9A[i] != 0xFF)
        {
            gBerryBlenderData->SyncArrowSpriteID[gBerryBlenderData->field_9A[i]] = gBerryBlenderData->SyncArrowSprite2ID[i];
            StartSpriteAnim(&gSprites[gBerryBlenderData->SyncArrowSpriteID[gBerryBlenderData->field_9A[i]]], i);
            playerName[0] = EOS;
            if (GetMultiplayerId() == gBerryBlenderData->field_9A[i])
                StringCopy(playerName, sBlenderRedColor);
            StringAppend(playerName, gLinkPlayers[gBerryBlenderData->field_9A[i]].name);
            isLongName = FALSE;
            if (StringLength(gLinkPlayers[gBerryBlenderData->field_9A[i]].name) > 5)
                isLongName = TRUE;
            Blender_PrintMessageInstant(playerName, i * 20, sBlenderOpponentNamePositions[isLongName][i][0], sBlenderOpponentNamePositions[isLongName][i][1]);
        }
    }
}

static void CB2_StartBlenderLocal(void)
{
    s32 i, j;
    switch (gBerryBlenderData->field_0)
    {
    case 0:
        InitBlenderBgs();
        Blender_SetBankBerryData(0, gSpecialVar_ItemId);
        Blender_CopyBerryData(&gBerryBlenderData->blendedBerries[0], gSpecialVar_ItemId);
        SetOpponentsBerryData(gSpecialVar_ItemId, gBerryBlenderData->playersNo, &gBerryBlenderData->blendedBerries[0]);
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlenderData->field_70[i] = 0;
            for (j = 0; j < 3; j++)
            {
                gBerryBlenderData->scores[i][j] = 0;
            }
        }
        gBerryBlenderData->field_7C = 0;
        gBerryBlenderData->field_1 = 0;
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            gBerryBlenderData->field_0++;
            SetAffineSrc();
        }
        break;
    case 2:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlenderData->SyncArrowSprite2ID[i] = CreateSprite(&sBlenderArrowSpriteTemplate, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
            StartSpriteAnim(&gSprites[gBerryBlenderData->SyncArrowSprite2ID[i]], i + 8);
        }
        gBerryBlenderData->field_0++;
        break;
    case 3:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gBerryBlenderData->field_0++;
        gBerryBlenderData->framesToWait = 0;
        break;
    case 4:
        if (++gBerryBlenderData->framesToWait == 2)
            HandleStateState();
        if (!gPaletteFade.active)
            gBerryBlenderData->field_0 = 8;
        break;
    case 8:
        gBerryBlenderData->field_0 = 11;
        gBerryBlenderData->field_13C = 0;
        break;
    case 11:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            u32 var = sPlayerIdMap[gBerryBlenderData->playersNo - 2][i];
            if (gBerryBlenderData->field_13C == var)
            {
                InitBerry(gBerryBlenderData->chosenItemID[gBerryBlenderData->field_13C], i);
                break;
            }
        }
        gBerryBlenderData->framesToWait = 0;
        gBerryBlenderData->field_0++;
        gBerryBlenderData->field_13C++;
        break;
    case 12:
        if (++gBerryBlenderData->framesToWait > 60)
        {
            if (gBerryBlenderData->field_13C >= gBerryBlenderData->playersNo)
            {
                gBerryBlenderData->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlenderData->playersNo - 2]] - 22528;
                gBerryBlenderData->field_0++;
            }
            else
                gBerryBlenderData->field_0--;
            gBerryBlenderData->framesToWait = 0;
        }
        break;
    case 13:
        gBerryBlenderData->field_0++;
        SetPlayerIdMaps();
        PlaySE(SE_FALL);
        HandleBgAffineSet(&gBerryBlenderData->field_168);
        break;
    case 14:
        REG_DISPCNT |= 0x400;
        gBerryBlenderData->arrowPos += 0x200;
        gBerryBlenderData->field_142 += 4;
        if (gBerryBlenderData->field_142 > 255)
        {
            gBerryBlenderData->field_0++;
            gBerryBlenderData->field_142 = 256;
            gBerryBlenderData->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlenderData->playersNo - 2]];
            REG_BG2CNT = 0x4882;
            gBerryBlenderData->framesToWait = 0;
            PlaySE(SE_TRUCK_DOOR);;
            PrintPlayerNames();
        }
        HandleBgAffineSet(&gBerryBlenderData->field_168);
        break;
    case 15:
        if (UpdateBlenderLandScreenShake())
        {
            gBerryBlenderData->field_0++;
        }
        HandleBgAffineSet(&gBerryBlenderData->field_168);
        break;
    case 16:
        CreateSprite(&sBlenderCountdownSpriteTemplate, 120, -16, 3);
        gBerryBlenderData->field_0++;
        break;
    case 18:
        gBerryBlenderData->field_0++;
        break;
    case 19:
        gBerryBlenderData->field_0++;
        break;
    case 20:
        gBerryBlenderData->field_0++;
        break;
    case 21:
        ResetLinkCmds();
        gBerryBlenderData->field_56 = 128;
        gBerryBlenderData->gameFrameTime = 0;
        gBerryBlenderData->field_14B = 0;
        gBerryBlenderData->field_7E = 0;
        SetMainCallback2(HandleGameFrameTime);

        for (i = 0; i < gSpecialVar_0x8004; i++)
        {
            gBerryBlenderData->field_148[i] = CreateTask(sLocalOpponentTasks[i], 10 + i);
        }

        if (GetCurrentMapMusic() != 403)
        {
            gBerryBlenderData->field_178 = GetCurrentMapMusic();
        }
        PlayBGM(MUS_CYCLING);
        PlaySE(SE_BERRY_BLENDER);
        Blender_ControlHitPitch();
        break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void ResetLinkCmds(void)
{
    s32 i;
    for (i = 0; i < 4; i++)
    {
        gSendCmd[0] = 0;
        gSendCmd[2] = 0;
        gRecvCmds[0][i] = 0;
        gRecvCmds[2][i] = 0;
    }
}

static void Task_OpponentMiss(u8 taskID)
{
   if(++gTasks[taskID].data[0] > gTasks[taskID].data[1])
   {
        gRecvCmds[2][gTasks[taskID].data[2]] = 0x2345;
        DestroyTask(taskID);
   }
}

static void CreateOpponentMissTask(u8 a0, u8 a1)
{
    u8 taskID = CreateTask(Task_OpponentMiss, 80);
    gTasks[taskID].data[1] = a1;
    gTasks[taskID].data[2] = a0;
}

static void Task_HandleOpponent1(u8 taskID)
{
    if (GetArrowProximity(gBerryBlenderData->arrowPos, 1) == 2)
    {
        if (gTasks[taskID].data[0] == 0)
        {
            if (gBerryBlenderData->field_14B == 0)
            {
                u8 rand = Random() / 655;
                if (gBerryBlenderData->field_56 < 500)
                {
                    if (rand > 75)
                        gRecvCmds[2][1] = 0x4523;
                    else
                        gRecvCmds[2][1] = 0x5432;
                    gRecvCmds[2][1] = 0x5432; // ???
                }
                else if (gBerryBlenderData->field_56 < 1500)
                {
                    if (rand > 80)
                        gRecvCmds[2][1] = 0x4523;
                    else
                    {
                        u8 value = rand - 21;
                        if (value < 60)
                            gRecvCmds[2][1] = 0x5432;
                        else if (rand < 10)
                            CreateOpponentMissTask(1, 5);
                    }
                }
                else if (rand <= 90)
                {
                    u8 value = rand - 71;
                    if (value < 20)
                        gRecvCmds[2][1] = 0x5432;
                    else if (rand < 30)
                        CreateOpponentMissTask(1, 5);
                }
                else
                   gRecvCmds[2][1] = 0x4523;
            }
            else
                gRecvCmds[2][1] = 0x4523;

            gTasks[taskID].data[0] = 1;
        }
    }
    else
        gTasks[taskID].data[0] = 0;
}

static void Task_HandleOpponent2(u8 taskID)
{
    u32 var1 = (gBerryBlenderData->arrowPos + 0x1800) & 0xFFFF;
    u32 var2 = gBerryBlenderData->field_A2[2] & 0xFF;
    if ((var1 >> 8) > sArrowHitRangeStart[var2] + 20 && (var1 >> 8) < sArrowHitRangeStart[var2] + 40)
    {
        if (gTasks[taskID].data[0] == 0)
        {
            if (gBerryBlenderData->field_14B == 0)
            {
                u8 rand = Random() / 655;
                if (gBerryBlenderData->field_56 < 500)
                {
                    if (rand > 66)
                        gRecvCmds[2][2] = 0x4523;
                    else
                        gRecvCmds[2][2] = 0x5432;
                }
                else
                {
                    u8 value;
                    if (rand > 65)
                        gRecvCmds[2][2] = 0x4523;
                    value = rand - 41;
                    if (value < 25)
                        gRecvCmds[2][2] = 0x5432;
                    if (rand < 10)
                        CreateOpponentMissTask(2, 5);
                }

                gTasks[taskID].data[0] = 1;
            }
            else
            {
                gRecvCmds[2][2] = 0x4523;
                gTasks[taskID].data[0] = 1;
            }
        }
    }
    else
        gTasks[taskID].data[0] = 0;
}

static void Task_HandleOpponent3(u8 taskID)
{
    u32 var1, var2;

    var1 = (gBerryBlenderData->arrowPos + 0x1800) & 0xFFFF;
    var2 = gBerryBlenderData->field_A2[3] & 0xFF;
    if ((var1 >> 8) > sArrowHitRangeStart[var2] + 20 && (var1 >> 8) < sArrowHitRangeStart[var2] + 40)
    {
        if (gTasks[taskID].data[0] == 0)
        {
            if (gBerryBlenderData->field_14B == 0)
            {
                u8 rand = (Random() / 655);
                if (gBerryBlenderData->field_56 < 500)
                {
                    if (rand > 88)
                        gRecvCmds[2][3] = 0x4523;
                    else
                        gRecvCmds[2][3] = 0x5432;
                }
                else
                {
                    if (rand > 60)
                        gRecvCmds[2][3] = 0x4523;
                    else
                    {
                        s8 value = rand - 56; // makes me wonder what the original code was
                        u8 value2 = value;
                        if (value2 < 5)
                            gRecvCmds[2][3] = 0x5432;
                    }
                    if (rand < 5)
                        CreateOpponentMissTask(3, 5);
                }
                gTasks[taskID].data[0] = 1;
            }
            else
            {
                gRecvCmds[2][3] = 0x4523;
                gTasks[taskID].data[0] = 1;
            }
        }
    }
    else
        gTasks[taskID].data[0] = 0;
}

static void CreateScoreSymbolSprite(u16 a0, u8 a1)
{
    u8 spriteID;

    spriteID = CreateSprite(&sBlenderScoreSymbolsSpriteTemplate,
                            sPlayerArrowPos[a1][0] - (10 * sPlayerArrowQuadrants[a1][0]),
                            sPlayerArrowPos[a1][1] - (10 * sPlayerArrowQuadrants[a1][1]),
                            1);
    if (a0 == 0x4523)
    {
        StartSpriteAnim(&gSprites[spriteID], 2);
        gSprites[spriteID].callback = SpriteCB_ScoreSymbolBest;
        PlaySE(SE_ICE_STAIRS);
    }
    else if (a0 == 0x5432)
    {
        StartSpriteAnim(&gSprites[spriteID], 0);
        PlaySE(SE_SUCCESS);
    }
    else if (a0 == 0x2345)
    {
        StartSpriteAnim(&gSprites[spriteID], 1);
        PlaySE(SE_FAILURE);
    }
    CreateParticleSprites();
}

static void UpdateSpeedFromHit(u16 a0)
{
    Blender_ControlHitPitch();
    switch (a0)
    {
    case 0x4523:
        if (gBerryBlenderData->field_56 < 1500)
            gBerryBlenderData->field_56 += (384 / sNumPlayersToSpeedDivisor[gBerryBlenderData->playersNo]);
        else
        {
            gBerryBlenderData->field_56 += (128 / sNumPlayersToSpeedDivisor[gBerryBlenderData->playersNo]);
            ShakeBgCoordForHit(&gBerryBlenderData->field_144, (gBerryBlenderData->field_56 / 100) - 10);
            ShakeBgCoordForHit(&gBerryBlenderData->field_146, (gBerryBlenderData->field_56 / 100) - 10);
        }
        break;
    case 0x5432:
        if (gBerryBlenderData->field_56 < 1500)
            gBerryBlenderData->field_56 += (256 / sNumPlayersToSpeedDivisor[gBerryBlenderData->playersNo]);
        break;
    case 0x2345:
        gBerryBlenderData->field_56 -= (256 / sNumPlayersToSpeedDivisor[gBerryBlenderData->playersNo]);
        if (gBerryBlenderData->field_56 < 128)
            gBerryBlenderData->field_56 = 128;
        break;
    }
}

static void UpdateOpponentScores(void)
{
    s32 i;

    if (gSpecialVar_0x8004 != 0)
    {
        if (gSendCmd[2] != 0)
        {
            gRecvCmds[2][0] = gSendCmd[2];
            gRecvCmds[0][0] = 0x4444;
            gSendCmd[2] = 0;
        }
        for (i = 1; i < 4; i++)
        {
            if (gRecvCmds[2][i] != 0)
                gRecvCmds[0][i] = 0x4444;
        }
    }
    for (i = 0; i < gBerryBlenderData->playersNo; i++)
    {
        if (gRecvCmds[0][i] == 0x4444)
        {
            u32 var = gBerryBlenderData->field_A2[i];
            if (gRecvCmds[2][i] == 0x4523)
            {
                UpdateSpeedFromHit(0x4523);
                gBerryBlenderData->field_13E += (gBerryBlenderData->field_56 / 55);
                if (gBerryBlenderData->field_13E >= 1000)
                    gBerryBlenderData->field_13E = 1000;
                CreateScoreSymbolSprite(0x4523, var);
                gBerryBlenderData->scores[i][BLENDER_SCORE_BEST]++;
            }
            else if (gRecvCmds[2][i] == 0x5432)
            {
                UpdateSpeedFromHit(0x5432);
                gBerryBlenderData->field_13E += (gBerryBlenderData->field_56 / 70);
                CreateScoreSymbolSprite(0x5432, var);
                gBerryBlenderData->scores[i][BLENDER_SCORE_GOOD]++;
            }
            else if (gRecvCmds[2][i] == 0x2345)
            {
                CreateScoreSymbolSprite(0x2345, var);
                UpdateSpeedFromHit(0x2345);
                // looks like a bug
                if (((u8 *)&gBerryBlenderData->field_4)[0x0F] > 1000)
                    gBerryBlenderData->field_13E = 1000;
                if (gBerryBlenderData->scores[i][BLENDER_SCORE_MISS] < 999)
                    gBerryBlenderData->scores[i][BLENDER_SCORE_MISS]++;
            }
            if (gRecvCmds[2][i] == 0x2345 || gRecvCmds[2][i] == 0x4523 || gRecvCmds[2][i] == 0x5432)
            {
                if (gBerryBlenderData->field_56 > 1500)
                    m4aMPlayTempoControl(&gMPlayInfo_BGM, ((gBerryBlenderData->field_56 - 750) / 20) + 256);
                else
                    m4aMPlayTempoControl(&gMPlayInfo_BGM, 256);
            }
        }
    }
    if (gSpecialVar_0x8004 != 0)
    {
        for (i = 0; i < gBerryBlenderData->playersNo; i++)
        {
            gRecvCmds[0][i] = 0;
            gRecvCmds[2][i] = 0;
        }
    }
}

static void HandlePlayerInput(void)
{
    bool8 A_pressed = 0;
    u8 var2 = gBerryBlenderData->field_A2[GetMultiplayerId()];
    if (gBerryBlenderData->field_6F == 0)
    {
        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A && JOY_NEW(A_BUTTON))
            A_pressed = ((gMain.heldKeysRaw & (A_BUTTON | L_BUTTON)) != (A_BUTTON | L_BUTTON));
        else if (JOY_NEW(A_BUTTON))
            A_pressed = 1;
        if (A_pressed)
        {
            u8 var3;
            StartSpriteAnim(&gSprites[gBerryBlenderData->SyncArrowSpriteID[gBerryBlenderData->field_9A[var2]]], var2 + 4);
            var3 = GetArrowProximity(gBerryBlenderData->arrowPos, GetMultiplayerId());
            if (var3 == 2)
                gSendCmd[2] = 0x4523;
            else if (var3 == 1)
                gSendCmd[2] = 0x5432;
            else
                gSendCmd[2] = 0x2345;
        }
    }
    if (++gBerryBlenderData->field_7E > 5)
    {
        if (gBerryBlenderData->field_56 > 128)
            gBerryBlenderData->field_56--;
        gBerryBlenderData->field_7E = 0;
    }
    if (gDebugModeEnabled && JOY_NEW(L_BUTTON))
        gBerryBlenderData->field_14B ^= 1;
}

static void HandleGameFrameTime(void)
{
    SetAffineSrc();
    if (gBerryBlenderData->gameFrameTime < (99 * 60 * 60) + (59 * 60)) // game time can't be longer than 99 minutes and 59 seconds, can't print 3 digits
        gBerryBlenderData->gameFrameTime++;
    HandlePlayerInput();
    SetLinkDebugValues((u16)(gBerryBlenderData->field_56), gBerryBlenderData->field_13E);
    UpdateOpponentScores();
    InitField140(gBerryBlenderData->field_13E, 1000);
    SetMaxRPM(gBerryBlenderData->field_56);
    RestoreBgCoords();
    UpdateBlenderCenter();
    if (gBerryBlenderData->field_6F == 0 && gBerryBlenderData->field_140 >= 1000)
    {
        gBerryBlenderData->field_13E = 1000;
        gBerryBlenderData->field_6F = 1;
        SetMainCallback2(HandleStateRyBlender);
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static bool8 IsBerryBlenderItemID(struct BlenderBerry* berries, u8 index1, u8 index2)
{
    if (berries[index1].itemID != berries[index2].itemID
     || (StringCompare(berries[index1].name, berries[index2].name) == 0
      && (berries[index1].flavours[0] == berries[index2].flavours[0]
       && berries[index1].flavours[1] == berries[index2].flavours[1]
       && berries[index1].flavours[2] == berries[index2].flavours[2]
       && berries[index1].flavours[3] == berries[index2].flavours[3]
       && berries[index1].flavours[4] == berries[index2].flavours[4]
       && berries[index1].smoothness == berries[index2].smoothness)))
        return TRUE;
    else
        return FALSE;
}

u32 Blender_GetPokeblockColor(struct BlenderBerry* berries, s16* a1, u8 playersNo, u8 a3)
{
    s16 vars[5];
    s32 i;
    s32 r6;
    u8 r2;

    // bug, writing one index too far
#ifdef UBFIX
    for (i = 0; i < 5; i++)
#else
    for (i = 0; i <= 5; i++)
#endif
        vars[i] = a1[i];
    r6 = 0;
    for (i = 0; i < 5; i++)
    {
        if (vars[i] == 0)
            r6++;
    }
    if (r6 == 5 || a3 > 3)
        return PBLOCK_CLR_BLACK;
    for (i = 0; i < playersNo; i++)
    {
        for (r6 = 0; r6 < playersNo; r6++)
        {
            if (berries[i].itemID == berries[r6].itemID && i != r6
                && (berries[i].itemID != ITEM_ENIGMA_BERRY || IsBerryBlenderItemID(berries, i, r6)))
                    return PBLOCK_CLR_BLACK;
        }
    }
    r2 = 0;
    for (r2 = 0, i = 0; i < 5; i++)
    {
        if (vars[i] > 0)
            r2++;
    }
    if (r2 > 3)
        return PBLOCK_CLR_WHITE;
    if (r2 == 3)
        return PBLOCK_CLR_GRAY;
    for (i = 0; i < 5; i++)
    {
        if (vars[i] > 50)
            return PBLOCK_CLR_GOLD;
    }
    if (r2 == 1 && vars[0] > 0)
        return PBLOCK_CLR_RED;
    if (r2 == 1 && vars[1] > 0)
        return PBLOCK_CLR_BLUE;
    if (r2 == 1 && vars[2] > 0)
        return PBLOCK_CLR_PINK;
    if (r2 == 1 && vars[3] > 0)
        return PBLOCK_CLR_GREEN;
    if (r2 == 1 && vars[4] > 0)
        return PBLOCK_CLR_YELLOW;
    if (r2 == 2)
    {
        s32 var = 0;
        for (i = 0; i < 5; i++)
        {
            if (vars[i] > 0)
                sPokeblockPresentFlavors[var++] = i;
        }
        if (vars[sPokeblockPresentFlavors[0]] >= vars[sPokeblockPresentFlavors[1]])
        {
            if (sPokeblockPresentFlavors[0] == 0)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_PURPLE;
            if (sPokeblockPresentFlavors[0] == 1)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_INDIGO;
            if (sPokeblockPresentFlavors[0] == 2)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_BROWN;
            if (sPokeblockPresentFlavors[0] == 3)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_LITEBLUE;
            if (sPokeblockPresentFlavors[0] == 4)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_OLIVE;
        }
        else
        {
            if (sPokeblockPresentFlavors[1] == 0)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_PURPLE;
            if (sPokeblockPresentFlavors[1] == 1)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_INDIGO;
            if (sPokeblockPresentFlavors[1] == 2)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_BROWN;
            if (sPokeblockPresentFlavors[1] == 3)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_LITEBLUE;
            if (sPokeblockPresentFlavors[1] == 4)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_OLIVE;
        }
    }
    return 0;
}

static void InitDebugMaxRPMStage(s16 value)
{
    sDebugMaxRPMStage = value;
}

s16 BlenderDebug_GetMaxRPMStage(void)
{
    return sDebugMaxRPMStage;
}

static void InitDebugGameTimeStage(s16 value)
{
    sDebugGameTimeStage = value;
}

s16 BlenderDebug_GetGameTimeStage(void)
{
    return sDebugGameTimeStage;
}

static void Blender_CalculatePokeblock(struct BlenderBerry* berries, struct Pokeblock* pokeblock, u8 playersNo, u8* flavours, u16 maxRPM)
{
    s32 i;
    s32 j;
    s32 var3;
    s32 var4;
    s32 var6;
    u8 r10;

    for (i = 0; i < 6; i++)
        sPokeblockFlavors[i] = 0;
    for (i = 0; i < playersNo; i++)
    {
        for (j = 0; j < 6; j++)
            sPokeblockFlavors[j] += berries[i].flavours[j];
    }

    var6 = sPokeblockFlavors[0];
    sPokeblockFlavors[0] -= sPokeblockFlavors[1];
    sPokeblockFlavors[1] -= sPokeblockFlavors[2];
    sPokeblockFlavors[2] -= sPokeblockFlavors[3];
    sPokeblockFlavors[3] -= sPokeblockFlavors[4];
    sPokeblockFlavors[4] -= var6;

    var6 = 0;
    for (i = 0; i < 5; i++)
    {
        if (sPokeblockFlavors[i] < 0)
        {
            sPokeblockFlavors[i] = 0;
            var6++;
        }
    }
    r10 = var6;
    for (i = 0; i < 5; i++)
    {
        if (sPokeblockFlavors[i] > 0)
        {
            if (sPokeblockFlavors[i] < var6)
                sPokeblockFlavors[i] = 0;
            else
                sPokeblockFlavors[i] -= var6;
        }
    }
    for (i = 0; i < 5; i++)
    {
        sDebugPokeblockFactorFlavors[i] = sPokeblockFlavors[i];
    }

    var6 = maxRPM / 333 + 100;
    sDebugPokeblockFactorRPM = var6;

    for (i = 0; i < 5; i++)
    {
        var3 = sPokeblockFlavors[i];
        var3 = (var3 * var6) / 10;
        var4 = var3 % 10;
        var3 /= 10;
        if (var4 > 4)
            var3++;
        sPokeblockFlavors[i] = var3;
    }
    for (i = 0; i < 5; i++)
    {
        sDebugPokeblockFactorFlavorsAfterRPM[i] = sPokeblockFlavors[i];
    }
    pokeblock->color = Blender_GetPokeblockColor(berries, &sPokeblockFlavors[0], playersNo, r10);
    sPokeblockFlavors[5] = (sPokeblockFlavors[5] / playersNo) - playersNo;
    if (sPokeblockFlavors[5] < 0)
        sPokeblockFlavors[5] = 0;
    if (pokeblock->color == 12)
    {
        var6 = Random() % 10;
        for (i = 0; i < 5; i++)
        {
            if ((sBlackPokeblockFlavorFlags[var6] >> i) & 1)
                sPokeblockFlavors[i] = 2;
            else
                sPokeblockFlavors[i] = 0;
        }
    }
    for (i = 0; i < 6; i++)
    {
        if (sPokeblockFlavors[i] > 255)
            sPokeblockFlavors[i] = 255;
    }
    pokeblock->spicy = sPokeblockFlavors[0];
    pokeblock->dry = sPokeblockFlavors[1];
    pokeblock->sweet = sPokeblockFlavors[2];
    pokeblock->bitter = sPokeblockFlavors[3];
    pokeblock->sour = sPokeblockFlavors[4];
    pokeblock->feel = sPokeblockFlavors[5];
    for (i = 0; i < 6; i++)
    {
        flavours[i] = sPokeblockFlavors[i];
    }
}

static void BlenderDebug_CalculatePokeblock(struct BlenderBerry* berries, struct Pokeblock* pokeblock, u8 playersNo, u8* flavours, u16 a4)
{
    Blender_CalculatePokeblock(berries, pokeblock, playersNo, flavours, a4);
}

/*static*/ void InitPlayersNo(void)
{
    u32 frames = (u16)(gBerryBlenderData->gameFrameTime);
    u16 max_RPM = gBerryBlenderData->max_RPM;
    s16 var = 0;

    if (frames < 900)
        var = 5;
    else if ((u16)(frames - 900) < 600)
        var = 4;
    else if ((u16)(frames - 1500) < 600)
        var = 3;
    else if ((u16)(frames - 2100) < 900)
        var = 2;
    else if ((u16)(frames - 3300) < 300)
        var = 1;
    InitDebugGameTimeStage(var);

    var = 0;
    if (max_RPM <= 64)
    {
        if (max_RPM >= 50 && max_RPM < 100)
            var = -1;
        else if (max_RPM >= 100 && max_RPM < 150)
            var = -2;
        else if (max_RPM >= 150 && max_RPM < 200)
            var = -3;
        else if (max_RPM >= 200 && max_RPM < 250)
            var = -4;
        else if (max_RPM >= 250 && max_RPM < 300)
            var = -5;
        else if (max_RPM >= 350 && max_RPM < 400)
            var = -6;
        else if (max_RPM >= 400 && max_RPM < 450)
            var = -7;
        else if (max_RPM >= 500 && max_RPM < 550)
            var = -8;
        else if (max_RPM >= 550 && max_RPM < 600)
            var = -9;
        else if (max_RPM >= 600)
            var = -10;
    }
    InitDebugMaxRPMStage(var);
}

static void HandleBlenderPrintMessageInstant(void)
{
    gBerryBlenderData->field_AA = 0;
    Menu_DrawStdWindowFrame(23, 8, 28, 13);
    Blender_PrintMessageInstant(sBlenderTextYesNoTerminating, 0x50, 25, 9);
    Blender_PrintMessageInstant(sBlenderYesNoCursor, 0x60, 24, 9 + gBerryBlenderData->field_AA * 2);
}

static void HandleBlenderPrintMessageInstantInitialize(u8 value)
{
    gBerryBlenderData->field_AA = value;
    Blender_PrintMessageInstant(sBlenderYesNoCursor, 0x60, 24, 9 + gBerryBlenderData->field_AA * 2);
    Blender_PrintMessageInstant(sBlenderYesNoBlank, 0x62, 24, 9 + ((gBerryBlenderData->field_AA ^ 1) * 2));
}

static void HandleStateRyBlender(void)
{
    u8 i;
    u8 multiplayerID; // unused

    SetAffineSrc();
    multiplayerID = GetMultiplayerId();
    switch (gBerryBlenderData->field_6F)
    {
    case 1:
        ClearLinkCallback();
        m4aMPlayTempoControl(&gMPlayInfo_BGM, 256);
        for (i = 0; i < gSpecialVar_0x8004; i++)
        {
            DestroyTask(gBerryBlenderData->field_148[i]);
        }
        gBerryBlenderData->field_6F++;
        break;
    case 2:
        gBerryBlenderData->field_56 -= 32;
        if (gBerryBlenderData->field_56 <= 0)
        {
            gBerryBlenderData->field_56 = 0;
            if (gReceivedRemoteLinkPlayers != 0)
                gBerryBlenderData->field_6F++;
            else
                gBerryBlenderData->field_6F = 5;
            gBerryBlenderData->field_0 = 0;
            m4aMPlayStop(&gMPlayInfo_SE2);
        }
        Blender_ControlHitPitch();
        break;
    case 3:
        if (/*multiplayerID != 0*/ GetMultiplayerId() != 0)
            gBerryBlenderData->field_6F++;
        else if (IsLinkTaskFinished())
        {
            gBerryBlenderData->field_1BC = gBerryBlenderData->gameFrameTime;
            gBerryBlenderData->field_1C0 = gBerryBlenderData->max_RPM;
            SendBlock(0, &gBerryBlenderData->field_1BC, 40);
            gBerryBlenderData->field_6F++;
        }
        break;
    case 4:
        if (GetBlockReceivedStatus())
        {
            u32* ptr = ((u32*)(&gBlockRecvBuffer[0][0]));
            gBerryBlenderData->max_RPM = gBlockRecvBuffer[0][2];
            gBerryBlenderData->gameFrameTime = *ptr;
            gBerryBlenderData->field_6F++;
            ResetBlockReceivedFlags();
        }
        break;
    case 5:
        if (Blender_PrintBlendingRanking())
            gBerryBlenderData->field_6F++;
        break;
    case 6:
        if (Blender_PrintBlendingResults())
        {
            if (gInGameOpponentsNo == 0)
                IncrementGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS);
            else
                IncrementGameStat(GAME_STAT_POKEBLOCKS);
            gBerryBlenderData->field_6F++;
        }
        break;
    case 7:
        gBerryBlenderData->field_6F++;
        Blender_PrintMessage(sBlenderTextBlendAnotherBerryPrompt, 100, 2, 15);
        break;
    case 8:
        if (Blender_UpdateWindowText())
            gBerryBlenderData->field_6F++;
        break;
    case 9:
        gBerryBlenderData->field_AA = 0;
        HandleBlenderPrintMessageInstant();
        gBerryBlenderData->field_6F++;
        break;
    case 10:
        if (JOY_NEW(DPAD_UP))
        {
            if (gBerryBlenderData->field_AA != 0)
                PlaySE(SE_SELECT);
            HandleBlenderPrintMessageInstantInitialize(0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            if (gBerryBlenderData->field_AA != 1)
                PlaySE(SE_SELECT);
            HandleBlenderPrintMessageInstantInitialize(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlenderData->field_6F++;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlenderData->field_6F++;
            HandleBlenderPrintMessageInstantInitialize(1);
        }
        break;
    case 11:
        gSendCmd[0] = 0x2FFF;
        if (gBerryBlenderData->field_AA == 0)
        {
            if (IsBagPocketNonEmpty(BAG_BERRIES) == FALSE) // is empty
            {
                gBerryBlenderData->field_7C = 2;
                gSendCmd[1] = 0x9999;
            }
            else if (GetFirstFreePokeblockSlot() == -1)
            {
                gBerryBlenderData->field_7C = 3;
                gSendCmd[1] = 0xAAAA;
            }
            else
            {
                gBerryBlenderData->field_7C = 0;
                gSendCmd[1] = 0x7779;
            }
            gBerryBlenderData->field_6F++;
        }
        else
        {
            gBerryBlenderData->field_7C = 1;
            gSendCmd[1] = 0x8888;
            gBerryBlenderData->field_6F++;
        }
        break;
    case 12:
        if (gInGameOpponentsNo)
        {
            SetMainCallback2(MainCallbackBlenderTextOutOf);
            gBerryBlenderData->field_6F = 0;
            gBerryBlenderData->field_0 = 0;
        }
        else
        {
            Blender_PrintMessage(sBlenderTextLinkStandby, 100, 2, 15);
            gBerryBlenderData->field_6F++;
        }
        break;
    case 13:
        if (Blender_UpdateWindowText())
        {
            SetMainCallback2(CB2_CheckPlayAgainLocal);
            gBerryBlenderData->field_6F = 0;
            gBerryBlenderData->field_0 = 0;
        }
        break;
    }
    RestoreBgCoords();
    SetMaxRPM(gBerryBlenderData->field_56);
    UpdateBlenderCenter();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

bool8 LinkPlayAgainHandleSaving(void)
{
    switch (gBerryBlenderData->field_1C4)
    {
    case 0:
        Link_SetSendBlockCallback();
        gBerryBlenderData->field_1C4 = 1;
        gBerryBlenderData->framesToWait = 0;
        break;
    case 1:
        if (IsLinkTaskFinished())
        {
            gBerryBlenderData->field_1C4++;
            gSoftResetDisabled = TRUE;
        }
        break;
    case 2:
        SaveForLink();
        gBerryBlenderData->field_1C4++;
        gBerryBlenderData->framesToWait = 0;
        break;
    case 3:
        if (++gBerryBlenderData->framesToWait == 10)
        {
            Link_SetSendBlockCallback();
            gBerryBlenderData->field_1C4++;
        }
        break;
    case 4:
        if (IsLinkTaskFinished())
        {
            if (SaveForLink_Continue())
                gBerryBlenderData->field_1C4 = 5;
            else
            {
                gBerryBlenderData->framesToWait = 0;
                gBerryBlenderData->field_1C4 = 3;
            }
        }
        break;
    case 5:
        gBerryBlenderData->field_1C4++;
        gBerryBlenderData->framesToWait = 0;
        break;
    case 6:
        if (++gBerryBlenderData->framesToWait > 5)
        {
            gSoftResetDisabled = FALSE;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void CB2_CheckPlayAgainLocal(void)
{
    switch (gBerryBlenderData->field_6F)
    {
    case 0:
        if (gBerryBlenderData->field_70[0] == 0x2222)
            gBerryBlenderData->field_6F = 5;
        else if (gBerryBlenderData->field_70[0] == 0x1111)
        {
            if (gBerryBlenderData->field_78 == 0x9999)
                gBerryBlenderData->field_6F = 2;
            else if (gBerryBlenderData->field_78 == 0xAAAA)
                gBerryBlenderData->field_6F = 1;
            else
                gBerryBlenderData->field_6F = 5;
        }
        break;
    case 1:
        gBerryBlenderData->field_6F = 3;
        Menu_EraseWindowRect(23, 8, 28, 13);
        StringCopy(gStringVar4, gLinkPlayers[gBerryBlenderData->field_7A].name);
        StringAppend(gStringVar4, sBlenderTextOtherCaseIsFull);
        Blender_PrintMessage(gStringVar4, 100, 2, 15);
        break;
    case 2:
        gBerryBlenderData->field_6F++;
        Menu_EraseWindowRect(23, 8, 28, 13);
        StringCopy(gStringVar4, gLinkPlayers[gBerryBlenderData->field_7A].name);
        StringAppend(gStringVar4, sBlenderTextNoBerriesForBlend);
        Blender_PrintMessage(gStringVar4, 100, 2, 15);
        break;
    case 3:
        if (Blender_UpdateWindowText())
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_6F++;
        }
        break;
    case 4:
        if (++gBerryBlenderData->framesToWait > 60)
            gBerryBlenderData->field_6F = 5;
        break;
    case 5:
        Blender_PrintMessageInstant(sBlenderTextSaving, 0x66, 2, 15);
        Link_SetSendBlockCallback();
        gBerryBlenderData->field_6F++;
        break;
    case 6:
        if (IsLinkTaskFinished())
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_6F++;
            gBerryBlenderData->field_1C4 = 0;
        }
        break;
    case 7:
        if (LinkPlayAgainHandleSaving())
        {
            PlaySE(SE_SAVE);
            gBerryBlenderData->field_6F++;
        }
        break;
    case 8:
        gBerryBlenderData->field_6F++;
        Link_SetSendBlockCallback();
        break;
    case 9:
        if (IsLinkTaskFinished())
        {
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gBerryBlenderData->field_6F++;
        }
        break;
    case 10:
        if (!gPaletteFade.active)
        {
            if (gBerryBlenderData->field_70[0] == 0x2222)
                SetMainCallback2(DoBerryBlending);
            else
            {
                gBerryBlenderData->framesToWait = 0;
                gBerryBlenderData->field_6F++;
            }
        }
        break;
    case 11:
        if (++gBerryBlenderData->framesToWait > 30)
        {
            SetCloseLinkCallback();
            gBerryBlenderData->field_6F++;
        }
        break;
    case 12:
        if (gReceivedRemoteLinkPlayers == 0)
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        break;
    }

    UpdateBlenderCenter();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void MainCallbackBlenderTextOutOf(void)
{
    switch (gBerryBlenderData->field_6F)
    {
    case 0:
        if (gBerryBlenderData->field_7C < 2)
            gBerryBlenderData->field_6F = 9;
        if (gBerryBlenderData->field_7C == 2)
            gBerryBlenderData->field_6F = 2;
        if (gBerryBlenderData->field_7C == 3)
            gBerryBlenderData->field_6F =1;
        break;
    case 1:
        gBerryBlenderData->field_6F = 3;
        Menu_EraseWindowRect(23, 8, 28, 13);
        Blender_PrintMessage(sBlenderTextCaseIsFull, 100, 2, 15);
        break;
    case 2:
        gBerryBlenderData->field_6F++;
        Menu_EraseWindowRect(23, 8, 28, 13);
        Blender_PrintMessage(sBlenderTextOutOfBerries, 100, 2, 15);
        break;
    case 3:
        if (Blender_UpdateWindowText())
            gBerryBlenderData->field_6F = 9;
        break;
    case 9:
        BeginFastPaletteFade(3);
        gBerryBlenderData->field_6F++;
        break;
    case 10:
        if (!gPaletteFade.active)
        {
            if (gBerryBlenderData->field_7C == 0)
                SetMainCallback2(DoBerryBlending);
            else
                SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        }
        break;
    }

    UpdateBlenderCenter();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void UpdateBlenderCenter(void)
{
    if (gReceivedRemoteLinkPlayers)
    {
        if (gRecvCmds[0][0] == 0x2FFF)
        {
            if (gRecvCmds[1][0] == 0x1111)
            {
                switch (gRecvCmds[2][0])
                {
                case 0x8888:
                    gBerryBlenderData->field_78 = 0x8888;
                    gBerryBlenderData->field_7A = gRecvCmds[3][0];
                    break;
                case 0x9999:
                    gBerryBlenderData->field_78 = 0x9999;
                    gBerryBlenderData->field_7A = gRecvCmds[3][0];
                    break;
                case 0xAAAA:
                    gBerryBlenderData->field_78 = 0xAAAA;
                    gBerryBlenderData->field_7A = gRecvCmds[3][0];
                    break;
                }
                gBerryBlenderData->field_70[0] = 0x1111;
            }
            else if (gRecvCmds[1][0] == 0x2222)
                gBerryBlenderData->field_70[0] = 0x2222;
        }
        if (GetMultiplayerId() == 0 && gBerryBlenderData->field_70[0] != 0x1111 && gBerryBlenderData->field_70[0] != 0x2222)
        {
            u8 i;
            for (i = 0; i < GetLinkPlayerCount(); i++)
            {
                if (gRecvCmds[0][i] == 0x2FFF)
                {
                    switch (gRecvCmds[1][i])
                    {
                    case 0x8888:
                        gBerryBlenderData->field_70[i] = 0x8888;
                        break;
                    case 0x7779:
                        gBerryBlenderData->field_70[i] = 0x7779;
                        break;
                    case 0x9999:
                        gBerryBlenderData->field_70[i] = 0x9999;
                        break;
                    case 0xAAAA:
                        gBerryBlenderData->field_70[i] = 0xAAAA;
                        break;
                    }
                }
            }
            for (i = 0; i < GetLinkPlayerCount(); i++)
            {
                if (gBerryBlenderData->field_70[i] == 0)
                    break;
            }
            if (i == GetLinkPlayerCount())
            {
                for (i = 0; i < GetLinkPlayerCount(); i++)
                {
                    if (gBerryBlenderData->field_70[i] != 0x7779)
                        break;
                }
                gSendCmd[0] = 0x2FFF;
                if (i == GetLinkPlayerCount())
                    gSendCmd[1] = 0x2222;
                else
                {
                    gSendCmd[1] = 0x1111;
                    gSendCmd[2] = gBerryBlenderData->field_70[i];
                    gSendCmd[3] = i;
                }
            }
        }
    }
}

static void HandleBgAffineSet(struct BgAffineDstData *dest)
{
    struct BgAffineSrcData affineSrc;
    affineSrc.texX = 30720;
    affineSrc.texY = 20480;
    affineSrc.scrX = 120 - gBerryBlenderData->field_144;
    affineSrc.scrY = 80 - gBerryBlenderData->field_146;
    affineSrc.sx = gBerryBlenderData->field_142;
    affineSrc.sy = gBerryBlenderData->field_142;
    affineSrc.alpha = gBerryBlenderData->arrowPos;
    BgAffineSet(&affineSrc, dest, 1);
}

static void SetAffineSrc(void)
{
    gBerryBlenderData->field_58 = gBerryBlenderData->arrowPos;
    gBerryBlenderData->arrowPos += gBerryBlenderData->field_56;
    HandleBgAffineSet(&gBerryBlenderData->field_168);
}

static void InitGlyphOffset(void)
{
    REG_BG2PA = gBerryBlenderData->field_168.pa;
    REG_BG2PB = gBerryBlenderData->field_168.pb;
    REG_BG2PC = gBerryBlenderData->field_168.pc;
    REG_BG2PD = gBerryBlenderData->field_168.pd;
    REG_BG2X = gBerryBlenderData->field_168.dx;
    REG_BG2Y = gBerryBlenderData->field_168.dy;
}

static void InitField146(void)
{
    REG_BG1HOFS = gBerryBlenderData->field_144;
    REG_BG1VOFS = gBerryBlenderData->field_146;
    REG_BG0HOFS = gBerryBlenderData->field_144;
    REG_BG0VOFS = gBerryBlenderData->field_146;
}

void SpriteCB_Particle(struct Sprite* sprite)
{
    sprite->data[2] += sprite->data[0];
    sprite->data[3] += sprite->data[1];
    sprite->x2 = sprite->data[2] / 8;
    sprite->y2 = sprite->data[3] / 8;
    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void CreateParticleSprites(void)
{
    s32 limit = (Random() % 2) + 1;
    s32 i;

    for (i = 0; i < limit; i++)
    {
        u16 rand;
        s32 x, y;
        u8 spriteID;

        rand = gBerryBlenderData->arrowPos + (Random() % 20);

        x = gSineTable[(rand & 0xFF) + 64] / 4;
        y = gSineTable[(rand & 0xFF)] / 4;

        spriteID = CreateSprite(&sBlenderParticlesSpriteTemplate, x + 120, y + 80, 1);
        gSprites[spriteID].data[0] = 16 - (Random() % 32);
        gSprites[spriteID].data[1] = 16 - (Random() % 32);

        gSprites[spriteID].callback = SpriteCB_Particle;
    }
}

static void SpriteCB_ScoreSymbol(struct Sprite* sprite)
{
    sprite->data[0]++;
    sprite->y2 = -(sprite->data[0] / 3);
    if (sprite->animEnded)
        DestroySprite(sprite);
}

void SpriteCB_ScoreSymbolBest(struct Sprite* sprite)
{
    sprite->data[0]++;
    sprite->y2 = -(sprite->data[0] * 2);
    if (sprite->y2 < -12)
        sprite->y2 = -12;
    if (sprite->animEnded)
        DestroySprite(sprite);
}

void Blender_SetBankBerryData(u8 bank, u16 itemID)
{
    gBerryBlenderData->chosenItemID[bank] = itemID;
    Blender_CopyBerryData(&gBerryBlenderData->blendedBerries[bank], itemID);
}

void Task_BerryBlenderDebug(u8 taskID)
{
    struct Task* task = &gTasks[taskID];
    if (gReceivedRemoteLinkPlayers)
    {
        s32 i;
        if (GetMultiplayerId() == 0)
        {
            if (++task->data[0] > 120)
                task->data[0] = 0;
            if (task->data[0] == 100)
            {
                Text_EraseWindowRect((struct Window *)&gBerryBlenderData->field_4, 0, 0, 16, 20);
                Menu_DrawStdWindowFrame(4, 4, 10, 12);
                for (i = 0; i < 3; i++)
                {
                    if (gLinkPlayers[i + 1].trainerId != 0)
                        Blender_PrintMessageInstant(&sBlenderResultsText[i * 6], 100 + (i * 10), 5, (2 * i) + 5);
                    Menu_DrawStdWindowFrame(0, 13, 29, 19);
                    Blender_PrintMessageInstant(sBlenderTextPressAToStart, 0x8C, 1, 15);
                }
            }
            if (JOY_NEW(A_BUTTON))
            {
                Link_SendAcknowledge();
                DestroyTask(taskID);
            }
        }
        else
        {
            if (task->data[0] == 10)
                Blender_PrintMessageInstant(sBlenderTextPleaseWait, 100, 3, 10);
            if (++task->data[0] > 120)
                task->data[0] = 0;
            if (sLinkDisconnectRequested > 4 && gReceivedRemoteLinkPlayers == 1)
                DestroyTask(taskID);
        }
    }
}

static u8 Blender_UpdateWindowText(void)
{
    return Text_UpdateWindow((struct Window *)&gBerryBlenderData->field_4);
}

static void Blender_PrintMessage(const u8 *text, u16 glyphOffset, u8 left, u8 top)
{
    Contest_StartTextPrinter((struct Window *)&gBerryBlenderData->field_4, text, gMenuTextTileOffset + glyphOffset, left, top);
}

static void Blender_PrintMessageInstant(const u8 *text, u16 glyphOffset, u8 left, u8 top)
{
    Text_InitWindowAndPrintText((struct Window *)&gBerryBlenderData->field_4, text, gMenuTextTileOffset + glyphOffset, left, top);
}

static void Blender_DrawWindowAndPrintMessage(const u8 *text, u16 glyphOffset, u8 left, u8 top, u8 right, u8 bottom)
{
    Menu_DrawStdWindowFrame(left, top, right, bottom);
    Text_InitWindowAndPrintText((struct Window *)&gBerryBlenderData->field_4, text, gMenuTextTileOffset + glyphOffset, left + 1, top + 1);
}

static void SpriteCB_CountdownNumber(struct Sprite* sprite)
{
    switch (sprite->data[0])
    {
    case 0:
        sprite->data[1] += 8;
        if (sprite->data[1] > 88)
        {
            sprite->data[1] = 88;
            sprite->data[0]++;
            PlaySE(SE_BALL_BOUNCE_1);
        }
        break;
    case 1:
        sprite->data[2] += 1;
        if (sprite->data[2] > 20)
        {
            sprite->data[0]++;
            sprite->data[2] = 0;
        }
        break;
    case 2:
        sprite->data[1] += 4;
        if (sprite->data[1] > 176)
        {
            if (++sprite->data[3] == 3)
            {
                DestroySprite(sprite);
                CreateSprite(&sBlenderStartSpriteTemplate, 120, -20, 2);
            }
            else
            {
                sprite->data[0] = 0;
                sprite->data[1] = -16;
                StartSpriteAnim(sprite, sprite->data[3]);
            }
        }
        break;
    }
    sprite->y2 = sprite->data[1];
}

static void SpriteCB_Start(struct Sprite* sprite)
{
    switch (sprite->data[0])
    {
    case 0:
        sprite->data[1] += 8;
        if (sprite->data[1] > 92)
        {
            sprite->data[1] = 92;
            sprite->data[0]++;
            PlaySE(SE_PIN);
        }
        break;
    case 1:
        sprite->data[2] += 1;
        if (sprite->data[2] > 20)
            sprite->data[0]++;
        break;
    case 2:
        sprite->data[1] += 4;
        if (sprite->data[1] > 176)
        {
            gBerryBlenderData->field_0++;
            DestroySprite(sprite);
        }
        break;
    }
    sprite->y2 = sprite->data[1];
}

static void InitField140(u16 a0, u16 a1)
{
    if (gBerryBlenderData->field_140 < a0)
    {
        gBerryBlenderData->field_140 += 2;
        HandleStateLendingResults(gBerryBlenderData->field_140, a1);
    }
}

static void HandleStateLendingResults(u16 a0, u16 a1)
{
    s32 var1, var2, var3, var4;
    u16* vram;

    vram = (u16*)(VRAM + 0x6000);
    var1 = (a0 * 64) / a1;
    var2 = var1 / 8;
    for (var4 = 0; var4 < var2; var4++)
    {
        vram[11 + var4] = 0x80E9;
        vram[43 + var4] = 0x80F9;
    }
    var3 = var1 % 8;
    if (var3 != 0)
    {
        vram[11 + var4] = var3 - 0x7F1F;
        vram[43 + var4] = var3 - 0x7F0F;
        var4++;
    }
    for (; var4 < 8; var4++)
    {
        vram[11 + var4] = 0x80E1;
        vram[43 + var4] = 0x80E1 + 16;
    }
}

static u32 GetPalAdders(u16 a0)
{
    return 360000 * a0 / 0x10000;
}

static void SetMaxRPM(u16 a0)
{
    u8 i;
    u8 palAdders[5];

    u32 var = GetPalAdders(a0);
    if (gBerryBlenderData->max_RPM < var)
        gBerryBlenderData->max_RPM = var;
    for (i = 0; i < 5; i++)
    {
        palAdders[i] = var % 10;
        var /= 10;
    }
    *((u16*)(VRAM + 0x6458)) = palAdders[4] + 0x8072;
    *((u16*)(VRAM + 0x645A)) = palAdders[3] + 0x8072;
    *((u16*)(VRAM + 0x645C)) = palAdders[2] + 0x8072;
    *((u16*)(VRAM + 0x6460)) = palAdders[1] + 0x8072;
    *((u16*)(VRAM + 0x6462)) = palAdders[0] + 0x8072;
}

static void ShakeBgCoordForHit(s16* a0, u16 a1)
{
    if (*a0 == 0)
        *a0 = (Random() % a1) - (a1 / 2);
}

static void RestoreBgCoord(s16* a0)
{
    if (*a0 < 0 )
        (*a0)++;
    if (*a0 > 0 )
        (*a0)--;
}

static void RestoreBgCoords(void)
{
    RestoreBgCoord(&gBerryBlenderData->field_144);
    RestoreBgCoord(&gBerryBlenderData->field_146);
}

static void BlenderLandShakeBgCoord(s16* a0, u16 a1)
{
    s32 var;
    if (a1 < 10)
        var = 16;
    else
        var = 8;
    if (*a0 == 0)
        *a0 = (Random() % var) - (var / 2);
    else
    {
        if (*a0 < 0)
            (*a0)++;
        if (*a0 > 0)
            (*a0)--;
    }
}

static bool8 UpdateBlenderLandScreenShake(void)
{
    if (gBerryBlenderData->framesToWait == 0)
    {
        gBerryBlenderData->field_144 = 0;
        gBerryBlenderData->field_146 = 0;
    }
    gBerryBlenderData->framesToWait++;
    BlenderLandShakeBgCoord(&gBerryBlenderData->field_144, gBerryBlenderData->framesToWait);
    BlenderLandShakeBgCoord(&gBerryBlenderData->field_146, gBerryBlenderData->framesToWait);
    if (gBerryBlenderData->framesToWait == 20)
    {
        gBerryBlenderData->field_144 = 0;
        gBerryBlenderData->field_146 = 0;
        return TRUE;
    }
    else
        return FALSE;
}

static void SetDummyAffineAnimTableInitialize(struct Sprite* sprite)
{
   sprite->x2 = -(gBerryBlenderData->field_144);
   sprite->y2 = -(gBerryBlenderData->field_146);
}

/*static*/ void Blender_TrySettingRecord(void)
{
    if (gSaveBlock1.berryBlenderRecords[gBerryBlenderData->playersNo - 2] < gBerryBlenderData->max_RPM)
        gSaveBlock1.berryBlenderRecords[gBerryBlenderData->playersNo - 2] = gBerryBlenderData->max_RPM;
}

bool8 Blender_PrintBlendingResults(void)
{
    u8 flavours[6];
    u8 text[20];
    u8 *textPtr;
    u16 berryIDs[4];
    u16 i, place, seconds, minutes;
    struct Pokeblock pokeblock;

    switch (gBerryBlenderData->field_0)
    {
    case 0:
        gBerryBlenderData->field_0++;
        gBerryBlenderData->framesToWait = 17;
        break;
    case 1:
        gBerryBlenderData->framesToWait -= 10;
        if (gBerryBlenderData->framesToWait < 0)
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        break;
    case 2:
        if (++gBerryBlenderData->framesToWait > 20)
        {
            for (i = 0; i < 3; i++)
                DestroySprite(&gSprites[gBerryBlenderData->scoreIconIDs[i]]);
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        break;
    case 3:
        {
            Menu_DrawStdWindowFrame(4, 2, 25, 17);
            Blender_PrintMessageInstant(sBlenderTextResultsOfBlending, 100, 12, 3);
            for (i = 0; i < gBerryBlenderData->playersNo; i++)
            {
                place = gBerryBlenderData->playerPlaces[i];
                ConvertIntToDecimalStringN(gBerryBlenderData->stringVar, i + 1, 0, 1);
                StringAppend(gBerryBlenderData->stringVar, sBlenderComma);
                StringAppend(gBerryBlenderData->stringVar, gLinkPlayers[place].name);
                Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 124 + (i * 36), 7,
                    sBlenderResultRowStart[gBerryBlenderData->playersNo] + (i * sBlenderResultRowStep[gBerryBlenderData->playersNo]));

                StringCopy(gBerryBlenderData->stringVar, gBerryBlenderData->blendedBerries[place].name);
                StringAppend(gBerryBlenderData->stringVar, sBlenderBerrySuffix);
                Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 144 + (i * 36), 17,
                    sBlenderResultRowStart[gBerryBlenderData->playersNo] + (i * sBlenderResultRowStep[gBerryBlenderData->playersNo]));
            }
            i = 4;
            Blender_PrintMessageInstant(sBlenderTextMaxSpeed, 124 + (i * 36), 6, 13);
            ConvertIntToDecimalStringN(gBerryBlenderData->stringVar, gBerryBlenderData->max_RPM / 100, 1, 3);
            StringAppend(gBerryBlenderData->stringVar, sBlenderComma);
            ConvertIntToDecimalStringN(text, gBerryBlenderData->max_RPM % 100, 2, 2);
            StringAppend(gBerryBlenderData->stringVar, text);
            StringAppend(gBerryBlenderData->stringVar, sBlenderTextRPM);
            Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 124 + (i * 36) + 14, 14, 13);

            Blender_PrintMessageInstant(sBlenderTextRequiredTime, 124 + (i * 36) + 34, 6, 15);
            seconds = (gBerryBlenderData->gameFrameTime / 60) % 60;
            minutes = gBerryBlenderData->gameFrameTime / 3600;
            ConvertIntToDecimalStringN(gBerryBlenderData->stringVar, minutes, 2, 2);
            textPtr = StringAppend(gBerryBlenderData->stringVar, sBlenderTextMin);
            ConvertIntToDecimalStringN(textPtr, seconds, 2, 2);
            StringAppend(gBerryBlenderData->stringVar, sBlenderTextSec);
            Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 124 + (i * 36) + 46, 14, 15);

            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        break;
    case 4:
        if (JOY_NEW(A_BUTTON))
            gBerryBlenderData->field_0++;
        break;
    case 5:
        Menu_EraseScreen();
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlenderData->chosenItemID[i] != 0)
                berryIDs[i] = gBerryBlenderData->chosenItemID[i] - 133;
        }
        InitPlayersNo();
        Blender_CalculatePokeblock(gBerryBlenderData->blendedBerries, &pokeblock, gBerryBlenderData->playersNo, flavours, gBerryBlenderData->max_RPM);
        Blender_PrintMadePokeblockString(&pokeblock, gBerryBlenderData->stringVar);
        CreateTask(Task_PlayPokeblockFanfare, 6);
        Blender_PrintMessage(gBerryBlenderData->stringVar, 100, 2, 15);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        GivePokeblock(&pokeblock);
        gBerryBlenderData->field_0++;
        break;
    case 6:
        if (Blender_UpdateWindowText())
        {
            Blender_TrySettingRecord();
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void Blender_PrintMadePokeblockString(struct Pokeblock* pokeblock, u8* dst)
{
    u8 text[12];
    u8 flavourLvl, feel;

    dst[0] = EOS;
    StringCopy(dst, gPokeblockNames[pokeblock->color]);
    StringAppend(dst, sBlenderTextPokeBlockMade);
    StringAppend(dst, sBlenderNewLine0);

    flavourLvl = GetHighestPokeblocksFlavorLevel(pokeblock);
    feel = GetPokeblocksFeel(pokeblock);

    StringAppend(dst, sBlenderTextBlockLevelIs);
    ConvertIntToDecimalStringN(text, flavourLvl, 0, 3);
    StringAppend(dst, text);

    StringAppend(dst, sBlenderTextBlockFeelIs);
    ConvertIntToDecimalStringN(text, feel, 0, 3);
    StringAppend(dst, text);

    StringAppend(dst, sBlenderTextPeriod);
    StringAppend(dst, sBlenderTextSeparator);
}

static void Blender_SortBasedOnPoints(u8* places, u8 playersNum, u32* scores)
{
    s32 i, j;
    for (i = 0; i < playersNum; i++)
    {
        for (j = 0; j < playersNum; j++)
        {
            if (scores[places[i]] > scores[places[j]])
            {
                u8 temp = places[i];
                places[i] = places[j];
                places[j] = temp;
            }
        }
    }
}

static void Blender_SortScores(void)
{
    u8 i;
    u8 places[4];
    u32 points[4];

    for (i = 0; i < gBerryBlenderData->playersNo; i++)
        places[i] = i;
    for (i = 0; i < gBerryBlenderData->playersNo; i++)
    {
        points[i] = 1000000 * gBerryBlenderData->scores[i][BLENDER_SCORE_BEST];
        points[i] += 1000 * gBerryBlenderData->scores[i][BLENDER_SCORE_GOOD];
        points[i] += 1000 - gBerryBlenderData->scores[i][BLENDER_SCORE_MISS];
    }
    Blender_SortBasedOnPoints(places, gBerryBlenderData->playersNo, points);
    for (i = 0; i < gBerryBlenderData->playersNo; i++)
        gBerryBlenderData->playerPlaces[i] = places[i];
}

static bool8 Blender_PrintBlendingRanking(void)
{
    u16 i, scoreType;
    u16 place;
    switch (gBerryBlenderData->field_0)
    {
    case 0:
        gBerryBlenderData->field_0++;
        gBerryBlenderData->framesToWait = 255;
        break;
    case 1:
        gBerryBlenderData->framesToWait -= 10;
        if (gBerryBlenderData->framesToWait < 0)
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        break;
    case 2:
        if (++gBerryBlenderData->framesToWait > 20)
        {
            gBerryBlenderData->framesToWait = 0;
            gBerryBlenderData->field_0++;
        }
        break;
    case 3:
        Menu_DrawStdWindowFrame(4, 2, 25, 17);
        Blender_PrintMessageInstant(sBlenderTextRanking, 100, 12, 3);

        gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_BEST] = CreateSprite(&sBlenderScoreSymbolsSpriteTemplate, 128, 52, 0);
        StartSpriteAnim(&gSprites[gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_BEST]], 3);
        gSprites[gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_BEST]].callback = SpriteCallbackDummy;

        gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_GOOD] = CreateSprite(&sBlenderScoreSymbolsSpriteTemplate, 160, 52, 0);
        gSprites[gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_GOOD]].callback = SpriteCallbackDummy;

        gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_MISS] = CreateSprite(&sBlenderScoreSymbolsSpriteTemplate, 192, 52, 0);
        StartSpriteAnim(&gSprites[gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_MISS]], 1);
        gSprites[gBerryBlenderData->scoreIconIDs[BLENDER_SCORE_MISS]].callback = SpriteCallbackDummy;

        Blender_SortScores();

        for (i = 0; i < gBerryBlenderData->playersNo; i++)
        {
            place = gBerryBlenderData->playerPlaces[i];
            ConvertIntToDecimalStringN(gBerryBlenderData->stringVar, i + 1, 0, 1);
            StringAppend(gBerryBlenderData->stringVar, sBlenderComma);
            StringAppend(gBerryBlenderData->stringVar, gLinkPlayers[place].name);
            Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 124 + ((i * 20) * 2), 5,
                8 + (i * sBlenderRankRowStep[gBerryBlenderData->playersNo]));
            for (scoreType = 0; scoreType < 3; scoreType++)
            {
                ConvertIntToDecimalStringN(gBerryBlenderData->stringVar, gBerryBlenderData->scores[place][scoreType], 1, 3);
                Blender_PrintMessageInstant(gBerryBlenderData->stringVar, 124 + (((i * 20) + 9 + (scoreType * 3)) * 2), 14 + (scoreType * 4),
                    8 + (i * sBlenderRankRowStep[gBerryBlenderData->playersNo]));
            }
        }
        gBerryBlenderData->framesToWait = 0;
        gBerryBlenderData->field_0++;
        break;
    case 4:
        if (++gBerryBlenderData->framesToWait > 20)
            gBerryBlenderData->field_0++;
        break;
    case 5:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlenderData->field_0++;
        }
        break;
    case 6:
        gBerryBlenderData->field_0 = 0;
        return TRUE;
    }
    return FALSE;
}

// debug menu goes here

void ShowBerryBlenderDebug(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    SetVBlankCallback(VBlankCB1_BerryBlender);
    Text_LoadWindowTemplate(6);
    InitMenuWindow(6);
    SeedRng(gMain.vblankCounter1);
    REG_DISPCNT = 0x1540;
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    sBlenderDebug.BPM = 8000;
    sBlenderDebug.field_10++;
    SetMainCallback2(HandleRunTasks);
}

// Partially fixes the clipping on longer names.
#  define BLENDER_DEBUG_BERRY_LEN 6

static void BlenderDebug_PrintBerryData(void)
{
    u8 text[128];
    u8 i;

    StringCopy(text, sBlenderTextBPM);
    Menu_PrintText(text, 2, 0);

    ConvertIntToDecimalStringN(text, sBlenderDebug.BPM / 100, 2, 3);
    Menu_PrintText(text, 6, 0);

    for (i = 0; i < 4; i++)
    {
        u8 var;

        if (sBlenderDebug.cursorPos == i)
        {
            text[0] = 0xEF;
            CopyItemName(sBlenderDebug.berries[i] + 133, &text[1]);
        }
        else
        {
            CopyItemName(sBlenderDebug.berries[i] + 133, &text[0]);
            text[BLENDER_DEBUG_BERRY_LEN] = CHAR_SPACE;
            text[BLENDER_DEBUG_BERRY_LEN + 1] = EOS;
        }
        var = (i * 3) + 3;
        Menu_PrintText(text, 2, var);

        ConvertIntToDecimalStringN(&text[0], gBerries[sBlenderDebug.berries[i]].spicy, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToDecimalStringN(&text[3], gBerries[sBlenderDebug.berries[i]].dry, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToDecimalStringN(&text[6], gBerries[sBlenderDebug.berries[i]].sweet, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToDecimalStringN(&text[9], gBerries[sBlenderDebug.berries[i]].bitter, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToDecimalStringN(&text[12], gBerries[sBlenderDebug.berries[i]].sour, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToDecimalStringN(&text[15], gBerries[sBlenderDebug.berries[i]].smoothness, 2, 2);

        text[17] = EOS;
        Menu_PrintText(text, BLENDER_DEBUG_BERRY_LEN + 1, var);
    }
    if (sBlenderDebug.pokeblock.color != 0)
    {
        StringCopy(text, gPokeblockNames[sBlenderDebug.pokeblock.color]);
        Menu_PrintText(text, 2, 15);

        ConvertIntToHexStringN(&text[0], sBlenderDebug.spicy, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToHexStringN(&text[3], sBlenderDebug.dry, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToHexStringN(&text[6], sBlenderDebug.sweet, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToHexStringN(&text[9], sBlenderDebug.bitter, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToHexStringN(&text[12], sBlenderDebug.sour, 2, 2);
        StringAppend(text, sBlenderTextSpace);

        ConvertIntToHexStringN(&text[15], sBlenderDebug.feel, 2, 2);

        text[17] = EOS;
        Menu_PrintText(text, BLENDER_DEBUG_BERRY_LEN + 1, 17);
    }
}

static void ConvertIntToHexString(void)
{
    u8 text[70];
    u8 buffer[10];
    u16 i;

    if (sBerryBlenderDebugState == 1)
    {
        u16 j;
        for (j = 0; j < 10; j++)
            gBerryBlenderDebugRunLengths[j] = 0;
        gBerryBlenderDebugRandomSeed = Random();
        sBerryBlenderDebugRun = 0;
        sBerryBlenderDebugState = 2;
        for (i = 0; i < 200; i++)
            gSharedMem[i] = 0;
        sBerryBlenderDebugExpectedBit = 0;
    }
    for (i = 0; i < 100; i++)
    {
        if (((Random() >> 15) & 1) == sBerryBlenderDebugExpectedBit)
            sBerryBlenderDebugRun++;
        else
        {
            u16* ewramPtr = ((u16*)(gSharedMem));
            ewramPtr[sBerryBlenderDebugRunIndex] = sBerryBlenderDebugRun;
            sBerryBlenderDebugRunIndex++;
            sBerryBlenderDebugRun = 0;
            sBerryBlenderDebugExpectedBit ^= 1;
        }
    }
    text[0] = EOS;

    ConvertIntToHexStringN(buffer, gBerryBlenderDebugRandomSeed, 2, 8);
    StringAppend(text, buffer);
    StringAppend(text, sBlenderTextSpace);

    ConvertIntToHexStringN(buffer, sBerryBlenderDebugRun, 2, 8);
    StringAppend(text, buffer);
    StringAppend(text, sBlenderNewLine1);

    if (sBerryBlenderDebugState == 3)
    {
        ConvertIntToHexStringN(buffer, sBerryBlenderDebugRunIndex, 2, 16);
        StringAppend(text, buffer);
        sBerryBlenderDebugState = 0;
    }

    Menu_PrintText(text, 2, 15);
}

static void HandleBlenderDebugCalculatePokeblock(void)
{
    if (JOY_NEW(R_BUTTON))
    {
        sBlenderDebug.BPM += 1000;
        if (sBlenderDebug.BPM > 30000)
            sBlenderDebug.BPM = 1000;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(L_BUTTON))
    {
        sBlenderDebug.BPM -= 1000;
        if (sBlenderDebug.BPM < 0)
            sBlenderDebug.BPM = 30000;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(DPAD_UP))
    {
        sBlenderDebug.cursorPos -= 1;
        if (sBlenderDebug.cursorPos < 0)
            sBlenderDebug.cursorPos = 3;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        sBlenderDebug.cursorPos += 1;
        if (sBlenderDebug.cursorPos > 3)
            sBlenderDebug.cursorPos = 0;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (--sBlenderDebug.berries[sBlenderDebug.cursorPos] < 0)
            sBlenderDebug.berries[sBlenderDebug.cursorPos] = 42;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (++sBlenderDebug.berries[sBlenderDebug.cursorPos] > 42)
            sBlenderDebug.berries[sBlenderDebug.cursorPos] = 0;
        sBlenderDebug.field_10++;
    }
    if (JOY_NEW(A_BUTTON))
    {
        u16 berryIDs[4];
        struct BlenderBerry berries[4];

        u16 i, notEnigma = 0;
        for (i = 0; i < 4; i++)
        {
            if (sBlenderDebug.berries[i] != 42)
            {
                notEnigma++;
                berryIDs[i] = sBlenderDebug.berries[i];
                Blender_CopyBerryData(&berries[i], sBlenderDebug.berries[i] + 133);
            }
            else
                break;
        }
        if (notEnigma > 1)
        {
            BlenderDebug_CalculatePokeblock(berries, &sBlenderDebug.pokeblock, notEnigma, &sBlenderDebug.spicy, sBlenderDebug.BPM);
            sBlenderDebug.field_10++;
        }
        else
            sBlenderDebug.pokeblock.color = 0xFF;
    }
    if (sBlenderDebug.field_10)
    {
        BlenderDebug_PrintBerryData();
        sBlenderDebug.field_10 = 0;
    }
    if (JOY_NEW(SELECT_BUTTON) && sBerryBlenderDebugState == 0)
    {
        sBerryBlenderDebugState++;
        sBerryBlenderDebugRun = 0;
        SeedRng(gMain.vblankCounter1);
    }
    if (sBerryBlenderDebugState != 0)
        ConvertIntToHexString();
}

static void HandleRunTasks(void)
{
    HandleBlenderDebugCalculatePokeblock();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

// debug menu ends
// blender record window begins

void ShowBerryBlenderRecordWindow(void)
{
    u8 text[30];
    s32 i;

    Menu_DrawStdWindowFrame(6, 3, 23, 16);
    Menu_PrintText(sBlenderTextMaxSpeedRecord, 8, 4);
    Menu_PrintText(sBlenderPlayerCountLabels, 8, 9);

    for (i = 0; i < 3; i++)
    {
        u32 record = gSaveBlock1.berryBlenderRecords[i];
        u8* txtPtr = ConvertIntToDecimalStringN(text, record / 100, 1, 3);
        txtPtr = StringAppend(txtPtr, sBlenderComma);
        txtPtr = ConvertIntToDecimalStringN(txtPtr, record % 100, 2, 2);
        StringAppend(txtPtr, sBlenderTextRPM);
        Menu_PrintText(text, 13, i * 2 + 9);
    }
}

static void Task_PlayPokeblockFanfare(u8 taskID)
{
    if (gTasks[taskID].data[0] == 0)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskID].data[0]++;
    }
    if (IsFanfareTaskInactive())
    {
        PlayBGM(gBerryBlenderData->field_178);
        DestroyTask(taskID);
    }
}
