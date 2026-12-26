#include "global.h"
#include "starter_choose.h"
#include "data.h"
#include "decompress.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/species.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "trig.h"
#include "scanline_effect.h"

extern u16 gSpecialVar_Result;
extern struct SpriteTemplate gCreatingSpriteTemplate;

//--------------------------------------------------
// Graphics Data
//--------------------------------------------------

const u16 gBirchBagGrassPal[2][16] =
{
    INCBIN_U16("graphics/misc/birch_bag.gbapal"),
    INCBIN_U16("graphics/misc/birch_grass.gbapal"),
};
static const u16 gBirchBallarrow_Pal[] = INCBIN_U16("graphics/misc/birch_ballarrow.gbapal");
static const u16 gBirchCircle_Pal[] = INCBIN_U16("graphics/misc/birch_circle.gbapal");
const u8 gBirchBagTilemap[] = INCBIN_U8("graphics/misc/birch_bag_map.bin.lz");
const u8 gBirchGrassTilemap[] = INCBIN_U8("graphics/misc/birch_grass_map.bin.lz");
const u8 gBirchHelpGfx[] = INCBIN_U8("graphics/misc/birch_help.4bpp.lz");
static const u8 gBirchBallarrow_Gfx[] = INCBIN_U8("graphics/misc/birch_ballarrow.4bpp.lz");
static const u8 gBirchCircle_Gfx[] = INCBIN_U8("graphics/misc/birch_circle.4bpp.lz");
static const u8 gStarterChoose_PokeballCoords[][2] =
{
    {60, 64},
    {120, 88},
    {180, 64},
};
const u8 sStarterChooseLabelData[][2] = {
    {3, 9},
    {17, 10},
    {12, 4},
};
static const u16 sStarterMons[] = {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP};
static const struct OamData gOamData_AffineOff_ObjNormal_32x32_6 =
{
    .y = 160,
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
static const struct OamData gOamData_AffineOff_ObjNormal_32x32_7 =
{
    .y = 160,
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
static const struct OamData gOamData_AffineDouble_ObjNormal_64x64_4 =
{
    .y = 160,
    .affineMode = 3,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const u8 sStarterSpritePositions[][2] =
{
    {60, 32},
    {120, 56},
    {180, 32},
    {0, 0},
};
static const union AnimCmd gStarterChooseSpriteAnim001[] =
{
    ANIMCMD_FRAME(48, 30),
    ANIMCMD_END,
};

const union AnimCmd sAnim_ItemBag_1[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END,
};

static const union AnimCmd gStarterChooseSpriteAnim003[] =
{
    ANIMCMD_FRAME(16, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(16, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd gStarterChooseSpriteAnim004[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const gStarterChooseSpriteAnimTable001[] =
{
    gStarterChooseSpriteAnim001,
};

const union AnimCmd *const sAnims_ItemBag[] =
{
    sAnim_ItemBag_1,
};

const union AnimCmd *const sStarterChooseBallAnimTable[] =
{
    gStarterChooseSpriteAnim003,
};

static const union AnimCmd *const gStarterChooseSpriteAnimTable003[] =
{
    gStarterChooseSpriteAnim004,
};

const union AffineAnimCmd gStarterChooseSpriteAffineAnim001[] =
{
    AFFINEANIMCMD_FRAME(16, 16, 0,  0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 15),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd gStarterChooseSpriteAffineAnim002[] =
{
    AFFINEANIMCMD_FRAME(20, 20, 0, 0),
    AFFINEANIMCMD_FRAME(20, 20, 0, 15),
    AFFINEANIMCMD_END,
};
const union AffineAnimCmd *const sStarterChooseBagAffineAnimTable[] =
{
    gStarterChooseSpriteAffineAnim001,
};

static const union AffineAnimCmd *const gStarterChooseSpriteAffineAnimTable002[] =
{
    gStarterChooseSpriteAffineAnim002,
};
static const struct CompressedSpriteSheet sStarterChooseBallArrowSpriteSheet[] =
{
    {gBirchBallarrow_Gfx, 0x0800, 0x1000},
    {NULL},
};
static const struct CompressedSpriteSheet sStarterChooseCircleSpriteSheet[] =
{
    {gBirchCircle_Gfx, 0x0800, 0x1001},
    {NULL},
};
const struct SpritePalette gStarterChooseSpritePalettes[] =
{
    {gBirchBallarrow_Pal, 0x1000},
    {gBirchCircle_Pal, 0x1001},
    {NULL},
};
static void HandleSin(struct Sprite *sprite);
static const struct SpriteTemplate gStarterChooseSpriteTemplate001 =
{
    .tileTag = 4096,
    .paletteTag = 4096,
    .oam = &gOamData_AffineOff_ObjNormal_32x32_6,
    .anims = gStarterChooseSpriteAnimTable001,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = HandleSin,
};
static void StartSpriteAnimIfDifferentPrepare(struct Sprite *sprite);
static const struct SpriteTemplate gStarterChooseSpriteTemplate002 =
{
    .tileTag = 4096,
    .paletteTag = 4096,
    .oam = &gOamData_AffineOff_ObjNormal_32x32_7,
    .anims = (const union AnimCmd *const *)sAnims_ItemBag,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = StartSpriteAnimIfDifferentPrepare,
};
static void StarterPokemonSpriteAnimCallback(struct Sprite *sprite);
static const struct SpriteTemplate gStarterChooseSpriteTemplate003 =
{
    .tileTag = 4097,
    .paletteTag = 4097,
    .oam = &gOamData_AffineDouble_ObjNormal_64x64_4,
    .anims = gStarterChooseSpriteAnimTable003,
    .images = NULL,
    .affineAnims = gStarterChooseSpriteAffineAnimTable002,
    .callback = StarterPokemonSpriteAnimCallback,
};

static void MainCallback2(void);
static void Task_StarterChoose1(u8 taskId);
static void Task_StarterChoose2(u8 taskId);
static void Task_StarterChoose3(u8 taskId);
static void Task_StarterChoose4(u8 taskId);
static void Task_StarterChoose5(u8 taskId);
static void Task_StarterChoose6(u8 taskId);

static void CreateStarterPokemonLabel(u8, u8);
static u8 CreatePokemonFrontSprite(u16, u8, u8);

//Position of the sprite of the selected starter Pokemon
#define STARTER_PKMN_POS_X 120
#define STARTER_PKMN_POS_Y 64

//Retrieves one of the available starter Pokemon
u16 GetStarterPokemon(u16 n)
{
    if (n > 3)
        n = 0;
    return sStarterMons[n];
}

static void VblankCallback(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

#define tStarterSelection data[0]
#define tPkmnSpriteId data[1]
#define tCircleSpriteId data[2]

void CB2_ChooseStarter(void)
{
    u16 savedIme;
    u8 taskId;
    u8 spriteId;

    SetVBlankCallback(NULL);

    REG_DISPCNT = 0;
    REG_BG3CNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);

    LZ77UnCompVram(&gBirchHelpGfx, (void *)VRAM);
    LZ77UnCompVram(&gBirchBagTilemap, (void *)(VRAM + 0x3000));
    LZ77UnCompVram(&gBirchGrassTilemap, (void *)(VRAM + 0x3800));
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    LoadPalette(gBirchBagGrassPal, 0, sizeof(gBirchBagGrassPal));
    LoadCompressedObjectPic(&sStarterChooseBallArrowSpriteSheet[0]);
    LoadCompressedObjectPic(&sStarterChooseCircleSpriteSheet[0]);
    LoadSpritePalettes(gStarterChooseSpritePalettes);
    Text_LoadWindowTemplate(0);
    InitMenuWindow(6);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

    SetVBlankCallback(VblankCallback);
    SetMainCallback2(MainCallback2);

    REG_WININ = 0x3F;
    REG_WINOUT = 0x1F;
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_BLDCNT = 0xFE;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x7;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;

    taskId = CreateTask(Task_StarterChoose1, 0);
    gTasks[taskId].tStarterSelection = 1;

    //Create hand sprite
    spriteId = CreateSprite(&gStarterChooseSpriteTemplate001, 120, 56, 2);
    gSprites[spriteId].data[0] = taskId;

    //Create three Pokeball sprites
    spriteId = CreateSprite(
      &gStarterChooseSpriteTemplate002,
      gStarterChoose_PokeballCoords[0][0], gStarterChoose_PokeballCoords[0][1], 2);
    gSprites[spriteId].data[0] = taskId;
    gSprites[spriteId].data[1] = 0;
    spriteId = CreateSprite(
      &gStarterChooseSpriteTemplate002,
      gStarterChoose_PokeballCoords[1][0], gStarterChoose_PokeballCoords[1][1], 2);
    gSprites[spriteId].data[0] = taskId;
    gSprites[spriteId].data[1] = 1;
    spriteId = CreateSprite(
      &gStarterChooseSpriteTemplate002,
      gStarterChoose_PokeballCoords[2][0], gStarterChoose_PokeballCoords[2][1], 2);
    gSprites[spriteId].data[0] = taskId;
    gSprites[spriteId].data[1] = 2;
}

static void MainCallback2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void Task_StarterChoose1(u8 taskId)
{
    CreateStarterPokemonLabel(0xFF, gTasks[taskId].tStarterSelection);
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gOtherText_BirchInTrouble, 3, 15);
    gTasks[taskId].func = Task_StarterChoose2;
}

static void Task_StarterChoose2(u8 taskId)
{
    u8 selection = gTasks[taskId].tStarterSelection;

    if (JOY_NEW(A_BUTTON))
    {
        u8 spriteId;

        Menu_EraseWindowRect(
          sStarterChooseLabelData[selection][0],
          sStarterChooseLabelData[selection][1],
          sStarterChooseLabelData[selection][0] + 8,
          sStarterChooseLabelData[selection][1] + 3);

        REG_WIN0H = 0;
        REG_WIN0V = 0;

        //Create white circle background
        spriteId = CreateSprite(
          &gStarterChooseSpriteTemplate003,
          gStarterChoose_PokeballCoords[selection][0],
          gStarterChoose_PokeballCoords[selection][1],
          1);
        gTasks[taskId].tCircleSpriteId = spriteId;

        //Create Pokemon sprite
        spriteId = CreatePokemonFrontSprite(
          GetStarterPokemon(gTasks[taskId].tStarterSelection),
          gStarterChoose_PokeballCoords[selection][0],
          gStarterChoose_PokeballCoords[selection][1]);
        gSprites[spriteId].affineAnims = sStarterChooseBagAffineAnimTable;
        gSprites[spriteId].callback = StarterPokemonSpriteAnimCallback;
        gTasks[taskId].tPkmnSpriteId = spriteId;

        gTasks[taskId].func = Task_StarterChoose3;
    }
    else
    {
        if (JOY_NEW(DPAD_LEFT) && selection > 0)
        {
            gTasks[taskId].tStarterSelection--;
            CreateStarterPokemonLabel(selection, gTasks[taskId].tStarterSelection);
        }
        else if (JOY_NEW(DPAD_RIGHT) && selection < 2)
        {
            gTasks[taskId].tStarterSelection++;
            CreateStarterPokemonLabel(selection, gTasks[taskId].tStarterSelection);
        }
    }
}

static void Task_StarterChoose3(u8 taskId)
{
    if (gSprites[gTasks[taskId].tCircleSpriteId].affineAnimEnded &&
      gSprites[gTasks[taskId].tCircleSpriteId].x == STARTER_PKMN_POS_X &&
      gSprites[gTasks[taskId].tCircleSpriteId].y == STARTER_PKMN_POS_Y)
    {
        gTasks[taskId].func = Task_StarterChoose4;
    }
}

static void Task_StarterChoose4(u8 taskId)
{
    PlayCry_Normal(GetStarterPokemon(gTasks[taskId].tStarterSelection), 0);
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    //"Do you choose this POKEMON?"
    Menu_PrintText(gOtherText_DoYouChoosePoke, 3, 15);
    DisplayYesNoMenu(21, 7);
    gTasks[taskId].func = Task_StarterChoose5;
}

static void Task_StarterChoose5(u8 taskId)
{
    u8 spriteId;

    switch (Menu_ProcessInputNoWrap_())
    {
    case 0:  // YES
        //Return the starter choice and exit.
        gSpecialVar_Result = gTasks[taskId].tStarterSelection;
        SetMainCallback2(gMain.savedCallback);
        break;
    case 1:  // NO
    case -1: // B button
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(21, 7, 27, 12);

        spriteId = gTasks[taskId].tPkmnSpriteId;
        FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[spriteId].oam.paletteNum));
        FreeOamMatrix(gSprites[spriteId].oam.matrixNum);
        DestroySprite(&gSprites[spriteId]);

        spriteId = gTasks[taskId].tCircleSpriteId;
        FreeOamMatrix(gSprites[spriteId].oam.matrixNum);
        DestroySprite(&gSprites[spriteId]);
        gTasks[taskId].func = Task_StarterChoose6;
        break;
    }
}

static void Task_StarterChoose6(u8 taskId)
{
    gTasks[taskId].func = Task_StarterChoose1;
}

void AddTextColorCtrlCode(u8 *string, u8 bgColor, u8 textColor, u8 shadowColor)
{
    *(string++) = EXT_CTRL_CODE_BEGIN;
    *(string++) = 4;
    *(string++) = textColor;
    *(string++) = bgColor;
    *(string++) = shadowColor;
}

#define SET_CHAR(str, index, c) \
{                               \
    u8 *p = str + index;        \
    *p = c;                     \
}

#define WIN_RANGE_ADD(a, b) (((a) << 8) + (b))

static void CreateStarterPokemonLabel(u8 prevSelection, u8 selection)
{
    u8 srcIndex;
    u8 dstIndex;
    u8 labelLeft;
    u8 labelRight;
    u8 labelTop;
    u8 labelBottom;
    u16 rightX;
    const u8 *category;
    u8 categoryText[16];
    u8 speciesName[16];
    u16 species;

    if (prevSelection != 0xFF)
    {
        //Remove the old Pokemon label
        Menu_EraseWindowRect(
            sStarterChooseLabelData[prevSelection][0],
            sStarterChooseLabelData[prevSelection][1],
            sStarterChooseLabelData[prevSelection][0] + 8,
            sStarterChooseLabelData[prevSelection][1] + 3);
        REG_WIN0H = 0;
        REG_WIN0V = 0;
    }

    species = GetStarterPokemon(selection);
    category = GetPokemonCategory(SpeciesToNationalPokedexNum(species));
    AddTextColorCtrlCode(categoryText, 0, 15, 8);
    srcIndex = 0;
    dstIndex = 5;
    while (category[srcIndex] != CHAR_SPACE && srcIndex < 5)
    {
        categoryText[dstIndex] = category[srcIndex];
        srcIndex++;
        dstIndex++;
    }
    for (srcIndex = 0; srcIndex < 5; srcIndex++, dstIndex++)
    {
        categoryText[dstIndex] = gOtherText_Poke[srcIndex];
    }
    categoryText[dstIndex] = EOS;

    AddTextColorCtrlCode(speciesName, 0, 15, 8);
    srcIndex = 0;
    dstIndex = 5;
    while (gSpeciesNames[species][srcIndex] != EOS && srcIndex < 10)
    {
        speciesName[dstIndex] = gSpeciesNames[species][srcIndex];
        srcIndex++;
        dstIndex++;
    }
    speciesName[dstIndex] = EOS;

    Menu_PrintText(categoryText, sStarterChooseLabelData[selection][0], sStarterChooseLabelData[selection][1]);
    rightX = sStarterChooseLabelData[selection][0] + 9;
    Menu_PrintText(
        speciesName,
        rightX - srcIndex,
        sStarterChooseLabelData[selection][1] + 2);

    labelLeft = sStarterChooseLabelData[selection][0] * 8 - 4;
    labelRight = rightX * 8 + 4;
    labelTop = sStarterChooseLabelData[selection][1] * 8;
    labelBottom = (sStarterChooseLabelData[selection][1] + 4) * 8;
    REG_WIN0H = WIN_RANGE_ADD(labelLeft, labelRight);
    REG_WIN0V = WIN_RANGE_ADD(labelTop, labelBottom);
}

static void nullsub_72(struct Sprite *sprite)
{
}

static u8 CreatePokemonFrontSprite(u16 species, u8 x, u8 y)
{
    u8 spriteId;

    DecompressPicFromTable_2(
      &gMonFrontPicTable[species],
      gMonFrontPicCoords[species].coords, gMonFrontPicCoords[species].y_offset,
      gMonSpriteGfx_Sprite_ptr[0], gMonSpriteGfx_Sprite_ptr[1],
      species);
    LoadCompressedObjectPalette(&gMonPaletteTable[species]);
    SetMultiuseSpriteTemplateToPokemon(species, 1);
    spriteId = CreateSprite(&gCreatingSpriteTemplate, x, y, 0);
    gSprites[spriteId].callback = nullsub_72;
    gSprites[spriteId].oam.priority = 0;
    return spriteId;
}

//Sprite callback
static void HandleSin(struct Sprite *sprite)
{
    sprite->x = sStarterSpritePositions[gTasks[sprite->data[0]].tStarterSelection][0];
    sprite->y = sStarterSpritePositions[gTasks[sprite->data[0]].tStarterSelection][1];
    sprite->y2 = Sin(sprite->data[1], 8);
    sprite->data[1] = (u8)sprite->data[1] + 4;
}

//Sprite callback
static void StartSpriteAnimIfDifferentPrepare(struct Sprite *sprite)
{
    if (gTasks[sprite->data[0]].tStarterSelection == sprite->data[1])
        StartSpriteAnimIfDifferent(sprite, 1);
    else
        StartSpriteAnimIfDifferent(sprite, 0);
}

//Sprite callback
static void StarterPokemonSpriteAnimCallback(struct Sprite *sprite)
{
    //Move sprite to upper center of screen
    if (sprite->x > STARTER_PKMN_POS_X)
        sprite->x -= 4;
    if (sprite->x < STARTER_PKMN_POS_X)
        sprite->x += 4;
    if (sprite->y > STARTER_PKMN_POS_Y)
        sprite->y -= 2;
    if (sprite->y < STARTER_PKMN_POS_Y)
        sprite->y += 2;
}
