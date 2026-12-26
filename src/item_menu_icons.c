#include "global.h"
#include "battle.h"
#include "berry.h"
#include "decompress.h"
#include "graphics.h"
#include "item.h"
#include "item_menu_icons.h"
#include "sprite.h"
#include "ewram.h"
#include "constants/items.h"

static const struct OamData sBerrySpriteOamData =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 7,
    .affineParam = 0,
};

static const struct OamData gOamData_AffineDouble_ObjNormal_64x64_3 =
{
    .y = 0,
    .affineMode = 3,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 7,
    .affineParam = 0,
};

static const union AnimCmd sBerrySpriteAnimSeq[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sBerrySpriteAnimTable[] =
{
    sBerrySpriteAnimSeq,
};

static const struct SpriteFrameImage sBerrySpriteImageTable[] =
{
    {ewramBerryPic, 0x800},
};

static void SpriteCB_BerrySprite(struct Sprite *);
static const struct SpriteTemplate sBerrySpriteTemplate =
{
    .tileTag = 0xFFFF,
    .paletteTag = 30020,
    .oam = &sBerrySpriteOamData,
    .anims = sBerrySpriteAnimTable,
    .images = sBerrySpriteImageTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_BerrySprite,
};

static const union AffineAnimCmd gItemMenuSpriteAffineAnim003[] =
{
    AFFINEANIMCMD_FRAME(-1, -1, -3, 96),
    AFFINEANIMCMD_FRAME(0, 0, 0, 16),
    AFFINEANIMCMD_FRAME(-2, -2, -1, 64),
    AFFINEANIMCMD_FRAME(-8, 0, 0, 16),
    AFFINEANIMCMD_FRAME(0, -8, 0, 16),
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0),
};

static const union AffineAnimCmd gItemMenuSpriteAffineAnim004[] =
{
    AFFINEANIMCMD_FRAME(-1, -1, 3, 96),
    AFFINEANIMCMD_FRAME(0, 0, 0, 16),
    AFFINEANIMCMD_FRAME(-2, -2, 1, 64),
    AFFINEANIMCMD_FRAME(-8, 0, 0, 16),
    AFFINEANIMCMD_FRAME(0, -8, 0, 16),
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0),
};

static const union AffineAnimCmd *const gItemMenuSpriteAffineAnimTable002[] =
{
    gItemMenuSpriteAffineAnim003,
    gItemMenuSpriteAffineAnim004,
};

static const struct SpriteTemplate gItemMenuSpriteTemplate001 =
{
    .tileTag = 0xFFFF,
    .paletteTag = 30020,
    .oam = &gOamData_AffineDouble_ObjNormal_64x64_3,
    .anims = sBerrySpriteAnimTable,
    .images = sBerrySpriteImageTable,
    .affineAnims = gItemMenuSpriteAffineAnimTable002,
    .callback = SpriteCallbackDummy,
};

static const struct {const u8 *lzPic; const u8 *lzPalette;} sBerryGraphicsTable[] =
{
    {gBerryPic_Cheri,  gBerryPalette_Cheri},
    {gBerryPic_Chesto, gBerryPalette_Chesto},
    {gBerryPic_Pecha,  gBerryPalette_Pecha},
    {gBerryPic_Rawst,  gBerryPalette_Rawst},
    {gBerryPic_Aspear, gBerryPalette_Aspear},
    {gBerryPic_Leppa,  gBerryPalette_Leppa},
    {gBerryPic_Oran,   gBerryPalette_Oran},
    {gBerryPic_Persim, gBerryPalette_Persim},
    {gBerryPic_Lum,    gBerryPalette_Lum},
    {gBerryPic_Sitrus, gBerryPalette_Sitrus},
    {gBerryPic_Figy,   gBerryPalette_Figy},
    {gBerryPic_Wiki,   gBerryPalette_Wiki},
    {gBerryPic_Mago,   gBerryPalette_Mago},
    {gBerryPic_Aguav,  gBerryPalette_Aguav},
    {gBerryPic_Iapapa, gBerryPalette_Iapapa},
    {gBerryPic_Razz,   gBerryPalette_Razz},
    {gBerryPic_Bluk,   gBerryPalette_Bluk},
    {gBerryPic_Nanab,  gBerryPalette_Nanab},
    {gBerryPic_Wepear, gBerryPalette_Wepear},
    {gBerryPic_Pinap,  gBerryPalette_Pinap},
    {gBerryPic_Pomeg,  gBerryPalette_Pomeg},
    {gBerryPic_Kelpsy, gBerryPalette_Kelpsy},
    {gBerryPic_Qualot, gBerryPalette_Qualot},
    {gBerryPic_Hondew, gBerryPalette_Hondew},
    {gBerryPic_Grepa,  gBerryPalette_Grepa},
    {gBerryPic_Tamato, gBerryPalette_Tamato},
    {gBerryPic_Cornn,  gBerryPalette_Cornn},
    {gBerryPic_Magost, gBerryPalette_Magost},
    {gBerryPic_Rabuta, gBerryPalette_Rabuta},
    {gBerryPic_Nomel,  gBerryPalette_Nomel},
    {gBerryPic_Spelon, gBerryPalette_Spelon},
    {gBerryPic_Pamtre, gBerryPalette_Pamtre},
    {gBerryPic_Watmel, gBerryPalette_Watmel},
    {gBerryPic_Durin,  gBerryPalette_Durin},
    {gBerryPic_Belue,  gBerryPalette_Belue},
    {gBerryPic_Liechi, gBerryPalette_Liechi},
    {gBerryPic_Ganlon, gBerryPalette_Ganlon},
    {gBerryPic_Salac,  gBerryPalette_Salac},
    {gBerryPic_Petaya, gBerryPalette_Petaya},
    {gBerryPic_Apicot, gBerryPalette_Apicot},
    {gBerryPic_Lansat, gBerryPalette_Lansat},
    {gBerryPic_Starf,  gBerryPalette_Starf},
    {gBerryPic_Enigma, gBerryPalette_Enigma},
};

static void DrawBerryPic(const u8 *src, u8 *dst)
{
    u8 i;
    u8 j;

    memset(dst, 0, 0x800);
    dst += 0x100;
    for (i = 0; i < 6; i++)
    {
        dst += 32;
        for (j = 0; j < 6; j++)
        {
            memcpy(dst, src, 32);
            dst += 32;
            src += 32;
        }
        if (i != 5)
            dst += 32;
    }
}

static void LoadBerryPic(u8 berryId)
{
    struct SpritePalette spritePal;

    if (berryId == 0x2A && IsEnigmaBerryValid() == TRUE)
    {
        DrawBerryPic(gSaveBlock1.enigmaBerry.pic, ewramBerryPic);
        spritePal.data = gSaveBlock1.enigmaBerry.palette;
        spritePal.tag = 0x7544;
        LoadSpritePalette(&spritePal);
    }
    else
    {
        spritePal.data = (u16 *)sBerryGraphicsTable[berryId].lzPalette;
        spritePal.tag = 0x7544;
        LoadCompressedObjectPalette((struct CompressedSpritePalette *)&spritePal);
        LZDecompressWram(sBerryGraphicsTable[berryId].lzPic, ewramBerryPicTemp);
        DrawBerryPic(ewramBerryPicTemp, ewramBerryPic);
    }
}

u8 CreateBerrySprite(u8 berryId, s16 x, s16 y)
{
    LoadBerryPic(berryId);
    return CreateSprite(&sBerrySpriteTemplate, x, y, 0);
}

static void SpriteCB_BerrySprite(struct Sprite *sprite)
{
    sprite->y2 = -gBattle_BG1_Y;
}

void FreeSpritePaletteByTagInitialize(void)
{
    FreeSpritePaletteByTag(0x7544);
    FreeSpritePaletteByTag(8);
}

u8 CreateSpinningBerrySprite(u8 berryId, u8 x, u8 y, bool8 animate)
{
    u8 spriteId;

    FreeSpritePaletteByTag(0x7544);
    LoadBerryPic(berryId);
    spriteId = CreateSprite(&gItemMenuSpriteTemplate001, x, y, 0);
    if (animate == TRUE)
        StartSpriteAffineAnim(&gSprites[spriteId], 1);
    return spriteId;
}

const struct CompressedSpriteSheet gBerryCheckCircleSpriteSheet = {gBerryCheckCircle_Gfx, 2048, 0x2710};

const struct CompressedSpritePalette gBerryCheckCircleSpritePalette = {gBerryCheck_Pal, 0x2710};

static const struct OamData gOamData_AffineOff_ObjNormal_32x32_3 =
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

static const union AnimCmd gItemMenuSpriteAnim001[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const gItemMenuSpriteAnimTable001[] =
{
    gItemMenuSpriteAnim001,
};

static const struct SpriteTemplate gItemMenuSpriteTemplate002 =
{
    .tileTag = 10000,
    .paletteTag = 10000,
    .oam = &gOamData_AffineOff_ObjNormal_32x32_3,
    .anims = gItemMenuSpriteAnimTable001,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_BerrySprite,
};

u8 GetMenuTemplate(s16 x)
{
    return CreateSprite(&gItemMenuSpriteTemplate002, x, 99, 0);
}
