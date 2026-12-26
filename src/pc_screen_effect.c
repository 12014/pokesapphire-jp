#include "global.h"
#include "main.h"
#include "palette.h"
#include "sprite.h"
#include "pc_screen_effect.h"

static void HandleStateSelectedPalettes(void);
static void HBlankCB_WhiteBarsFade(void);
static void SetBlankCallback(struct Sprite *);
static void SetDummyAffineAnimTable(struct Sprite *);
static void HBlankIntrOn(IntrFunc);
static void HBlankIntrOff(void);

extern const struct OamData gOamData_AffineOff_ObjNormal_32x8_6;
extern const union AnimCmd *const sPCScreenEffectSpriteAnimTable[1];
extern const u16 sPCScreenEffectPalette[0x10];
extern const u8 sPCScreenEffectGraphics[0x80];

EWRAM_DATA struct PCScreenEffectStruct *gPcScreenEffect = NULL;

void CreateMarkingComboSprite(struct PCScreenEffectStruct *unkStruct)
{
    u16 i;

    struct SpriteSheet sprSheet = { sPCScreenEffectGraphics, sizeof(sPCScreenEffectGraphics), 0 };
    struct SpritePalette sprPalette = { sPCScreenEffectPalette, 0 };
    struct SpriteTemplate sprTemplate =
        {
            0,
            0,
            &gOamData_AffineOff_ObjNormal_32x8_6,
            sPCScreenEffectSpriteAnimTable,
            NULL,
            gDummySpriteAffineAnimTable,
            SetBlankCallback,
        };

    sprSheet.tag = unkStruct->tileTag;
    sprTemplate.tileTag =  unkStruct->tileTag;
    sprPalette.tag = unkStruct->paletteTag;
    sprTemplate.paletteTag = unkStruct->paletteTag;

    LoadSpriteSheet(&sprSheet);
    LoadSpritePalette(&sprPalette);

    unkStruct->unk0C = 1;
    unkStruct->unk0A = 0;
    unkStruct->unk08 = 0;
    unkStruct->selectedPalettes  = ~(0x10000 << IndexOfSpritePaletteTag(unkStruct->paletteTag)) & 0xFFFF0000;

    if (unkStruct->unk04 == 0)
        unkStruct->unk04 = 16;

    if (unkStruct->unk06 == 0)
        unkStruct->unk06 = 20;

    gPcScreenEffect = unkStruct;

    for (i = 0; i < 8; i++)
    {
        u8 spriteId = CreateSprite(&sprTemplate, 32 * i + 8, 80, 0);
        if (spriteId == MAX_SPRITES)
            break;
        gSprites[spriteId].data[0] = (i < 4) ? -unkStruct->unk04 : unkStruct->unk04;
    }

    REG_BLDCNT = 191;
    REG_BLDY = 16;
}

bool8 IsStruct(void)
{
    if (gPcScreenEffect->unk08 == 0)
    {
        BlendPalettes(gPcScreenEffect->selectedPalettes, 16, FADE_COLOR_WHITE);
        HBlankIntrOn(HandleStateSelectedPalettes);
        gPcScreenEffect->unk08++;
    }

    if (gPcScreenEffect->unk0A < 8)
        return FALSE;

    gPcScreenEffect->unk0C += gPcScreenEffect->unk06;

    if (gPcScreenEffect->unk0C >= 80)
    {
        gPcScreenEffect->unk0C = 80;
        REG_BLDCNT = 0;
        REG_BLDY = 0;
        HBlankIntrOff();
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void HandleIndexOfSpritePalette(struct PCScreenEffectStruct * a0)
{
    u16 i;
    u8 spriteId;

    struct SpriteSheet spriteSheet = { sPCScreenEffectGraphics, sizeof(sPCScreenEffectGraphics), 0 };
    struct SpritePalette spritePalette = { sPCScreenEffectPalette, 0 };
    struct SpriteTemplate spriteTemplate =
        {
            0,
            0,
            &gOamData_AffineOff_ObjNormal_32x8_6,
            sPCScreenEffectSpriteAnimTable,
            NULL,
            gDummySpriteAffineAnimTable,
            SetDummyAffineAnimTable,
        };

    spriteSheet.tag = a0->tileTag;
    spriteTemplate.tileTag = a0->tileTag;
    spritePalette.tag = a0->paletteTag;
    spriteTemplate.paletteTag = a0->paletteTag;

    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&spritePalette);

    a0->unk0C = 0x50;
    a0->unk08 = 0;
    a0->unk0A = 0;
    a0->selectedPalettes = 0xffff0000 & ~(0x10000 << IndexOfSpritePaletteTag(a0->paletteTag));
    if (a0->unk04 == 0)
        a0->unk04 = 16;
    if (a0->unk06 == 0)
        a0->unk06 = 20;
    gPcScreenEffect = a0;

    for (i = 0; i < 8; i++)
    {
        if (i < 4)
        {
            spriteId = CreateSprite(&spriteTemplate, i * 32 - 0x70, 0x50, 0);
            if (spriteId == MAX_SPRITES)
                break;
            gSprites[spriteId].data[0] = a0->unk04;
            gSprites[spriteId].data[1] = 1;
        }
        else
        {
            // Fakematching
            spriteId = CreateSprite(&spriteTemplate, ((i << 21) + (0x80 << 16)) >> 16, 0x50, 0);
            if (spriteId == MAX_SPRITES)
                break;
            gSprites[spriteId].data[0] = -a0->unk04;
            gSprites[spriteId].data[1] = -1;
        }
        gSprites[spriteId].data[2] = i * 32 + 8;
        gSprites[spriteId].data[4] = 0;
        gSprites[spriteId].invisible = TRUE;
    }
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 16;
    HBlankIntrOn(HBlankCB_WhiteBarsFade);
}

bool8 IsTaskID(void)
{
    switch (gPcScreenEffect->unk08)
    {
        case 0:
            gPcScreenEffect->unk0C -= gPcScreenEffect->unk06;
            if (gPcScreenEffect->unk0C < 2)
            {
                BlendPalettes(gPcScreenEffect->selectedPalettes, 16, FADE_COLOR_WHITE);
                SetHBlankCallback(HandleStateSelectedPalettes);
                gPcScreenEffect->unk0C = 1;
                gPcScreenEffect->unk08++;
            }
            break;
        case 1:
            if (gPcScreenEffect->unk0A == 8)
            {
                BlendPalettes(0xFFFFFFFF, 16, RGB(0, 0, 0));
                gPcScreenEffect->unk08++;
            }
            break;
        case 2:
            REG_BLDCNT = 0;
            REG_BLDY = 0;
            FreeSpriteTilesByTag(gPcScreenEffect->tileTag);
            FreeSpritePaletteByTag(gPcScreenEffect->paletteTag);
            HBlankIntrOff();
            gPcScreenEffect->unk08++;
            return TRUE;
        default:
            return TRUE;
    }
    return FALSE;
}

static void HandleStateSelectedPalettes(void)
{
    vu16 vcount = REG_VCOUNT & 0xFF;
    if (vcount == 0x50)
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_LIGHTEN;
    else
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
}

static void HBlankCB_WhiteBarsFade(void)
{
    vu16 vcount = REG_VCOUNT & 0xFF;
    if (vcount > 0x50 - gPcScreenEffect->unk0C && vcount < 0x50 + gPcScreenEffect->unk0C)
        REG_BLDY = 0;
    else
        REG_BLDY = 16;
}

static void SetBlankCallback(struct Sprite *sprite)
{
    sprite->x += sprite->data[0];
    if (sprite->x < -0x08 || sprite->x > 0xf8)
    {
        DestroySprite(sprite);
        gPcScreenEffect->unk0A++;
        if (gPcScreenEffect->unk0A == 8)
        {
            FreeSpriteTilesByTag(gPcScreenEffect->tileTag);
            FreeSpritePaletteByTag(gPcScreenEffect->paletteTag);
            BlendPalettes(gPcScreenEffect->selectedPalettes, 0, FADE_COLOR_WHITE);
            SetHBlankCallback(HBlankCB_WhiteBarsFade);
        }
    }
}

static void SetDummyAffineAnimTable(struct Sprite *sprite)
{
    if (sprite->data[4] == 0 && gPcScreenEffect->unk0C == 1)
    {
        sprite->x += sprite->data[0];
        if (sprite->x > -0x10 && sprite->x < 0x100)
            sprite->invisible = FALSE;
        if (sprite->data[1] > 0)
        {
            if (sprite->x >= sprite->data[2])
                sprite->data[4] = 1;
        }
        else
        {
            if (sprite->x <= sprite->data[2])
                sprite->data[4] = 1;
        }
        if (sprite->data[4])
        {
            gPcScreenEffect->unk0A++;
            sprite->x = sprite->data[2];
        }
    }
}

static void HBlankIntrOn(IntrFunc cb)
{
    u16 imeBak;
    INTR_CHECK |= INTR_FLAG_HBLANK;
    REG_DISPSTAT |= DISPSTAT_HBLANK_INTR;
    imeBak = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_HBLANK;
    REG_IME = imeBak;
    gMain.intrCheck |= INTR_FLAG_HBLANK;
    SetHBlankCallback(cb);
}

static void HBlankIntrOff(void)
{
    u16 imeBak;
    INTR_CHECK &= ~INTR_FLAG_HBLANK;
    REG_DISPSTAT &= ~DISPSTAT_HBLANK_INTR;
    imeBak = REG_IME;
    REG_IME = 0;
    REG_IE &= ~INTR_FLAG_HBLANK;
    REG_IME = imeBak;
    gMain.intrCheck &= ~INTR_FLAG_HBLANK;
    SetHBlankCallback(NULL);
}

const struct OamData gOamData_AffineOff_ObjNormal_32x8_6 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 1
};

const union AnimCmd gPcScreenEffectSpriteAnim001[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd *const sPCScreenEffectSpriteAnimTable[] = {
    gPcScreenEffectSpriteAnim001
};

const u16 sPCScreenEffectPalette[] = INCBIN_U16("graphics/unknown/unknown_3D18EC.gbapal");
const u8 sPCScreenEffectGraphics[] = INCBIN_U8("graphics/unknown/unknown_3D190C.4bpp");
