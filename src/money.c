#include "global.h"
#include "money.h"
#include "graphics.h"
#include "event_data.h"
#include "string_util.h"
#include "menu.h"
#include "sprite.h"
#include "decompress.h"
#include "strings.h"

#define MAX_MONEY 999999

EWRAM_DATA static u8 sMoneyLabelSpriteId = 0;

#define MONEY_LABEL_TAG 0x2722

static const struct OamData sOamData_MoneyLabel =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_MoneyLabel[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_MoneyLabel[] =
{
    sSpriteAnim_MoneyLabel,
};

static const struct SpriteTemplate sSpriteTemplate_MoneyLabel =
{
    .tileTag = MONEY_LABEL_TAG,
    .paletteTag = MONEY_LABEL_TAG,
    .oam = &sOamData_MoneyLabel,
    .anims = sSpriteAnimTable_MoneyLabel,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct CompressedSpriteSheet sSpriteSheet_MoneyLabel =
{
    .data = gShopMenuMoney_Gfx,
    .size = 8 * TILE_SIZE_4BPP,
    .tag = MONEY_LABEL_TAG,
};

static const struct CompressedSpritePalette sSpritePalette_MoneyLabel =
{
    .data = gShopMenu_Pal,
    .tag = MONEY_LABEL_TAG
};

bool8 IsEnoughMoney(u32 budget, u32 cost)
{
    if (budget >= cost)
        return TRUE;
    else
        return FALSE;
}

void AddMoney(u32 *moneyPtr, u32 toAdd)
{
    // check overflow, can't have less money after you receive more
    if (*moneyPtr > *moneyPtr + toAdd)
    {
        *moneyPtr = MAX_MONEY;
        return;
    }

    *moneyPtr += toAdd;
    // can't have more money than MAX
    if (*moneyPtr > MAX_MONEY)
        *moneyPtr = MAX_MONEY;
}

void RemoveMoney(u32 *moneyPtr, u32 toSub)
{
    // can't subtract more than you already have
    if (*moneyPtr < toSub)
        *moneyPtr = 0;
    else
        *moneyPtr -= toSub;
}

void PrintMoneyAmount(u32 amount, u8 fieldWidth, u8 x, u8 y)
{
    ConvertIntToDecimalStringN(gStringVar1, amount, STR_CONV_MODE_RIGHT_ALIGN, fieldWidth);
    Menu_PrintText(gText_PokedollarVar1, x, y);
}

void ChangeAmountInMoneyBox(u32 amount, u8 x, u8 y)
{
    PrintMoneyAmount(amount, 6, x + 6, y + 1);
}

void DrawMoneyBox(u32 amount, u8 x, u8 y)
{
    Menu_DrawStdWindowFrame(x, y, x + 13, y + 3);
    ChangeAmountInMoneyBox(amount, x, y);

    LoadCompressedSpriteSheet(&sSpriteSheet_MoneyLabel);
    LoadCompressedSpritePalette(&sSpritePalette_MoneyLabel);

    sMoneyLabelSpriteId = CreateSprite(&sSpriteTemplate_MoneyLabel, x * TILE_WIDTH + 19, y * TILE_HEIGHT + 11, 0);
}

void HideMoneyBox(u8 x, u8 y)
{
    DestroySpriteAndFreeResources(&gSprites[sMoneyLabelSpriteId]);
    FreeSpritePaletteByTag(MONEY_LABEL_TAG);
    Menu_EraseWindowRect(x, y, x + 13, y + 3);
}

bool8 IsEnoughForCostInVar0x8005(void)
{
    return IsEnoughMoney(gSaveBlock1.money, gSpecialVar_0x8005);
}

void SubtractMoneyFromVar0x8005(void)
{
    RemoveMoney(&gSaveBlock1.money, gSpecialVar_0x8005);
}
