#include "global.h"
#include "battle_anim.h"
#include "battle_anim_internal.h"
#include "trig.h"

extern s16 gBattleAnimArgs[];
extern u8 gBattleAnimAttacker;
extern u8 gBattleAnimTarget;

extern const union AnimCmd *const sAnims_SmallBubbles[];

void AnimSpriteOnMonPos(struct Sprite *sprite);
void AnimPoisonBubble(struct Sprite *sprite);
void AnimPoisonBubble_Step2(struct Sprite *sprite);
void AnimPoisonBubble_Step3(struct Sprite *sprite);
void AnimPoisonBubble_Step5(struct Sprite *sprite);
void AnimBubbleEffect(struct Sprite *sprite);
static void AnimPoisonBubbleArc(struct Sprite *sprite);
static void AnimPoisonBubbleArc2(struct Sprite *sprite);
static void Anim_Poison_Step4(struct Sprite *sprite);
static void AnimBubbleEffectStep(struct Sprite *sprite);

const union AnimCmd sAnim_ToxicBubble_1[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sAnims_ToxicBubble[] =
{
    sAnim_ToxicBubble_1,
};

const struct SpriteTemplate gToxicBubbleSpriteTemplate =
{
    .tileTag = ANIM_TAG_TOXIC_BUBBLE,
    .paletteTag = ANIM_TAG_TOXIC_BUBBLE,
    .oam = &gOamData_BattleAnim_AffineOff_ObjNormal_16x32,
    .anims = sAnims_ToxicBubble,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = AnimSpriteOnMonPos,
};

const union AnimCmd sAnim_PoisonBubble_1[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END,
};

const union AnimCmd sAnim_PoisonBubble_1_2[] =
{
    ANIMCMD_FRAME(4, 1),
    ANIMCMD_END,
};

const union AnimCmd sAnim_PoisonBubble_1_3[] =
{
    ANIMCMD_FRAME(8, 1),
    ANIMCMD_END,
};

const union AnimCmd *const sAnims_PoisonBubble[] =
{
    sAnim_PoisonBubble_1,
};

const union AnimCmd *const sAnims_PoisonBubble_3[] =
{
    sAnim_PoisonBubble_1_2,
};

const union AnimCmd *const sAnims_PoisonBubble_2[] =
{
    sAnim_PoisonBubble_1_3,
};

const union AffineAnimCmd sAffineAnim_PoisonBubble_1[] =
{
    AFFINEANIMCMD_FRAME(0x160, 0x160, 0, 0),
    AFFINEANIMCMD_FRAME(0xFFF6, 0xFFF6, 0, 10),
    AFFINEANIMCMD_FRAME(0xA, 0xA, 0, 10),
    AFFINEANIMCMD_JUMP(0),
};

const union AffineAnimCmd sAffineAnim_PoisonBubble_1_2[] =
{
    AFFINEANIMCMD_FRAME(0xEC, 0xEC, 0, 0),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_PoisonBubble[] =
{
    sAffineAnim_PoisonBubble_1,
};

const union AffineAnimCmd *const sAffineAnims_PoisonBubble_2[] =
{
    sAffineAnim_PoisonBubble_1_2,
};

const struct SpriteTemplate gPoisonBubbleSpriteTemplate_2 =
{
    .tileTag = ANIM_TAG_POISON_BUBBLE,
    .paletteTag = ANIM_TAG_POISON_BUBBLE,
    .oam = &gOamData_AffineDouble_ObjNormal_16x16,
    .anims = sAnims_PoisonBubble,
    .images = NULL,
    .affineAnims = sAffineAnims_PoisonBubble,
    .callback = AnimPoisonBubble,
};

const struct SpriteTemplate gPoisonBubbleSpriteTemplate_3 =
{
    .tileTag = ANIM_TAG_POISON_BUBBLE,
    .paletteTag = ANIM_TAG_POISON_BUBBLE,
    .oam = &gOamData_AffineDouble_ObjNormal_16x16,
    .anims = sAnims_PoisonBubble,
    .images = NULL,
    .affineAnims = sAffineAnims_PoisonBubble,
    .callback = AnimPoisonBubble_Step2,
};

const struct SpriteTemplate gPoisonBubbleSpriteTemplate_4 =
{
    .tileTag = ANIM_TAG_POISON_BUBBLE,
    .paletteTag = ANIM_TAG_POISON_BUBBLE,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_16x16,
    .anims = sAnims_PoisonBubble_2,
    .images = NULL,
    .affineAnims = sAffineAnims_PoisonBubble_2,
    .callback = AnimPoisonBubble_Step3,
};

const union AffineAnimCmd sAffineAnim_PoisonBubble_1_3[] =
{
    AFFINEANIMCMD_FRAME(0xFFF0, 0x10, 0, 6),
    AFFINEANIMCMD_FRAME(0x10, 0xFFF0, 0, 6),
    AFFINEANIMCMD_JUMP(0),
};

const union AffineAnimCmd *const sAffineAnims_PoisonBubble_3[] =
{
    sAffineAnim_PoisonBubble_1_3,
};

const struct SpriteTemplate gPoisonBubbleSpriteTemplate_5 =
{
    .tileTag = ANIM_TAG_POISON_BUBBLE,
    .paletteTag = ANIM_TAG_POISON_BUBBLE,
    .oam = &gOamData_AffineDouble_ObjNormal_16x16,
    .anims = sAnims_PoisonBubble_3,
    .images = NULL,
    .affineAnims = sAffineAnims_PoisonBubble_3,
    .callback = AnimPoisonBubble_Step5,
};

const union AffineAnimCmd sAffineAnim_Poison_1[] =
{
    AFFINEANIMCMD_FRAME(0x9C, 0x9C, 0, 0),
    AFFINEANIMCMD_FRAME(0x5, 0x5, 0, 20),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sAffineAnims_Poison[] =
{
    sAffineAnim_Poison_1,
};

const struct SpriteTemplate gPoisonBubbleSpriteTemplate =
{
    .tileTag = ANIM_TAG_POISON_BUBBLE,
    .paletteTag = ANIM_TAG_POISON_BUBBLE,
    .oam = &gOamData_BattleAnim_AffineNormal_ObjNormal_16x16,
    .anims = sAnims_PoisonBubble,
    .images = NULL,
    .affineAnims = sAffineAnims_Poison,
    .callback = AnimBubbleEffect,
};

const struct SpriteTemplate gWaterBubbleSpriteTemplate =
{
    .tileTag = ANIM_TAG_SMALL_BUBBLES,
    .paletteTag = ANIM_TAG_SMALL_BUBBLES,
    .oam = &gOamData_AffineNormal_ObjBlend_16x16,
    .anims = sAnims_SmallBubbles,
    .images = NULL,
    .affineAnims = sAffineAnims_Poison,
    .callback = AnimBubbleEffect,
};

void AnimPoisonBubble(struct Sprite *sprite)
{
    if (!gBattleAnimArgs[3])
        StartSpriteAnim(sprite, 2);

    InitAnimSpritePos(sprite, 1);

    sprite->data[0] = gBattleAnimArgs[2];
    sprite->data[2] = GetBattlerSpriteCoord(gBattleAnimTarget, 2);
    sprite->data[4] = GetBattlerSpriteCoord(gBattleAnimTarget, 3);
    sprite->data[5] = -30;

    InitAnimArcTranslation(sprite);

    sprite->callback = AnimPoisonBubbleArc;
}

static void AnimPoisonBubbleArc(struct Sprite *sprite) // same as AnimPoisonBubbleArc2
{
    if (TranslateAnimArc(sprite))
        DestroyAnimSprite(sprite);
}

void AnimPoisonBubble_Step2(struct Sprite *sprite)
{
    s16 l1, l2;
    if (!gBattleAnimArgs[3])
        StartSpriteAnim(sprite, 2);

    InitAnimSpritePos(sprite, 1);
    SetAverageBattlerPositions(gBattleAnimTarget, 1, &l1, &l2);

    if (GetBattlerSide(gBattleAnimAttacker))
        gBattleAnimArgs[4] = -gBattleAnimArgs[4];

    sprite->data[0] = gBattleAnimArgs[2];
    sprite->data[2] = l1 + gBattleAnimArgs[4];
    sprite->data[4] = l2 + gBattleAnimArgs[5];
    sprite->data[5] = -30;

    InitAnimArcTranslation(sprite);

    sprite->callback = AnimPoisonBubbleArc2;
}

static void AnimPoisonBubbleArc2(struct Sprite *sprite) // same as AnimPoisonBubbleArc
{
    if (TranslateAnimArc(sprite))
        DestroyAnimSprite(sprite);
}

void AnimPoisonBubble_Step3(struct Sprite *sprite)
{
    sprite->data[0] = gBattleAnimArgs[2];
    sprite->data[1] = sprite->x;
    sprite->data[2] = sprite->x + gBattleAnimArgs[0];
    sprite->data[3] = sprite->y;
    sprite->data[4] = sprite->y + gBattleAnimArgs[1];

    InitSpriteDataForLinearTranslation(sprite);

    sprite->data[5] = sprite->data[1] / gBattleAnimArgs[2];
    sprite->data[6] = sprite->data[2] / gBattleAnimArgs[2];

    sprite->callback = Anim_Poison_Step4;
}

static void Anim_Poison_Step4(struct Sprite *sprite)
{
    TranslateSpriteLinearFixedPoint(sprite);

    sprite->data[1] -= sprite->data[5];
    sprite->data[2] -= sprite->data[6];

    if (!sprite->data[0])
        DestroyAnimSprite(sprite);
}

void AnimPoisonBubble_Step5(struct Sprite *sprite)
{
    SetAverageBattlerPositions(gBattleAnimTarget, TRUE, &sprite->x, &sprite->y);

    if (GetBattlerSide(gBattleAnimAttacker))
        gBattleAnimArgs[0] = -gBattleAnimArgs[0];

    sprite->x += gBattleAnimArgs[0];
    sprite->y += gBattleAnimArgs[1];

    sprite->data[0] = gBattleAnimArgs[4];
    sprite->data[2] = sprite->x + gBattleAnimArgs[2];
    sprite->data[4] = sprite->y + sprite->data[0];

    sprite->callback = StartAnimLinearTranslation;
    StoreSpriteCallbackInData(sprite, DestroyAnimSprite);
}

// Animates a bubble by rising upward, swaying side to side, and
// enlarging the sprite. This is used as an after-effect by poison-type
// moves, along with MOVE_BUBBLE, and MOVE_BUBBLEBEAM.
// arg 0: initial x pixel offset
// arg 1: initial y pixel offset
// arg 2: 0 = single-target, 1 = multi-target
void AnimBubbleEffect(struct Sprite *sprite)
{
    if (!gBattleAnimArgs[2])
    {
        InitSpritePosToAnimTarget(sprite, TRUE);
    }
    else
    {
        SetAverageBattlerPositions(gBattleAnimTarget, TRUE, &sprite->x, &sprite->y);

        if (GetBattlerSide(gBattleAnimAttacker))
            gBattleAnimArgs[0] = -gBattleAnimArgs[0];

        sprite->x += gBattleAnimArgs[0];
        sprite->y += gBattleAnimArgs[1];
    }

    sprite->callback = AnimBubbleEffectStep;
}

static void AnimBubbleEffectStep(struct Sprite *sprite)
{
    sprite->data[0] = (sprite->data[0] + 0xB) & 0xFF;
    sprite->x2 = Sin(sprite->data[0], 4);
    sprite->data[1] += 0x30;
    sprite->y2 = -(sprite->data[1] >> 8);

    if (sprite->affineAnimEnded)
        DestroyAnimSprite(sprite);
}
