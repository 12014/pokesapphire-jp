#include "global.h"
#include "task.h"
#include "palette.h"
#include "main.h"
#include "menu_helpers.h"
#include "text.h"
#include "text_window.h"
#include "menu.h"
#include "overworld.h"
#include "decompress.h"
#include "data.h"
#include "sprite.h"
#include "item_use.h"
#include "pokeblock.h"
#include "party_menu.h"
#include "strings.h"
#include "string_util.h"
#include "m4a.h"
#include "field_effect.h"
#include "sound.h"
#include "trig.h"
#include "ewram.h"

extern struct MusicPlayerInfo gMPlayInfo_BGM;
extern u8 gPokeblockMonID;
extern s16 gPokeblockGain;

extern const u8 gPokeblockRed_Pal[];
extern const u8 gPokeblockBlue_Pal[];
extern const u8 gPokeblockPink_Pal[];
extern const u8 gPokeblockGreen_Pal[];
extern const u8 gPokeblockYellow_Pal[];
extern const u8 gPokeblockPurple_Pal[];
extern const u8 gPokeblockIndigo_Pal[];
extern const u8 gPokeblockBrown_Pal[];
extern const u8 gPokeblockLiteBlue_Pal[];
extern const u8 gPokeblockOlive_Pal[];
extern const u8 gPokeblockGray_Pal[];
extern const u8 gPokeblockBlack_Pal[];
extern const u8 gPokeblockWhite_Pal[];
extern const u8 gPokeblockGold_Pal[];
extern const u8 gPokeblock_Gfx[];
extern const u8 gBattleEnvironmentTiles_Building[];
extern const u8 gPokeblockFeedingBgTilemap[];
extern const u8 gBattleEnvironmentPalette_BattleTower[];
extern const struct CompressedSpriteSheet gPokeblockDeviceSpriteSheet;
extern const struct CompressedSpritePalette gPokeblockDeviceSpritePalette;

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim001[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim002[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim003[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim004[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim005[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim006[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim007[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim008[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim009[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim010[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim011[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim012[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim013[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim014[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim015[];
static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim016[];
static const union AnimCmd sThrownPokeblockSpriteAnim[];

bool8 IsPokeSpriteNotFlipped(u16 species);

// this file's functions
static void HandleStateThrownPokeblockAnim(void);
static void CalculateMonAnimLength(void);
static void UpdateMonAnim(void);
static u8 CreatePokeblockCaseSpriteForFeeding(void);
static u8 CreatePokeblockSprite(void);
static u8 PokeblockFeed_CreatePokeSprite(struct Pokemon* mon);
static bool8 IsBattleEnvironmentPaletteBattle(struct Pokemon* mon);
static void LaunchPokeblockFeedTask(u8);
static void StartMonJumpForPokeblock(u8);
static void SetSpriteCallbackDummyCleanup(struct Sprite* sprite);
static void Task_PrintAtePokeblockText(u8 taskID);
static void Task_PaletteFadeToReturn(u8 taskID);
static void SetPokeblockFeedSpritePal(u8);
static void DoPokeblockCaseThrowEffect(u8, bool8);
static bool8 InitMonAnimStage(void);
static bool8 IsPokeblockFeedPoke(void);
static bool8 FreePokeSpriteMatrix(void);
void CalculateMonAnimMovement(void);
static void SpriteCB_ThrownPokeblock(struct Sprite* sprite);
static void InitPokeblockFeedAnim(void);

// EWRAM
EWRAM_DATA static struct CompressedSpritePalette sPokeblockFeedSpritePal = {0};

// IWRAM common
struct Sprite* gPokeblockFeedPokeSprite;
u16 gPokeblockFeedMonSpecies;
bool8 gPokeblockMonNotFlipped;
u8 gPokeblockFeedMonSpriteID;
u8 gPokeblockFeedMonNature;
u16 sPokeblockFeedMaxAnimStageTime;
u8 gPokeblockFeedUnused0;
u8 sPokeblockFeedLoadState;
u8 sPokeblockFeedAnimId;
struct Sprite gPokeblockFeedPokeSpriteCopy;
u16 sPokeblockFeedTimer;
s16 sPokeblockFeedAnimData[24];

// rodata

static const u8 sNatureToMonPokeblockAnim[][2] __attribute__((section(".rodata.sPokeblockFeedLayout"))) =
{
    {  0, 0 }, // HARDY
    {  3, 0 }, // LONELY
    {  4, 1 }, // BRAVE
    {  5, 0 }, // ADAMANT
    { 10, 0 }, // NAUGHTY
    { 13, 0 }, // BOLD
    { 15, 0 }, // DOCILE
    { 16, 2 }, // RELAXED
    { 18, 0 }, // IMPISH
    { 19, 0 }, // LAX
    { 20, 0 }, // TIMID
    { 25, 0 }, // HASTY
    { 27, 3 }, // SERIOUS
    { 28, 0 }, // JOLLY
    { 29, 0 }, // NAIVE
    { 33, 4 }, // MODEST
    { 36, 0 }, // MILD
    { 37, 0 }, // QUIET
    { 39, 0 }, // BASHFUL
    { 42, 0 }, // RASH
    { 45, 0 }, // CALM
    { 46, 5 }, // GENTLE
    { 47, 6 }, // SASSY
    { 48, 0 }, // CAREFUL
    { 53, 0 }, // QUIRKY
};

static const s16 sMonPokeblockAnims[][10] __attribute__((section(".rodata.sMonPokeblockAnims"))) =
{
    // HARDY
    {   0,   4,   0,   8,  24,   0,   0,   0,  12,   0},
    {   0,   4,   0,  16,  24,   0,   0,   0,  12,   0},
    {   0,   4,   0,  32,  32,   0,   0,   0,  16,   1},

    // LONELY
    {   0,   3,   6,   0,  48,   0,   0,   0,  24,   1},

    // BRAVE
    {  64,  16, -24,   0,  32,   0,   0,   0,   0,   1},

    // ADAMANT
    {   0,   4,   8,   0,  16,   0,  -8,   0,   0,   0},
    {   0,   0,   0,   0,  16,   0,   0,   0,   0,   0},
    {   0,   4,   8,   0,  16,   0,  -8,   0,   0,   0},
    {   0,   0,   0,   0,  16,   0,   0,   0,   0,   0},
    {   0,   4, -16,   0,   4,   0,  16,   0,   0,   1},

    // NAUGHTY
    {   0,   3,   6,   0,  12,   0,   0,   0,   6,   0},
    {   0,   3,  -6,   0,  12,   0,   0,   0,   6,   0},
    {   0,  16,  16,   0,  45,   1,   0,   0,   0,   1},

    // BOLD
    {   0,  16,   0,  24,  32,   0,   0,   0,  16,   0},
    {   0,  16,   0,  23,  32,   0,   0,   0,  16,   1},

    // DOCILE
    {   0,   0,   0,   0,  80,   0,   0,   0,   0,   1},

    // RELAXED
    {   0,   2,   8,   0,  32,   0,   0,   0,   0,   0},
    {   0,   2,  -8,   0,  32,   0,   0,   0,   0,   1},

    // IMPISH
    {   0,  32,   2,   1,  48,   1,   0,   0,  24,   1},

    // LAX
    {   0,   2,  16,  16, 128,   0,   0,   0,   0,   1},

    // TIMID
    {   0,   2,  -8,   0,  48,   0, -24,   0,   0,   0},
    {   0,   0,   0,   0,   8,   0,   0,   0,   0,   0},
    {  64,  32,   2,   0,  36,   0,   0,   0,   0,   0},
    {   0,   0,   0,   0,   8,   0,   0,   0,   0,   0},
    {   0,   2,   8,   0,  48,   0,  24,   0,   0,   1},

    // HASTY
    {  64,  24,  16,   0,  32,   0,   0,   0,   0,   0},
    {   0,  28,   2,   1,  32,   1,   0,   0,  16,   1},

    // SERIOUS
    {   0,   0,   0,   0,  32,   0,   0,   0,   0,   1},

    // JOLLY
    {  64,  16, -16,   2,  48,   0,   0,   0,  32,   1},

    // NAIVE
    {   0,  12,  -8,   4,  24,   0,   8,   0,  12,   0},
    {   0,  12,   8,   8,  24,   0, -16,   0,  12,   0},
    {   0,  12,  -8,  16,  24,   0,  16,   0,  12,   0},
    {   0,  12,   8,  28,  24,   0,  -8,   0,  12,   1},

    // MODEST
    {   0,   0,   0,   0,   8,   0,   0,   0,   0,   0},
    {  64,  16,  -4,   0,  32,   0,   0,   0,   0,   0},
    {   0,   0,   0,   0,   8,   0,   0,   0,   0,   1},

    // MILD
    { 128,   4,   0,   8,  64,   0,   0,   0,   0,   1},

    // QUIET
    {   0,   2,  16,   0,  48,   0,   0,   0,   0,   0},
    { 128,   2,  16,   0,  48,   0,   0,   0,   0,   1},

    // BASHFUL
    {   0,   2,  -4,   0,  48,   0, -48,   0,   0,   0},
    {   0,   0,   0,   0,  80,   0,   0,   0,   0,   0},
    {   0,   2,   8,   0,  24,   0,  48,   0,   0,   1},

    // RASH
    {  64,   4,  64,  58,  52,   0, -88,   0,   0,   0},
    {   0,   0,   0,   0,  80,   0,   0,   0,   0,   0},
    {   0,  24,  80,   0,  32,   0,  88,   0,   0,   1},

    // CALM
    {   0,   2,  16,   4,  64,   0,   0,   0,   0,   1},

    // GENTLE
    {   0,   0,   0,   0,  32,   0,   0,   0,   0,   1},

    // SASSY
    {   0,   0,   0,   0,  42,   0,   0,   0,   0,   1},

    // CAREFUL
    {   0,   4,   0,   8,  24,   0,   0,   0,  12,   0},
    {   0,   0,   0,   0,  12,   0,   0,   0,   0,   0},
    {   0,   4,   0,  12,  24,   0,   0,   0,  12,   0},
    {   0,   0,   0,   0,  12,   0,   0,   0,   0,   0},
    {   0,   4,   0,   4,  24,   0,   0,   0,  12,   1},

    // QUIRKY
    {   0,   4,  16,  12,  64,   0,   0,   0,   0,   0},
    {   0,  -4,  16,  12,  64,   0,   0,   0,   0,   1},
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim001[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim002[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 12, 1),
    AFFINEANIMCMD_FRAME(0, 0, 0, 30),
    AFFINEANIMCMD_FRAME(0, 0, -12, 1),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim003[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0, 0, 12, 1),
    AFFINEANIMCMD_FRAME(0, 0, 0, 28),
    AFFINEANIMCMD_FRAME(0, 0, -4, 3),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim004[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 32),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 16),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim005[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 32),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 16),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim006[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 8),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim007[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 8),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim008[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 32),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 8),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim009[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 32),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 8),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim010[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 24),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 4),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim011[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -1, 4),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 24),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 4),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim012[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 24),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -12, 2),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim013[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 1, 24),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 16),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -12, 2),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sPokeblockFeedSpriteAffineAnimTable001[] =
{
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim002,
    sPokeblockFeedSpriteAffineAnim004,
    sPokeblockFeedSpriteAffineAnim006,
    sPokeblockFeedSpriteAffineAnim008,
    sPokeblockFeedSpriteAffineAnim010,
    sPokeblockFeedSpriteAffineAnim012,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim003,
    sPokeblockFeedSpriteAffineAnim005,
    sPokeblockFeedSpriteAffineAnim007,
    sPokeblockFeedSpriteAffineAnim009,
    sPokeblockFeedSpriteAffineAnim011,
    sPokeblockFeedSpriteAffineAnim013,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
    sPokeblockFeedSpriteAffineAnim001,
};

static const u8* const sPokeblocksPals[] =
{
    gPokeblockRed_Pal,
    gPokeblockBlue_Pal,
    gPokeblockPink_Pal,
    gPokeblockGreen_Pal,
    gPokeblockYellow_Pal,
    gPokeblockPurple_Pal,
    gPokeblockIndigo_Pal,
    gPokeblockBrown_Pal,
    gPokeblockLiteBlue_Pal,
    gPokeblockOlive_Pal,
    gPokeblockGray_Pal,
    gPokeblockBlack_Pal,
    gPokeblockWhite_Pal,
    gPokeblockGold_Pal
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim014[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sPokeblockFeedSpriteAffineAnimTable002[] =
{
    sPokeblockFeedSpriteAffineAnim014
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim015[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 16, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 16, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 16, 1),
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim016[] =
{
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 8, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, 0, 8),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -16, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -16, 1),
    AFFINEANIMCMD_FRAME(0x0, 0x0, -16, 1),
    AFFINEANIMCMD_FRAME(-0x100, 0x100, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sPokeblockFeedSpriteAffineAnimTable003[] =
{
    sPokeblockFeedSpriteAffineAnim014
};

static const union AffineAnimCmd *const sPokeblockFeedSpriteAffineAnimTable004[] =
{
    sPokeblockFeedSpriteAffineAnim015
};

static const union AffineAnimCmd *const sPokeblockFeedSpriteAffineAnimTable005[] =
{
    sPokeblockFeedSpriteAffineAnim016
};

static const struct OamData sThrownPokeblockOamData =
{
    .y = 0,
    .affineMode = 3,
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

static const union AnimCmd sThrownPokeblockSpriteAnim[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sThrownPokeblockAnimTable[] =
{
    sThrownPokeblockSpriteAnim,
};

static const union AffineAnimCmd sPokeblockFeedSpriteAffineAnim017[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(-8, -8, 0, 1),
    AFFINEANIMCMD_JUMP(1)
};

static const union AffineAnimCmd *const sThrownPokeblockAffineAnimTable[] __attribute__((section(".rodata.sPokeblockFeedTrailing"))) =
{
    sPokeblockFeedSpriteAffineAnim017
};

static const struct CompressedSpriteSheet sPokeblockFeedSpriteSheet __attribute__((section(".rodata.sPokeblockFeedTrailing"))) =
{
    gPokeblock_Gfx, 0x20, 14818
};

static const struct SpriteTemplate sThrownPokeblockSpriteTemplate __attribute__((section(".rodata.sPokeblockFeedTrailing"))) =
{
    .tileTag = 14818,
    .paletteTag = 14818,
    .oam = &sThrownPokeblockOamData,
    .anims = sThrownPokeblockAnimTable,
    .images = NULL,
    .affineAnims = sThrownPokeblockAffineAnimTable,
    .callback = SpriteCB_ThrownPokeblock
};

// code

static void CB2_PokeblockFeed(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB_PokeblockFeed(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool8 TransitionToPokeblockFeedScene(void)
{
    switch (gMain.state)
    {
    case 0:
        ClearVideoCallbacks();
        MenuHelpers_ResetVideo();
        HandleStateThrownPokeblockAnim();
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = 1;
        gMain.state++;
        break;
    case 2:
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 4:
        Text_LoadWindowTemplate(42);
        gMain.state++;
        break;
    case 5:
        MultistepInitMenuWindowBegin(42);
        gMain.state++;
        break;
    case 6:
        if (MultistepInitMenuWindowContinue())
        {
            ePokeblockGfxState = 0;
            gMain.state++;
        }
        break;
    case 7:
        if (IsBattleEnvironmentPaletteBattle(&gPlayerParty[gPokeblockMonID]))
        {
            gMain.state++;
        }
        break;
    case 8:
        ePokeblockFeedCaseSpriteId = CreatePokeblockCaseSpriteForFeeding();
        gMain.state++;
        break;
    case 9:
        ePokeblockMonSpriteId = PokeblockFeed_CreatePokeSprite(&gPlayerParty[gPokeblockMonID]);
        gMain.state++;
        break;
    case 10:
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        gMain.state++;
        break;
    case 11:
        {
            u16 savedIME = REG_IME;
            REG_IME = 0;
            REG_IE |= 1;
            REG_IME = savedIME;
            REG_DISPSTAT |= 8;
            SetVBlankCallback(VBlankCB_PokeblockFeed);
            gMain.state++;
        }
        break;
    case 12:
        if (Overworld_IsRecvQueueAtMax() != 1)
        {
            gMain.state++;
        }
        break;
    case 13:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gPaletteFade.bufferTransferDisabled = 0;
        SetMainCallback2(CB2_PokeblockFeed);
        return TRUE;
    }
    return FALSE;
}

void CB2_PreparePokeblockFeedScene(void)
{
    while (1)
    {
        if (TransitionToPokeblockFeedScene() == 1)
        {
            LaunchPokeblockFeedTask(1);
            break;
        }
        if (MenuHelpers_IsLinkActive() == 1)
            break;
    }
}

static void HandleStateThrownPokeblockAnim(void)
{
    REG_BG1CNT = 0x1D0Al;
    REG_DISPCNT = 0x1340;
}

static bool8 IsBattleEnvironmentPaletteBattle(struct Pokemon* mon)
{
    u16 species;
    u32 PiD, TiD;
    switch (ePokeblockGfxState)
    {
    case 0:
        species = GetMonData(mon, MON_DATA_SPECIES2);
        PiD = GetMonData(mon, MON_DATA_PERSONALITY);
        HandleLoadSpecialPokePic(&gMonFrontPicTable[species], gMonFrontPicCoords[species].coords, gMonFrontPicCoords[species].y_offset, (void *)EWRAM, gMonSpriteGfx_Sprite_ptr[1], species, PiD);
        ePokeblockGfxState++;
        break;
    case 1:
        {
            const struct CompressedSpritePalette* palette;

            species = GetMonData(mon, MON_DATA_SPECIES2);
            PiD = GetMonData(mon, MON_DATA_PERSONALITY);
            TiD = GetMonData(mon, MON_DATA_OT_ID);
            palette = GetMonSpritePalStructFromOtIdPersonality(species, TiD, PiD);
            LoadCompressedObjectPalette(palette);
            SetMultiuseSpriteTemplateToPokemon(palette->tag, 1);
            ePokeblockGfxState++;
        }
        break;
    case 2:
        LoadCompressedObjectPic(&gPokeblockDeviceSpriteSheet);
        ePokeblockGfxState++;
        break;
    case 3:
        LoadCompressedObjectPalette(&gPokeblockDeviceSpritePalette);
        ePokeblockGfxState++;
        break;
    case 4:
        LoadCompressedObjectPic(&sPokeblockFeedSpriteSheet);
        ePokeblockGfxState++;
        break;
    case 5:
        SetPokeblockFeedSpritePal(gSpecialVar_ItemId);
        LoadCompressedObjectPalette(&sPokeblockFeedSpritePal);
        ePokeblockGfxState++;
        break;
    case 6:
        LZDecompressVram(gBattleEnvironmentTiles_Building, (void*)(VRAM + 0x8000));
        ePokeblockGfxState++;
        break;
    case 7:
        LZDecompressVram(gPokeblockFeedingBgTilemap, (void*)(VRAM + 0xE800));
        ePokeblockGfxState++;
        break;
    case 8:
        LoadCompressedPalette(gBattleEnvironmentPalette_BattleTower, 0x20, 0x60);
        ePokeblockGfxState = 0;
        return TRUE;
    }
    return FALSE;
}

static void SetPokeblockFeedSpritePal(u8 pkbID)
{
    u8 color = GetPokeblockData(&gSaveBlock1.pokeblocks[pkbID], PBLOCK_COLOR);
    sPokeblockFeedSpritePal.data = sPokeblocksPals[color - 1];
    sPokeblockFeedSpritePal.tag = 0x39E2;
}

static void Task_HandlePokeblockFeed(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        switch (gTasks[taskID].data[0])
        {
        case 0:
            sPokeblockFeedLoadState = 0;
            sPokeblockFeedTimer = 0;
            CalculateMonAnimLength();
            break;
        case 255:
            DoPokeblockCaseThrowEffect(ePokeblockFeedCaseSpriteId, gTasks[taskID].data[1]);
            break;
        case 269:
            ePokeblockSpriteId = CreatePokeblockSprite();
            break;
        case 281:
            StartMonJumpForPokeblock(ePokeblockMonSpriteId);
            break;
        case 297:
            gTasks[taskID].func = Task_PrintAtePokeblockText;
            return;
        }
        if (sPokeblockFeedTimer < sPokeblockFeedMaxAnimStageTime)
            UpdateMonAnim();
        else if (sPokeblockFeedTimer == sPokeblockFeedMaxAnimStageTime)
            gTasks[taskID].data[0] = 254;

        sPokeblockFeedTimer++;
        gTasks[taskID].data[0]++;
    }
}

static void LaunchPokeblockFeedTask(u8 a0)
{
    u8 taskID = CreateTask(Task_HandlePokeblockFeed, 0);
    gTasks[taskID].data[0] = 0;
    gTasks[taskID].data[1] = a0;
}

static void Task_WaitForAtePokeblockText(u8 taskID)
{
    if (Menu_UpdateWindowText() == 1)
        gTasks[taskID].func = Task_PaletteFadeToReturn;
}

static void Task_PrintAtePokeblockText(u8 taskID)
{
    struct Pokemon* mon = &gPlayerParty[gPokeblockMonID];
    struct Pokeblock* pokeblock = &gSaveBlock1.pokeblocks[gSpecialVar_ItemId];

    gPokeblockGain = PokeblockGetGain(GetNature(mon), pokeblock);
    GetMonNickname(mon, gStringVar1);
    PokeblockCopyName(pokeblock, gStringVar2);

    if (gPokeblockGain == 0)
        StringExpandPlaceholders(gStringVar4, gContestStatsText_NormallyAte);
    else if (gPokeblockGain > 0)
        StringExpandPlaceholders(gStringVar4, gContestStatsText_HappilyAte);
    else
        StringExpandPlaceholders(gStringVar4, gContestStatsText_DisdainfullyAte);

    MenuPrintMessage(gStringVar4, 1, 15);
    gTasks[taskID].func = Task_WaitForAtePokeblockText;
}

static void Task_ReturnAfterPaletteFade(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, -1, 256);
        SetMainCallback2(gMain.savedCallback);
        DestroyTask(taskID);
    }
}

static void Task_PaletteFadeToReturn(u8 taskID)
{
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = Task_ReturnAfterPaletteFade;
}

static u8 PokeblockFeed_CreatePokeSprite(struct Pokemon* mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES2);
    u8 spriteID = CreateSprite(&gCreatingSpriteTemplate, 48, 80, 2);

    gPokeblockFeedMonSpecies = species;
    gPokeblockFeedMonSpriteID = spriteID;
    gPokeblockFeedMonNature = GetNature(mon);
    gSprites[spriteID].data[2] = species;
    gSprites[spriteID].callback = SpriteCallbackDummy;
    gPokeblockMonNotFlipped = 1;
    if (!IsPokeSpriteNotFlipped(species))
    {
        gSprites[spriteID].affineAnims = sPokeblockFeedSpriteAffineAnimTable002;
        gSprites[spriteID].oam.affineMode = 3;
        CalcCenterToCornerVec(&gSprites[spriteID], gSprites[spriteID].oam.shape, gSprites[spriteID].oam.size, gSprites[spriteID].oam.affineMode);
        gPokeblockMonNotFlipped = 0;
    }
    return spriteID;
}

static void StartMonJumpForPokeblock(u8 spriteID)
{
    gSprites[spriteID].x = 48;
    gSprites[spriteID].y = 80;
    gSprites[spriteID].data[0] = -8;
    gSprites[spriteID].data[1] = 1;
    gSprites[spriteID].callback = SetSpriteCallbackDummyCleanup;
}

static void SetSpriteCallbackDummyCleanup(struct Sprite* sprite)
{
    sprite->x += 4;
    sprite->y += sprite->data[0];
    sprite->data[0] += sprite->data[1];
    if (sprite->data[0] == 0)
        PlayCry_Normal(sprite->data[2], 0);
    if (sprite->data[0] == 9)
        sprite->callback = SpriteCallbackDummy;
}

static u8 CreatePokeblockCaseSpriteForFeeding(void)
{
    u8 spriteID = CreatePokeblockCaseSprite(188, 100, 2);
    gSprites[spriteID].oam.affineMode = 1;
    gSprites[spriteID].affineAnims = sPokeblockFeedSpriteAffineAnimTable003;
    gSprites[spriteID].callback = SpriteCallbackDummy;
    InitSpriteAffineAnim(&gSprites[spriteID]);
    return spriteID;
}

static void DoPokeblockCaseThrowEffect(u8 spriteID, bool8 a1)
{
    FreeOamMatrix(gSprites[spriteID].oam.matrixNum);
    gSprites[spriteID].oam.affineMode = 3;
    if (!a1)
        gSprites[spriteID].affineAnims = sPokeblockFeedSpriteAffineAnimTable004;
    else
        gSprites[spriteID].affineAnims = sPokeblockFeedSpriteAffineAnimTable005;
    InitSpriteAffineAnim(&gSprites[spriteID]);
}

static u8 CreatePokeblockSprite(void)
{
    u8 spriteID = CreateSprite(&sThrownPokeblockSpriteTemplate, 174, 84, 1);
    gSprites[spriteID].data[0] = -12;
    gSprites[spriteID].data[1] = 1;
    return spriteID;
}

static void SpriteCB_ThrownPokeblock(struct Sprite* sprite)
{
    sprite->x -= 4;
    sprite->y += sprite->data[0];
    sprite->data[0] += sprite->data[1];
    if (sprite->data[0] == 10)
        DestroySprite(sprite);
}

static void CalculateMonAnimLength(void)
{
    u8 animID, i;

    sPokeblockFeedMaxAnimStageTime = 1;
    animID = sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][0];
    for (i = 0; i < 8; i++, animID++)
    {
        sPokeblockFeedMaxAnimStageTime += sMonPokeblockAnims[animID][4];
        if (sMonPokeblockAnims[animID][9] == 1)
            break;
    }
}

static void UpdateMonAnim(void)
{
    switch (sPokeblockFeedLoadState)
    {
    case 0:
        sPokeblockFeedAnimId = sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][0];
        gPokeblockFeedPokeSprite = &gSprites[gPokeblockFeedMonSpriteID];
        gPokeblockFeedPokeSpriteCopy = *gPokeblockFeedPokeSprite;
        sPokeblockFeedLoadState = 10;
        break;
    case 1 ... 9:
        break;
    case 10:
        InitMonAnimStage();
        if (sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][1] != 0)
        {
            gPokeblockFeedPokeSprite->oam.affineMode = 3;
            gPokeblockFeedPokeSprite->oam.matrixNum = 0;
            gPokeblockFeedPokeSprite->affineAnims = sPokeblockFeedSpriteAffineAnimTable001;
            InitSpriteAffineAnim(gPokeblockFeedPokeSprite);
        }
        sPokeblockFeedLoadState = 50;
    case 50:
        if (sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][1] != 0)
        {
            if (gPokeblockMonNotFlipped == 0)
                StartSpriteAffineAnim(gPokeblockFeedPokeSprite, sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][1] + 10);
            else
                StartSpriteAffineAnim(gPokeblockFeedPokeSprite, sNatureToMonPokeblockAnim[gPokeblockFeedMonNature][1]);
        }
        sPokeblockFeedLoadState = 60;
        break;
    case 60:
        if (IsPokeblockFeedPoke() == 1)
        {
            if (sPokeblockFeedAnimData[9] == 0)
            {
                sPokeblockFeedAnimId++;
                InitMonAnimStage();
                sPokeblockFeedLoadState = 60;
            }
            else
            {
                FreeOamMatrix(gPokeblockFeedPokeSprite->oam.matrixNum);
                sPokeblockFeedLoadState = 70;
            }
        }
        break;
    case 70:
        FreePokeSpriteMatrix();
        sPokeblockFeedAnimId = 0;
        sPokeblockFeedLoadState = 0;
        break;
    case 71 ... 90:
        break;
    }
}

static bool8 InitMonAnimStage(void)
{
    u8 i;
    for (i = 0; i < 10; i++)
        sPokeblockFeedAnimData[i] = sMonPokeblockAnims[sPokeblockFeedAnimId][i];
    if (sPokeblockFeedAnimData[4] == 0)
        return TRUE;
    else
    {
        sPokeblockFeedAnimData[10] = Sin(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[2]);
        sPokeblockFeedAnimData[11] = Cos(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[3]);
        sPokeblockFeedAnimData[12] = sPokeblockFeedAnimData[4];
        sPokeblockFeedAnimData[13] = gPokeblockFeedPokeSprite->x2;
        sPokeblockFeedAnimData[14] = gPokeblockFeedPokeSprite->y2;
        CalculateMonAnimMovement();
        sPokeblockFeedAnimData[4] = sPokeblockFeedAnimData[12];
        InitPokeblockFeedAnim();
        sPokeblockFeedAnimData[4] = sPokeblockFeedAnimData[12];
        return FALSE;
    }
}

static bool8 IsPokeblockFeedPoke(void)
{
    u16 var = sPokeblockFeedAnimData[12] - sPokeblockFeedAnimData[4];

    gPokeblockFeedPokeSprite->x2 = ePokeblockFeedMonAnimX[var];
    gPokeblockFeedPokeSprite->y2 = ePokeblockFeedMonAnimY[var];

    if (--sPokeblockFeedAnimData[4] == 0)
        return TRUE;
    else
        return FALSE;
}

static bool8 FreePokeSpriteMatrix(void)
{
    FreeSpriteOamMatrix(gPokeblockFeedPokeSprite);
    return FALSE;
}

static void InitPokeblockFeedAnim(void)
{
    u16 i;
    u16 r8 = sPokeblockFeedAnimData[8];
    u16 r7 = sPokeblockFeedAnimData[12] - r8;
    s16 var3 = sPokeblockFeedAnimData[13] + sPokeblockFeedAnimData[6];
    s16 r9 = sPokeblockFeedAnimData[14] + sPokeblockFeedAnimData[7];

    for (i = 0; i < r7 - 1; i++)
    {
        s16* r3 = &ePokeblockFeedMonAnimX[r8 + i];
        s16 r1 = *r3 - (var3);

        s16* r5 = &ePokeblockFeedMonAnimY[r8 + i];
        s16 r4 = *r5 - r9;

        *r3 -= r1 * (i + 1) / r7;
        *r5 -= r4 * (i + 1) / r7;
    }

    ePokeblockFeedMonAnimX[(r8 + r7) - 1] = var3;
    ePokeblockFeedMonAnimY[(r8 + r7) - 1] = r9;
}

void CalculateMonAnimMovement(void)
{
    bool8 var_24 = FALSE;
    s16 r8 = sPokeblockFeedAnimData[13] - sPokeblockFeedAnimData[10];
    s16 r7 = sPokeblockFeedAnimData[14] - sPokeblockFeedAnimData[11];
    while (1)
    {
        u16 r5;
        u16 r4;
        u16 var;

        var = abs(sPokeblockFeedAnimData[5]);
        r5 = var + sPokeblockFeedAnimData[3];
        sPokeblockFeedAnimData[3] = r5;

        if (sPokeblockFeedAnimData[2] < 0)
            var_24 = TRUE;

        r4 = sPokeblockFeedAnimData[12] - sPokeblockFeedAnimData[4];

        if (sPokeblockFeedAnimData[4] == 0)
            break;

        if (!var_24)
        {
            ePokeblockFeedMonAnimX[r4] = Sin(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[2] + r5 / 256) + r8;
            ePokeblockFeedMonAnimY[r4] = Cos(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[3] + r5 / 256) + r7;
        }
        else
        {
            ePokeblockFeedMonAnimX[r4] = Sin(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[2] - r5 / 256) + r8;
            ePokeblockFeedMonAnimY[r4] = Cos(sPokeblockFeedAnimData[0], sPokeblockFeedAnimData[3] - r5 / 256) + r7;
        }

        sPokeblockFeedAnimData[0] += sPokeblockFeedAnimData[1];
        sPokeblockFeedAnimData[0] &= 0xFF;
        sPokeblockFeedAnimData[4]--;
    }
}
