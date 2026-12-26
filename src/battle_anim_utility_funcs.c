#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "util.h"
#include "decompress.h"
#include "ewram.h"
#include "palette.h"
#include "random.h"
#include "battle_anim_internal.h"
#include "sound.h"
#include "task.h"
#include "trig.h"
#include "constants/battle.h"
#include "constants/songs.h"

extern s16 gBattleAnimArgs[];
extern u8 gBattleAnimAttacker;
extern u8 gBattleAnimTarget;
extern u8 gHealthboxSpriteIds[];
extern u8 gBattlersCount;
extern u8 gBattlerSpriteIds[];
extern u8 gBattleEnvironment;
extern u16 gBattlerPartyIndexes[];
extern u8 gBattlerTarget;
extern u8 gEffectBattler;
extern u8 gBattlerAttacker;
extern u8 gAnimVisualTaskCount;

extern const u8 gBattleAnimMaskCurseGfx[];
extern const u8 gBattleAnimMaskCurseTilemap[];
extern const u8 gBattleStatMask1_Tilemap[];
extern const u8 gBattleStatMask2_Tilemap[];
extern const u8 gBattleStatMask_Gfx[];
extern const u16 gBattleStatMask1_Pal[];
extern const u16 gBattleStatMask2_Pal[];
extern const u16 gBattleStatMask3_Pal[];
extern const u16 gBattleStatMask4_Pal[];
extern const u16 gBattleStatMask5_Pal[];
extern const u16 gBattleStatMask6_Pal[];
extern const u16 gBattleStatMask7_Pal[];
extern const u16 gBattleStatMask8_Pal[];

extern void Anim_Flying_Step10(struct Sprite *);

extern const u16 gBattleAnimNormalWhitePalette;
static void AnimTask_BlendSpriteColor_Step1(u8 taskId, u32 selectedPalettes);
static void AnimTask_BlendSpriteColor_Step2(u8 taskId);
static void AnimTask_Normal_Step17(u8 taskId);
static void AnimTask_Normal_Step19(u8 taskId);
static void Anim_Normal_Step16(struct Sprite *sprite);
static void AnimTask_Normal_Step21(u8 taskId);
static void AnimTask_Normal_Step23(u8 taskId);
static void AnimTask_Normal_Step24(u8 taskId);
static void AnimTask_Normal_Step26(u8 taskId);
static void Anim_Normal_Step17(u32, u16);
static void AnimTask_Normal_Step29(u8 taskId);
static void AnimTask_Normal_Step35(u8 taskId);
static void AnimTask_Normal_Step45(u8 taskId);

void AnimTask_Normal_Step13(u8 taskId)
{
    u32 selectedPalettes = UnpackSelectedBattleAnimPalettes(gBattleAnimArgs[0]);
    selectedPalettes |= GetBattleMonSpritePalettesMask(
        (gBattleAnimArgs[0] >> 7)  & 1,
        (gBattleAnimArgs[0] >> 8)  & 1,
        (gBattleAnimArgs[0] >> 9)  & 1,
        (gBattleAnimArgs[0] >> 10) & 1);

    AnimTask_BlendSpriteColor_Step1(taskId, selectedPalettes);
}

void AnimTask_Normal_Step14(u8 taskId)
{
    u8 battler;
    u32 selectedPalettes;
    u8 sp[2];

    sp[1] = 0xFF;
    selectedPalettes = UnpackSelectedBattleAnimPalettes(1);
    switch (gBattleAnimArgs[0])
    {
    case 2:
        selectedPalettes = 0;
        // fall through
    case 0:
        sp[0] = gBattleAnimAttacker;
        break;
    case 3:
        selectedPalettes = 0;
        // fall through
    case 1:
        sp[0] = gBattleAnimTarget;
        break;
    case 4:
        sp[0] = gBattleAnimAttacker;
        sp[1] = gBattleAnimTarget;
        break;
    case 5:
        sp[0] = 0xFF;
        break;
    case 6:
        selectedPalettes = 0;
        sp[0] = gBattleAnimAttacker ^ 2;
        break;
    case 7:
        selectedPalettes = 0;
        sp[0] = gBattleAnimTarget ^ 2;
        break;
    }

    for (battler = 0; battler < 4; battler++)
    {
        if (battler != sp[0] && battler != sp[1] && IsAnimBankSpriteVisible(battler))
        {
            u8 paletteIndex = GetSpritePalIdxByBattler(battler);
            selectedPalettes |= (0x10000 << paletteIndex);
        }
    }

    AnimTask_BlendSpriteColor_Step1(taskId, selectedPalettes);
}

void AnimTask_Normal_Step15(u8 taskId)
{
    u32 selectedPalettes = UnpackSelectedBattleAnimPalettes(gBattleAnimArgs[0]);

    switch (gBattleEnvironment)
    {
    case BATTLE_ENVIRONMENT_GRASS:
        gBattleAnimArgs[4] = 0x0B0C;
        break;
    case BATTLE_ENVIRONMENT_LONG_GRASS:
        gBattleAnimArgs[4] = 0x09E0;
        break;
    case BATTLE_ENVIRONMENT_SAND:
        gBattleAnimArgs[4] = 0x2F1E;
        break;
    case BATTLE_ENVIRONMENT_UNDERWATER:
        gBattleAnimArgs[4] = 0x4800;
        break;
    case BATTLE_ENVIRONMENT_WATER:
        gBattleAnimArgs[4] = 0x7ECB;
        break;
    case BATTLE_ENVIRONMENT_POND:
        gBattleAnimArgs[4] = 0x7ECB;
        break;
    case BATTLE_ENVIRONMENT_MOUNTAIN:
        gBattleAnimArgs[4] = 0x2A16;
        break;
    case BATTLE_ENVIRONMENT_CAVE:
        gBattleAnimArgs[4] = 0x0D2E;
        break;
    case BATTLE_ENVIRONMENT_BUILDING:
        gBattleAnimArgs[4] = 0x7FFF;
        break;
    case BATTLE_ENVIRONMENT_PLAIN:
        gBattleAnimArgs[4] = 0x7FFF;
        break;
    }

    AnimTask_BlendSpriteColor_Step1(taskId, selectedPalettes);
}

// Used to add a color mask to a Sprite.
// arg 0: spriteId
// arg 1: ??? unknown
// arg 2: ??? unknown
// arg 3: coefficient
// arg 4: color code
void AnimTask_BlendSpriteColor(u8 taskId)
{
    u8 paletteIndex = IndexOfSpritePaletteTag(gBattleAnimArgs[0]);
    AnimTask_BlendSpriteColor_Step1(taskId, 1 << (paletteIndex + 16));
}

static void AnimTask_BlendSpriteColor_Step1(u8 taskId, u32 selectedPalettes)
{
    gTasks[taskId].data[0] = selectedPalettes;
    gTasks[taskId].data[1] = selectedPalettes >> 16;
    gTasks[taskId].data[2] = gBattleAnimArgs[1];
    gTasks[taskId].data[3] = gBattleAnimArgs[2];
    gTasks[taskId].data[4] = gBattleAnimArgs[3];
    gTasks[taskId].data[5] = gBattleAnimArgs[4];
    gTasks[taskId].data[10] = gBattleAnimArgs[2];
    gTasks[taskId].func = AnimTask_BlendSpriteColor_Step2;
    gTasks[taskId].func(taskId);
}

static void AnimTask_BlendSpriteColor_Step2(u8 taskId)
{
    u32 selectedPalettes;
    u16 singlePaletteMask = 0;

    if (gTasks[taskId].data[9] == gTasks[taskId].data[2])
    {
        gTasks[taskId].data[9] = 0;
        selectedPalettes = gTasks[taskId].data[0] | (gTasks[taskId].data[1] << 16);
        while (selectedPalettes != 0)
        {
            if (selectedPalettes & 1)
                BlendPalette(singlePaletteMask, 16, gTasks[taskId].data[10], gTasks[taskId].data[5]);
            singlePaletteMask += 0x10;
            selectedPalettes >>= 1;
        }

        if (gTasks[taskId].data[10] < gTasks[taskId].data[4])
            gTasks[taskId].data[10]++;
        else if (gTasks[taskId].data[10] > gTasks[taskId].data[4])
            gTasks[taskId].data[10]--;
        else
            DestroyAnimVisualTask(taskId);
    }
    else
    {
        gTasks[taskId].data[9]++;
    }
}

void AnimTask_Normal_Step16(u8 taskId)
{
    BeginHardwarePaletteFade(
        gBattleAnimArgs[0],
        gBattleAnimArgs[1],
        gBattleAnimArgs[2],
        gBattleAnimArgs[3],
        gBattleAnimArgs[4]);

    gTasks[taskId].func = AnimTask_Normal_Step17;
}

static void AnimTask_Normal_Step17(u8 taskId)
{
    if (!gPaletteFade.active)
        DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step18(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    task->data[0] = gBattleAnimArgs[0];
    task->data[1] = 0;
    task->data[2] = gBattleAnimArgs[1];
    task->data[3] = gBattleAnimArgs[2];
    task->data[4] = gBattleAnimArgs[3];
    task->data[5] = 0;
    task->func = AnimTask_Normal_Step19;
}

static void AnimTask_Normal_Step19(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (task->data[4])
    {
        if (task->data[1])
        {
            task->data[1]--;
        }
        else
        {
            task->data[6] = duplicate_obj_of_side_rel2move_in_transparent_mode(task->data[0]);
            if (task->data[6] >= 0)
            {
                gSprites[task->data[6]].oam.priority = task->data[0] ? 1 : 2;
                gSprites[task->data[6]].data[0] = task->data[3];
                gSprites[task->data[6]].data[1] = taskId;
                gSprites[task->data[6]].data[2] = 5;
                gSprites[task->data[6]].callback = Anim_Normal_Step16;
                task->data[5]++;
            }

            task->data[4]--;
            task->data[1] = task->data[2];
        }
    }
    else if (task->data[5] == 0)
    {
        DestroyAnimVisualTask(taskId);
    }
}

static void Anim_Normal_Step16(struct Sprite *sprite)
{
    if (sprite->data[0])
    {
        sprite->data[0]--;
    }
    else
    {
        gTasks[sprite->data[1]].data[sprite->data[2]]--;
        obj_delete_but_dont_free_vram(sprite);
    }
}

void AnimTask_Normal_Step20(u8 taskId)
{
    u16 species;
    int spriteId, newSpriteId;
    u16 var0;
    struct BattleAnimBgData subStruct;

    var0 = 0;
    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x3F3D;
    REG_DISPCNT |= DISPCNT_OBJWIN_ON;
    REG_BLDCNT = 0x3F42;
    REG_BLDALPHA = 0x0C08;
    REG_BG1CNT_BITFIELD.priority = 0;
    REG_BG1CNT_BITFIELD.screenSize = 0;
    REG_BG1CNT_BITFIELD.areaOverflowMode = 1;

    if (!IsContest())
        REG_BG1CNT_BITFIELD.charBaseBlock = 1;

    if (IsDoubleBattle() && !IsContest())
    {
        if (GetBattlerPosition(gBattleAnimAttacker) == B_POSITION_OPPONENT_RIGHT
         || GetBattlerPosition(gBattleAnimAttacker) == B_POSITION_PLAYER_LEFT)
        {
            if (IsAnimBankSpriteVisible(gBattleAnimAttacker ^ 2) == TRUE)
            {
                gSprites[gBattlerSpriteIds[gBattleAnimAttacker ^ 2]].oam.priority -= 1;
                REG_BG1CNT_BITFIELD.priority = 1;
                var0 = 1;
            }
        }
    }

    if (IsContest())
    {
        species = gContestResources__moveAnim.species;
    }
    else
    {
        if (GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
            species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[gBattleAnimAttacker]], MON_DATA_SPECIES);
        else
            species = GetMonData(&gPlayerParty[gBattlerPartyIndexes[gBattleAnimAttacker]], MON_DATA_SPECIES);
    }

    spriteId = GetAnimBattlerSpriteId(0);
    newSpriteId = CreateInvisibleSpriteCopy(gBattleAnimAttacker, spriteId, species);
    GetBattleAnimBg1Data(&subStruct);
    DmaFill32Defvars(3, 0, subStruct.field_4, 0x1000);
    LZDecompressVram(&gBattleAnimMaskCurseTilemap, subStruct.field_4);
    if (IsContest())
        RelocateBattleBgPal(subStruct.field_8, (u16 *)subStruct.field_4, 0, 0);

    LZDecompressVram(&gBattleAnimMaskCurseGfx, subStruct.field_0);
    LoadPalette(&gBattleAnimNormalWhitePalette, subStruct.field_8 * 16 + 1, 2);

    gBattle_BG1_X = -gSprites[spriteId].x + 32;
    gBattle_BG1_Y = -gSprites[spriteId].y + 32;
    gTasks[taskId].data[0] = newSpriteId;
    gTasks[taskId].data[6] = var0;
    gTasks[taskId].func = AnimTask_Normal_Step21;
}

static void AnimTask_Normal_Step21(u8 taskId)
{
    struct BattleAnimBgData subStruct;
    struct Sprite *sprite;

    gTasks[taskId].data[10] += 4;
    gBattle_BG1_Y -= 4;
    if (gTasks[taskId].data[10] == 64)
    {
        gTasks[taskId].data[10] = 0;
        gBattle_BG1_Y += 64;
        if (++gTasks[taskId].data[11] == 4)
        {
            ResetBattleAnimBg(0);
            gBattle_WIN0H = 0;
            gBattle_WIN0V = 0;
            REG_WININ = 0x3F3F;
            REG_WINOUT = 0x3F3F;

            if (!IsContest())
                REG_BG1CNT_BITFIELD.charBaseBlock = 0;

            REG_DISPCNT ^= DISPCNT_OBJWIN_ON;
            REG_BLDCNT = 0;
            REG_BLDALPHA = 0;
            sprite = &gSprites[GetAnimBattlerSpriteId(0)]; // unused
            sprite = &gSprites[gTasks[taskId].data[0]];
            DestroySprite(sprite);

            GetBattleAnimBg1Data(&subStruct);
            DmaFill32Defvars(3, 0, subStruct.field_4, 0x800);
            if (gTasks[taskId].data[6] == 1)
                gSprites[gBattlerSpriteIds[gBattleAnimAttacker ^ 2]].oam.priority++;

            REG_BG1CNT_BITFIELD.areaOverflowMode = 0;
            do {} while(0); // needed to match. perhaps part of a debug macro
            gBattle_BG1_Y = 0;
            DestroyAnimVisualTask(taskId);
        }
    }
}

void AnimTask_Normal_Step22(u8 taskId)
{
    u8 i;

    for (i = 0; i < 8; i++)
        gTasks[taskId].data[i] = gBattleAnimArgs[i];

    gTasks[taskId].func = AnimTask_Normal_Step23;
}

static void AnimTask_Normal_Step23(u8 taskId)
{
    int i;
    u8 battler1, battler2;
    u16 species;
    u8 spriteId, spriteId2;
    u16 var0;
    struct BattleAnimBgData subStruct;
    s16 taskData[8];

    spriteId2 = 0;
    var0 = 0;

    for (i = 0; i < 8; i++)
    {
        taskData[i] = gTasks[taskId].data[i];
        gTasks[taskId].data[i] = 0;
    }

    if (taskData[2] == 0)
        battler1 = gBattleAnimAttacker;
    else
        battler1 = gBattleAnimTarget;

    battler2 = battler1 ^ 2;
    if (IsContest() || (taskData[3] && !IsAnimBankSpriteVisible(battler2)))
        taskData[3] = 0;

    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x3F3D;
    REG_DISPCNT |= DISPCNT_OBJWIN_ON;
    REG_BLDCNT = 0x3F42;
    REG_BLDALPHA = 0x1000;
    REG_BG1CNT_BITFIELD.priority = 0;
    REG_BG1CNT_BITFIELD.screenSize = 0;
    REG_BG1CNT_BITFIELD.areaOverflowMode = 1;
    if (!IsContest())
        REG_BG1CNT_BITFIELD.charBaseBlock = 1;

    if (IsDoubleBattle() && taskData[3] == 0)
    {
        if (GetBattlerPosition(battler1) == B_POSITION_OPPONENT_RIGHT
         || GetBattlerPosition(battler1) == B_POSITION_PLAYER_LEFT)
        {
            if (IsAnimBankSpriteVisible(battler2) == TRUE)
            {
                gSprites[gBattlerSpriteIds[battler2]].oam.priority -= 1;
                REG_BG1CNT_BITFIELD.priority = 1;
                var0 = 1;
            }
        }
    }

    if (IsContest())
    {
        species = gContestResources__moveAnim.species;
    }
    else
    {
        if (GetBattlerSide(battler1) != B_SIDE_PLAYER)
            species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler1]], MON_DATA_SPECIES);
        else
            species = GetMonData(&gPlayerParty[gBattlerPartyIndexes[battler1]], MON_DATA_SPECIES);
    }

    spriteId = CreateInvisibleSpriteCopy(battler1, gBattlerSpriteIds[battler1], species);
    if (taskData[3])
        spriteId2 = CreateInvisibleSpriteCopy(battler2, gBattlerSpriteIds[battler2], species);

    GetBattleAnimBg1Data(&subStruct);
    if (taskData[0] == 0)
        LZDecompressVram(&gBattleStatMask1_Tilemap, subStruct.field_4);
    else
        LZDecompressVram(&gBattleStatMask2_Tilemap, subStruct.field_4);

    if (IsContest())
        RelocateBattleBgPal(subStruct.field_8, (u16 *)subStruct.field_4, 0, 0);

    LZDecompressVram(&gBattleStatMask_Gfx, subStruct.field_0);

    if (taskData[1] == 0)
        LoadCompressedPalette(gBattleStatMask2_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 1)
        LoadCompressedPalette(gBattleStatMask1_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 2)
        LoadCompressedPalette(gBattleStatMask3_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 3)
        LoadCompressedPalette(gBattleStatMask4_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 4)
        LoadCompressedPalette(gBattleStatMask6_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 5)
        LoadCompressedPalette(gBattleStatMask7_Pal, subStruct.field_8 << 4, 32);
    else if (taskData[1] == 6)
        LoadCompressedPalette(gBattleStatMask8_Pal, subStruct.field_8 << 4, 32);
    else
        LoadCompressedPalette(gBattleStatMask5_Pal, subStruct.field_8 << 4, 32);

    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;

    if (taskData[0] == 1)
    {
        gBattle_BG1_X = 64;
        gTasks[taskId].data[1] = -3;
    }
    else
    {
        gTasks[taskId].data[1] = 3;
    }

    if (taskData[4] == 0)
    {
        gTasks[taskId].data[4] = 10;
        gTasks[taskId].data[5] = 20;
    }
    else
    {
        gTasks[taskId].data[4] = 13;
        gTasks[taskId].data[5] = 30;
    }

    gTasks[taskId].data[0] = spriteId;
    gTasks[taskId].data[2] = taskData[3];
    gTasks[taskId].data[3] = spriteId2;
    gTasks[taskId].data[6] = var0;
    gTasks[taskId].data[7] = gBattlerSpriteIds[battler2];
    gTasks[taskId].func = AnimTask_Normal_Step24;

    if (taskData[0] == 0)
        PlaySE12WithPanning(SE_M_STAT_INCREASE, BattleAnimAdjustPanning2(SOUND_PAN_ATTACKER));
    else
        PlaySE12WithPanning(SE_M_STAT_DECREASE, BattleAnimAdjustPanning2(SOUND_PAN_ATTACKER));
}

static void AnimTask_Normal_Step24(u8 taskId)
{
    gBattle_BG1_Y += gTasks[taskId].data[1];

    switch (gTasks[taskId].data[15])
    {
    case 0:
        if (gTasks[taskId].data[11]++ > 0)
        {
            gTasks[taskId].data[11] = 0;
            gTasks[taskId].data[12]++;
            REG_BLDALPHA = ((16 - gTasks[taskId].data[12]) << 8) | gTasks[taskId].data[12];
            if (gTasks[taskId].data[12] == gTasks[taskId].data[4])
                gTasks[taskId].data[15]++;
        }
        break;
    case 1:
        if (++gTasks[taskId].data[10] == gTasks[taskId].data[5])
            gTasks[taskId].data[15]++;
        break;
    case 2:
        if (gTasks[taskId].data[11]++ > 0)
        {
            gTasks[taskId].data[11] = 0;
            gTasks[taskId].data[12]--;
            REG_BLDALPHA = ((16 - gTasks[taskId].data[12]) << 8) | gTasks[taskId].data[12];
            if (gTasks[taskId].data[12] == 0)
            {
                ResetBattleAnimBg(0);
                gBattle_WIN0H = 0;
                gBattle_WIN0V = 0;
                REG_WININ = 0x3F3F;
                REG_WINOUT = 0x3F3F;

                if (!IsContest())
                    REG_BG1CNT_BITFIELD.charBaseBlock = 0;

                REG_DISPCNT ^= DISPCNT_OBJWIN_ON;
                REG_BLDCNT = 0;
                REG_BLDALPHA = 0;
                DestroySprite(&gSprites[gTasks[taskId].data[0]]);
                if (gTasks[taskId].data[2])
                    DestroySprite(&gSprites[gTasks[taskId].data[3]]);

                if (gTasks[taskId].data[6] == 1)
                    gSprites[gTasks[taskId].data[7]].oam.priority++;

                REG_BG1CNT_BITFIELD.areaOverflowMode = 0;
                DestroyAnimVisualTask(taskId);
            }
        }
        break;
    }
}

void AnimTask_Normal_Step25(u8 taskId)
{
    u32 selectedPalettes = GetBattleMonSpritePalettesMask(1, 1, 1, 1);
    Anim_Normal_Step17(selectedPalettes, 0);
    gTasks[taskId].data[14] = selectedPalettes >> 16;

    selectedPalettes = GetBattlePalettesMask(1, 0, 0, 0, 0, 0, 0) & 0xFFFF;
    Anim_Normal_Step17(selectedPalettes, 0xFFFF);
    gTasks[taskId].data[15] = selectedPalettes;

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0;
    gTasks[taskId].func = AnimTask_Normal_Step26;
}

static void AnimTask_Normal_Step26(u8 taskId)
{
    u16 i;
    struct Task *task = &gTasks[taskId];

    switch (task->data[0])
    {
    case 0:
        if (++task->data[1] > 6)
        {
            task->data[1] = 0;
            task->data[2] = 16;
            task->data[0]++;
        }
        break;
    case 1:
        if (++task->data[1] > 1)
        {
            task->data[1] = 0;
            task->data[2]--;

            for (i = 0; i < 16; i++)
            {
                if ((task->data[15] >> i) & 1)
                {
                    u16 paletteOffset = i * 16;
                    BlendPalette(paletteOffset, 16, task->data[2], 0xFFFF);
                }

                if ((task->data[14] >> i) & 1)
                {
                    u16 paletteOffset = i * 16 + 0x100;
                    BlendPalette(paletteOffset, 16, task->data[2], 0);
                }
            }

            if (task->data[2] == 0)
                task->data[0]++;
        }
        break;
    case 2:
        DestroyAnimVisualTask(taskId);
        break;
    }
}

static void Anim_Normal_Step17(u32 selectedPalettes, u16 color)
{
    u16 i;

    for (i = 0; i < 32; i++)
    {
        if (selectedPalettes & 1)
        {
            u16 curOffset = i * 16;
            u16 paletteOffset = curOffset;
            while (curOffset < paletteOffset + 16)
            {
                gPlttBufferFaded[curOffset] = color;
                curOffset++;
            }
        }

        selectedPalettes >>= 1;
    }
}

void AnimTask_Normal_Step27(u8 taskId)
{
    u32 i;
    int j;
    u32 selectedPalettes = 0;

    for (i = 0; i < 4; i++)
    {
        if (gBattleAnimAttacker != i)
            selectedPalettes |= 1 << (i + 16);
    }

    for (j = 5; j != 0; j--)
        gBattleAnimArgs[j] = gBattleAnimArgs[j - 1];

    AnimTask_BlendSpriteColor_Step1(taskId, selectedPalettes);
}

void AnimTask_Normal_Step28(u8 taskId)
{
    u8 newTaskId;

    UpdateAnimBg3ScreenSize(0);
    newTaskId = CreateTask(AnimTask_Normal_Step29, 5);
    if (gBattleAnimArgs[2] && GetBattlerSide(gBattleAnimAttacker) != B_SIDE_PLAYER)
    {
        gBattleAnimArgs[0] = -gBattleAnimArgs[0];
        gBattleAnimArgs[1] = -gBattleAnimArgs[1];
    }

    gTasks[newTaskId].data[1] = gBattleAnimArgs[0];
    gTasks[newTaskId].data[2] = gBattleAnimArgs[1];
    gTasks[newTaskId].data[3] = gBattleAnimArgs[3];
    gTasks[newTaskId].data[0]++;
    DestroyAnimVisualTask(taskId);
}

static void AnimTask_Normal_Step29(u8 taskId)
{
    gTasks[taskId].data[10] += gTasks[taskId].data[1];
    gTasks[taskId].data[11] += gTasks[taskId].data[2];
    gBattle_BG3_X += gTasks[taskId].data[10] >> 8;
    gBattle_BG3_Y += gTasks[taskId].data[11] >> 8;
    gTasks[taskId].data[10] &= 0xFF;
    gTasks[taskId].data[11] &= 0xFF;

    if (gBattleAnimArgs[7] == gTasks[taskId].data[3])
    {
        gBattle_BG3_X = 0;
        gBattle_BG3_Y = 0;
        UpdateAnimBg3ScreenSize(1);
        DestroyTask(taskId);
    }
}

void AnimTask_Normal_Step30(u8 taskId)
{
    gBattleAnimArgs[7] = GetBattlerSide(gBattleAnimAttacker);
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step31(u8 taskId)
{
    gBattleAnimArgs[7] = GetBattlerSide(gBattleAnimTarget);
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step32(u8 taskId)
{
    gBattleAnimArgs[7] = (gBattleAnimAttacker ^ 2) == gBattleAnimTarget;
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step33(u8 taskId)
{
    u16 i;

    for (i = 0; i < 4; i++)
    {
        if (i != gBattleAnimAttacker && IsAnimBankSpriteVisible(i))
            gSprites[gBattlerSpriteIds[i]].invisible = gBattleAnimArgs[0];
    }

    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step34(u8 taskId, int unused, u16 arg2, u8 battler1, u8 arg4, u8 arg5, u8 arg6, u8 arg7, const u8 *arg8, const u8 *arg9, const u16 *palette)
{
    u16 species;
    u8 spriteId, spriteId2;
    struct BattleAnimBgData subStruct;
    u8 battler2;

    spriteId2 = 0;
    battler2 = battler1 ^ 2;

    if (IsContest() || (arg4 && !IsAnimBankSpriteVisible(battler2)))
        arg4 = 0;

    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x3F3D;
    REG_DISPCNT |= DISPCNT_OBJWIN_ON;
    REG_BLDCNT = 0x3F42;
    REG_BLDALPHA = 0x1000;
    REG_BG1CNT_BITFIELD.priority = 0;
    REG_BG1CNT_BITFIELD.screenSize = 0;
    REG_BG1CNT_BITFIELD.areaOverflowMode = 1;
    if (!IsContest())
        REG_BG1CNT_BITFIELD.charBaseBlock = 1;

    if (IsContest())
    {
        species = gContestResources__moveAnim.species;
    }
    else
    {
        if (GetBattlerSide(battler1) != B_SIDE_PLAYER)
            species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler1]], MON_DATA_SPECIES);
        else
            species = GetMonData(&gPlayerParty[gBattlerPartyIndexes[battler1]], MON_DATA_SPECIES);
    }

    spriteId = CreateInvisibleSpriteCopy(battler1, gBattlerSpriteIds[battler1], species);
    if (arg4)
        spriteId2 = CreateInvisibleSpriteCopy(battler2, gBattlerSpriteIds[battler2], species);

    GetBattleAnimBg1Data(&subStruct);
    LZDecompressVram(arg9, subStruct.field_4);
    if (IsContest())
        RelocateBattleBgPal(subStruct.field_8, (u16 *)subStruct.field_4, 0, 0);

    LZDecompressVram(arg8, subStruct.field_0);
    LoadCompressedPalette(palette, subStruct.field_8 << 4, 32);
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gTasks[taskId].data[1] = arg2;
    gTasks[taskId].data[4] = arg5;
    gTasks[taskId].data[5] = arg7;
    gTasks[taskId].data[6] = arg6;
    gTasks[taskId].data[0] = spriteId;
    gTasks[taskId].data[2] = arg4;
    gTasks[taskId].data[3] = spriteId2;
    gTasks[taskId].func = AnimTask_Normal_Step35;
}

static void AnimTask_Normal_Step35(u8 taskId)
{
    gTasks[taskId].data[13] += gTasks[taskId].data[1] < 0 ? -gTasks[taskId].data[1] : gTasks[taskId].data[1];
    if (gTasks[taskId].data[1] < 0)
        gBattle_BG1_Y -= gTasks[taskId].data[13] >> 8;
    else
        gBattle_BG1_Y += gTasks[taskId].data[13] >> 8;

    gTasks[taskId].data[13] &= 0xFF;
    switch (gTasks[taskId].data[15])
    {
    case 0:
        if (gTasks[taskId].data[11]++ >= gTasks[taskId].data[6])
        {
            gTasks[taskId].data[11] = 0;
            gTasks[taskId].data[12]++;
            REG_BLDALPHA = ((16 - gTasks[taskId].data[12]) << 8) | gTasks[taskId].data[12];
            if (gTasks[taskId].data[12] == gTasks[taskId].data[4])
                gTasks[taskId].data[15]++;
        }
        break;
    case 1:
        if (++gTasks[taskId].data[10] == gTasks[taskId].data[5])
            gTasks[taskId].data[15]++;
        break;
    case 2:
        if (gTasks[taskId].data[11]++ >= gTasks[taskId].data[6])
        {
            gTasks[taskId].data[11] = 0;
            gTasks[taskId].data[12]--;
            REG_BLDALPHA = ((16 - gTasks[taskId].data[12]) << 8) | gTasks[taskId].data[12];
            if (gTasks[taskId].data[12] == 0)
            {
                ResetBattleAnimBg(0);
                gBattle_WIN0H = 0;
                gBattle_WIN0V = 0;
                REG_WININ = 0x3F3F;
                REG_WINOUT = 0x3F3F;

                if (!IsContest())
                    REG_BG1CNT_BITFIELD.charBaseBlock = 0;

                REG_DISPCNT ^= DISPCNT_OBJWIN_ON;
                REG_BLDCNT = 0;
                REG_BLDALPHA = 0;
                DestroySprite(&gSprites[gTasks[taskId].data[0]]);
                if (gTasks[taskId].data[2])
                    DestroySprite(&gSprites[gTasks[taskId].data[3]]);

                REG_BG1CNT_BITFIELD.areaOverflowMode = 0;
                DestroyAnimVisualTask(taskId);
            }
        }
        break;
    }
}

void AnimTask_GetBattleEnvironment(u8 taskId)
{
    gBattleAnimArgs[0] = gBattleEnvironment;
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step36(u8 taskId)
{
    u32 selectedPalettes;
    u8 *dest;
    int offset;
    int i = 0;

    if (gBattleAnimArgs[0] == 0)
    {
        selectedPalettes = GetBattlePalettesMask(1, 0, 0, 0, 0, 0, 0);
        while ((selectedPalettes & 1) == 0)
        {
            selectedPalettes >>= 1;
            i++;
        }
    }
    else if (gBattleAnimArgs[0] == 1)
    {
        i = gBattleAnimAttacker + 16;
    }
    else if (gBattleAnimArgs[0] == 2)
    {
        i = gBattleAnimTarget + 16;
    }

    offset = gBattleAnimArgs[1] * 32;
    dest = IsContest() ? &((u8 *)eBattleAnimPalBackup_Contest)[offset] : &((u8 *)eBattleAnimPalBackup_Battle)[offset];
    // This doesn't match when u16* is used.
    memcpy(dest, &((u8 *)gPlttBufferUnfaded)[i * 32], 32);
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step37(u8 taskId)
{
    u32 selectedPalettes;
    u8 *src;
    u8 *dest;
    int offset;
    int i = 0;

    if (gBattleAnimArgs[0] == 0)
    {
        selectedPalettes = GetBattlePalettesMask(1, 0, 0, 0, 0, 0, 0);
        while ((selectedPalettes & 1) == 0)
        {
            selectedPalettes >>= 1;
            i++;
        }
    }
    else if (gBattleAnimArgs[0] == 1)
    {
        i = gBattleAnimAttacker + 16;
    }
    else if (gBattleAnimArgs[0] == 2)
    {
        i = gBattleAnimTarget + 16;
    }

    dest = &((u8 *)gPlttBufferUnfaded)[i * 32];
    offset = gBattleAnimArgs[1] * 32;
    src = IsContest() ? &((u8 *)eBattleAnimPalBackup_Contest)[offset] : &((u8 *)eBattleAnimPalBackup_Battle)[offset];
    // This doesn't match when u16* is used.
    memcpy(dest, src, 32);
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step38(u8 taskId)
{
    u32 selectedPalettes;
    int i = 0;

    if (gBattleAnimArgs[0] == 0)
    {
        selectedPalettes = GetBattlePalettesMask(1, 0, 0, 0, 0, 0, 0);
        while ((selectedPalettes & 1) == 0)
        {
            selectedPalettes >>= 1;
            i++;
        }
    }
    else if (gBattleAnimArgs[0] == 1)
    {
        i = gBattleAnimAttacker + 16;
    }
    else if (gBattleAnimArgs[0] == 2)
    {
        i = gBattleAnimTarget + 16;
    }

    memcpy(&gPlttBufferUnfaded[i * 16], &gPlttBufferFaded[i * 16], 32);
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step39(u8 taskId)
{
    if (IsContest())
        gBattleAnimArgs[7] = 1;
    else
        gBattleAnimArgs[7] = 0;

    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step40(u8 taskId)
{
    gBattleAnimAttacker = gBattlerTarget;
    gBattleAnimTarget = gEffectBattler;
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step41(u8 taskId)
{
    if (GetBattlerSide(gBattleAnimAttacker) == GetBattlerSide(gBattleAnimTarget))
        gBattleAnimArgs[7] = 1;
    else
        gBattleAnimArgs[7] = 0;

    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step42(u8 taskId)
{
    gBattleAnimTarget = gBattlerTarget;
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step43(u8 taskId)
{
    gBattleAnimAttacker = gBattlerAttacker;
    gBattleAnimTarget = gEffectBattler;
    DestroyAnimVisualTask(taskId);
}

void AnimTask_Normal_Step44(u8 taskId)
{
    if (IsContest())
    {
        DestroyAnimVisualTask(taskId);
    }
    else
    {
        gTasks[taskId].data[0] = gBattleSpriteInfo[gBattleAnimAttacker].invisible;
        gBattleSpriteInfo[gBattleAnimAttacker].invisible = TRUE;
        gTasks[taskId].func = AnimTask_Normal_Step45;
        gAnimVisualTaskCount--;
    }
}

static void AnimTask_Normal_Step45(u8 taskId)
{
    if (gBattleAnimArgs[7] == 0x1000)
    {
        gBattleSpriteInfo[gBattleAnimAttacker].invisible = gTasks[taskId].data[0] & 1;
        DestroyTask(taskId);
    }
}
