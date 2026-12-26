#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "palette.h"
#include "battle_anim_internal.h"
#include "trig.h"
#include "main.h"
#include "random.h"

struct MainLayout
{
    u8 padding[0x439];
    u8 oamLoadDisabled : 1;
    u8 inBattle : 1;
};

#define MAIN_IN_BATTLE (((struct MainLayout *)&gMain)->inBattle)

extern s16 gBattleAnimArgs[];
extern u8 gBattleAnimAttacker;
extern u8 gBattleAnimTarget;
extern u8 gAnimVisualTaskCount;
extern struct OamMatrix gOamMatrices[];
extern u8 gBattlerPositions[];
extern const struct SpriteTemplate gImpactSpriteTemplate_4;

void RunStoredCallbackWhenAffineAnimEnds(struct Sprite *sprite);
static void AnimGust_2(struct Sprite *sprite);
static void Anim_Flying_Step2(struct Sprite *sprite);
static void AnimGust_Step3(struct Sprite *sprite);
static void Anim_Flying_Step4(struct Sprite *sprite);
static void AnimAirWave2_Step5(struct Sprite *sprite);
static void AnimRoundShadow_Step6(struct Sprite *sprite);
static void Anim_Flying_Step7(struct Sprite *sprite);
static void AnimRoundShadow_Step8(struct Sprite *sprite);
static void AnimFallingFeather(struct Sprite *sprite);
static void Anim_Flying_Step9(struct Sprite *sprite);
static void DestroyAnimSpriteAfterTimer(struct Sprite *sprite);
static void AnimSmallBubbles_Step11(struct Sprite *sprite);
static void AnimWhiteFeather_Step12(struct Sprite *sprite);
static void Anim_Flying_Step13(struct Sprite *sprite);
static void AnimWhirlwindLines_Step14(struct Sprite *sprite);
static void Anim_Flying_Step15(struct Sprite *sprite);
static void AnimRoundShadow_Step17(struct Sprite *sprite);
static void AnimRoundShadow_Step18(struct Sprite *sprite);
static void AnimRoundShadow_Step19(struct Sprite *sprite);
static void Anim_Flying_Step20(struct Sprite *sprite);
static void Anim_Flying_Step21(struct Sprite *sprite);
static void AnimSplash_Step22(struct Sprite *sprite);
static void AnimSweatBead_Step23(struct Sprite *sprite);
static void Anim_Flying_Step24(struct Sprite *sprite);
static void AnimCircleOfLight_Step25(struct Sprite *sprite);
static void Anim_Flying_Step26(struct Sprite *sprite);
static void AnimBird_Step27(struct Sprite *sprite);
static void Anim_Flying_Step28(struct Sprite *sprite);

static void AnimTask_Flying_Step2(u8 taskId);

const struct SpriteTemplate gGustSpriteTemplate_2 =
{
    .tileTag = ANIM_TAG_GUST,
    .paletteTag = ANIM_TAG_GUST,
    .oam = &gOamData_BattleAnim_AffineOff_ObjNormal_32x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimGust_2,
};

const union AffineAnimCmd sAffineAnim_Gust_1_2[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0xA, 0x0, 0, 24),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_Gust_2[] =
{
    sAffineAnim_Gust_1_2,
};

const struct SpriteTemplate gGustSpriteTemplate_3 =
{
    .tileTag = ANIM_TAG_GUST,
    .paletteTag = ANIM_TAG_GUST,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_32x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_Gust_2,
    .callback = AnimGust_Step3,
};

const union AnimCmd sAnim_AirWave2_1[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(0, 3, .hFlip = TRUE),
    ANIMCMD_FRAME(0, 3, .vFlip = TRUE),
    ANIMCMD_FRAME(0, 3, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};

const union AnimCmd *const sAnims_AirWave2[] =
{
    sAnim_AirWave2_1,
};

const struct SpriteTemplate gAirWave2SpriteTemplate =
{
    .tileTag = ANIM_TAG_AIR_WAVE_2,
    .paletteTag = ANIM_TAG_AIR_WAVE_2,
    .oam = &gOamData_BattleAnim_ObjNormal_32x16,
    .anims = sAnims_AirWave2,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimAirWave2_Step5,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_1[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x28, 0x0, 0, 6),
    AFFINEANIMCMD_FRAME(0x0, 0xFFE0, 0, 5),
    AFFINEANIMCMD_FRAME(0xFFF0, 0x20, 0, 10),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_RoundShadow[] =
{
        sAffineAnim_RoundShadow_1,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_1_2[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, 50, 1),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_2[] =
{
    AFFINEANIMCMD_FRAME(0x0, 0x0, -40, 1),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_RoundShadow_2[] =
{
    sAffineAnim_RoundShadow_1_2,
    sAffineAnim_RoundShadow_2,
};

const struct SpriteTemplate gRoundShadowSpriteTemplate =
{
    .tileTag = ANIM_TAG_ROUND_SHADOW,
    .paletteTag = ANIM_TAG_ROUND_SHADOW,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RoundShadow,
    .callback = AnimRoundShadow_Step6,
};

const struct SpriteTemplate gRoundShadowSpriteTemplate_2 =
{
    .tileTag = ANIM_TAG_ROUND_SHADOW,
    .paletteTag = ANIM_TAG_ROUND_SHADOW,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RoundShadow_2,
    .callback = AnimRoundShadow_Step8,
};

const union AnimCmd sAnim_WhiteFeather_2[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

const union AnimCmd sAnim_WhiteFeather_1_2[] =
{
    ANIMCMD_FRAME(16, 0, .hFlip = TRUE),
    ANIMCMD_END,
};

const union AnimCmd *const sAnims_WhiteFeather[] =
{
    sAnim_WhiteFeather_2,
    sAnim_WhiteFeather_1_2,
};

const struct SpriteTemplate gWhiteFeatherSpriteTemplate =
{
    .tileTag = ANIM_TAG_WHITE_FEATHER,
    .paletteTag = ANIM_TAG_WHITE_FEATHER,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_32x32,
    .anims = sAnims_WhiteFeather,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimFallingFeather,
};

const u16 sFlyingParticlePalette[] = INCBIN_U16("graphics/unknown/unknown_3DA4B0.gbapal");

const struct SpriteTemplate gSmallBubblesSpriteTemplate_2 =
{
    .tileTag = ANIM_TAG_SMALL_BUBBLES,
    .paletteTag = ANIM_TAG_SMALL_BUBBLES,
    .oam = &gOamData_BattleAnim_ObjNormal_16x16,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimSmallBubbles_Step11,
};

const struct SpriteTemplate gWhiteFeatherSpriteTemplate_2 =
{
    .tileTag = ANIM_TAG_WHITE_FEATHER,
    .paletteTag = ANIM_TAG_WHITE_FEATHER,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_32x32,
    .anims = sAnims_WhiteFeather,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimWhiteFeather_Step12,
};

const union AnimCmd sAnim_WhirlwindLines_1[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_FRAME(8, 1),
    ANIMCMD_FRAME(16, 1),
    ANIMCMD_FRAME(8, 1, .hFlip = TRUE),
    ANIMCMD_FRAME(0, 1, .hFlip = TRUE),
    ANIMCMD_END,
};

const union AnimCmd *const sAnims_WhirlwindLines[] =
{
    sAnim_WhirlwindLines_1,
};

const struct SpriteTemplate gWhirlwindLinesSpriteTemplate =
{
    .tileTag = ANIM_TAG_WHIRLWIND_LINES,
    .paletteTag = ANIM_TAG_WHIRLWIND_LINES,
    .oam = &gOamData_BattleAnim_ObjNormal_32x16,
    .anims = sAnims_WhirlwindLines,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimWhirlwindLines_Step14,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_1_3[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x28, 0x0, 0, 6),
    AFFINEANIMCMD_FRAME(0x0, 0xFFE0, 0, 5),
    AFFINEANIMCMD_FRAME(0xFFEC, 0x0, 0, 7),
    AFFINEANIMCMD_FRAME(0xFFEC, 0xFFEC, 0, 5),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_RoundShadow_3[] =
{
    sAffineAnim_RoundShadow_1_3,
};

const struct SpriteTemplate gRoundShadowSpriteTemplate_3 =
{
    .tileTag = ANIM_TAG_ROUND_SHADOW,
    .paletteTag = ANIM_TAG_ROUND_SHADOW,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RoundShadow_3,
    .callback = AnimRoundShadow_Step17,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_1_4[] =
{
    AFFINEANIMCMD_FRAME(0xA0, 0x100, 0, 0),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_RoundShadow_4[] =
{
    sAffineAnim_RoundShadow_1_4,
};

const struct SpriteTemplate gRoundShadowSpriteTemplate_4 =
{
    .tileTag = ANIM_TAG_ROUND_SHADOW,
    .paletteTag = ANIM_TAG_ROUND_SHADOW,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RoundShadow_4,
    .callback = AnimRoundShadow_Step18,
};

const union AffineAnimCmd sAffineAnim_RoundShadow_1_5[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0x28, 0x0, 0, 6),
    AFFINEANIMCMD_FRAME(0x0, 0xFFE0, 0, 5),
    AFFINEANIMCMD_FRAME(0xFFF0, 0x20, 0, 10),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_RoundShadow_5[] =
{
    sAffineAnim_RoundShadow_1_5,
};

const struct SpriteTemplate gRoundShadowSpriteTemplate_5 =
{
    .tileTag = ANIM_TAG_ROUND_SHADOW,
    .paletteTag = ANIM_TAG_ROUND_SHADOW,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RoundShadow_5,
    .callback = AnimRoundShadow_Step19,
};

const union AffineAnimCmd sAffineAnim_Flying_1[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x0, 0, 0),
    AFFINEANIMCMD_FRAME(0x0, 0x20, 0, 12),
    AFFINEANIMCMD_FRAME(0x0, 0xFFE0, 0, 11),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_Flying[] =
{
    sAffineAnim_Flying_1,
};

const struct SpriteTemplate gSplashSpriteTemplate =
{
    .tileTag = ANIM_TAG_SPLASH,
    .paletteTag = ANIM_TAG_SPLASH,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimSplash_Step22,
};

const struct SpriteTemplate gSweatBeadSpriteTemplate =
{
    .tileTag = ANIM_TAG_SWEAT_BEAD,
    .paletteTag = ANIM_TAG_SWEAT_BEAD,
    .oam = &gOamData_BattleAnim_ObjNormal_8x8,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimSweatBead_Step23,
};

const struct SpriteTemplate gCircleOfLightSpriteTemplate_6 =
{
    .tileTag = ANIM_TAG_CIRCLE_OF_LIGHT,
    .paletteTag = ANIM_TAG_CIRCLE_OF_LIGHT,
    .oam = &gOamData_AffineOff_ObjBlend_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimCircleOfLight_Step25,
};

const struct SpriteTemplate gBirdSpriteTemplate =
{
    .tileTag = ANIM_TAG_BIRD,
    .paletteTag = ANIM_TAG_BIRD,
    .oam = &gOamData_BattleAnim_AffineDouble_ObjNormal_64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimBird_Step27,
};

static void AnimGust_2(struct Sprite *sprite)
{
    InitSpritePosToAnimTarget(sprite, FALSE);
    sprite->y += 20;
    sprite->data[1] = 0xBF;
    sprite->callback = Anim_Flying_Step2;
    Anim_Flying_Step2(sprite);
}

static void Anim_Flying_Step2(struct Sprite *sprite) {
    sprite->x2 = Sin(sprite->data[1], 0x20);
    sprite->y2 = Cos(sprite->data[1], 0x8);
    sprite->data[1] = (sprite->data[1] + 5) & 0xFF;
    if (++sprite->data[0] == 0x47) {
        DestroyAnimSprite(sprite);
    }
}

void AnimTask_Flying(u8 taskId)
{
    gTasks[taskId].data[0] = gBattleAnimArgs[1];
    gTasks[taskId].data[1] = gBattleAnimArgs[0];
    gTasks[taskId].data[2] = IndexOfSpritePaletteTag(0x2719);
    gTasks[taskId].func = AnimTask_Flying_Step2;
}

static void AnimTask_Flying_Step2(u8 taskId)
{
    u8 data2;
    u16 temp;
    int i, base;

    if (gTasks[taskId].data[10]++ == gTasks[taskId].data[1])
    {
        gTasks[taskId].data[10] = 0;

        data2 = gTasks[taskId].data[2];
        temp = gPlttBufferFaded[16 * data2 + 0x108];

        i = 7;
        base = data2 * 16;

        do
        {
            gPlttBufferFaded[base + 0x101 + i] = gPlttBufferFaded[base + 0x100 + i];
            i--;
        }
        while (i > 0);

        gPlttBufferFaded[base + 0x101] = temp;
    }

    if (--gTasks[taskId].data[0] == 0)
    {
        DestroyAnimVisualTask(taskId);
    }
}

static void AnimGust_Step3(struct Sprite *sprite)
{
    InitAnimSpritePos(sprite, 1);
    if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
    {
        gBattleAnimArgs[2] = -gBattleAnimArgs[2];
    }
    sprite->data[0] = gBattleAnimArgs[4];
    sprite->data[1] = sprite->x;
    sprite->data[2] = GetBattlerSpriteCoord(gBattleAnimTarget, 2) + gBattleAnimArgs[2];
    sprite->data[3] = sprite->y;
    sprite->data[4] = GetBattlerSpriteCoord(gBattleAnimTarget, 3) + gBattleAnimArgs[3];
    InitAnimLinearTranslation(sprite);
    sprite->callback = RunStoredCallbackWhenAffineAnimEnds;
    StoreSpriteCallbackInData(sprite, Anim_Flying_Step4);
}

static void Anim_Flying_Step4(struct Sprite *sprite)
{
    if (TranslateAnimLinear(sprite) != 0)
    {
        DestroyAnimSprite(sprite);
    }
}

static void AnimAirWave2_Step5(struct Sprite *sprite)
{
    if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
    {
        gBattleAnimArgs[0] = -gBattleAnimArgs[0];
        gBattleAnimArgs[1] = -gBattleAnimArgs[1];
        gBattleAnimArgs[2] = -gBattleAnimArgs[2];
        gBattleAnimArgs[3] = -gBattleAnimArgs[3];
    }

    if (IsContest())
    {
        gBattleAnimArgs[1] = -gBattleAnimArgs[1];
        gBattleAnimArgs[3] = -gBattleAnimArgs[3];
    }

    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, 2);
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, 3);
    sprite->x += gBattleAnimArgs[0];
    sprite->y += gBattleAnimArgs[1];
    sprite->data[0] = gBattleAnimArgs[4];

    if (gBattleAnimArgs[6] == 0)
    {
        sprite->data[2] = GetBattlerSpriteCoord(gBattleAnimTarget, 2);
        sprite->data[4] = GetBattlerSpriteCoord(gBattleAnimTarget, 3);
    }
    else
    {
        SetAverageBattlerPositions(gBattleAnimTarget, 1, &sprite->data[2], &sprite->data[4]);
    }

    sprite->data[2] = sprite->data[2] + gBattleAnimArgs[2];
    sprite->data[4] = sprite->data[4] + gBattleAnimArgs[3];
    sprite->callback = StartAnimLinearTranslation;

    StoreSpriteCallbackInData(sprite, DestroyAnimSprite);
    SeekSpriteAnim(sprite, gBattleAnimArgs[5]);
}

static void AnimRoundShadow_Step6(struct Sprite *sprite)
{
    InitAnimSpritePos(sprite, 1);
    sprite->data[0] = gBattleAnimArgs[2];
    sprite->data[1] = gBattleAnimArgs[3];
    sprite->callback = Anim_Flying_Step7;
    gSprites[GetAnimBattlerSpriteId(0)].invisible = TRUE;
}

static void Anim_Flying_Step7(struct Sprite *sprite)
{
    if (sprite->data[0] > 0)
    {
        sprite->data[0]--;
    }
    else
    {
        sprite->data[2] += sprite->data[1];
        sprite->y2 -= (sprite->data[2] >> 8);
    }

    if (sprite->y + sprite->y2 < -32)
    {
        DestroyAnimSprite(sprite);
    }
}

static void AnimRoundShadow_Step8(struct Sprite *sprite)
{
    if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
    {
        sprite->x = 272;
        sprite->y = -32;
        StartSpriteAffineAnim(sprite, 1);
    }
    else
    {
        sprite->x = -32;
        sprite->y = -32;
    }

    sprite->data[0] = gBattleAnimArgs[0];
    sprite->data[1] = sprite->x;
    sprite->data[2] = GetBattlerSpriteCoord(gBattleAnimTarget, 2);
    sprite->data[3] = sprite->y;
    sprite->data[4] = GetBattlerSpriteCoord(gBattleAnimTarget, 3);

    InitAnimLinearTranslation(sprite);
    sprite->callback = Anim_Flying_Step9;
}

static void Anim_Flying_Step9(struct Sprite *sprite)
{
    sprite->data[0] = 1;
    TranslateAnimLinear(sprite);

    if (((u16) sprite->data[3] >> 8) > 200)
    {
        sprite->x += sprite->x2;
        sprite->x2 = 0;
        sprite->data[3] &= 0xFF;
    }

    //The below if statement relies on overflow when cast to unsigned whenever x and x2 add up to less than 32.
    if ((u32) (sprite->x + sprite->x2 + 32) > 304 || sprite->y + sprite->y2 > 160)
    {
        gSprites[GetAnimBattlerSpriteId(0)].invisible = FALSE;
        DestroyAnimSprite(sprite);
    }
}

void Anim_Flying_Step10(struct Sprite *sprite)
{
    if (sprite->data[0]-- > 0)
        return;
    if (sprite->oam.affineMode & 1)
    {
        FreeOamMatrix(sprite->oam.matrixNum);
        sprite->oam.affineMode = 0;
    }

    DestroySprite(sprite);
    gAnimVisualTaskCount--;
}

struct FeatherDanceData
{
    u16 unk0_0a : 1;
    u16 unk0_0b : 1;
    u16 unk0_0c : 1;
    u16 unk0_0d : 1;
    u16 unk0_1 : 4;
    u16 unk1 : 8;
    u16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC[2];

    u16 unkE_0 : 1;
    u16 unkE_1 : 15;
};
#define ANIM_SWITCH(sprite)                                                                        \
    {                                                                                              \
        (sprite)->hFlip ^= 1;                                                                      \
        (sprite)->animNum = (sprite)->hFlip;                                                       \
        (sprite)->animBeginning = TRUE;                                                            \
        (sprite)->animEnded = FALSE;                                                               \
    }

#define CHANGE_PRIORITY(sprite, data)                                                              \
    {                                                                                              \
        if ((data)->unk0_0c)                                                                       \
        {                                                                                          \
            if (MAIN_IN_BATTLE)                                                                    \
            {                                                                                      \
                if ((data)->unkE_0 == 0)                                                           \
                {                                                                                  \
                    (sprite)->oam.priority--;                                                      \
                    (data)->unkE_0 ^= 1;                                                           \
                }                                                                                  \
                else                                                                               \
                {                                                                                  \
                    (sprite)->oam.priority++;                                                      \
                    (data)->unkE_0 ^= 1;                                                           \
                }                                                                                  \
            }                                                                                      \
            else                                                                                   \
            {                                                                                      \
                if ((data)->unkE_0 == 0)                                                           \
                {                                                                                  \
                    (sprite)->subpriority -= 12;                                                   \
                    (data)->unkE_0 ^= 1;                                                           \
                }                                                                                  \
                else                                                                               \
                {                                                                                  \
                    (sprite)->subpriority += 12;                                                   \
                    (data)->unkE_0 ^= 1;                                                           \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
    }

static void AnimFallingFeather(struct Sprite *sprite)
{
    u8 battler, sinIndex;
    u32 matrixNum;
    s16 sinVal;

    struct FeatherDanceData *data = (struct FeatherDanceData *)sprite->data;

    battler =  (gBattleAnimArgs[7] & 0x100) ? gBattleAnimAttacker : gBattleAnimTarget;

    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        gBattleAnimArgs[0] = -gBattleAnimArgs[0];

    sprite->x = GetBattlerSpriteCoord(battler, BATTLER_COORD_ATTR_HEIGHT) + gBattleAnimArgs[0];
    sinVal = GetBattlerSpriteCoord(battler, BATTLER_COORD_ATTR_WIDTH);
    sprite->y = sinVal + gBattleAnimArgs[1];

    data->unk8 = (u16)sprite->y << 8;
    data->unkE_1 = (u16)(sinVal + gBattleAnimArgs[6]);

    data->unk0_0c = 1;
    data->unk2 = (u16)(gBattleAnimArgs[2] & 0xFF);
    data->unkA = (u16)gBattleAnimArgs[2] >> 8;
    data->unk4 = gBattleAnimArgs[3];
    data->unk6 = (u16)gBattleAnimArgs[4];
    *((u16 *)data->unkC) = (u16)gBattleAnimArgs[5];

    if (data->unk2 >= 64 && data->unk2 < 192)
    {
        if (MAIN_IN_BATTLE)
        {
            sprite->oam.priority = GetBattlerSpriteBGPriority(battler) + 1;
        }
        else
        {
            sprite->oam.priority = GetBattlerSpriteBGPriority(battler);
        }

        data->unkE_0 = 0;

        if (!(data->unk4 & 0x8000))
        {
            ANIM_SWITCH(sprite);
        }
    }
    else
    {
        sprite->oam.priority = GetBattlerSpriteBGPriority(battler);
        data->unkE_0 = 1;

        if (data->unk4 & 0x8000)
        {
            ANIM_SWITCH(sprite);
        }
    }

    data->unk0_1 = data->unk2/64;

    sprite->x2 = (gSineTable[data->unk2] * (s32)data->unkC[0]) >> 8;
    matrixNum = sprite->oam.matrixNum;

    sinIndex = ((-sprite->x2 >> 1) + data->unkA) & 0xFF;
    sinVal = gSineTable[sinIndex];

    gOamMatrices[matrixNum].a = gOamMatrices[matrixNum].d = gSineTable[sinIndex + 64];
    gOamMatrices[matrixNum].b = sinVal;
    gOamMatrices[matrixNum].c = -sinVal;

    sprite->callback = DestroyAnimSpriteAfterTimer;
}

static void DestroyAnimSpriteAfterTimer(struct Sprite *sprite)
{
    // (Probably) Functionally equivalent

    u8 sinIndex;
    u32 matrixNum;
    s16 sinVal = 0;
    struct FeatherDanceData *data = (struct FeatherDanceData *)sprite->data;

    if (data->unk0_0a)
    {
        if (data->unk1-- > 0) return;
        data->unk0_0a = 0;
        data->unk1 = 0;
        return;
    }
    switch (data->unk2 / 64)
    {
    case 0:
        if ((u8)data->unk0_1 == 1) // this must be cast to u8
        {
            data->unk0_0d = 1;
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if ((u8)data->unk0_1 == 3)
        {
            data->unk0_0b ^= 1;
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if (data->unk0_0d)
        {
            ANIM_SWITCH(sprite);
            CHANGE_PRIORITY(sprite, data);
            data->unk0_0d = 0;
        }
        data->unk0_1 = 0;
        break;
    case 1:
        if ((u8)data->unk0_1 == 0)
        {
            data->unk0_0d = 1;
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if ((u8)data->unk0_1 == 2)
        {
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if (data->unk0_0d)
        {
            ANIM_SWITCH(sprite);
            CHANGE_PRIORITY(sprite, data);
            data->unk0_0d = 0;
        }
        data->unk0_1 = 1;
        break;
    case 2:
        if ((u8)data->unk0_1 == 3)
        {
            data->unk0_0d = 1;
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if ((u8)data->unk0_1 == 1)
        {
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if (data->unk0_0d)
        {
            ANIM_SWITCH(sprite);
            CHANGE_PRIORITY(sprite, data)
            data->unk0_0d = 0;
        }
        data->unk0_1 = 2;
        break;
    case 3:
        if ((u8)data->unk0_1 == 2)
        {
            data->unk0_0d = 1;
        }
        else if ((u8)data->unk0_1 == 0)
        {
            data->unk0_0b ^= 1;
            data->unk0_0a = 1;
            data->unk1 = 0;
        }
        else if (data->unk0_0d)
        {
            ANIM_SWITCH(sprite);
            CHANGE_PRIORITY(sprite, data);
            data->unk0_0d = 0;
        }
        data->unk0_1 = 3;
        break;
    }

    sprite->x2 = ((s32)(data->unkC[data->unk0_0b]) * gSineTable[data->unk2]) >> 8;
    matrixNum = sprite->oam.matrixNum;

    sinIndex = ((-sprite->x2 >> 1) + data->unkA) & 0xFF;
    sinVal = gSineTable[sinIndex];

    gOamMatrices[matrixNum].a = gOamMatrices[matrixNum].d = gSineTable[sinIndex + 64];
    gOamMatrices[matrixNum].b = sinVal;
    gOamMatrices[matrixNum].c = -sinVal;

    data->unk8 += data->unk6;
    sprite->y = (s16)(data->unk8 >> 8);
    if (data->unk4 & 0x8000)
        data->unk2 = (data->unk2 - (data->unk4 & 0x7FFF)) & 0xFF;
    else
        data->unk2 = (data->unk2 + (data->unk4 & 0x7FFF)) & 0xFF;
    // 080dacfe
    if (sprite->y + sprite->y2 >= data->unkE_1)
    {
        sprite->data[0] = 0;
        sprite->callback = Anim_Flying_Step10;
    }
}

static void AnimSmallBubbles_Step11(struct Sprite *sprite)
{
    sprite->oam.priority = GetBattlerSpriteBGPriority(gBattleAnimTarget);
    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, 2);
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, 3);
    sprite->callback = TranslateAnimSpriteToTargetMonLocation;
}

static void AnimWhiteFeather_Step12(struct Sprite * sprite)
{
    u32 matrixNum;
    s16 rand;
    s16 sinVal;

    sprite->data[1] = gBattleAnimArgs[0];
    sprite->data[2] = gBattleAnimArgs[1];
    sprite->data[3] = gBattleAnimArgs[2];

    if (MAIN_IN_BATTLE)
    {
        if (gBattlerPositions[gBattleAnimTarget] & 1)
        {
            sprite->data[7] = GetBattlerSpriteCoord(gBattleAnimTarget, 1) + gBattleAnimArgs[3];
        }
        else
        {
            // 080dade0
            sprite->data[7] = GetBattlerSpriteCoord(gBattleAnimTarget, 1) + 40;
        }

        if (gBattleAnimArgs[4])
        {
            sprite->oam.priority = GetBattlerSpriteBGPriority(gBattleAnimTarget) + 1;
            // 080dae24
        }
        else
        {
            sprite->oam.priority = GetBattlerSpriteBGPriority(gBattleAnimTarget);
        }
    }
    else
    {
        sprite->data[7] = GetBattlerSpriteCoord(gBattleAnimTarget, 1) + gBattleAnimArgs[3];
    }

    sprite->data[4] = gSineTable[sprite->data[1] & 0xff];
    sprite->data[5] = -gSineTable[(sprite->data[1] & 0xff) + 64];
    sprite->data[6] = 0;
    sprite->x2 = sprite->y2 = 0;

    matrixNum = sprite->oam.matrixNum;
    sprite->data[1] = ((u16)sprite->data[1] >> 8);

    rand = Random();
    if (rand & 0x8000)
    {
        sprite->data[1] = 0xff - sprite->data[1];
    }

    sinVal = gSineTable[sprite->data[1]];

    gOamMatrices[matrixNum].a = gOamMatrices[matrixNum].d = gSineTable[sprite->data[1] + 64];
    gOamMatrices[matrixNum].b = sinVal;
    gOamMatrices[matrixNum].c = -sinVal;

    sprite->animBeginning = 1;
    sprite->animEnded = 0;

    if (rand & 1)
    {
        sprite->animNum = 1;
        sprite->hFlip = 1;
    }

    sprite->callback = Anim_Flying_Step13;

}

static void Anim_Flying_Step13(struct Sprite *sprite)
{
    u16 dataCpy[8];
    struct FeatherDanceData *data = (struct FeatherDanceData *)sprite->data;

    if (++sprite->data[0] < 5)
        return;

    sprite->x2 = (sprite->data[4] * sprite->data[6]) >> 8;
    sprite->y2 = (sprite->data[5] * sprite->data[6]) >> 8;

    sprite->data[6] += sprite->data[3] & 0xff;

    if (sprite->data[6] < (sprite->data[2] & 0xff))
        return;
    sprite->x += sprite->x2;
    sprite->y += sprite->y2;

    sprite->x2 = 0;
    sprite->y2 = 0;

    memcpy(dataCpy, sprite->data, 16);
    memset(sprite->data, 0, 16);

    data->unk8 = (u16)sprite->y << 8;
    data->unk6 = dataCpy[3] >> 8;
    data->unk2 = 0;
    data->unkA = dataCpy[1];

    if (sprite->animNum != 0)
    {
        if (data->unk6 & 8)
        {
            data->unk4 = 0x8001;
        }
        else
        {
            data->unk4 = 0x8002;
        }
    }
    else
    {
        if (data->unk6 & 8)
        {
            data->unk4 = 1;
        }
        else
        {
            data->unk4 = 2;
        }
    }

    data->unkC[0] = (u8)(dataCpy[2] >> 8);
    data->unkC[1] = data->unkC[0] - 2;
    data->unkE_1 = dataCpy[7];

    sprite->callback = DestroyAnimSpriteAfterTimer;
}

static void AnimWhirlwindLines_Step14(struct Sprite *sprite)
{
    u16 arg;
    u8 mult;

    if (gBattleAnimArgs[2] == 0)
    {
        InitAnimSpritePos(sprite, 0);
    }
    else
    {
        InitSpritePosToAnimTarget(sprite, FALSE);
    }

    if ((!gBattleAnimArgs[2] && !GetBattlerSide(gBattleAnimAttacker))
        || (gBattleAnimArgs[2] == 1 && !GetBattlerSide(gBattleAnimTarget)))
    {
        sprite->x += 8;
    }

    SeekSpriteAnim(sprite, gBattleAnimArgs[4]);
    sprite->x -= 32;
    sprite->data[1] = 0x0ccc;

    arg = gBattleAnimArgs[4];
    mult = 12;
    sprite->x2 += mult * arg;
    sprite->data[0] = arg;
    sprite->data[7] = gBattleAnimArgs[3];
    sprite->callback = Anim_Flying_Step15;
}

static void Anim_Flying_Step15(struct Sprite *sprite)
{
    sprite->x2 += sprite->data[1] >> 8;

    if (++sprite->data[0] == 6)
    {
        sprite->data[0] = 0;
        sprite->x2 = 0;
        StartSpriteAnim(sprite, 0);
    }

    if (sprite->data[7]-- == 0)
    {
        DestroyAnimSprite(sprite);
    }
}

void Anim_Flying_Step16(u8 task)
{
    u16 data = gTasks[task].data[0];
    if ((data & 31) == 0)
    {
        ++gAnimVisualTaskCount;

        gBattleAnimArgs[0] = Sin(gTasks[task].data[0], -13);
        gBattleAnimArgs[1] = Cos(gTasks[task].data[0], -13);
        gBattleAnimArgs[2] = 1;
        gBattleAnimArgs[3] = 3;

        CreateSpriteAndAnimate(&gImpactSpriteTemplate_4,
                               GetBattlerSpriteCoord(gBattleAnimTarget, 2),
                               GetBattlerSpriteCoord(gBattleAnimTarget, 3),
                               3);
    }

    gTasks[task].data[0] += 8;

    if (gTasks[task].data[0] > 0xff)
    {
        DestroyAnimVisualTask(task);
    }
}

static void AnimRoundShadow_Step17(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
        case 0:
            InitAnimSpritePos(sprite, 1);
            gSprites[GetAnimBattlerSpriteId(0)].invisible = TRUE;
            ++sprite->data[0];
            break;
        case 1:
            if (sprite->affineAnimEnded)
            {
                DestroyAnimSprite(sprite);
            }
    }
}

static void AnimRoundShadow_Step18(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
        case 0:
            sprite->y = GetBattlerSpriteCoord(gBattleAnimTarget, 1);
            sprite->y2 = -sprite->y - 32;
            ++sprite->data[0];
            break;
        case 1:
            sprite->y2 += 10;
            if (sprite->y2 >= 0)
            {
                ++sprite->data[0];
            }
            break;
        case 2:
            sprite->y2 -= 10;
            if (sprite->y + sprite->y2 < -32)
            {
                gSprites[GetAnimBattlerSpriteId(0)].invisible = FALSE;
                DestroyAnimSprite(sprite);
            }
    }
}

static void AnimRoundShadow_Step19(struct Sprite *sprite)
{
    InitAnimSpritePos(sprite, 1);
    sprite->data[0] = gBattleAnimArgs[2];
    sprite->data[1] = gBattleAnimArgs[3];
    sprite->callback = Anim_Flying_Step20;
    gSprites[GetAnimBattlerSpriteId(0)].invisible = TRUE;
}

static void Anim_Flying_Step20(struct Sprite *sprite)
{
    if (sprite->data[0] > 0)
    {
        --sprite->data[0];
    }
    else if (sprite->y + sprite->y2 > -32)
    {
        sprite->data[2] += sprite->data[1];
        sprite->y2 -= (sprite->data[2] >> 8);
    }
    else
    {
        sprite->invisible = TRUE;
        if (sprite->data[3]++ > 20)
        {
            sprite->callback = Anim_Flying_Step21;
        }
    }
}

static void Anim_Flying_Step21(struct Sprite *sprite)
{
    sprite->y2 += sprite->data[2] >> 8;

    if (sprite->y + sprite->y2 > -32)
    {
        sprite->invisible = FALSE;
    }

    if (sprite->y2 > 0)
    {
        DestroyAnimSprite(sprite);
    }
}

static void AnimSplash_Step22(struct Sprite *sprite)
{
    u32 matrixNum;
    int t1, t2;

    switch (sprite->data[0])
    {
    case 0:
        if (!gBattleAnimArgs[0])
        {
            sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, 0);
            sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, 1);
        }
        else
        {
            sprite->x = GetBattlerSpriteCoord(gBattleAnimTarget, 0);
            sprite->y = GetBattlerSpriteCoord(gBattleAnimTarget, 1);
        }

        sprite->data[1] = 512;

        TrySetSpriteRotScale(sprite, 0, 256, sprite->data[1], 0);
        sprite->data[0]++;
        break;
    case 1:
        if (sprite->data[2] <= 11)
            sprite->data[1] -= 40;
        else
            sprite->data[1] += 40;

        sprite->data[2]++;

        TrySetSpriteRotScale(sprite, 0, 256, sprite->data[1], 0);

        matrixNum = sprite->oam.matrixNum;

        t1 = 15616;
        t2 = t1 / gOamMatrices[matrixNum].d + 1;

        if (t2 > 128)
            t2 = 128;

        t2 = (64 - t2) / 2;
        sprite->y2 = t2;

        if (sprite->data[2] == 24)
        {
            ResetSpriteRotScale_PreserveAffine(sprite);
            DestroyAnimSprite(sprite);
        }
        break;
    }
}

static void AnimSweatBead_Step23(struct Sprite *sprite)
{
    int v1, v2;

    v1 = 0x1ff & Random();
    v2 = 0x7f & Random();

    if (v1 & 1)
    {
        sprite->data[0] = 736 + v1;
    }
    else
    {
        sprite->data[0] = 736 - v1;
    }

    if (v2 & 1)
    {
        sprite->data[1] = 896 + v2;
    }
    else
    {
        sprite->data[1] = 896 - v2;
    }

    sprite->data[2] = gBattleAnimArgs[0];

    if (sprite->data[2])
    {
        sprite->oam.matrixNum = 8;
    }

    if (gBattleAnimArgs[1] == 0)
    {
        sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, 0);
        sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, 1) + 32;
    }
    else
    {
        sprite->x = GetBattlerSpriteCoord(gBattleAnimTarget, 0);
        sprite->y = GetBattlerSpriteCoord(gBattleAnimTarget, 1) + 32;
    }

    sprite->callback = Anim_Flying_Step24;
}

static void Anim_Flying_Step24(struct Sprite *sprite)
{
    if (sprite->data[2] == 0)
    {
        sprite->x2 += sprite->data[0] >> 8;
        sprite->y2 -= sprite->data[1] >> 8;
    }
    else
    {
        sprite->x2 -= sprite->data[0] >> 8;
        sprite->y2 -= sprite->data[1] >> 8;
    }

    sprite->data[0] = sprite->data[0];
    sprite->data[1] -= 32;

    if (sprite->data[0] < 0)
    {
        sprite->data[0] = 0;
    }

    if (++sprite->data[3] == 31)
    {
        DestroyAnimSprite(sprite);
    }
}

static void AnimCircleOfLight_Step25(struct Sprite *sprite)
{
    sprite->data[6] = 0;
    sprite->data[7] = 0x40;
    sprite->callback = Anim_Flying_Step26;
}

static void Anim_Flying_Step26(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
        case 0:
            if (++sprite->data[1] > 8)
            {
                sprite->data[1] = 0;
                sprite->invisible ^= 1;
                if (++sprite->data[2] > 5 && sprite->invisible)
                {
                    sprite->data[0]++;
                }
            }
            break;
        case 1:
            DestroyAnimSprite(sprite);
    }
}

static void AnimBird_Step27(struct Sprite *sprite)
{
    s16 posx, posy;
    u16 rotation;

    posx = sprite->x;
    posy = sprite->y;

    sprite->x = GetBattlerSpriteCoord(gBattleAnimAttacker, 2);
    sprite->y = GetBattlerSpriteCoord(gBattleAnimAttacker, 3);

    sprite->data[4] = sprite->x << 4;
    sprite->data[5] = sprite->y << 4;

    sprite->data[6] = ((posx - sprite->x) << 4) / 12;
    sprite->data[7] = ((posy - sprite->y) << 4) / 12;

    rotation = ArcTan2Neg(posx - sprite->x, posy - sprite->y);
    rotation += 0xc000;

    TrySetSpriteRotScale(sprite, 1, 0x100, 0x100, rotation);

    sprite->callback = Anim_Flying_Step28;
}

static void Anim_Flying_Step28(struct Sprite *sprite)
{
    sprite->data[4] += sprite->data[6];
    sprite->data[5] += sprite->data[7];

    sprite->x = sprite->data[4] >> 4;
    sprite->y = sprite->data[5] >> 4;

    if ((u16) (sprite->x + 0x2d) > 0x14a || sprite->y > 0x9d || sprite->y < -0x2d)
    {
        DestroySpriteAndMatrix(sprite);
    }
}

void AnimTask_SetAttackerVisibility(u8 taskId)
{
    if (gBattleAnimArgs[0] == 0)
    {
        u8 spriteId = GetAnimBattlerSpriteId(0);
        gSprites[spriteId].invisible = TRUE;
    }
    else
    {
        u8 spriteId = GetAnimBattlerSpriteId(0);
        gSprites[spriteId].invisible = FALSE;
    }

    DestroyAnimVisualTask(taskId);
}
