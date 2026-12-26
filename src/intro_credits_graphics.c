#include "global.h"

EWRAM_DATA u16 gCreditsScrollingBgYOffset = 0;
EWRAM_DATA s16 gCreditsSceneryYOffset = 0;
EWRAM_DATA s16 gIntroCredits_MovingSceneryState = 0;

#include "gba/m4a_internal.h"
#include "intro.h"
#include "data.h"
#include "decompress.h"
#include "hall_of_fame.h"
#include "intro_credits_graphics.h"
#include "libgcnmultiboot.h"
#include "link.h"
#include "m4a.h"
#include "main.h"
#include "new_game.h"
#include "palette.h"
#include "random.h"
#include "save.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/species.h"
#include "task.h"
#include "title_screen.h"
#include "trig.h"
#include "scanline_effect.h"

// define register constants for the inline asm
asm(".include \"constants/gba_constants.inc\"\n");

extern u16 gCreditsScrollingBgYOffset;
extern s16 gCreditsSceneryYOffset;
extern s16 gIntroCredits_MovingSceneryState;

struct IntroCreditsSpriteMetadata
{
    u8 animNum:4;
    u8 shape:2;
    u8 size:2;
    u8 x;
    u8 y;
    u8 subpriority;
    u16 xOff;
};

void IntroCredits_StateFunc000(struct Sprite *);
void nullsub_82(struct Sprite *);
void nullsub_83(struct Sprite *);

const u16 sIntroGrassPalette[] = INCBIN_U16("graphics/intro/intro2_grass.gbapal");
const u16 sIntroGrassSunsetPalette[] = INCBIN_U16("graphics/intro/intro2_grass_afternoon.gbapal");
const u16 gIntroGrassNightPalette[] = INCBIN_U16("graphics/intro/credits_grass_tiles.gbapal");
const u8 sIntroCreditsGrassTiles[] = INCBIN_U8("graphics/intro/credits_grass_tiles.4bpp.lz");
const u8 gIntroGrassNightTilemap[] = INCBIN_U8("graphics/intro/intro2_grass_map.bin.lz");
const u16 gIntroExtraPalette01[] = INCBIN_U16("graphics/intro/intro2_clouds_bg.gbapal");
const u16 gIntroBgCloudsPalette[] = INCBIN_U16("graphics/intro/intro2_clouds_bg_sunset.gbapal");
const u8 sIntroCreditsCloudTiles[] = INCBIN_U8("graphics/intro/credits_cloud_tiles.4bpp.lz");
const u8 gIntroBgCloudsTilemap[] = INCBIN_U8("graphics/intro/intro2_bgclouds_map.bin.lz");
const u16 gIntroExtraPalette03[] = INCBIN_U16("graphics/intro/credits_cloud_tiles.gbapal");
const u16 gIntroBgTrees2PaletteRepeat[] = INCBIN_U16("graphics/intro/intro2_bgclouds_afternoon.gbapal");
const u8 sIntroCreditsCloudTilemap[] = INCBIN_U8("graphics/intro/credits_cloud_tilemap.bin.lz");
const u16 gIntroBgTreesPalette[] = INCBIN_U16("graphics/intro/intro2_bgtrees.gbapal");
const u16 gIntroBgTrees2AfternoonPalette[] = INCBIN_U16("graphics/intro/intro2_bgtrees2_afternoon.gbapal");
const u8 sIntroCreditsTreeTiles[] = INCBIN_U8("graphics/intro/credits_tree_tiles.4bpp.lz");
const u8 gIntroBgTreesTilemap[] = INCBIN_U8("graphics/intro/intro2_bgtrees_map.bin.lz");
const u16 gIntroBgTreesPaletteRepeat2[] = INCBIN_U16("graphics/intro/intro2_bgtrees.gbapal");
const u8 sIntroCreditsTreesSmallTiles[] = INCBIN_U8("graphics/intro/intro2_bgtreessmall.4bpp.lz");
const u16 gIntroExtraPalette02[] = INCBIN_U16("graphics/intro/intro2_houses.gbapal");
const u8 sIntroCreditsNightBackground[] = INCBIN_U8("graphics/intro/intro2_bgnight.4bpp.lz");
const u16 gIntroBgNightPalette[] = INCBIN_U16("graphics/intro/intro2_bgnight.gbapal");
const u8 gIntroBgNightTilemap[] = INCBIN_U8("graphics/intro/intro2_bgnight_map.bin.lz");
const u8 sIntroCreditsNightTiles[] = INCBIN_U8("graphics/intro/intro2_night.4bpp.lz");
const u16 sIntroCreditsBrendanPalette[] = INCBIN_U16("graphics/intro/intro2_brendan.gbapal");
const u8 sIntroCreditsBrendanTiles[] = INCBIN_U8("graphics/intro/intro2_brendan.4bpp.lz");
const u16 sIntroCreditsMayPalette[] = INCBIN_U16("graphics/intro/intro2_may.gbapal");
static const u8 sIntroCreditsPreMayPadding[480] = { 0 };
const u8 sIntroCreditsMayTiles[] = INCBIN_U8("graphics/intro/intro2_may.4bpp.lz");
const u8 sIntroCreditsBicycleTiles[] = INCBIN_U8("graphics/intro/intro2_bicycle.4bpp.lz");
const u16 sIntroCreditsLatiosPalette[] = INCBIN_U16("graphics/intro/intro2_latios.gbapal");
const u8 sIntroCreditsLatiosTiles[] = INCBIN_U8("graphics/intro/intro2_latios.4bpp.lz");
const u16 sIntroCreditsLatiasPalette[] = INCBIN_U16("graphics/intro/intro2_latias.gbapal");
const u8 sIntroCreditsLatiasTiles[] = INCBIN_U8("graphics/intro/intro2_latias.4bpp.lz");
void IntroCredits_StateFunc007(struct Sprite *);
const struct SpriteTemplate sIntroCreditsScenerySpriteTemplate = {
    .tileTag = 2000,
    .paletteTag = 0xFFFF,
    .oam = &gDummyOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = IntroCredits_StateFunc007,
};
const struct CompressedSpriteSheet sIntroCreditsCloudSpriteSheet = {
    sIntroCreditsCloudTilemap, 0x400, 2000
};
static const u8 sIntroCreditsPostLatiasPadding[8] = { 0 };
const union AnimCmd sIntroCreditsNightAnim[] = { ANIMCMD_FRAME(0, 30), ANIMCMD_END };
static const union AnimCmd sIntroCreditsCloudAnim1[] = { ANIMCMD_FRAME(16, 30), ANIMCMD_END };
static const union AnimCmd sIntroCreditsCloudAnim2[] = { ANIMCMD_FRAME(20, 30), ANIMCMD_END };
static const union AnimCmd sIntroCreditsCloudAnim3[] = { ANIMCMD_FRAME(22, 30), ANIMCMD_END };
static const union AnimCmd *const sIntroCreditsCloudAnimTable[] = {
    sIntroCreditsNightAnim,
    sIntroCreditsCloudAnim1,
    sIntroCreditsCloudAnim2,
    sIntroCreditsCloudAnim3,
};
static const struct OamData sIntroCreditsBackgroundOam[9] = {
    { .y = 128, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 0, .shape = 1, .x = 32, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 3, .paletteNum = 0, .affineParam = 0 },
    { .y = 128, .affineMode = 2, .objMode = 3, .mosaic = 1, .bpp = 0, .shape = 2, .x = 32, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 3, .paletteNum = 0, .affineParam = 0 },
    { .y = 65, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 0, .shape = 3, .x = 296, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
    { .y = 65, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 0, .x = 296, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
    { .y = 18, .affineMode = 0, .objMode = 1, .mosaic = 0, .bpp = 1, .shape = 1, .x = 44, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 1, .paletteNum = 0, .affineParam = 0 },
    { .y = 18, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 0, .shape = 2, .x = 44, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 1, .paletteNum = 0, .affineParam = 0 },
    { .y = 19, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 0, .shape = 0, .x = 302, .matrixNum = 19, .size = 1, .tileNum = 256, .priority = 0, .paletteNum = 0, .affineParam = 0 },
    { .y = 19, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 0, .x = 302, .matrixNum = 19, .size = 1, .tileNum = 256, .priority = 0, .paletteNum = 0, .affineParam = 0 },
    { .y = 19, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 1, .shape = 3, .x = 302, .matrixNum = 19, .size = 1, .tileNum = 256, .priority = 0, .paletteNum = 0, .affineParam = 0 },
};
const struct CompressedSpriteSheet sIntroCreditsTreeSpriteSheet = {
    sIntroCreditsTreesSmallTiles, 0x400, 2000
};
static const u8 sIntroCreditsBackgroundOamPadding[8] = { 0 };
static const union AnimCmd sIntroCreditsTreeAnim0[] = { ANIMCMD_FRAME(0, 30), ANIMCMD_END };
static const union AnimCmd sIntroCreditsTreeAnim1[] = { ANIMCMD_FRAME(16, 30), ANIMCMD_END };
static const union AnimCmd sIntroCreditsTreeAnim2[] = { ANIMCMD_FRAME(24, 30), ANIMCMD_END };
static const union AnimCmd *const sIntroCreditsTreeAnimTable[] = {
    sIntroCreditsTreeAnim0,
    sIntroCreditsTreeAnim1,
    sIntroCreditsTreeAnim2,
};
static const struct OamData sIntroCreditsTreeOam[12] = {
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 0, .shape = 0, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 2, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 0, .shape = 1, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 2, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 0, .shape = 2, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 2, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 0, .shape = 3, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 2, .affineParam = 0 },
    { .y = 161, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 1, .shape = 0, .x = 344, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 161, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 1, .shape = 1, .x = 344, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 161, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 1, .shape = 2, .x = 344, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 161, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 1, .shape = 3, .x = 344, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 162, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 0, .x = 88, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
    { .y = 162, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 1, .x = 88, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
    { .y = 162, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 2, .x = 88, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
    { .y = 162, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 3, .x = 88, .matrixNum = 19, .size = 1, .tileNum = 0, .priority = 2, .paletteNum = 0, .affineParam = 0 },
};
const struct CompressedSpriteSheet sIntroCreditsNightSpriteSheet[] = {
    { sIntroCreditsNightTiles, 0x400, 2000 },
    {},
};
static const union AnimCmd sIntroCreditsNightSceneryAnim[] = { ANIMCMD_FRAME(0, 30), ANIMCMD_END };
const union AnimCmd *const sIntroCreditsNightAnimTable[] = {
    sIntroCreditsNightSceneryAnim,
};
static const struct OamData sIntroCreditsNightOam[6] = {
    { .y = 128, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 0, .shape = 0, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 0, .shape = 1, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 2, .mosaic = 0, .bpp = 1, .shape = 1, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 1, .bpp = 0, .shape = 2, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 2, .mosaic = 1, .bpp = 1, .shape = 2, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
    { .y = 128, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 1, .shape = 3, .x = 88, .matrixNum = 18, .size = 1, .tileNum = 0, .priority = 0, .paletteNum = 1, .affineParam = 0 },
};
const struct OamData sIntroCreditsBicycleOam = {
    .y = 160, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 0,
    .shape = 0, .x = 0, .matrixNum = 0, .size = 3, .tileNum = 0,
    .priority = 1, .paletteNum = 0, .affineParam = 0,
};
static const union AnimCmd sIntroCreditsBicycleAnim[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_FRAME(192, 8),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd *const sIntroCreditsBicycleAnimTable[] = {
    sIntroCreditsBicycleAnim,
};
const struct SpriteTemplate sIntroCreditsBrendanBikeSpriteTemplate = {
    .tileTag = 1002,
    .paletteTag = 1002,
    .oam = &sIntroCreditsBicycleOam,
    .anims = sIntroCreditsBicycleAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = nullsub_82,
};
const struct SpriteTemplate sIntroCreditsMayBikeSpriteTemplate = {
    .tileTag = 1003,
    .paletteTag = 1003,
    .oam = &sIntroCreditsBicycleOam,
    .anims = sIntroCreditsBicycleAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = nullsub_82,
};
const struct OamData sIntroCreditsRiderOam = {
    .y = 160, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 0,
    .shape = 1, .x = 0, .matrixNum = 0, .size = 3, .tileNum = 0,
    .priority = 1, .paletteNum = 0, .affineParam = 0,
};
static const union AnimCmd sIntroCreditsRiderAnim[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(96, 8),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd *const sIntroCreditsRiderAnimTable[] = {
    sIntroCreditsRiderAnim,
};
const struct SpriteTemplate sIntroCreditsBrendanSpriteTemplate = {
    .tileTag = 1001,
    .paletteTag = 1002,
    .oam = &sIntroCreditsRiderOam,
    .anims = sIntroCreditsRiderAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = IntroCredits_StateFunc000,
};
const struct SpriteTemplate sIntroCreditsMaySpriteTemplate = {
    .tileTag = 1001,
    .paletteTag = 1003,
    .oam = &sIntroCreditsRiderOam,
    .anims = sIntroCreditsRiderAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = IntroCredits_StateFunc000,
};
const struct OamData sIntroCreditsEonOam = {
    .y = 160, .affineMode = 0, .objMode = 0, .mosaic = 0, .bpp = 0,
    .shape = 0, .x = 0, .matrixNum = 0, .size = 3, .tileNum = 0,
    .priority = 1, .paletteNum = 0, .affineParam = 0,
};
static const union AnimCmd sIntroCreditsLatiosAnim[] = {
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END,
};
static const union AnimCmd sIntroCreditsLatiasAnim[] = {
    ANIMCMD_FRAME(64, 16),
    ANIMCMD_END,
};
static const union AnimCmd *const sIntroCreditsEonAnimTable[] = {
    sIntroCreditsLatiosAnim,
    sIntroCreditsLatiasAnim,
};
const struct SpriteTemplate sIntroCreditsLatiosSpriteTemplate = {
    .tileTag = 1004,
    .paletteTag = 1004,
    .oam = &sIntroCreditsEonOam,
    .anims = sIntroCreditsEonAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = nullsub_83,
};
const struct SpriteTemplate sIntroCreditsLatiasSpriteTemplate = {
    .tileTag = 1005,
    .paletteTag = 1005,
    .oam = &sIntroCreditsEonOam,
    .anims = sIntroCreditsEonAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = nullsub_83,
};
const struct CompressedSpriteSheet sIntroCreditsBrendanSpriteSheet[] = {
    { sIntroCreditsBrendanTiles, 0x3800, 1002 },
    {},
};
const struct CompressedSpriteSheet sIntroCreditsMaySpriteSheet[] = {
    { sIntroCreditsMayTiles, 0x3800, 1003 },
    {},
};
const struct CompressedSpriteSheet sIntroCreditsBicycleSpriteSheet[] = {
    { sIntroCreditsBicycleTiles, 0x1000, 1001 },
    {},
};
const struct CompressedSpriteSheet sIntroCreditsLatiosSpriteSheet[] = {
    { sIntroCreditsLatiosTiles, 0x1000, 1004 },
    {},
};
const struct CompressedSpriteSheet sIntroCreditsLatiasSpriteSheet[] = {
    { sIntroCreditsLatiasTiles, 0x1000, 1005 },
    {},
};
const struct SpritePalette sIntroCreditsSpritePalettes[] = {
    { sIntroCreditsBrendanPalette, 1002 },
    { sIntroCreditsMayPalette, 1003 },
    { sIntroCreditsLatiosPalette, 1004 },
    { sIntroCreditsLatiasPalette, 1005 },
};
static const u8 sIntroCreditsSpriteSheetPadding[8] = { 0 };
const struct CompressedSpriteSheet sIntroCreditsBrendanBikeSpriteSheet[] = {
    { sIntroCreditsBrendanTiles, 0x2000, 1002 },
    {},
};
const struct CompressedSpriteSheet sIntroCreditsMayBikeSpriteSheet[] = {
    { sIntroCreditsMayTiles, 0x2000, 1003 },
    {},
};

#define sIntroCreditsCloudMetadata ((const struct IntroCreditsSpriteMetadata *)sIntroCreditsBackgroundOam)
#define sIntroCreditsTreeMetadata ((const struct IntroCreditsSpriteMetadata *)sIntroCreditsTreeOam)
#define sIntroCreditsNightMetadata ((const struct IntroCreditsSpriteMetadata *)sIntroCreditsNightOam)
extern u8 gReservedSpritePaletteCount;

void IntroCredits_StateFunc001();
void IntroCredits_StateFunc002();

void load_intro_part2_graphics(u8 a)
{
    LZ77UnCompVram(&sIntroCreditsGrassTiles, (void *)(VRAM + 0x4000));
    LZ77UnCompVram(&gIntroGrassNightTilemap, (void *)(VRAM + 0x7800));
    LoadPalette(&sIntroGrassPalette, 240, 32);
    switch (a)
    {
    case 0:
    default:
        LZ77UnCompVram(&sIntroCreditsCloudTiles, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgCloudsTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroExtraPalette01, 0, 96);
        LoadCompressedObjectPic(&sIntroCreditsCloudSpriteSheet);
        LoadPalette(&gIntroExtraPalette03, 256, 32);
        IntroCredits_StateFunc001();
        break;
    case 1:
        LZ77UnCompVram(&sIntroCreditsTreeTiles, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgTreesTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroBgTreesPalette, 0, 32);
        LoadCompressedObjectPic(&sIntroCreditsTreeSpriteSheet);
        LoadPalette(&gIntroBgTreesPaletteRepeat2, 256, 32);
        IntroCredits_StateFunc002();
        break;
    }
    gIntroCredits_MovingSceneryState = 0;
    gReservedSpritePaletteCount = 8;
}

void Intro_StateFunc028(u8 a)
{
    if (a == 1)
    {
        REG_BG3CNT = 0x603;
        REG_BG2CNT = 0x702;
        REG_BG1CNT = 0xF05;
        REG_DISPCNT = 0x1E40;
    }
    else
    {
        REG_BG3CNT = 0x603;
        REG_BG2CNT = 0x702;
        REG_BG1CNT = 0xF05;
        REG_DISPCNT = 0x1E40;
    }
}

void IntroCredits_StateFunc003();

void IntroCredits_StateFunc004(u8 a)
{
    LZ77UnCompVram(&sIntroCreditsGrassTiles, (void *)(VRAM + 0x4000));
    LZ77UnCompVram(&gIntroGrassNightTilemap, (void *)(VRAM + 0x7800));
    switch (a)
    {
    case 0:
    default:
        LoadPalette(&sIntroGrassPalette, 240, 32);
        LZ77UnCompVram(&sIntroCreditsCloudTiles, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgCloudsTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroExtraPalette01, 0, 96);
        LoadCompressedObjectPic(&sIntroCreditsCloudSpriteSheet);
        LZ77UnCompVram(&sIntroCreditsCloudTilemap, (void *)(VRAM + 0x10000));
        LoadPalette(&gIntroExtraPalette03, 256, 32);
        IntroCredits_StateFunc001();
        break;
    case 1:
        LoadPalette(&sIntroGrassSunsetPalette, 240, 32);
        LZ77UnCompVram(&sIntroCreditsCloudTiles, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgCloudsTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroBgCloudsPalette, 0, 96);
        LoadCompressedObjectPic(&sIntroCreditsCloudSpriteSheet);
        LZ77UnCompVram(&sIntroCreditsCloudTilemap, (void *)(VRAM + 0x10000));
        LoadPalette(&gIntroBgTrees2PaletteRepeat, 256, 32);
        IntroCredits_StateFunc001();
        break;
    case 2:
    case 3:
        LoadPalette(&sIntroGrassSunsetPalette, 240, 32);
        LZ77UnCompVram(&sIntroCreditsTreeTiles, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgTreesTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroBgTrees2AfternoonPalette, 0, 32);
        LoadCompressedObjectPic(&sIntroCreditsTreeSpriteSheet);
        LoadPalette(&gIntroBgTrees2AfternoonPalette, 256, 32);
        IntroCredits_StateFunc002();
        break;
    case 4:
        LoadPalette(&gIntroGrassNightPalette, 240, 32);
        LZ77UnCompVram(&sIntroCreditsNightBackground, (void *)(VRAM));
        LZ77UnCompVram(&gIntroBgNightTilemap, (void *)(VRAM + 0x3000));
        LoadPalette(&gIntroExtraPalette02, 0, 64);
        LoadCompressedObjectPic(sIntroCreditsNightSpriteSheet);
        LoadPalette(&gIntroBgNightPalette, 256, 32);
        IntroCredits_StateFunc003();
        break;
    }
    gReservedSpritePaletteCount = 8;
    gIntroCredits_MovingSceneryState = 0;
}

void IntroCredits_StateFunc005(u8 a)
{
    REG_BG3CNT = 0x603;
    REG_BG2CNT = 0x702;
    REG_BG1CNT = 0xF05;
    REG_DISPCNT = 0x1F40;
}

u8 Intro_StateFunc027(u8 a, u16 b, u16 c, u16 d)
{
    u8 taskId = CreateTask(&IntroCredits_StateFunc006, 0);

    gTasks[taskId].data[0] = a;
    gTasks[taskId].data[1] = b;
    gTasks[taskId].data[2] = 0;
    gTasks[taskId].data[3] = 0;
    gTasks[taskId].data[4] = c;
    gTasks[taskId].data[5] = 0;
    gTasks[taskId].data[6] = 0;
    gTasks[taskId].data[7] = d;
    gTasks[taskId].data[8] = 8;
    gTasks[taskId].data[9] = 0;
    IntroCredits_StateFunc006(taskId);
    return taskId;
}

void IntroCredits_StateFunc006(u8 taskId)
{
    s16 deltaBG1HOFS;
    s16 deltaBG2HOFS;
    s16 deltaBG3HOFS;
    s32 r2;

    deltaBG1HOFS = gTasks[taskId].data[1];
    if (deltaBG1HOFS != 0)
    {
        r2 = (gTasks[taskId].data[2] << 16) + (u16)gTasks[taskId].data[3];
        r2 -= 16 * (u16)deltaBG1HOFS;
        gTasks[taskId].data[2] = r2 >> 16;
        gTasks[taskId].data[3] = r2;
        REG_BG1HOFS = gTasks[taskId].data[2];
        REG_BG1VOFS = gCreditsScrollingBgYOffset + gCreditsSceneryYOffset;
    }

    deltaBG2HOFS = gTasks[taskId].data[4];
    if (deltaBG2HOFS != 0)
    {
        r2 = (gTasks[taskId].data[5] << 16) + (u16)gTasks[taskId].data[6];
        r2 -= 16 * (u16)deltaBG2HOFS;
        gTasks[taskId].data[5] = r2 >> 16;
        gTasks[taskId].data[6] = r2;
        REG_BG2HOFS = gTasks[taskId].data[5];
        if (gTasks[taskId].data[0] != 0)
            REG_BG2VOFS = gCreditsScrollingBgYOffset + gCreditsSceneryYOffset;
        else
            REG_BG2VOFS = gCreditsScrollingBgYOffset;
    }

    deltaBG3HOFS = gTasks[taskId].data[7];
    if (deltaBG3HOFS != 0)
    {
        r2 = (gTasks[taskId].data[8] << 16) + (u16)gTasks[taskId].data[9];
        r2 -= 16 * (u16)deltaBG3HOFS;
        gTasks[taskId].data[8] = r2 >> 16;
        gTasks[taskId].data[9] = r2;
        REG_BG3HOFS = gTasks[taskId].data[8];
        REG_BG3VOFS = gCreditsScrollingBgYOffset;
    }
}

void CycleSceneryPalette(u8 mode)
{
    u16 x;
    u16 y;
    switch (mode)
    {
        case 0:
        default:
            /* stuff */
            if (gMain.vblankCounter1 & 3 || gPaletteFade.active)
                break;
            if (gMain.vblankCounter1 & 4)
            {
                x = gPlttBufferUnfaded[9];
                y = gPlttBufferUnfaded[10];
            }
            else
            {
                x = gPlttBufferUnfaded[10];
                y = gPlttBufferUnfaded[9];
            }
            LoadPalette(&x, 9, 2);
            LoadPalette(&y, 10, 2);
            break;
        case 2:
            if (gMain.vblankCounter1 & 3 || gPaletteFade.active)
                break;
            if (gMain.vblankCounter1 & 4)
            {
                x = 0x3D27;
                y = 0x295;
            }
            else
            {
                x = 0x31C;
                y = 0x3D27;
            }
            LoadPalette(&x, 12, 2);
            LoadPalette(&y, 13, 2);
            break;
        case 1:
            break;
    }
}

void IntroCredits_StateFunc007(struct Sprite *sprite)
{
    if (gIntroCredits_MovingSceneryState)
    {
        DestroySprite(sprite);
    }
    else
    {
        s32 var = ((sprite->x << 16) | (u16)sprite->data[2]) + (u16)sprite->data[1];
        sprite->x = var >> 16;
        sprite->data[2] = var;
        if (sprite->x > 255) sprite->x = 0xFFE0;
        if (sprite->data[0])
        {
            sprite->y2 = -(gCreditsScrollingBgYOffset + gCreditsSceneryYOffset);
        }
        else
        {
            sprite->y2 = -gCreditsScrollingBgYOffset;
        }
    }
}

void IntroCredits_StateFunc008(u8 a, const struct IntroCreditsSpriteMetadata *b, const union AnimCmd *const *c, u8 d)
{
    u8 i;

    for(i = 0; i < d; i++)
    {
        u8 sprite = CreateSprite(&sIntroCreditsScenerySpriteTemplate, b[i].x, b[i].y, b[i].subpriority);
        CalcCenterToCornerVec(&gSprites[sprite], b[i].shape, b[i].size, 0);
        gSprites[sprite].oam.priority = 3;
        gSprites[sprite].oam.shape = b[i].shape;
        gSprites[sprite].oam.size = b[i].size;
        gSprites[sprite].oam.paletteNum = 0;
        gSprites[sprite].anims = c;
        StartSpriteAnim(&gSprites[sprite], b[i].animNum);
        gSprites[sprite].data[0] = a;
        gSprites[sprite].data[1] = b[i].xOff;
        gSprites[sprite].data[2] = 0;
    }
}

void IntroCredits_StateFunc001()
{
    IntroCredits_StateFunc008(0, sIntroCreditsCloudMetadata, sIntroCreditsCloudAnimTable, 9);
}

void IntroCredits_StateFunc002()
{
    IntroCredits_StateFunc008(1, sIntroCreditsTreeMetadata, sIntroCreditsTreeAnimTable, 12);
}

void IntroCredits_StateFunc003()
{
    IntroCredits_StateFunc008(1, sIntroCreditsNightMetadata, sIntroCreditsNightAnimTable, 6);
}

void nullsub_82(struct Sprite *sprite)
{
}

void IntroCredits_StateFunc000(struct Sprite* sprite)
{
    sprite->invisible = gSprites[sprite->data[0]].invisible;
    sprite->x = gSprites[sprite->data[0]].x;
    sprite->y = gSprites[sprite->data[0]].y + 8;
    sprite->x2 = gSprites[sprite->data[0]].x2;
    sprite->y2 = gSprites[sprite->data[0]].y2;
}

u8 intro_create_brendan_sprite(s16 a, s16 b)
{
    u8 sprite = CreateSprite(&sIntroCreditsBrendanBikeSpriteTemplate, a, b, 0);
    u8 brendan = CreateSprite(&sIntroCreditsBrendanSpriteTemplate, a, b + 8, 1);
    gSprites[brendan].data[0] = sprite;
    return sprite;
}

u8 intro_create_may_sprite(s16 a, s16 b)
{
    u8 sprite = CreateSprite(&sIntroCreditsMayBikeSpriteTemplate, a, b, 0);
    u8 may = CreateSprite(&sIntroCreditsMaySpriteTemplate, a, b + 8, 1);
    gSprites[may].data[0] = sprite;
    return sprite;
}

void nullsub_83(struct Sprite *sprite)
{
}

void IntroCredits_StateFunc009(struct Sprite* sprite)
{
    sprite->invisible = gSprites[sprite->data[0]].invisible;
    sprite->y = gSprites[sprite->data[0]].y;
    sprite->x2 = gSprites[sprite->data[0]].x2;
    sprite->y2 = gSprites[sprite->data[0]].y2;
}

u8 intro_create_latios_sprite(s16 a, s16 b)
{
    u8 sprite = CreateSprite(&sIntroCreditsLatiosSpriteTemplate, a - 32, b, 2);
    u8 latios = CreateSprite(&sIntroCreditsLatiosSpriteTemplate, a + 32, b, 2);
    gSprites[latios].data[0] = sprite;
    StartSpriteAnim(&gSprites[latios], 1);
    gSprites[latios].callback = &IntroCredits_StateFunc009;
    return sprite;
}

u8 intro_create_latias_sprite(s16 a, s16 b)
{
    u8 sprite = CreateSprite(&sIntroCreditsLatiasSpriteTemplate, a - 32, b, 2);
    u8 latios = CreateSprite(&sIntroCreditsLatiasSpriteTemplate, a + 32, b, 2);
    gSprites[latios].data[0] = sprite;
    StartSpriteAnim(&gSprites[latios], 1);
    gSprites[latios].callback = &IntroCredits_StateFunc009;
    return sprite;
}
