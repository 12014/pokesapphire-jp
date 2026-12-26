#include "global.h"
#include "main.h"
#include "menu_cursor.h"
#include "text_window.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "mon_markings.h"

#define MENU_TEXT_SPRITE_X_OFFSET 32
#define MON_MARKINGS_DATA(name) __attribute__((section(".rodata." #name)))

extern u8 gPokenavConditionMenuMisc_Gfx[];
extern const u8 sPokenavConditionMenuData[];
extern u16 gUiExtraPalette01[];
void CreateMonMarkingsMenuSprites(s16, s16, u16, u16);

struct MonMarkingsMenuData
{
    u32 menuState;
    u32 visibleMarkingMask;
};

const u16 gMonMarkingsMenuPalette[] MON_MARKINGS_DATA(gMonMarkingsMenuPalette) =
    INCBIN_U16("graphics/misc/mon_markings.gbapal");
const u8 gMonMarkingsMenuGfx[] MON_MARKINGS_DATA(gMonMarkingsMenuGfx) =
    INCBIN_U8("graphics/misc/mon_markings.4bpp");

const struct MonMarkingsMenuData sMonMarkingsMenuData[] MON_MARKINGS_DATA(sMonMarkingsMenuData) =
{
    { .menuState = 0x02135009, .visibleMarkingMask = 0x000000FF },
};

const struct OamData gOamData_AffineOff_ObjNormal_64x64_2
    MON_MARKINGS_DATA(gOamData_AffineOff_ObjNormal_64x64_2) =
{
    .size = 3
};

const struct OamData gOamData_AffineOff_ObjNormal_8x8_15
    MON_MARKINGS_DATA(gOamData_AffineOff_ObjNormal_8x8_15) =
{
};

const union AnimCmd sMonMarkingsAnimFrame0[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame0) =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame1[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame1) =
{
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame2[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame2) =
{
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame3[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame3) =
{
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame4[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame4) =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame5[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame5) =
{
    ANIMCMD_FRAME(5, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame6[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame6) =
{
    ANIMCMD_FRAME(6, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame7[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame7) =
{
    ANIMCMD_FRAME(7, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame8[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame8) =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnimFrame9[] MON_MARKINGS_DATA(sMonMarkingsAnimFrame9) =
{
    ANIMCMD_FRAME(9, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sMonMarkingsAnimTable0[] MON_MARKINGS_DATA(sMonMarkingsAnimTable0) =
{
    sMonMarkingsAnimFrame0,
    sMonMarkingsAnimFrame1,
    sMonMarkingsAnimFrame2,
    sMonMarkingsAnimFrame3,
    sMonMarkingsAnimFrame4,
    sMonMarkingsAnimFrame5,
    sMonMarkingsAnimFrame6,
    sMonMarkingsAnimFrame7,
    sMonMarkingsAnimFrame8,
    sMonMarkingsAnimFrame9,
};

const union AnimCmd sMonMarkingsAnim0[] MON_MARKINGS_DATA(sMonMarkingsAnim0) =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim1[] MON_MARKINGS_DATA(sMonMarkingsAnim1) =
{
    ANIMCMD_FRAME(64, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sMonMarkingsAnimTable1[] MON_MARKINGS_DATA(sMonMarkingsAnimTable1) =
{
    sMonMarkingsAnim0,
    sMonMarkingsAnim1,
};

const struct OamData sMonMarkingsOamData MON_MARKINGS_DATA(sMonMarkingsOamData) =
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
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sMonMarkingsAnim2[] MON_MARKINGS_DATA(sMonMarkingsAnim2) =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim3[] MON_MARKINGS_DATA(sMonMarkingsAnim3) =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim4[] MON_MARKINGS_DATA(sMonMarkingsAnim4) =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim5[] MON_MARKINGS_DATA(sMonMarkingsAnim5) =
{
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim6[] MON_MARKINGS_DATA(sMonMarkingsAnim6) =
{
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim7[] MON_MARKINGS_DATA(sMonMarkingsAnim7) =
{
    ANIMCMD_FRAME(20, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim8[] MON_MARKINGS_DATA(sMonMarkingsAnim8) =
{
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim9[] MON_MARKINGS_DATA(sMonMarkingsAnim9) =
{
    ANIMCMD_FRAME(28, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim10[] MON_MARKINGS_DATA(sMonMarkingsAnim10) =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim11[] MON_MARKINGS_DATA(sMonMarkingsAnim11) =
{
    ANIMCMD_FRAME(36, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim12[] MON_MARKINGS_DATA(sMonMarkingsAnim12) =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim13[] MON_MARKINGS_DATA(sMonMarkingsAnim13) =
{
    ANIMCMD_FRAME(44, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim14[] MON_MARKINGS_DATA(sMonMarkingsAnim14) =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim15[] MON_MARKINGS_DATA(sMonMarkingsAnim15) =
{
    ANIMCMD_FRAME(52, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim16[] MON_MARKINGS_DATA(sMonMarkingsAnim16) =
{
    ANIMCMD_FRAME(56, 5),
    ANIMCMD_END,
};

const union AnimCmd sMonMarkingsAnim17[] MON_MARKINGS_DATA(sMonMarkingsAnim17) =
{
    ANIMCMD_FRAME(60, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sMonMarkingsAnimTable2[] MON_MARKINGS_DATA(sMonMarkingsAnimTable2) =
{
    sMonMarkingsAnim2,
    sMonMarkingsAnim3,
    sMonMarkingsAnim4,
    sMonMarkingsAnim5,
    sMonMarkingsAnim6,
    sMonMarkingsAnim7,
    sMonMarkingsAnim8,
    sMonMarkingsAnim9,
    sMonMarkingsAnim10,
    sMonMarkingsAnim11,
    sMonMarkingsAnim12,
    sMonMarkingsAnim13,
    sMonMarkingsAnim14,
    sMonMarkingsAnim15,
    sMonMarkingsAnim16,
    sMonMarkingsAnim17,
};

static EWRAM_DATA struct PokemonMarkMenu *sMenu = NULL;

struct PokemonMarkMenuLocalized
{
    u16 baseTileTag;
    u16 basePaletteTag;
    u8 markings;
    s8 cursorPos;
    bool8 markingsArray[4];
    u8 cursorBaseY;
    bool8 spriteSheetLoadRequired;
    struct Sprite *menuWindowSprites[2];
    struct Sprite *menuMarkingSprites[4];
    struct Sprite *menuTextSprite;
    struct Sprite *unk28;
    const u8 *frameTiles;
    const u16 *framePalette;
    u8 menuWindowSpriteTiles[0x1000];
    u8 filler1034[0x80];
    u8 tileLoadState;
};

#define sMenuLocalized ((struct PokemonMarkMenuLocalized *)sMenu)

extern void CreateMonMarkingsMenuSprites(s16, s16, u16, u16);
static void nullsub_65(struct Sprite *);
static void SpriteCB_Marking(struct Sprite *);
static void PokenavMarkings_UpdateCursorSprite(struct Sprite *);
static struct Sprite *LoadSpriteSheetUpdate(u16, u16, const u16 *, u16);

void InitMonMarkingsMenu(struct PokemonMarkMenu *ptr)
{
    sMenu = ptr;
}

void BufferMenuWindowTiles(void)
{
    const struct FrameGraphics *frame = TextWindow_GetFrameGraphics(gSaveBlock2.optionsWindowFrameType);

    sMenuLocalized->frameTiles = frame->tiles;
    sMenuLocalized->framePalette = frame->palette;
    sMenuLocalized->tileLoadState = 0;
    CpuFill16(0, sMenuLocalized->menuWindowSpriteTiles, sizeof(sMenuLocalized->menuWindowSpriteTiles));
}

bool8 BufferMenuFrameTiles(void)
{
    u16 i;
    u8 *dest = sMenuLocalized->menuWindowSpriteTiles + sMenuLocalized->tileLoadState * 0x100;

    switch (sMenuLocalized->tileLoadState)
    {
    case 0:
        CpuFastCopy(sMenuLocalized->frameTiles, dest, TILE_SIZE_4BPP);
        for (i = 0; i < 6; i++)
        {
            CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP, dest + TILE_SIZE_4BPP * (i + 1), TILE_SIZE_4BPP);
        }
        CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 2, dest + TILE_SIZE_4BPP * 7, TILE_SIZE_4BPP);
        sMenuLocalized->tileLoadState++;
        break;
    default:
        CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 3, dest, TILE_SIZE_4BPP);
        for (i = 0; i < 6; i++)
        {
            CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 4, dest + TILE_SIZE_4BPP * (i + 1), TILE_SIZE_4BPP);
        }
        CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 5, dest + TILE_SIZE_4BPP * 7, TILE_SIZE_4BPP);
        sMenuLocalized->tileLoadState++;
        break;
    case 13:
        CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 6, dest, TILE_SIZE_4BPP);
        for (i = 0; i < 6; i++)
        {
            CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 7, dest + TILE_SIZE_4BPP * (i + 1), TILE_SIZE_4BPP);
        }
        CpuFastCopy(sMenuLocalized->frameTiles + TILE_SIZE_4BPP * 8, dest + TILE_SIZE_4BPP * 7, TILE_SIZE_4BPP);
        sMenuLocalized->tileLoadState++;
        return FALSE;
    case 14:
        return FALSE;
    }

    return TRUE;
}

void HandleStateTileLoadState(void)
{
    BufferMenuWindowTiles();
    while (BufferMenuFrameTiles())
        ;
}

void OpenMonMarkingsMenu(u8 markings, s16 x, s16 y)
{
    u16 i;

    sMenu->cursorPos = 0;
    sMenu->markings = markings;
    for (i = 0; i < 4; i++)
        sMenu->markingsArray[i] = (sMenu->markings >> i) & 1;
    CreateMonMarkingsMenuSprites(x, y, sMenu->baseTileTag, sMenu->basePaletteTag);
}

void FreeMonMarkingsMenu(void)
{
    u16 i;

    for (i = 0; i < 3; i++)
    {
        FreeSpriteTilesByTag(sMenu->baseTileTag + i);
    }

    FreeSpritePaletteByTag(sMenu->basePaletteTag);
    FreeSpritePaletteByTag(sMenu->basePaletteTag + 1);

    for (i = 0; i < 2; i++)
    {
        if (!sMenu->menuWindowSprites[i])
            return;
        DestroySprite(sMenu->menuWindowSprites[i]);
    }

    for (i = 0; i < 4; i++)
    {
        if (!sMenu->menuMarkingSprites[i])
            return;
        DestroySprite(sMenu->menuMarkingSprites[i]);
    }

    if (sMenu->menuTextSprite)
        DestroySprite(sMenu->menuTextSprite);

    if (sMenuLocalized->unk28)
        DestroySprite(sMenuLocalized->unk28);
}

bool8 HandleMonMarkingsMenuInput(void)
{
    u16 i;

    if (JOY_NEW(DPAD_UP))
    {
        s8 pos;
        PlaySE(SE_SELECT);
        pos = --sMenu->cursorPos;
        if (pos < 0)
            sMenu->cursorPos = 5;
        return TRUE;
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        s8 pos;
        PlaySE(SE_SELECT);
        pos = ++sMenu->cursorPos;
        if (pos > 5)
            sMenu->cursorPos = 0;
        return TRUE;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);

        switch (sMenu->cursorPos)
        {
        case 4:
            sMenu->markings = 0;
            for (i = 0; i < 4; i++)
                sMenu->markings |= sMenu->markingsArray[i] << i;
            return FALSE;
        case 5:
            return FALSE;
        }

        sMenu->markingsArray[sMenu->cursorPos] = !sMenu->markingsArray[sMenu->cursorPos];
        return TRUE;
    }

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        return FALSE;
    }

    return TRUE;
}

void CreateMonMarkingsMenuSprites(s16 x, s16 y, u16 baseTileTag, u16 basePaletteTag)
{
    u16 i;
    u8 spriteId;

    struct SpriteSheet sheets[] =
    {
        { sMenuLocalized->menuWindowSpriteTiles, 0x1000, baseTileTag },
        { gPokenavConditionMenuMisc_Gfx, 0x320, baseTileTag + 1 },
        { NULL, 0 }
    };

    struct SpritePalette palettes[] =
    {
        { sMenuLocalized->framePalette, basePaletteTag },
        { (const u16 *)sPokenavConditionMenuData, basePaletteTag + 1},
        { NULL, 0 }
    };

    struct SpriteTemplate sprTemplate =
    {
        baseTileTag,
        basePaletteTag,
        &gOamData_AffineOff_ObjNormal_64x64_2,
        sMonMarkingsAnimTable1,
        NULL,
        gDummySpriteAffineAnimTable,
        nullsub_65,
    };

    LoadSpriteSheets(sheets);
    LoadSpritePalettes(palettes);

    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(&sprTemplate, x + 32, y + 32, 1);
        if (spriteId != 64)
        {
            sMenu->menuWindowSprites[i] = &gSprites[spriteId];
            StartSpriteAnim(&gSprites[spriteId], i);
        }
        else
        {
            sMenu->menuWindowSprites[i] = NULL;
            return;
        }
    }

    sMenu->menuWindowSprites[1]->y = y + 96;

    sprTemplate.tileTag++;
    sprTemplate.paletteTag++;
    sprTemplate.anims = sMonMarkingsAnimTable0;
    sprTemplate.callback = SpriteCB_Marking;
    sprTemplate.oam = &gOamData_AffineOff_ObjNormal_8x8_15;

    for (i = 0; i < 4; i++)
    {
        spriteId = CreateSprite(&sprTemplate, x + 32, y + 16 + 16 * i, 0);
        if (spriteId != 64)
        {
            sMenu->menuMarkingSprites[i] = &gSprites[spriteId];
            gSprites[spriteId].data[0] = i;
        }
        else
        {
            sMenu->menuMarkingSprites[i] = NULL;
            return;
        }
    }

    sprTemplate.callback = SpriteCallbackDummy;

    spriteId = CreateSprite(&sprTemplate, 0, 0, 0);

    if (spriteId != 64)
    {
        sMenuLocalized->unk28 = &gSprites[spriteId];
        sMenuLocalized->unk28->oam.shape = ST_OAM_SQUARE;
        sMenuLocalized->unk28->oam.size = 2;
        StartSpriteAnim(sMenuLocalized->unk28, 9);
        sMenuLocalized->unk28->x = x + MENU_TEXT_SPRITE_X_OFFSET;
        sMenuLocalized->unk28->y = y + 80;
        CalcCenterToCornerVec(sMenuLocalized->unk28, 1, 2, 0);
    }
    else
    {
        sMenuLocalized->unk28 = NULL;
    }

    sprTemplate.callback = PokenavMarkings_UpdateCursorSprite;
    spriteId = CreateSprite(&sprTemplate, x + 12, 0, 0);
    if (spriteId != 64)
    {
        sMenu->menuTextSprite = &gSprites[spriteId];
        sMenu->menuTextSprite->data[0] = y + 16;
        StartSpriteAnim(sMenu->menuTextSprite, 8);
    }
    else
    {
        sMenu->menuTextSprite = NULL;
    }
}

void nullsub_65(struct Sprite *sprite)
{
}

void SpriteCB_Marking(struct Sprite *sprite)
{
    if (sMenu->markingsArray[sprite->data[0]])
        StartSpriteAnim(sprite, 2 * sprite->data[0] + 1);
    else
        StartSpriteAnim(sprite, 2 * sprite->data[0]);
}

static void PokenavMarkings_UpdateCursorSprite(struct Sprite *sprite)
{
    sprite->y = sprite->data[0] + sMenu->cursorPos * 16;
}

struct Sprite *InitMonMarkingsMenuPaletteInitialize(u16 tileTag, u16 paletteTag, const u16 *palette)
{
    if (!palette)
        palette = gMonMarkingsMenuPalette;
    return LoadSpriteSheetUpdate(tileTag, paletteTag, palette, 16);
}

struct Sprite *InitMonMarkingsMenuPalette(u16 tileTag, u16 paletteTag, const u16 *palette)
{
    if (!palette)
        palette = gMonMarkingsMenuPalette;
    return LoadSpriteSheetUpdate(tileTag, paletteTag, palette, 1);
}

struct Sprite *LoadSpriteSheetUpdate(u16 tileTag, u16 paletteTag, const u16 *palette, u16 size)
{
    u8 spriteId;
    struct SpriteTemplate sprTemplate;
    struct SpriteSheet sheet = { gMonMarkingsMenuGfx, 0x80, tileTag };
    struct SpritePalette sprPalette = { palette, paletteTag };

    sprTemplate.tileTag = tileTag;
    sprTemplate.paletteTag = paletteTag;
    sprTemplate.oam = &sMonMarkingsOamData;
    sprTemplate.anims = sMonMarkingsAnimTable2;
    sprTemplate.images = NULL;
    sprTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sprTemplate.callback = nullsub_65;

    sheet.size = size * 0x80;

    LoadSpriteSheet(&sheet);
    LoadSpritePalette(&sprPalette);

    spriteId = CreateSprite(&sprTemplate, 0, 0, 0);
    if (spriteId != 64)
        return  &gSprites[spriteId];
    else
        return NULL;
}

void HandleDmaCopy16Defvars(u8 markings, void *dest)
{
    DmaCopy16Defvars(3, gMonMarkingsMenuGfx + markings * 0x80, dest, 0x80);
}
