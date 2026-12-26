
#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "pokemon_menu.h"
#include "fldeff.h"
#include "script.h"
#include "secret_base.h"
#include "sound.h"
#include "constants/field_effects.h"
#include "constants/metatile_behaviors.h"
#include "constants/songs.h"

extern u8 DoSecretBaseCaveFieldEffectScript[];
extern u8 DoSecretBaseTreeFieldEffectScript[];
extern u8 DoSecretBaseShrubFieldEffectScript[];

const u8 sCaveEntrance_Gfx0[] = INCBIN_U8("graphics/unknown_sprites/83D259C/0.4bpp");
const u8 sCaveEntrance_Gfx1[] = INCBIN_U8("graphics/unknown_sprites/83D259C/1.4bpp");
const u8 sCaveEntrance_Gfx2[] = INCBIN_U8("graphics/unknown_sprites/83D259C/2.4bpp");
const u8 sCaveEntrance_Gfx3[] = INCBIN_U8("graphics/unknown_sprites/83D259C/3.4bpp");
const u8 sCaveEntrance_Gfx4[] = INCBIN_U8("graphics/unknown_sprites/83D259C/4.4bpp");
const u8 sSecretPowerBlankTiles[32] = {0};
const u16 gFieldEffectObjectPalette7[] = INCBIN_U16("graphics/field_effect_objects/palettes/07.gbapal");
const u8 sShrubEntrance_Gfx0[] = INCBIN_U8("graphics/unknown_sprites/83D25EC/0.4bpp");
const u8 sShrubEntrance_Gfx1[] = INCBIN_U8("graphics/unknown_sprites/83D25EC/1.4bpp");
const u8 sShrubEntrance_Gfx2[] = INCBIN_U8("graphics/unknown_sprites/83D25EC/2.4bpp");
const u8 sShrubEntrance_Gfx3[] = INCBIN_U8("graphics/unknown_sprites/83D25EC/3.4bpp");
const u8 sShrubEntrance_Gfx4[] = INCBIN_U8("graphics/unknown_sprites/83D25EC/4.4bpp");
const u8 sTreeEntrance_Gfx0[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/0.4bpp");
const u8 sTreeEntrance_Gfx1[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/1.4bpp");
const u8 sTreeEntrance_Gfx2[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/2.4bpp");
const u8 sTreeEntrance_Gfx3[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/3.4bpp");
const u8 sTreeEntrance_Gfx4[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/4.4bpp");
const u8 sTreeEntrance_UnusedGfx[] = INCBIN_U8("graphics/unknown_sprites/83D25C4/5.4bpp");  // unused
const u16 gFieldEffectObjectPalette8[] = INCBIN_U16("graphics/field_effect_objects/palettes/08.gbapal");
const u8 sSecretPowerDecorationGfx0[] = INCBIN_U8("graphics/unknown_sprites/83D2688/0.4bpp");
const u8 sSecretPowerDecorationGfx1[] = INCBIN_U8("graphics/unknown_sprites/83D2688/1.4bpp");
const u8 sSecretPowerDecorationGfx2[] = INCBIN_U8("graphics/unknown_sprites/83D2688/2.4bpp");

static const struct OamData sSecretPowerEntranceOam =
{
    .size = 1,
    .priority = 2,
};

const union AnimCmd sAnim_CaveEntranceOpen[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_END,
};

const union AnimCmd sAnim_TreeEntranceOpen[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_END,
};

const union AnimCmd sAnim_TreeEntranceClose[] =
{
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};

const union AnimCmd sAnim_TreeEntranceOpenFlipped[] =
{
    ANIMCMD_FRAME(0, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(3, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(4, 8, .hFlip = TRUE),
    ANIMCMD_END,
};

const union AnimCmd sAnim_TreeEntranceCloseFlipped[] =
{
    ANIMCMD_FRAME(4, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(3, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(2, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(1, 8, .hFlip = TRUE),
    ANIMCMD_FRAME(0, 8, .hFlip = TRUE),
    ANIMCMD_END,
};

const union AnimCmd sAnim_ShrubEntranceOpen[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_END,
};

const union AnimCmd *const sAnims_CaveEntrance[] =
{
    sAnim_CaveEntranceOpen,
};

const union AnimCmd *const sSecretPowerSpriteAnimTable1[] =
{
    sAnim_TreeEntranceOpen,
    sAnim_TreeEntranceClose,
    sAnim_TreeEntranceOpenFlipped,
    sAnim_TreeEntranceCloseFlipped,
};

const union AnimCmd *const sSecretPowerSpriteAnimTable2[] =
{
    sAnim_ShrubEntranceOpen,
};

const struct SpriteFrameImage sFrames_CaveEntrance[] =
{
    {sCaveEntrance_Gfx0, 0x80},
    {sCaveEntrance_Gfx1, 0x80},
    {sCaveEntrance_Gfx2, 0x80},
    {sCaveEntrance_Gfx3, 0x80},
    {sCaveEntrance_Gfx4, 0x80},
};

const struct SpriteFrameImage sFrames_TreeEntrance[] =
{
    {sTreeEntrance_Gfx0, 0x80},
    {sTreeEntrance_Gfx1, 0x80},
    {sTreeEntrance_Gfx2, 0x80},
    {sTreeEntrance_Gfx3, 0x80},
    {sTreeEntrance_Gfx4, 0x80},
};

const struct SpriteFrameImage sFrames_ShrubEntrance[] =
{
    {sShrubEntrance_Gfx0, 0x80},
    {sShrubEntrance_Gfx1, 0x80},
    {sShrubEntrance_Gfx2, 0x80},
    {sShrubEntrance_Gfx3, 0x80},
    {sShrubEntrance_Gfx4, 0x80},
};

static void CaveEntranceSpriteCallback1(struct Sprite *);
static const struct SpriteTemplate sSpriteTemplate_CaveEntrance =
{
    .tileTag = 0xFFFF,
    .paletteTag = 4099,
    .oam = &sSecretPowerEntranceOam,
    .anims = sAnims_CaveEntrance,
    .images = sFrames_CaveEntrance,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = CaveEntranceSpriteCallback1,
};

static void TreeEntranceSpriteCallback1(struct Sprite *);
const struct SpriteTemplate sSpriteTemplate_TreeEntrance =
{
    .tileTag = 0xFFFF,
    .paletteTag = 4104,
    .oam = &sSecretPowerEntranceOam,
    .anims = sSecretPowerSpriteAnimTable1,
    .images = sFrames_TreeEntrance,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = TreeEntranceSpriteCallback1,
};

static void ShrubEntranceSpriteCallback1(struct Sprite *);
const struct SpriteTemplate sSpriteTemplate_ShrubEntrance =
{
    .tileTag = 0xFFFF,
    .paletteTag = 4104,
    .oam = &sSecretPowerEntranceOam,
    .anims = sSecretPowerSpriteAnimTable2,
    .images = sFrames_ShrubEntrance,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = ShrubEntranceSpriteCallback1,
};

const struct SpritePalette gFieldEffectObjectPaletteInfo7 =
    {gFieldEffectObjectPalette7, 0x1003};
const struct SpritePalette gFieldEffectObjectPaletteInfo8 = {gFieldEffectObjectPalette8, 0x1008};

static void FieldCallback_SecretBaseCave(void);
static void StartSecretBaseCaveFieldEffect(void);
static void CaveEntranceSpriteCallback2(struct Sprite *);
static void CaveEntranceSpriteCallbackEnd(struct Sprite *);
static void FieldCallback_SecretBaseTree(void);
static void StartSecretBaseTreeFieldEffect(void);
static void TreeEntranceSpriteCallback2(struct Sprite *);
static void TreeEntranceSpriteCallbackEnd(struct Sprite *);
static void FieldCallback_SecretBaseShrub(void);
static void StartSecretBaseShrubFieldEffect(void);
static void ShrubEntranceSpriteCallback2(struct Sprite *sprite);
static void ShrubEntranceSpriteCallbackEnd(struct Sprite *sprite);

static void SetCurrentSecretBase(void)
{
    SetCurrentSecretBaseFromPosition(&gPlayerFacingPosition, gMapHeader.events);
    SetCurrentSecretBaseVar();
}

static void AdjustSecretPowerSpritePixelOffsets(void)
{
    switch (gFieldEffectArguments[1])
    {
    case DIR_SOUTH:
        gFieldEffectArguments[5] = 8;
        gFieldEffectArguments[6] = 40;
        break;
    case DIR_NORTH:
        gFieldEffectArguments[5] = 8;
        gFieldEffectArguments[6] = 8;
        break;
    case DIR_WEST:
        gFieldEffectArguments[5] = -8;
        gFieldEffectArguments[6] = 24;
        break;
    case DIR_EAST:
        gFieldEffectArguments[5] = 24;
        gFieldEffectArguments[6] = 24;
        break;
    }
}


bool8 SetUpFieldMove_SecretPower(void)
{
    u8 behavior;

    CheckPlayerHasSecretBase();
    if (gSpecialVar_Result == 1 || GetPlayerFacingDirection() != DIR_NORTH)
        return FALSE;

    GetXYCoordsOneStepInFrontOfPlayer(&gPlayerFacingPosition.x, &gPlayerFacingPosition.y);
    behavior = MapGridGetMetatileBehaviorAt(gPlayerFacingPosition.x, gPlayerFacingPosition.y);

    if (MetatileBehavior_IsSecretBaseCave(behavior) == TRUE)
    {
        SetCurrentSecretBase();
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_SecretBaseCave;
        return TRUE;
    }

    if (MetatileBehavior_IsSecretBaseTree(behavior) == TRUE)
    {
        SetCurrentSecretBase();
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_SecretBaseTree;
        return TRUE;
    }

    if (MetatileBehavior_IsSecretBaseShrub(behavior) == TRUE)
    {
        SetCurrentSecretBase();
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_SecretBaseShrub;
        return TRUE;
    }

    return FALSE;
}

static void FieldCallback_SecretBaseCave(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    ScriptContext_SetupScript(DoSecretBaseCaveFieldEffectScript);
}

bool8 FldEff_UseSecretPowerCave(void)
{
    u8 taskId = oei_task_add();

    gTasks[taskId].data[8] = (uintptr_t)StartSecretBaseCaveFieldEffect >> 16;
    gTasks[taskId].data[9] = (uintptr_t)StartSecretBaseCaveFieldEffect;

    return FALSE;
}

static void StartSecretBaseCaveFieldEffect(void)
{
    FieldEffectActiveListRemove(FLDEFF_USE_SECRET_POWER_CAVE);
    FieldEffectStart(FLDEFF_SECRET_POWER_CAVE);
}

bool8 FldEff_SecretPowerCave(void)
{
    AdjustSecretPowerSpritePixelOffsets();
    CreateSprite(
        &sSpriteTemplate_CaveEntrance,
        gSprites[gPlayerAvatar.spriteId].oam.x + gFieldEffectArguments[5],
        gSprites[gPlayerAvatar.spriteId].oam.y + gFieldEffectArguments[6],
        148);
    return FALSE;
}

static void CaveEntranceSpriteCallback1(struct Sprite *sprite)
{
    PlaySE(SE_M_ROCK_THROW);
    sprite->data[0] = 0;
    sprite->callback = CaveEntranceSpriteCallback2;
}

static void CaveEntranceSpriteCallback2(struct Sprite *sprite)
{
    if (sprite->data[0] < 40)
    {
        sprite->data[0]++;
        if (sprite->data[0] == 20)
            SetOpenedSecretBaseMetatile();
    }
    else
    {
        sprite->data[0] = 0;
        sprite->callback = CaveEntranceSpriteCallbackEnd;
    }
}

static void CaveEntranceSpriteCallbackEnd(struct Sprite *sprite)
{
    FieldEffectStop(sprite, FLDEFF_SECRET_POWER_CAVE);
    ScriptContext_Enable();
}

static void FieldCallback_SecretBaseTree(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    ScriptContext_SetupScript(DoSecretBaseTreeFieldEffectScript);
}

bool8 FldEff_UseSecretPowerTree(void)
{
    u8 taskId = oei_task_add();

    gTasks[taskId].data[8] = (uintptr_t)StartSecretBaseTreeFieldEffect >> 16;
    gTasks[taskId].data[9] = (uintptr_t)StartSecretBaseTreeFieldEffect;

    return FALSE;
}

static void StartSecretBaseTreeFieldEffect(void)
{
    FieldEffectActiveListRemove(FLDEFF_USE_SECRET_POWER_TREE);
    FieldEffectStart(FLDEFF_SECRET_POWER_TREE);
}

bool8 FldEff_SecretPowerTree(void)
{
    s16 behavior = MapGridGetMetatileBehaviorAt(gPlayerFacingPosition.x, gPlayerFacingPosition.y) & 0xFFF;

    if (behavior == MB_SECRET_BASE_SPOT_TREE_1)
        gFieldEffectArguments[7] = 0;

    if (behavior == MB_SECRET_BASE_SPOT_TREE_2)
        gFieldEffectArguments[7] = 2;

    AdjustSecretPowerSpritePixelOffsets();
    CreateSprite(
        &sSpriteTemplate_TreeEntrance,
        gSprites[gPlayerAvatar.spriteId].oam.x + gFieldEffectArguments[5],
        gSprites[gPlayerAvatar.spriteId].oam.y + gFieldEffectArguments[6],
        148);

    if (gFieldEffectArguments[7] == 1 || gFieldEffectArguments[7] == 3)
        SetOpenedSecretBaseMetatile();

    return FALSE;
}

static void TreeEntranceSpriteCallback1(struct Sprite *sprite)
{
    PlaySE(SE_M_SCRATCH);
    sprite->animNum = gFieldEffectArguments[7];
    sprite->data[0] = 0;
    sprite->callback = TreeEntranceSpriteCallback2;
}

static void TreeEntranceSpriteCallback2(struct Sprite *sprite)
{
    sprite->data[0]++;

    if (sprite->data[0] >= 40)
    {
        if (gFieldEffectArguments[7] == 0 || gFieldEffectArguments[7] == 2)
            SetOpenedSecretBaseMetatile();

        sprite->data[0] = 0;
        sprite->callback = TreeEntranceSpriteCallbackEnd;
    }
}

static void TreeEntranceSpriteCallbackEnd(struct Sprite *sprite)
{
    FieldEffectStop(sprite, FLDEFF_SECRET_POWER_TREE);
    ScriptContext_Enable();
}

static void FieldCallback_SecretBaseShrub(void)
{
    gFieldEffectArguments[0] = gLastFieldPokeMenuOpened;
    ScriptContext_SetupScript(DoSecretBaseShrubFieldEffectScript);
}

bool8 FldEff_UseSecretPowerShrub(void)
{
    u8 taskId = oei_task_add();

    gTasks[taskId].data[8] = (uintptr_t)StartSecretBaseShrubFieldEffect >> 16;
    gTasks[taskId].data[9] = (uintptr_t)StartSecretBaseShrubFieldEffect;

    return FALSE;
}

static void StartSecretBaseShrubFieldEffect(void)
{
    FieldEffectActiveListRemove(FLDEFF_USE_SECRET_POWER_SHRUB);
    FieldEffectStart(FLDEFF_SECRET_POWER_SHRUB);
}

bool8 FldEff_SecretPowerShrub(void)
{
    AdjustSecretPowerSpritePixelOffsets();
    CreateSprite(
        &sSpriteTemplate_ShrubEntrance,
        gSprites[gPlayerAvatar.spriteId].oam.x + gFieldEffectArguments[5],
        gSprites[gPlayerAvatar.spriteId].oam.y + gFieldEffectArguments[6],
        148);
    return FALSE;
}

static void ShrubEntranceSpriteCallback1(struct Sprite *sprite)
{
    PlaySE(SE_M_POISON_POWDER);
    sprite->data[0] = 0;
    sprite->callback = ShrubEntranceSpriteCallback2;
}

static void ShrubEntranceSpriteCallback2(struct Sprite *sprite)
{
    if (sprite->data[0] < 40)
    {
        sprite->data[0]++;
        if (sprite->data[0] == 20)
            SetOpenedSecretBaseMetatile();
    }
    else
    {
        sprite->data[0] = 0;
        sprite->callback = ShrubEntranceSpriteCallbackEnd;
    }
}

static void ShrubEntranceSpriteCallbackEnd(struct Sprite *sprite)
{
    FieldEffectStop(sprite, FLDEFF_SECRET_POWER_SHRUB);
    ScriptContext_Enable();
}

#include "field_camera.h"
#include "task.h"

static void Task_SecretBasePCTurnOn(u8);

u32 FldEff_SecretBasePCTurnOn(void)
{
    s16 x, y;
    u8 taskId;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    taskId = CreateTask(Task_SecretBasePCTurnOn, 0);
    gTasks[taskId].data[0] = x;
    gTasks[taskId].data[1] = y;
    gTasks[taskId].data[2] = 0;

    return 0;
}

static void Task_SecretBasePCTurnOn(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[2])
    {
    case 4:
    case 12:
        MapGridSetMetatileIdAt(data[0], data[1], 548);
        CurrentMapDrawMetatileAt(data[0], data[1]);
        break;
    case 8:
    case 16:
        MapGridSetMetatileIdAt(data[0], data[1], 544);
        CurrentMapDrawMetatileAt(data[0], data[1]);
        break;
    case 20:
        MapGridSetMetatileIdAt(data[0], data[1], 548);
        CurrentMapDrawMetatileAt(data[0], data[1]);
        FieldEffectActiveListRemove(FLDEFF_SECRET_BASE_PC_TURN_ON);
        ScriptContext_Enable();
        DestroyTask(taskId);
        return;
    }

    data[2]++;
}

void DoSecretBasePCTurnOffEffect(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    PlaySE(SE_PC_OFF);

    if (!VarGet(VAR_CURRENT_SECRET_BASE))
        MapGridSetMetatileIdAt(x, y, 3616);
    else
        MapGridSetMetatileIdAt(x, y, 3617);

    CurrentMapDrawMetatileAt(x, y);
}

#include "event_object_movement.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"

extern const u8 sSecretPowerDecorationGfx0[];
extern const u8 sSecretPowerDecorationGfx1[];
extern const u8 sSecretPowerDecorationGfx2[];
extern const u16 gTilesetPalettes_SecretBase[][16];

const struct OamData gOamData_AffineOff_ObjNormal_16x32_4 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 2,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gFldeffDecorationSpriteAnim001[] =
{
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_END,
};

const union AnimCmd *const gFldeffDecorationSpriteAnimTable001[] =
{
    gFldeffDecorationSpriteAnim001,
};

const struct SpriteFrameImage gFldeffDecorationSpriteImageTable001[] =
{
    {sSecretPowerDecorationGfx0, 0x100},
    {sSecretPowerDecorationGfx1, 0x100},
    {sSecretPowerDecorationGfx2, 0x100},
};

void SpriteCB_SandPillar_0(struct Sprite *);
void SpriteCB_SandPillar_1(struct Sprite *);
void SpriteCB_SandPillar_2(struct Sprite *);
const struct SpriteTemplate gFldeffDecorationSpriteTemplate001 =
{
    .tileTag = 0xFFFF,
    .paletteTag = 4110,
    .oam = &gOamData_AffineOff_ObjNormal_16x32_4,
    .anims = gFldeffDecorationSpriteAnimTable001,
    .images = gFldeffDecorationSpriteImageTable001,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SandPillar_0,
};

// This uses one of the secret base palettes, so there is no "09.pal" file.
const struct SpritePalette gFieldEffectObjectPaletteInfo9 = {gTilesetPalettes_SecretBase[5], 0x100E};

extern const struct SpriteTemplate *const gFieldEffectObjectTemplatePointers[36];

static void Task_PopSecretBaseBalloon(u8);
static void DoBalloonSoundEffect(s16);

void PopSecretBaseBalloon(s16 metatileId, s16 x, s16 y)
{
    u8 taskId = CreateTask(Task_PopSecretBaseBalloon, 0);

    gTasks[taskId].data[0] = metatileId;
    gTasks[taskId].data[1] = x;
    gTasks[taskId].data[2] = y;
    gTasks[taskId].data[3] = 0;
    gTasks[taskId].data[4] = 1;
}

static void Task_PopSecretBaseBalloon(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (data[3]  == 6)
        data[3] = 0;
    else
        data[3]++;

    if (data[3] == 0)
    {
        if (data[4] == 2)
            DoBalloonSoundEffect(data[0]);
        MapGridSetMetatileIdAt(data[1], data[2], data[0] + data[4]);
        CurrentMapDrawMetatileAt(data[1], data[2]);
        if (data[4] == 3)
            DestroyTask(taskId);
        else
            data[4]++;
    }
}

static void DoBalloonSoundEffect(s16 metatileId)
{
    switch (metatileId)
    {
    case 824:
        PlaySE(SE_BALLOON_RED);
        break;
    case 828:
        PlaySE(SE_BALLOON_BLUE);
        break;
    case 832:
        PlaySE(SE_BALLOON_YELLOW);
        break;
    case 552:
        PlaySE(SE_MUD_BALL);
        break;
    }
}

bool8 FldEff_Nop47(void)
{
    return FALSE;
}

bool8 FldEff_Nop48(void)
{
    return FALSE;
}

static void DoSecretBaseBreakableDoorEffect(s16 x, s16 y)
{
    PlaySE(SE_BREAKABLE_DOOR);
    MapGridSetMetatileIdAt(x, y, 630);
    MapGridSetMetatileIdAt(x, y - 1, 622);
    CurrentMapDrawMetatileAt(x, y);
    CurrentMapDrawMetatileAt(x, y - 1);
}

static void Task_ShatterSecretBaseBreakableDoor(u8 taskId)
{
    if (gTasks[taskId].data[0] == 7)
    {
        DoSecretBaseBreakableDoorEffect(gTasks[taskId].data[1], gTasks[taskId].data[2]);
        DestroyTask(taskId);
    }
    else
    {
        gTasks[taskId].data[0]++;
    }
}

void ShatterSecretBaseBreakableDoor(s16 x, s16 y)
{
    u8 dir = GetPlayerFacingDirection();
    if (dir == DIR_SOUTH)
    {
        DoSecretBaseBreakableDoorEffect(x, y);
    }
    else if (dir == DIR_NORTH)
    {
        u8 taskId = CreateTask(Task_ShatterSecretBaseBreakableDoor, 5);
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = x;
        gTasks[taskId].data[2] = y;
    }
}

static void Task_SecretBaseMusicNoteMatSound(u8 taskId)
{
    if (gTasks[taskId].data[1] == 7)
    {
        switch (gTasks[taskId].data[0]) // metatileId
        {
        case 632:
            PlaySE(SE_NOTE_C);
            break;
        case 633:
            PlaySE(SE_NOTE_D);
            break;
        case 634:
            PlaySE(SE_NOTE_E);
            break;
        case 635:
            PlaySE(SE_NOTE_F);
            break;
        case 636:
            PlaySE(SE_NOTE_G);
            break;
        case 637:
            PlaySE(SE_NOTE_A);
            break;
        case 638:
            PlaySE(SE_NOTE_B);
            break;
        case 691:
            PlaySE(SE_NOTE_C_HIGH);
            break;
        }

        DestroyTask(taskId);
    }
    else
    {
        gTasks[taskId].data[1]++;
    }
}

void PlaySecretBaseMusicNoteMatSound(s16 metatileId)
{
    u8 taskId = CreateTask(Task_SecretBaseMusicNoteMatSound, 5);
    gTasks[taskId].data[0] = metatileId;
    gTasks[taskId].data[1] = 0;
}

void SpriteCB_GlitterMatSparkle(struct Sprite *sprite)
{
    sprite->data[0]++;
    if (sprite->data[0] == 8)
        PlaySE(SE_M_HEAL_BELL);
    if (sprite->data[0] >= 32)
        DestroySprite(sprite);
}

void DoSecretBaseGlitterMatSparkle(void)
{
    s16 x = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x;
    s16 y = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y;
    u8 spriteId;

    SetFieldEffectScreenPosition(&x, &y, 8, 4);
    spriteId = CreateSpriteAtEnd(gFieldEffectObjectTemplatePointers[22], x, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].coordOffsetEnabled = TRUE;
        gSprites[spriteId].oam.priority = 1;
        gSprites[spriteId].oam.paletteNum = 5;
        gSprites[spriteId].callback = SpriteCB_GlitterMatSparkle;
        gSprites[spriteId].data[0] = 0;
    }
}

bool8 FldEff_SandPillar(void)
{
    s16 x, y;

    LockPlayerFieldControls();
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gFieldEffectArguments[5] = x;
    gFieldEffectArguments[6] = y;

    switch (GetPlayerFacingDirection())
    {
    case DIR_SOUTH:
        CreateSprite(
            &gFldeffDecorationSpriteTemplate001,
            gSprites[gPlayerAvatar.spriteId].oam.x + 8,
            gSprites[gPlayerAvatar.spriteId].oam.y + 32,
            0);
        break;
    case DIR_NORTH:
        CreateSprite(
            &gFldeffDecorationSpriteTemplate001,
            gSprites[gPlayerAvatar.spriteId].oam.x + 8,
            gSprites[gPlayerAvatar.spriteId].oam.y,
            148);
        break;
    case DIR_WEST:
        CreateSprite(
            &gFldeffDecorationSpriteTemplate001,
            gSprites[gPlayerAvatar.spriteId].oam.x - 8,
            gSprites[gPlayerAvatar.spriteId].oam.y + 16,
            148);
        break;
    case DIR_EAST:
        CreateSprite(
            &gFldeffDecorationSpriteTemplate001,
            gSprites[gPlayerAvatar.spriteId].oam.x + 24,
            gSprites[gPlayerAvatar.spriteId].oam.y + 16,
            148);
        break;
    }

    return FALSE;
}

void SpriteCB_SandPillar_0(struct Sprite *sprite)
{
    PlaySE(SE_M_ROCK_THROW);
    if (MapGridGetMetatileIdAt(gFieldEffectArguments[5], gFieldEffectArguments[6] - 1) == 646)
        MapGridSetMetatileIdAt(gFieldEffectArguments[5], gFieldEffectArguments[6] - 1, 3586);
    else
        MapGridSetMetatileIdAt(gFieldEffectArguments[5], gFieldEffectArguments[6] - 1, 644);
    MapGridSetMetatileIdAt(gFieldEffectArguments[5], gFieldEffectArguments[6], 522);
    CurrentMapDrawMetatileAt(gFieldEffectArguments[5], gFieldEffectArguments[6] - 1);
    CurrentMapDrawMetatileAt(gFieldEffectArguments[5], gFieldEffectArguments[6]);
    sprite->data[0] = 0;
    sprite->callback = SpriteCB_SandPillar_1;
}

void SpriteCB_SandPillar_1(struct Sprite *sprite)
{
    if (sprite->data[0] < 18)
    {
        sprite->data[0]++;
    }
    else
    {
        MapGridSetMetatileIdAt(gFieldEffectArguments[5], gFieldEffectArguments[6], 3724);
        CurrentMapDrawMetatileAt(gFieldEffectArguments[5], gFieldEffectArguments[6]);
        sprite->data[0] = 0;
        sprite->callback = SpriteCB_SandPillar_2;
    }
}

void SpriteCB_SandPillar_2(struct Sprite *sprite)
{
    FieldEffectStop(sprite, FLDEFF_SAND_PILLAR);
    ScriptContext_Enable();
}

void GetShieldToyTVDecorationInfo(void)
{
    s16 x, y;
    s32 metatileId;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);

    metatileId = MapGridGetMetatileIdAt(x, y);

    switch (metatileId)
    {
    case 822:
        ConvertIntToDecimalStringN(gStringVar1, 100, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringCopy(gStringVar2, gSecretBaseText_GoldRank);
        gSpecialVar_Result = 0;
        break;
    case 734:
        ConvertIntToDecimalStringN(gStringVar1, 50, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringCopy(gStringVar2, gSecretBaseText_SilverRank);
        gSpecialVar_Result = 0;
        break;
    case 756:
        gSpecialVar_Result = 1;
        break;
    case 757:
        gSpecialVar_Result = 2;
        break;
    case 758:
        gSpecialVar_Result = 3;
        break;
    }
}

#include "fldeff_misc.h"

static void Task_FieldPoisonEffect(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 0:
        data[1] += 2;
        if (data[1] > 8)
        {
            data[0]++;
        }
        break;
    case 1:
        data[1] -= 2;
        if (data[1] == 0)
        {
            data[0]++;
        }
        break;
    case 2:
        DestroyTask(taskId);
        return;
    }

    REG_MOSAIC = (data[1] << 4) | data[1];
}

void FldeffPoison_Start(void)
{
    PlaySE(SE_FIELD_POISON);
    CreateTask(Task_FieldPoisonEffect, 80);
}

bool32 FldeffPoison_IsActive(void)
{
    return FuncIsActiveTask(Task_FieldPoisonEffect);
}

static void Task_WateringBerryTreeAnim_0(u8);
static void Task_WateringBerryTreeAnim_1(u8);
static void Task_WateringBerryTreeAnim_2(u8);
static void Task_WateringBerryTreeAnim_3(u8);

static void Task_WateringBerryTreeAnim_0(u8 taskId)
{
    gTasks[taskId].func = Task_WateringBerryTreeAnim_1;
}

static void Task_WateringBerryTreeAnim_1(u8 taskId)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!ObjectEventIsMovementOverridden(playerObjEvent)
        || ObjectEventClearHeldMovementIfFinished(playerObjEvent))
    {
        SetPlayerAvatarWatering(GetPlayerFacingDirection());
        ObjectEventSetHeldMovement(playerObjEvent, GetWalkInPlaceNormalMovementAction(GetPlayerFacingDirection()));
        gTasks[taskId].func = Task_WateringBerryTreeAnim_2;
    }
}

static void Task_WateringBerryTreeAnim_2(u8 taskId)
{
    struct ObjectEvent *playerObjEvent = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (ObjectEventClearHeldMovementIfFinished(playerObjEvent))
    {
        s16 value = gTasks[taskId].data[1]++;

        if (value < 10)
        {
            ObjectEventSetHeldMovement(playerObjEvent, GetWalkInPlaceNormalMovementAction(GetPlayerFacingDirection()));
        }
        else
        {
            gTasks[taskId].func = Task_WateringBerryTreeAnim_3;
        }
    }
}

static void Task_WateringBerryTreeAnim_3(u8 taskId)
{
    SetPlayerAvatarTransitionFlags(GetPlayerAvatarFlags());
    DestroyTask(taskId);
    ScriptContext_Enable();
}

void DoWateringBerryTreeAnim(void)
{
    CreateTask(Task_WateringBerryTreeAnim_0, 80);
}

#include "sprite.h"

extern const struct OamData gFieldOamData_32x8;

static const u8 sRecordMixingEffectGfx0[] = INCBIN_U8("graphics/unknown_sprites/83D2860/0.4bpp");
static const u8 sRecordMixingEffectGfx1[] = INCBIN_U8("graphics/unknown_sprites/83D2860/1.4bpp");
static const u8 sRecordMixingEffectGfx2[] = INCBIN_U8("graphics/unknown_sprites/83D2860/2.4bpp");
static const u16 sPalette_3D2840[] = INCBIN_U16("graphics/unknown/unknown_3D2840.gbapal");

static const struct SpriteFrameImage sBattleTransitionSpriteImageTable001[] =
{
    { sRecordMixingEffectGfx0, sizeof(sRecordMixingEffectGfx0) },
    { sRecordMixingEffectGfx1, sizeof(sRecordMixingEffectGfx1) },
    { sRecordMixingEffectGfx2, sizeof(sRecordMixingEffectGfx2) },
};

static const struct SpritePalette sRecordMixingSpritePalette = { sPalette_3D2840, 0x1000 };

static const union AnimCmd sFldeffRecordmixingSpriteAnim001[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_FRAME(1, 30),
    ANIMCMD_FRAME(2, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sFldeffRecordmixingSpriteAnimTable001[] =
{
    sFldeffRecordmixingSpriteAnim001,
};

static const struct SpriteTemplate sFldeffRecordmixingSpriteTemplate001 =
{
    .tileTag = 0xFFFF,
    .paletteTag = 0x1000,
    .oam = &gFieldOamData_32x8,
    .anims = sFldeffRecordmixingSpriteAnimTable001,
    .images = sBattleTransitionSpriteImageTable001,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

u8 CreateRecordMixingSprite(void)
{
    u8 spriteId;

    LoadSpritePalette(&sRecordMixingSpritePalette);

    spriteId = CreateSprite(&sFldeffRecordmixingSpriteTemplate001, 0, 0, 82);

    if (spriteId == MAX_SPRITES)
    {
        return MAX_SPRITES;
    }
    else
    {
        struct Sprite *sprite = &gSprites[spriteId];
        GetMapCoordsFromSpritePos(16, 13, &sprite->x, &sprite->y);
        sprite->coordOffsetEnabled = TRUE;
        sprite->x += 16;
        sprite->y += 2;
    }

    return spriteId;
}

void DestroyRecordMixingSprite(void)
{
    int i;

    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].template == &sFldeffRecordmixingSpriteTemplate001)
        {
            FreeSpritePalette(&gSprites[i]);
            DestroySprite(&gSprites[i]);
        }
    }
}
