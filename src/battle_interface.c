#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "data.h"
#include "decompress.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "battle_anim_internal.h"
#include "safari_zone.h"
#include "constants/songs.h"
#include "battle_message.h"
#include "constants/species.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "ewram.h"
#include "graphics.h"
#include "pokemon_summary_screen.h"

struct BattleBar
{
    u8 healthboxSpriteId;
    u32 maxValue;
    u32 oldValue;
    u32 receivedValue;
    int currValue;
};

void SpriteCB_HealthBar(struct Sprite *sprite);
void SpriteCB_StatusSummaryBar_Enter(struct Sprite *sprite);
void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *sprite);

extern const struct OamData gOamData_AffineOff_ObjNormal_64x32;

extern const struct SpriteTemplate sHealthboxPlayerSpriteTemplates[];
extern const struct SpriteTemplate sHealthboxOpponentSpriteTemplates[];
extern const struct SpriteTemplate sHealthbarSpriteTemplates[];
extern const struct SubspriteTable sHealthBar_SubspriteTables[];
extern const struct SpriteTemplate sBattleInterfaceSpriteTemplate1;
extern const u8 sHealthboxLevelText[];
extern const u8 sEmptyWhiteText_GrayHighlight[];
extern const u8 sHealthboxHpText[];
extern const u8 sHealthboxNicknameText[];
extern const struct CompressedSpriteSheet gBattleBallStatusBarSpriteSheets[];
extern const struct SpritePalette gBattleBallStatusBarWindowSpritePalettes[];
extern const struct SpritePalette gBattleBallStatusBarHpSpritePalettes[];
extern const struct SpriteSheet gBattleBallStatusIconSpriteSheets[];
extern const struct SpriteTemplate sBattleInterfaceSpriteTemplate2[];
extern const struct SpriteTemplate sBattleInterfaceSpriteTemplate3[];
extern const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Enter;
extern const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Exit;

extern u8 gDisplayedStringBattle[];
extern u8 gBattlersCount;
extern u16 gBattlerPartyIndexes[];
extern u8 gBattlerPositions[];
extern u8 gHealthboxSpriteIds[];

extern u16 gBattleTypeFlags;

extern const u8 gHealthboxElementsGfxTable[][32];

extern const u16 gBattleInterfaceStatusIcons_DynPal[];

#define ABS(n) ((n) >= 0 ? (n) : -(n))
// Used for computing copy destination addresses
#define MACRO1(n) ((n) - (n) / 8 * 8) + 64 * ((n) / 8)

static void SpriteCB_HealthBoxOther(struct Sprite *);
static const void *GetHealthboxElementGfxPtr(u8);
static void UpdateHpTextInHealthboxInDoubles(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent);
/*static*/ void draw_status_ailment_maybe(u8);
extern void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *);
static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *);
static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *);
static void Task_HidePartyStatusSummary_DuringBattle(u8 taskId);
static void Task_HidePartyStatusSummary_BattleStart_1(u8 taskId);
static void Task_HidePartyStatusSummary_BattleStart_2(u8 taskId);
static u8 HandleStateTaskIdPrepare(u8, u8);
static int HandleStateTaskIdCleanup(s32, s32, int, int *, u8, u16);
static u8 GetScaledExpFraction(int, int, int, u8);
static void MoveBattleBarGraphically(u8, u8);
static u8 CalcBarFilledPixels(int a, int b, int c, int *d, u8 *e, u8 f);
static void Debug_TestHealthBar_Helper(struct BattleInterfaceStruct1 *a, int *b, u16 *c);

static int do_nothing(s16 unused1, s16 unused2, int unused3)
{
    return 9;
}

void Debug_DrawNumber(s16 number, u16 *dest, bool8 unk)
{
    s8 i, j;
    u8 buff[4];

    for (i = 0; i < 4; i++)
    {
        buff[i] = 0;
    }

    for (i = 3; ; i--)
    {
        if (number > 0)
        {
            buff[i] = number % 10;
            number /= 10;
        }
        else
        {
            for (; i > -1; i--)
            {
                buff[i] = 0xFF;
            }
            if (buff[3] == 0xFF)
                buff[3] = 0;
            break;
        }
    }

    if (!unk)
    {
        for (i = 0, j = 0; i < 4; i++)
        {
            if (buff[j] == 0xFF)
            {
                dest[j + 0x00] &= 0xFC00;
                dest[j + 0x00] |= 0x1E;
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x1E;
            }
            else
            {
                dest[j + 0x00] &= 0xFC00;
                dest[j + 0x00] |= 0x14 + buff[j];
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x34 + buff[i];
            }
            j++;
        }
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            if (buff[i] == 0xFF)
            {
                dest[i + 0x00] &= 0xFC00;
                dest[i + 0x00] |= 0x1E;
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x1E;
            }
            else
            {
                dest[i + 0x00] &= 0xFC00;
                dest[i + 0x00] |= 0x14 + buff[i];
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x34 + buff[i];
            }
        }
    }
}

void DrawBattleDebugNumbers(s16 a, s16 b, u16 *c)
{
    c[4] = 0x1E;
    Debug_DrawNumber(b, c, 0);
    Debug_DrawNumber(a, c + 5, 1);
}

u8 battle_make_oam_normal_battle(u8 a)
{
    int sp0 = 0;
    u8 spriteId1;
    u8 spriteId2;
    u8 spriteId3;
    struct Sprite *sprite;

    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(a) == 0)
        {
            spriteId1 = CreateSprite(&sHealthboxPlayerSpriteTemplates[0], 240, 160, 1);
            spriteId2 = CreateSpriteAtEnd(&sHealthboxPlayerSpriteTemplates[0], 240, 160, 1);

            gSprites[spriteId1].oam.shape = 0;
            gSprites[spriteId2].oam.shape = 0;
            gSprites[spriteId2].oam.tileNum += 64;
        }
        else
        {
            spriteId1 = CreateSprite(&sHealthboxOpponentSpriteTemplates[0], 240, 160, 1);
            spriteId2 = CreateSpriteAtEnd(&sHealthboxOpponentSpriteTemplates[0], 240, 160, 1);

            gSprites[spriteId2].oam.tileNum += 32;
            sp0 = 2;
        }
        //_080439F2

        gSprites[spriteId1].oam.affineParam = spriteId2;
        gSprites[spriteId2].data[5] = spriteId1;
        gSprites[spriteId2].callback = SpriteCB_HealthBoxOther;
    }
    //_08043A28
    else
    {
        if (GetBattlerSide(a) == 0)
        {
            spriteId1 = CreateSprite(&sHealthboxPlayerSpriteTemplates[GetBattlerPosition(a) / 2], 240, 160, 1);
            spriteId2 = CreateSpriteAtEnd(&sHealthboxPlayerSpriteTemplates[GetBattlerPosition(a) / 2], 240, 160, 1);

            gSprites[spriteId1].oam.affineParam = spriteId2;
            gSprites[spriteId2].data[5] = spriteId1;
            gSprites[spriteId2].oam.tileNum += 32;
            gSprites[spriteId2].callback = SpriteCB_HealthBoxOther;
            sp0 = 1;
        }
        //_08043ACC
        else
        {
            spriteId1 = CreateSprite(&sHealthboxOpponentSpriteTemplates[GetBattlerPosition(a) / 2], 240, 160, 1);
            spriteId2 = CreateSpriteAtEnd(&sHealthboxOpponentSpriteTemplates[GetBattlerPosition(a) / 2], 240, 160, 1);

            gSprites[spriteId1].oam.affineParam = spriteId2;
            gSprites[spriteId2].data[5] = spriteId1;
            gSprites[spriteId2].oam.tileNum += 32;
            gSprites[spriteId2].callback = SpriteCB_HealthBoxOther;
            sp0 = 2;
        }
        //_08043B4E
    }
    //_08043B50

    spriteId3 = CreateSpriteAtEnd(&sHealthbarSpriteTemplates[gBattlerPositions[a]], 140, 60, 0);
    sprite = &gSprites[spriteId3];
    SetSubspriteTables(sprite, &sHealthBar_SubspriteTables[GetBattlerSide(a)]);
    sprite->subspriteMode = 2;
    sprite->oam.priority = 1;
    CpuCopy32(GetHealthboxElementGfxPtr(1), OBJ_VRAM0 + sprite->oam.tileNum * 32, 64);

    gSprites[spriteId1].data[5] = spriteId3;
    gSprites[spriteId1].data[6] = a;
    gSprites[spriteId1].invisible = TRUE;
    gSprites[spriteId2].invisible = TRUE;
    sprite->data[5] = spriteId1;
    sprite->data[6] = sp0;
    sprite->invisible = TRUE;

    return spriteId1;
}

u8 battle_make_oam_safari_battle(void)
{
    u8 spriteId1 = CreateSprite(&sBattleInterfaceSpriteTemplate1, 240, 160, 1);
    u8 spriteId2 = CreateSpriteAtEnd(&sBattleInterfaceSpriteTemplate1, 240, 160, 1);

    gSprites[spriteId1].oam.shape = 0;
    gSprites[spriteId2].oam.shape = 0;
    gSprites[spriteId2].oam.tileNum += 0x40;
    gSprites[spriteId1].oam.affineParam = spriteId2;
    gSprites[spriteId2].data[5] = spriteId1;
    gSprites[spriteId2].callback = SpriteCB_HealthBoxOther;
    return spriteId1;
}

static const void *GetHealthboxElementGfxPtr(u8 a)
{
    return gHealthboxElementsGfxTable[a];
}

void SpriteCB_HealthBar(struct Sprite *sprite)
{
    u8 r5 = sprite->data[5];

    switch (sprite->data[6])
    {
    case 0:
        sprite->x = gSprites[r5].x + 16;
        sprite->y = gSprites[r5].y;
        break;
    case 1:
        sprite->x = gSprites[r5].x + 16;
        sprite->y = gSprites[r5].y;
        break;
    default:
    case 2:
        sprite->x = gSprites[r5].x + 8;
        sprite->y = gSprites[r5].y;
        break;
    }
    sprite->x2 = gSprites[r5].x2;
    sprite->y2 = gSprites[r5].y2;
}

static void SpriteCB_HealthBoxOther(struct Sprite *sprite)
{
    u8 data5 = sprite->data[5];

    sprite->x = gSprites[data5].x + 64;
    sprite->y = gSprites[data5].y;
    sprite->x2 = gSprites[data5].x2;
    sprite->y2 = gSprites[data5].y2;
}

void SetBattleBarStruct(u8 a, u8 b, u32 c, u32 d, u32 e)
{
    eBattleBars[a].healthboxSpriteId = b;
    eBattleBars[a].maxValue = c;
    eBattleBars[a].oldValue = d;
    eBattleBars[a].receivedValue = e;
    eBattleBars[a].currValue = -0x8000;
}

void SetHealthboxSpriteInvisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = TRUE;
    gSprites[gSprites[healthboxSpriteId].data[5]].invisible = TRUE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = TRUE;
}

void SetHealthboxSpriteVisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = FALSE;
    gSprites[gSprites[healthboxSpriteId].data[5]].invisible = FALSE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = FALSE;
}

static void UpdateSpritePos(u8 spriteId, s16 x, s16 y)
{
    gSprites[spriteId].x = x;
    gSprites[spriteId].y = y;
}

void DestroyHealthboxSprites(u8 a)
{
    DestroySprite(&gSprites[gSprites[a].oam.affineParam]);
    DestroySprite(&gSprites[gSprites[a].data[5]]);
    DestroySprite(&gSprites[a]);
}

void nullsub_11()
{
}

void UpdateOamPriorityInAllHealthboxes(u8 priority)
{
    s32 i;

    for (i = 0; i < gBattlersCount; i++)
    {
        u8 spriteId1;
        u8 spriteId2;
        u8 spriteId3;

        spriteId1 = gHealthboxSpriteIds[i];
        spriteId2 = gSprites[spriteId1].oam.affineParam;
        spriteId3 = gSprites[spriteId1].data[5];
        gSprites[spriteId1].oam.priority = priority;
        gSprites[spriteId2].oam.priority = priority;
        gSprites[spriteId3].oam.priority = priority;
    }
}

void InitBattlerHealthboxCoords(u8 a)
{
    s16 x = 0;
    s16 y = 0;

    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(a) != 0)
        {
            x = 44;
            y = 30;
        }
        else
        {
            x = 158;
            y = 88;
        }
    }
    else
    {
        switch (GetBattlerPosition(a))
        {
        case 0:
            x = 159;
            y = 77;
            break;
        case 2:
            x = 171;
            y = 102;
            break;
        case 1:
            x = 44;
            y = 19;
            break;
        case 3:
            x = 32;
            y = 44;
            break;
        }
    }
    UpdateSpritePos(gHealthboxSpriteIds[a], x, y);
}

/*static*/ void UpdateLvlInHealthbox(u8 healthboxSpriteId, u8 lvl)
{
    u8 text[30];
    u8 i;
    u8 tileOffset;
    u8 numTiles;

    memcpy(text, sHealthboxLevelText, sizeof(text));
    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].data[6]) == B_SIDE_PLAYER)
            tileOffset = 0x49;
        else
            tileOffset = 0x28;
    }
    else
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].data[6]) == B_SIDE_PLAYER)
            tileOffset = 0x29;
        else
            tileOffset = 0x28;
    }

    if (lvl == 100)
    {
        ConvertIntToDecimalStringN(&text[6], lvl, 0, 3);
        numTiles = 3;
    }
    else
    {
        CpuCopy32(GetHealthboxElementGfxPtr(0x2A),
                  OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + tileOffset) * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
        ConvertIntToDecimalStringN(&text[6], lvl, 0, 2);
        if (lvl < 10)
        {
            text[7] = CHAR_SPACE;
            text[8] = EOS;
        }
        numTiles = 2;
        tileOffset++;
    }

    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);

    for (i = 0; i < numTiles; i++)
        CpuCopy32(&eBattleInterfaceGfxBuffer[i * 64 + 32],
                  OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + tileOffset + i) * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
}

void UpdateHpTextInHealthbox(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent)
{
    u8 text[0x14];
    u8 i;
    u8 tileOffset;
    u8 battler;

    memcpy(text, sEmptyWhiteText_GrayHighlight, sizeof(text));
    battler = gSprites[healthboxSpriteId].data[6];

    if (IsDoubleBattle() == TRUE || GetBattlerSide(battler) == 1)
    {
        UpdateHpTextInHealthboxInDoubles(healthboxSpriteId, value, maxOrCurrent);
        return;
    }

    if (GetBattlerSide(gSprites[healthboxSpriteId].data[6]) == 0)
    {
        if (maxOrCurrent == 0)
            tileOffset = 0x1D;
        else
            tileOffset = 0x59;
    }
    else
    {
        if (maxOrCurrent == 0)
            tileOffset = 0x14;
        else
            tileOffset = 0x30;
    }

    ConvertIntToDecimalStringN(&text[6], value, STR_CONV_MODE_RIGHT_ALIGN, 3);
    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);

    for (i = 0; i < 3; i++)
        CpuCopy32(&eBattleInterfaceGfxBuffer[0x20 + i * 0x40],
                  OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + tileOffset + i) * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
}

static void UpdateHpTextInHealthboxInDoubles(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent)
{
    u8 text[0x14];
    u8 *ptr;
    u8 healthBarSpriteId;
    u8 battlerId;
    u8 tileOffset;
    u8 i;

    memcpy(text, sHealthboxHpText, sizeof(text));

    battlerId = gSprites[healthboxSpriteId].data[6];
    if (gBattleSpriteInfo[battlerId].hpNumbersNoBars == FALSE)
        return;

    if (maxOrCurrent == HP_CURRENT)
        tileOffset = 0;
    else
        tileOffset = 4;

    healthBarSpriteId = gSprites[healthboxSpriteId].data[5];
    ptr = ConvertIntToDecimalStringN(&text[6], value, STR_CONV_MODE_RIGHT_ALIGN, 3);
    if (maxOrCurrent == HP_CURRENT)
        StringCopy(ptr, &sEmptyWhiteText_GrayHighlight[20]);

    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);
    for (i = tileOffset; i < tileOffset + 3; i++)
    {
        if (i < 3)
            CpuCopy32(&eBattleInterfaceGfxBuffer[0x20 + (i - tileOffset) * 0x40],
                      OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 1 + i) * TILE_SIZE_4BPP,
                      TILE_SIZE_4BPP);
        else
            CpuCopy32(&eBattleInterfaceGfxBuffer[0x20 + (i - tileOffset) * 0x40],
                      OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 4 + i - 3) * TILE_SIZE_4BPP,
                      TILE_SIZE_4BPP);
    }

    if (maxOrCurrent == HP_CURRENT)
    {
        CpuCopy32(&eBattleInterfaceGfxBuffer[0x20 + 3 * 0x40],
                  OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 4) * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
        CpuFill32(0, OBJ_VRAM0 + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
    }
    else if (GetBattlerSide(battlerId) == B_SIDE_PLAYER)
    {
        CpuCopy32(GetHealthboxElementGfxPtr(0x74),
                  OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + 0x34) * TILE_SIZE_4BPP,
                  TILE_SIZE_4BPP);
    }
}

void PrintSafariMonInfo(u8 a, struct Pokemon *pkmn)
{
    u8 text[20];
    s32 j;
    u8* spriteTileNum;
    u8 *barFontGfx;
    u8 i, var, nature, healthBarSpriteId;

    // TODO: make this a local variable
    memcpy(text, sEmptyWhiteText_GrayHighlight, sizeof(text));
    barFontGfx = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[a].data[6]) * 0x180];
    var = 5;
    nature = GetNature(pkmn);
    StringCopy(text + 6, gNatureNamePointers[nature]);
    RenderTextHandleBold(barFontGfx, text);

    for (j = 6, i = 0; i < var; i++, j++)
    {
        u8 elementId;

        if ((text[j] >= 55 && text[j] <= 74) || (text[j] >= 135 && text[j] <= 154))
            elementId = 44;
        else if ((text[j] >= 75 && text[j] <= 79) || (text[j] >= 155 && text[j] <= 159))
            elementId = 45;
        else
            elementId = 43;

        CpuCopy32(GetHealthboxElementGfxPtr(elementId), &barFontGfx[i * 64], 0x20);
    }

    for (j = 1; j < var + 1; j++)
    {
        spriteTileNum = (gSprites[a].oam.tileNum + MACRO1(j)) * TILE_SIZE_4BPP + (void *)OBJ_VRAM0;
        CpuCopy32(barFontGfx, spriteTileNum, 32);
        barFontGfx += 32;

        spriteTileNum = (8 + gSprites[a].oam.tileNum + MACRO1(j)) * TILE_SIZE_4BPP + (void *)OBJ_VRAM0;
        CpuCopy32(barFontGfx, spriteTileNum, 32);
        barFontGfx += 32;
    }

    healthBarSpriteId = gSprites[a].data[5];
    ConvertIntToDecimalStringN(text + 6, gBattleStruct->safariCatchFactor, 1, 2);
    ConvertIntToDecimalStringN(text + 9, gBattleStruct->safariFleeRate, 1, 2);
    text[5] = CHAR_SPACE;
    text[8] = CHAR_SLASH;
    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);

    for (j = 0; j < 5; j++)
    {
        if (j < 2)
        {
            CpuCopy32(
                &eBattleInterfaceGfxBuffer[j * 64 + 32],
                 ((gSprites[healthBarSpriteId].oam.tileNum + 2 + j) * TILE_SIZE_4BPP) + (void*)(OBJ_VRAM0),
                32
            );
        }
        else
        {
            CpuCopy32(
                &eBattleInterfaceGfxBuffer[j * 64 + 32],
                (void*)(OBJ_VRAM0) + (gSprites[healthBarSpriteId].oam.tileNum + 8 + j - 2) * TILE_SIZE_4BPP, // Must be written as "8 + j - 2" to match
                32
            );
        }
    }
}

extern u8 gDebugModeEnabled;

void SwapHpBarsWithHpText(void)
{
    s32 i;
    u8 spriteId;

    for (i = 0; i < gBattlersCount; i++)
    {
        if (gSprites[gHealthboxSpriteIds[i]].callback == SpriteCallbackDummy
         && GetBattlerSide(i) != 1
         && (IsDoubleBattle() || GetBattlerSide(i) != 0))
        {
            u8 r6;

            gBattleSpriteInfo[i].hpNumbersNoBars ^= 1;
            r6 = gBattleSpriteInfo[i].hpNumbersNoBars;
            if (GetBattlerSide(i) == 0)
            {

                if (!IsDoubleBattle())
                    continue;
                if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                    continue;

                if (r6 == 1)
                {
                    spriteId = gSprites[gHealthboxSpriteIds[i]].data[5];

                    CpuFill32(0, OBJ_VRAM0 + gSprites[spriteId].oam.tileNum * 32, 0x100);
                    UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gPlayerParty[gBattlerPartyIndexes[i]], MON_DATA_HP), HP_CURRENT);
                    UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gPlayerParty[gBattlerPartyIndexes[i]], MON_DATA_MAX_HP), HP_MAX);
                }
                else
                {
                    draw_status_ailment_maybe(gHealthboxSpriteIds[i]);
                    UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gPlayerParty[gBattlerPartyIndexes[i]], 5);
                    CpuCopy32(GetHealthboxElementGfxPtr(0x75), OBJ_VRAM0 + 0x680 + gSprites[gHealthboxSpriteIds[i]].oam.tileNum * 32, 32);
                }
            }
            else
            {
                if (r6 == 1)
                {
                    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                    {
                        PrintSafariMonInfo(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]]);
                    }
                    else
                    {
                        spriteId = gSprites[gHealthboxSpriteIds[i]].data[5];

                        CpuFill32(0, OBJ_VRAM0 + gSprites[spriteId].oam.tileNum * 32, 0x100);
                        UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gEnemyParty[gBattlerPartyIndexes[i]], MON_DATA_HP), HP_CURRENT);
                        UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gEnemyParty[gBattlerPartyIndexes[i]], MON_DATA_MAX_HP), HP_MAX);
                    }
                }
                else
                {
                    draw_status_ailment_maybe(gHealthboxSpriteIds[i]);
                    UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]], 5);
                    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                        UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]], 4);
                }
            }
            gSprites[gHealthboxSpriteIds[i]].data[7] ^= 1;
        }
    }
}

u8 CreatePartyStatusSummarySprites(u8 a, const struct HpAndStatus *b, u8 c, u8 d)
{
    u8 r7;
    s16 x;
    s16 y;
    s16 r8;
    s16 r5;

    int i, j;
    u8 sp[6];
    s8 sp14;
    u8 sp18;
    u8 taskId;

    if (c == 0 || GetBattlerPosition(a) != 3)
    {
        if (GetBattlerSide(a) == 0)
        {
            r7 = 0;
            x = 136;
            y = 96;
            r8 = 100;
            r5 = -5;
        }
        else
        {
            r7 = 1;
            if (c == 0 || !IsDoubleBattle())
            {
                x = 104;
                y = 40;
            }
            else
            {
                x = 104;
                y = 16;
            }
            r8 = -100;
            r5 = 5;
        }
    }
    else
    {
        r7 = 1;
        x = 104;
        y = 40;
        r8 = -100;
        r5 = 5;
    }
    //_08044884

    for (i = 0, sp14 = 0; i < 6; i++)  //_080448A0
    {
        if (b[i].hp != 0xFFFF)
            sp14++;
    }

    LoadCompressedObjectPic(&gBattleBallStatusBarSpriteSheets[r7]);
    LoadSpriteSheet(&gBattleBallStatusIconSpriteSheets[r7]);
    LoadSpritePalette(&gBattleBallStatusBarWindowSpritePalettes[r7]);
    LoadSpritePalette(&gBattleBallStatusBarHpSpritePalettes[r7]);

    sp18 = CreateSprite(&sBattleInterfaceSpriteTemplate2[r7], x, y, 10);
    SetSubspriteTables(&gSprites[sp18], &sStatusSummaryBar_SubspriteTable_Enter);
    gSprites[sp18].x2 = r8;
    gSprites[sp18].data[0] = r5;
    if (r7 != 0)
    {
        gSprites[sp18].x -= 96;
        gSprites[sp18].oam.matrixNum = 8;
    }
    else
    {
        gSprites[sp18].x += 0x60;
    }
    //_0804495A
    for (i = 0; i < 6; i++)  //_08044970
    {
        sp[i] = CreateSpriteAtEnd(&sBattleInterfaceSpriteTemplate3[r7], x, y - 4, 9);
        if (d == 0)
        {
            gSprites[sp[i]].callback = SpriteCB_StatusSummaryBalls_OnSwitchout;
        }
        //_080449A0
        if (r7 == 0)
        {
            gSprites[sp[i]].x2 = 0;
            gSprites[sp[i]].y2 = 0;
        }
        //_080449BE
        gSprites[sp[i]].data[0] = sp18;
        if (r7 == 0)
        {
            gSprites[sp[i]].x += 10 * i + 24;
            gSprites[sp[i]].data[1] = 7 * i + 10;
            gSprites[sp[i]].x2 = 120;
        }
        //_08044A18
        else
        {
            gSprites[sp[i]].x -= 10 * (5 - i) + 24;
            gSprites[sp[i]].data[1] = 7 * (6 - i) + 10;
            gSprites[sp[i]].x2 = -120;
        }
        //_08044A56
        gSprites[sp[i]].data[2] = r7;
    }
    //_08044A76
    if (GetBattlerSide(a) == 0)
    {
        for (i = 0; i < 6; i++)  //_08044A9A
        {
            if (gBattleTypeFlags & BATTLE_TYPE_MULTI) // && b[i] != 0xFFFF && b[i]
            {
                if (b[i].hp == 0xFFFF)
                {
                    //_08044AE6
                    gSprites[sp[i]].oam.tileNum++;
                    gSprites[sp[i]].data[7] = 1;
                    // to sBattleInterfaceData022
                }
                else if (b[i].hp == 0)
                {
                    gSprites[sp[i]].oam.tileNum += 3;
                    // to sBattleInterfaceData021
                }
                else if (b[i].status != 0)
                {
                    gSprites[sp[i]].oam.tileNum += 2;
                }
            }
            //_08044ADC
            else
            {
                if (i >= sp14)
                {
                    //_08044AE6
                    gSprites[sp[i]].oam.tileNum++;
                    gSprites[sp[i]].data[7] = 1;
                    // to sBattleInterfaceData022
                }
                else if (b[i].hp == 0)
                {
                    //_08044B14
                    gSprites[sp[i]].oam.tileNum += 3;
                    // to sBattleInterfaceData021
                }
                else if (b[i].status != 0)
                {
                    gSprites[sp[i]].oam.tileNum += 2;
                }
            }
        }
    }
    //_08044B5E
    else
    {
        // Mismatch occurrs in this loop initialization
        j = 5;
        for (i = 0; i < 6; i++)
        {
            if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            {
                if (b[i].hp == 0xFFFF)
                {
                    gSprites[sp[j]].oam.tileNum++;
                    gSprites[sp[j]].data[7] = 1;
                }
                else if (b[i].hp == 0)
                {
                    gSprites[sp[j]].oam.tileNum += 3;
                }
                else if (b[i].status != 0)
                {
                    gSprites[sp[j]].oam.tileNum += 2;
                }
                j--;
            }
            else
            {
                if (i >= sp14)
                {
                    gSprites[sp[j]].oam.tileNum++;
                    gSprites[sp[j]].data[7] = 1;
                }
                else if (b[i].hp == 0)
                {
                    gSprites[sp[j]].oam.tileNum += 3;
                }
                else if (b[i].status != 0)
                {
                    gSprites[sp[j]].oam.tileNum += 2;
                }
                j--;
            }
        }
    }
    //_08044C38
    taskId = CreateTask(TaskDummy, 5);
    gTasks[taskId].data[0] = a;
    gTasks[taskId].data[1] = sp18;
    for (i = 0; i < 6; i++)
        gTasks[taskId].data[3 + i] = sp[i];
    gTasks[taskId].data[10] = d;
    PlaySE12WithPanning(SE_BALL_TRAY_ENTER, 0);
    return taskId;
}

void Task_HidePartyStatusSummary(u8 taskId)
{
    u8 sp[6];
    u8 r9;
    u8 r10;
    u8 sp8;
    s32 i;

    r9 = gTasks[taskId].data[10];
    r10 = gTasks[taskId].data[1];
    sp8 = gTasks[taskId].data[0];
    for (i = 0; i < 6; i++)
        sp[i] = gTasks[taskId].data[3 + i];

    REG_BLDCNT = 0x3F40;
    REG_BLDALPHA = 0x10;
    gTasks[taskId].data[15] = 16;
    for (i = 0; i < 6; i++)
        gSprites[sp[i]].oam.objMode = 1;
    gSprites[r10].oam.objMode = 1;
    if (r9 != 0)
    {
        for (i = 0; i < 6; i++)
        {
            if (GetBattlerSide(sp8) != 0)
            {
                gSprites[sp[5 - i]].data[1] = 7 * i;
                gSprites[sp[5 - i]].data[3] = 0;
                gSprites[sp[5 - i]].data[4] = 0;
                gSprites[sp[5 - i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
            else
            {
                gSprites[sp[i]].data[1] = 7 * i;
                gSprites[sp[i]].data[3] = 0;
                gSprites[sp[i]].data[4] = 0;
                gSprites[sp[i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
        }
        gSprites[r10].data[0] /= 2;
        gSprites[r10].data[1] = 0;
        gSprites[r10].callback = SpriteCB_StatusSummaryBar_Exit;
        SetSubspriteTables(&gSprites[r10], &sStatusSummaryBar_SubspriteTable_Exit);
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_1;
    }
    else
    {
        gTasks[taskId].func = Task_HidePartyStatusSummary_DuringBattle;
    }
}

static void Task_HidePartyStatusSummary_BattleStart_1(u8 taskId)
{
    u16 temp = gTasks[taskId].data[11]++;

    if ((temp & 1) == 0)
    {
        gTasks[taskId].data[15]--;
        if (gTasks[taskId].data[15] < 0)
            return;
        REG_BLDALPHA = (gTasks[taskId].data[15]) | ((16 - gTasks[taskId].data[15]) << 8);
    }
    if (gTasks[taskId].data[15] == 0)
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_2;
}

static void Task_HidePartyStatusSummary_BattleStart_2(u8 taskId)
{
    u8 sp[6];
    s32 i;

    gTasks[taskId].data[15]--;
    if (gTasks[taskId].data[15] == -1)
    {
        u8 var = gTasks[taskId].data[1];

        for (i = 0; i < 6; i++)
            sp[i] = gTasks[taskId].data[3 + i];
        DestroySpriteAndFreeResources(&gSprites[var]);
        DestroySpriteAndFreeResources(&gSprites[sp[0]]);
        for (i = 1; i < 6; i++)
            DestroySprite(&gSprites[sp[i]]);
    }
    else if (gTasks[taskId].data[15] == -3)
    {
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        DestroyTask(taskId);
    }
}

static void Task_HidePartyStatusSummary_DuringBattle(u8 taskId)
{
    u8 sp[6];
    s32 i;

    gTasks[taskId].data[15]--;
    // Same as above function except with this check.
    if (gTasks[taskId].data[15] >= 0)
    {
        REG_BLDALPHA = (gTasks[taskId].data[15]) | ((16 - gTasks[taskId].data[15]) << 8);
    }
    else if (gTasks[taskId].data[15] == -1)
    {
        u8 var = gTasks[taskId].data[1];

        for (i = 0; i < 6; i++)
            sp[i] = gTasks[taskId].data[3 + i];
        DestroySpriteAndFreeResources(&gSprites[var]);
        DestroySpriteAndFreeResources(&gSprites[sp[0]]);
        for (i = 1; i < 6; i++)
            DestroySprite(&gSprites[sp[i]]);
    }
    else if (gTasks[taskId].data[15] == -3)
    {
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        DestroyTask(taskId);
    }
}

void SpriteCB_StatusSummaryBar_Enter(struct Sprite *sprite)
{
    if (sprite->x2 != 0)
        sprite->x2 += sprite->data[0];
}

static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *sprite)
{
    sprite->data[1] += 32;
    if (sprite->data[0] > 0)
        sprite->x2 += sprite->data[1] >> 4;
    else
        sprite->x2 -= sprite->data[1] >> 4;
    sprite->data[1] &= 0xF;
}

void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *sprite)
{
    u8 r3;
    u16 r2;
    s8 pan;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }
    r3 = sprite->data[2];
    r2 = sprite->data[3];
    r2 += 56;
    sprite->data[3] = r2 & 0xFFF0;
    if (r3 != 0)
    {
        sprite->x2 += r2 >> 4;
        if (sprite->x2 > 0)
            sprite->x2 = 0;
    }
    else
    {
        sprite->x2 -= r2 >> 4;
        if (sprite->x2 < 0)
            sprite->x2 = 0;
    }
    if (sprite->x2 == 0)
    {
        pan = 63;
        if (r3 != 0)
            pan = -64;
        if (sprite->data[7] != 0)
            PlaySE2WithPanning(SE_BALL_TRAY_EXIT, pan);
        else
            PlaySE1WithPanning(SE_BALL_TRAY_BALL, pan);
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *sprite)
{
    u8 r0;
    u16 r2;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }
    r0 = sprite->data[2];
    r2 = sprite->data[3];
    r2 += 56;
    sprite->data[3] = r2 & 0xFFF0;
    if (r0 != 0)
        sprite->x2 += r2 >> 4;
    else
        sprite->x2 -= r2 >> 4;
    if (sprite->x2 + sprite->x > 248
     || sprite->x2 + sprite->x < -8)
    {
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *sprite)
{
    u8 spriteId = sprite->data[0];

    sprite->x2 = gSprites[spriteId].x2;
    sprite->y2 = gSprites[spriteId].y2;
}

/*static*/ void UpdateNickInHealthbox(u8 healthboxSpriteId, struct Pokemon *mon)
{
    s32 i;
    u8 tileIdx;
    u16 numTiles;
    u8 *ptr;
    u32 objVram;
    u8 gender;
    u16 species;
    u8 nickname[POKEMON_NAME_LENGTH];
    u8 kanaMarkElementId;
    u8 tileOffset = 0;

    StringCopy(gDisplayedStringBattle, sHealthboxNicknameText);
    GetMonData(mon, MON_DATA_NICKNAME, nickname);
    StringGetEnd10(nickname);
    ptr = StringCopy(gDisplayedStringBattle + 3, nickname);
    *ptr++ = EXT_CTRL_CODE_BEGIN;
    *ptr++ = EXT_CTRL_CODE_COLOR;
    gender = GetMonGender(mon);
    species = GetMonData(mon, MON_DATA_SPECIES);
    if (species == SPECIES_NIDORAN_F || species == SPECIES_NIDORAN_M)
    {
        if (StringCompare(nickname, gSpeciesNames[species]) == 0)
            gender = 100;
    }
    switch (gender)
    {
    default:
        *ptr = 0xB;
        *(ptr + 1) = EOS;
        break;
    case MON_MALE:
        *ptr++ = 0xB;
        *ptr = CHAR_MALE;
        *(ptr + 1) = EOS;
        break;
    case MON_FEMALE:
        *ptr++ = 0xA;
        *ptr = CHAR_FEMALE;
        *(ptr + 1) = EOS;
        break;
    }

    ptr = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[healthboxSpriteId].data[6]) * 0x180];

    numTiles = StringLength(gDisplayedStringBattle);
    i = numTiles - 6;
    tileIdx = 0;
    for (; i < 6; i++, tileIdx++)
    {
        gDisplayedStringBattle[numTiles + tileIdx] = CHAR_SPACE;
        gDisplayedStringBattle[numTiles + tileIdx + 1] = EOS;
    }
    numTiles = StringLength(gDisplayedStringBattle);
    numTiles -= 6;

    RenderTextHandleBold(ptr, gDisplayedStringBattle);
    for (i = 3, tileIdx = 0; tileIdx < numTiles; i++)
    {
        if ((gDisplayedStringBattle[i] >= 0x37 && gDisplayedStringBattle[i] <= 0x4A)
         || (gDisplayedStringBattle[i] >= 0x87 && gDisplayedStringBattle[i] <= 0x9A))
            kanaMarkElementId = 0x2C;
        else if ((gDisplayedStringBattle[i] >= 0x4B && gDisplayedStringBattle[i] <= 0x4F)
              || (gDisplayedStringBattle[i] >= 0x9B && gDisplayedStringBattle[i] <= 0x9F))
            kanaMarkElementId = 0x2D;
        else
            kanaMarkElementId = 0x2B;

        CpuCopy32(GetHealthboxElementGfxPtr(kanaMarkElementId), &ptr[tileIdx * 0x40], 32);
        tileIdx++;
    }

    if (GetBattlerSide(gSprites[healthboxSpriteId].data[6]) == 0 && !IsDoubleBattle())
    {
        for (i = 0; i < numTiles; i++)
        {
            objVram = ((gSprites[healthboxSpriteId].oam.tileNum + 2 + i + tileOffset) << 5) + (u32)OBJ_VRAM0;
            CpuCopy32(ptr, (void *)objVram, 32);
            ptr += 0x20;
            objVram = ((gSprites[healthboxSpriteId].oam.tileNum + 10 + i + tileOffset) << 5) + (u32)OBJ_VRAM0;
            CpuCopy32(ptr, (void *)objVram, 32);
            ptr += 0x20;
        }
    }
    else
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].data[6]) == 0)
            tileOffset = 1;

        for (i = 0; i < numTiles; i++)
        {
            objVram = ((gSprites[healthboxSpriteId].oam.tileNum + 1 + i + tileOffset) << 5) + (u32)OBJ_VRAM0;
            CpuCopy32(ptr, (void *)objVram, 32);
            ptr += 0x20;
            objVram = ((gSprites[healthboxSpriteId].oam.tileNum + 9 + i + tileOffset) << 5) + (u32)OBJ_VRAM0;
            CpuCopy32(ptr, (void *)objVram, 32);
            ptr += 0x20;
        }
    }
}

static void TryAddPokeballIconToHealthbox(u8 a, u8 b)
{
    u8 r4;

    if (gBattleTypeFlags & 0x200)
        return;
    if (gBattleTypeFlags & 8)
        return;

    r4 = gSprites[a].data[6];
    if (GetBattlerSide(r4) != 0)
    {
        u16 species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[r4]], MON_DATA_SPECIES);
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), 1) != 0)
        {
            r4 = gSprites[a].data[5];
            if (b != 0)
                CpuCopy32(GetHealthboxElementGfxPtr(0x46), OBJ_VRAM0 + (gSprites[r4].oam.tileNum + 8) * 32, 32);
            else
                CpuFill32(0, OBJ_VRAM0 + (gSprites[r4].oam.tileNum + 8) * 32, 32);
        }
    }
}

/*static*/ void draw_status_ailment_maybe(u8 a)
{
    s32 r4;
    s32 r4_2;
    u8 r7;
    u8 r10;
    s16 r8;
    const u8 *r6;
    u8 r0;
    s32 i;

    r7 = gSprites[a].data[6];
    r10 = gSprites[a].data[5];
    if (GetBattlerSide(r7) == 0)
    {
        r4 = GetMonData(&gPlayerParty[gBattlerPartyIndexes[r7]], MON_DATA_STATUS);
        if (!IsDoubleBattle())
            r8 = 0x1A;
        else
            r8 = 0x12;
    }
    else
    {
        r4 = GetMonData(&gEnemyParty[gBattlerPartyIndexes[r7]], MON_DATA_STATUS);
        r8 = 0x11;
    }
    if (r4 & 7)
    {
        r6 = GetHealthboxElementGfxPtr(HandleStateTaskIdPrepare(0x1B, r7));
        r0 = 2;
    }
    else if (r4 & 0x88)
    {
        r6 = GetHealthboxElementGfxPtr(HandleStateTaskIdPrepare(0x15, r7));
        r0 = 0;
    }
    else if (r4 & 0x10)
    {
        r6 = GetHealthboxElementGfxPtr(HandleStateTaskIdPrepare(0x21, r7));
        r0 = 4;
    }
    else if (r4 & 0x20)
    {
        r6 = GetHealthboxElementGfxPtr(HandleStateTaskIdPrepare(0x1E, r7));
        r0 = 3;
    }
    else if (r4 & 0x40)
    {
        r6 = GetHealthboxElementGfxPtr(HandleStateTaskIdPrepare(0x18, r7));
        r0 = 1;
    }
    else
    {
        r6 = GetHealthboxElementGfxPtr(0x27);

        for (i = 0; i < 3; i++)
            CpuCopy32(r6, OBJ_VRAM0 + (gSprites[a].oam.tileNum + r8 + i) * 32, 32);

        if (!gBattleSpriteInfo[r7].hpNumbersNoBars)
            CpuCopy32(GetHealthboxElementGfxPtr(1), OBJ_VRAM0 + gSprites[r10].oam.tileNum * 32, 64);

        TryAddPokeballIconToHealthbox(a, 1);
        return;
    }

    r4_2 = gSprites[a].oam.paletteNum * 16;
    r4_2 += r7 + 12;
    FillPalette(gBattleInterfaceStatusIcons_DynPal[r0], r4_2 + 0x100, 2);
    CpuCopy16(gPlttBufferUnfaded + 0x100 + r4_2, (void *)(OBJ_PLTT + r4_2 * 2), 2);
    CpuCopy32(r6, OBJ_VRAM0 + (gSprites[a].oam.tileNum + r8) * 32, 96);
    if (IsDoubleBattle() == TRUE || GetBattlerSide(r7) == TRUE)
    {
        if (!gBattleSpriteInfo[r7].hpNumbersNoBars)
        {
            CpuCopy32(GetHealthboxElementGfxPtr(0), OBJ_VRAM0 + gSprites[r10].oam.tileNum * 32, 32);
            CpuCopy32(GetHealthboxElementGfxPtr(0x41), OBJ_VRAM0 + (gSprites[r10].oam.tileNum + 1) * 32, 32);
        }
    }
    TryAddPokeballIconToHealthbox(a, 0);
}

static u8 HandleStateTaskIdPrepare(u8 a, u8 b)
{
    u8 ret = a;

    switch (a)
    {
    case 21:
        if (b == 0)
            ret = 21;
        else if (b == 1)
            ret = 71;
        else if (b == 2)
            ret = 86;
        else
            ret = 101;
        break;
    case 24:
        if (b == 0)
            ret = 24;
        else if (b == 1)
            ret = 74;
        else if (b == 2)
            ret = 89;
        else
            ret = 104;
        break;
    case 27:
        if (b == 0)
            ret = 27;
        else if (b == 1)
            ret = 77;
        else if (b == 2)
            ret = 92;
        else
            ret = 107;
        break;
    case 30:
        if (b == 0)
            ret = 30;
        else if (b == 1)
            ret = 80;
        else if (b == 2)
            ret = 95;
        else
            ret = 110;
        break;
    case 33:
        if (b == 0)
            ret = 33;
        else if (b == 1)
            ret = 83;
        else if (b == 2)
            ret = 98;
        else
            ret = 113;
        break;
    }
    return ret;
}

/*static*/ void UpdateSafariBallsTextOnHealthbox(u8 healthboxSpriteId)
{
    s32 i;
    u8 tileIdx;
    u16 numTiles;
    u8 *barFontGfx;
    u32 addr;
    u8 kanaMarkElementId;

    barFontGfx = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[healthboxSpriteId].data[6]) * 0x180];
    numTiles = 7;
    RenderTextHandleBold(barFontGfx, gBattleText_SafariBalls);
    for (i = 3, tileIdx = 0; tileIdx < numTiles; i++)
    {
        if ((gBattleText_SafariBalls[i] >= 0x37 && gBattleText_SafariBalls[i] <= 0x4A)
         || (gBattleText_SafariBalls[i] >= 0x87 && gBattleText_SafariBalls[i] <= 0x9A))
            kanaMarkElementId = 0x2C;
        else if ((gBattleText_SafariBalls[i] >= 0x4B && gBattleText_SafariBalls[i] <= 0x4F)
              || (gBattleText_SafariBalls[i] >= 0x9B && gBattleText_SafariBalls[i] <= 0x9F))
            kanaMarkElementId = 0x2D;
        else
            kanaMarkElementId = 0x2B;

        CpuCopy32(GetHealthboxElementGfxPtr(kanaMarkElementId), &barFontGfx[tileIdx * 0x40], 32);
        tileIdx++;
    }

    for (i = 3; i < numTiles + 3; i++)
    {
        addr = ((gSprites[healthboxSpriteId].oam.tileNum + (i % 8) + (0x40 * (i / 8))) << 5) + (u32)OBJ_VRAM0;
        CpuCopy32(barFontGfx, (void *)addr, 32);
        barFontGfx += 0x20;

        addr = ((gSprites[healthboxSpriteId].oam.tileNum + 8 + (i % 8) + (0x40 * (i / 8))) << 5) + (u32)OBJ_VRAM0;
        CpuCopy32(barFontGfx, (void *)addr, 32);
        barFontGfx += 0x20;
    }
}

/*static*/ void UpdateLeftNoOfBallsTextOnHealthbox(u8 a)
{
    u8 *r7;
    u8 status;
    s32 r6;
    s32 i;

    r7 = StringCopy(gDisplayedStringBattle, gBattleText_SafariBallsLeft);
    r7 = ConvertIntToDecimalStringN(r7, gNumSafariBalls, STR_CONV_MODE_RIGHT_ALIGN, 2);
    StringAppend(r7, gBattleText_HighlightRed);
    status = GetBattlerPosition(gSprites[a].data[6]);
    r7 = &eBattleInterfaceGfxBuffer[0x520 + status * 0x180];
    r6 = 7;
    RenderTextHandleBold(r7, gDisplayedStringBattle);
    r7 = &eBattleInterfaceGfxBuffer[0x520 + status * 0x180 + 32];
    for (i = 4; i < r6 + 4; i++)
    {
        CpuCopy32(r7, OBJ_VRAM0 + (gSprites[a].oam.tileNum + 0x18 + MACRO1(i)) * 32, 32);
        r7 += 64;
    }
}

void UpdateHealthboxAttribute(u8 a, struct Pokemon *pkmn, u8 c)
{
    u8 battlerId = gSprites[a].data[6];

    if (c == 0 && !IsDoubleBattle())
        GetBattlerSide(battlerId);

    if (GetBattlerSide(gSprites[a].data[6]) == 0)
    {
        if (c == 3 || c == 0)
            UpdateLvlInHealthbox(a, GetMonData(pkmn, MON_DATA_LEVEL));
        if (c == 1 || c == 0)
            UpdateHpTextInHealthbox(a, GetMonData(pkmn, MON_DATA_HP), 0);
        if (c == 2 || c == 0)
            UpdateHpTextInHealthbox(a, GetMonData(pkmn, MON_DATA_MAX_HP), 1);
        if (c == 5 || c == 0)
        {
            LoadBattleBarGfx(0);
            SetBattleBarStruct(battlerId, a, GetMonData(pkmn, MON_DATA_MAX_HP),
                               GetMonData(pkmn, MON_DATA_HP), 0);
            MoveBattleBar(battlerId, a, 0, 0);
        }
        if (!IsDoubleBattle() && (c == 6 || c == 0))
        {
            u16 species;
            s32 currExpBarValue, maxExpBarValue;
            u8 level;

            LoadBattleBarGfx(3);
            species = GetMonData(pkmn, MON_DATA_SPECIES);
            level = GetMonData(pkmn, MON_DATA_LEVEL);
            currExpBarValue = GetMonData(pkmn, MON_DATA_EXP) - gExperienceTables[gBaseStats[species].growthRate][level];
            maxExpBarValue = gExperienceTables[gBaseStats[species].growthRate][level + 1]
                    - gExperienceTables[gBaseStats[species].growthRate][level];
            SetBattleBarStruct(battlerId, a, maxExpBarValue, currExpBarValue, 0);
            MoveBattleBar(battlerId, a, 1, 0);
        }
        if (c == 4 || c == 0)
            UpdateNickInHealthbox(a, pkmn);
        if (c == 9 || c == 0)
            draw_status_ailment_maybe(a);
        if (c == 10)
            UpdateSafariBallsTextOnHealthbox(a);
        if (c == 10 || c == 11)
            UpdateLeftNoOfBallsTextOnHealthbox(a);
    }
    else
    {
        if (c == 3 || c == 0)
            UpdateLvlInHealthbox(a, GetMonData(pkmn, MON_DATA_LEVEL));
        if (c == 5 || c == 0)
        {
            LoadBattleBarGfx(0);
            SetBattleBarStruct(battlerId, a, GetMonData(pkmn, MON_DATA_MAX_HP),
                               GetMonData(pkmn, MON_DATA_HP), 0);
            MoveBattleBar(battlerId, a, 0, 0);
        }
        if (c == 4 || c == 0)
            UpdateNickInHealthbox(a, pkmn);
        if (c == 9 || c == 0)
            draw_status_ailment_maybe(a);
    }
}

s32 MoveBattleBar(u8 battler, u8 unused1, u8 whichBar, u8 unused2)
{
    s32 r6;

    if (whichBar == 0)
    {
        r6 = HandleStateTaskIdCleanup(eBattleBars[battler].maxValue, eBattleBars[battler].oldValue, eBattleBars[battler].receivedValue, &eBattleBars[battler].currValue, 6, 1);
    }
    else
    {
        u16 expFraction;
        s32 r8;

        expFraction = GetScaledExpFraction(eBattleBars[battler].oldValue, eBattleBars[battler].receivedValue, eBattleBars[battler].maxValue, 8);
        if (expFraction == 0)
            expFraction = 1;
        r8 = eBattleBars[battler].receivedValue;
        expFraction = ABS(r8 / expFraction);
        r6 = HandleStateTaskIdCleanup(eBattleBars[battler].maxValue, eBattleBars[battler].oldValue, r8, &eBattleBars[battler].currValue, 8, expFraction);
    }
    if (whichBar == 1 || (whichBar == 0 && (!gBattleSpriteInfo[battler].hpNumbersNoBars)))
        MoveBattleBarGraphically(battler, whichBar);
    if (r6 == -1)
        eBattleBars[battler].currValue = 0;
    return r6;
}

static void MoveBattleBarGraphically(u8 a, u8 b)
{
    u8 sp8[8];
    u8 r0;
    u8 r8;
    u8 i;

    switch (b)
    {
    case 0:
        r0 = CalcBarFilledPixels(eBattleBars[a].maxValue,
            eBattleBars[a].oldValue,
            eBattleBars[a].receivedValue,
            &eBattleBars[a].currValue,
            sp8,
            6);
        r8 = 3;
        if (r0 <= 0x18)
        {
            r8 = 0x38;
            if (r0 > 9)
                r8 = 0x2F;
        }
        for (i = 0; i < 6; i++)
        {
            u8 r4 = gSprites[eBattleBars[a].healthboxSpriteId].data[5];
            if (i < 2)
                CpuCopy32(GetHealthboxElementGfxPtr(r8) + sp8[i] * 32, OBJ_VRAM0 + (gSprites[r4].oam.tileNum + 2 + i) * 32, 32);
            else
                CpuCopy32(GetHealthboxElementGfxPtr(r8) + sp8[i] * 32, OBJ_VRAM0 + 64 + (i + gSprites[r4].oam.tileNum) * 32, 32);
        }
        break;
    case 1:
        CalcBarFilledPixels(eBattleBars[a].maxValue,
            eBattleBars[a].oldValue,
            eBattleBars[a].receivedValue,
            &eBattleBars[a].currValue,
            sp8,
            8);
        r0 = GetMonData(&gPlayerParty[gBattlerPartyIndexes[a]], MON_DATA_LEVEL);
        if (r0 == 100)
        {
            for (i = 0; i < 8; i++)
                sp8[i] = 0;
        }
        for (i = 0; i < 8; i++)
        {
            if (i < 4)
                CpuCopy32(GetHealthboxElementGfxPtr(0xC) + sp8[i] * 32, OBJ_VRAM0 + (gSprites[eBattleBars[a].healthboxSpriteId].oam.tileNum + 0x24 + i) * 32, 32);
            else
                CpuCopy32(GetHealthboxElementGfxPtr(0xC) + sp8[i] * 32, OBJ_VRAM0 + 0xB80 + (i + gSprites[eBattleBars[a].healthboxSpriteId].oam.tileNum) * 32, 32);
        }
        break;
    }
}

static int HandleStateTaskIdCleanup(s32 a, s32 b, int c, int *d, u8 e, u16 f)
{
    u8 r2 = e << 3;
    int r6;
    int ret;

    if (*d == -32768)
    {
        if (a < r2)
            *d = b << 8;
        else
            *d = b;
    }
    //_08045F8A
    b -= c;
    if (b < 0)
        b = 0;
    else if (b > a)
        b = a;
    if (a < r2)
    {
        int var = *d >> 8;

        r6 = *d;
        if (b == var && (r6 & 0xFF) == 0)
            return -1;
    }
    else
    {
        r6 = *d;
        if (b == r6)
            return -1;
    }
    //_08045FC4
    if (a < r2)
    {
        int r0 = (a << 8) / r2;

        if (c < 0)
        {
            *d = r6 + r0;
            ret = *d >> 8;
            if (ret >= b)
            {
                *d = b << 8;
                ret = b;
            }
        }
        //_08045FE2
        else
        {
            *d = r6 - r0;
            ret = *d >> 8;
            if ((*d & 0xFF) > 0)
                ret++;
            if (ret <= b)
            {
                *d = b << 8;
                ret = b;
            }
        }
    }
    else
    {
        //_08045FFE
        if (c < 0)
        {
            *d += f;
            if (*d > b)
                *d = b;
            ret = *d;
        }
        //_08046010
        else
        {
            *d -= f;
            if (*d < b)
                *d = b;
            ret = *d;
        }
    }
    return ret;
}

static u8 CalcBarFilledPixels(int a, int b, int c, int *d, u8 *e, u8 f)
{
    s32 r5 = b - c;
    u8 r3;
    u8 i;
    u8 r2;

    if (r5 < 0)
        r5 = 0;
    else if (r5 > a)
        r5 = a;
    r3 = f << 3;
    for (i = 0; i < f; i++)
        e[i] = 0;
    if (a < r3)
        r2 = *d * r3 / a >> 8;
    else
        r2 = *d * r3 / a;
    r3 = r2;
    if (r3 == 0 && r5 > 0)
    {
        e[0] = 1;
        r3 = 1;
    }
    else
    {
        for (i = 0; i < f; i++)
        {
            if (r2 >= 8)
            {
                e[i] = 8;
            }
            else
            {
                e[i] = r2;
                break;
            }
            r2 -= 8;
        }
    }
    return r3;
}

// These two functions seem as if they were made for testing the health bar.
s16 HandleDoNothing(struct BattleInterfaceStruct1 *a, int *b, u16 *c, int d)
{
    u16 r7;
    s16 r1;

    r7 = HandleStateTaskIdCleanup(a->unk0, a->unk4, a->unk8, b, 6, 1);
    Debug_TestHealthBar_Helper(a, b, c);
    if (a->unk0 < 0x30)
        r1 = *b >> 8;
    else
        r1 = *b;
    do_nothing(a->unk0, r1, d);
    return r7;
}

static void Debug_TestHealthBar_Helper(struct BattleInterfaceStruct1 *a, int *b, u16 *c)
{
    u8 sp8[6];
    u16 sp10[6];
    u8 i;

    CalcBarFilledPixels(a->unk0, a->unk4, a->unk8, b, (u8 *)sp8, 6);
    for (i = 0; i < 6; i++)
        sp10[i] = (a->unkC_0 << 12) | (a->unk10 + sp8[i]);
    CpuCopy16(sp10, c, sizeof(sp10));
}

static u8 GetScaledExpFraction(int a, int b, int c, u8 d)
{
    u8 r7 = d * 8;
    int r5 = a - b;
    s8 r4;
    s8 r0;
    s32 result;

    if (r5 < 0)
        r5 = 0;
    else if (r5 > c)
        r5 = c;

    r4 = a * r7 / c;
    r0 = r5 * r7 / c;
    result = r4 - r0;
    return ABS(result);
}

u8 GetScaledHPFraction(s16 hp, s16 maxhp, u8 scale)
{
    u8 result = hp * scale / maxhp;

    if (result == 0 && hp > 0)
        return 1;
    return result;
}

u8 GetHPBarLevel(s16 hp, s16 maxhp)
{
    int result;

    if (hp == maxhp)
        result = 4;
    else
    {
        u8 fraction = GetScaledHPFraction(hp, maxhp, 48);
        if (fraction >= 25)
            result = 3;
        else if (fraction >= 10)
            result = 2;
        else if (fraction > 0)
            result = 1;
        else
            result = 0;
    }
    return result;
}

#include "graphics.h"
enum
{
    TAG_HEALTHBOX_PLAYER1_TILE = 55039,
    TAG_HEALTHBOX_PLAYER2_TILE,
    TAG_HEALTHBOX_OPPONENT1_TILE,
    TAG_HEALTHBOX_OPPONENT2_TILE,
    TAG_HEALTHBOX_ELEMENT1 = 55044,
    TAG_HEALTHBOX_ELEMENT2,
    TAG_HEALTHBOX_ELEMENT3,
    TAG_HEALTHBOX_ELEMENT4,
    TAG_HEALTHBOX_SAFARI_TILE = 55051,
    TAG_BALL_STATUS_BAR1,
    TAG_BALL_STATUS_BAR2,
    TAG_HEALTHBOX_PALETTE = 55039,
    TAG_BALL_STATUS_BAR_PALETTE1 = 55056,
    TAG_BALL_STATUS_BAR_PALETTE2,
    TAG_BALL_STATUS_BALLET_PALETTE1 = 55058,
    TAG_BALL_STATUS_BALLET_PALETTE2,
    TAG_BALL_STATUS_ICON1 = 55060,
    TAG_BALL_STATUS_ICON2,
};

enum
{
    TAG_BATTLE_WINDOW_LARGE = 55052,
    TAG_BATTLE_WINDOW_SMALL = 55039,
    TAG_BATTLE_WINDOW_SMALL2 = 55040,
    TAG_BATTLE_WINDOW_SMALL3 = 55041,
    TAG_BATTLE_WINDOW_LARGE2 = 55051,
    TAG_BATTLE_WINDOW_BLANK1 = 55044,
    TAG_BATTLE_WINDOW_BLANK2 = 55045,
    TAG_BATTLE_WINDOW_BLANK3 = 55046,
    TAG_BATTLE_WINDOW_BLANK4 = 55047,
    TAG_BATTLE_WINDOW_HP_PALETTE = 55044,
    TAG_BALL_STATUS_BAR_WINDOW_PALETTE1 = 55056,
    TAG_BALL_STATUS_BAR_WINDOW_PALETTE2,
    TAG_BALL_STATUS_BAR_HP_PALETTE1,
    TAG_BALL_STATUS_BAR_HP_PALETTE2,
    TAG_BALL_STATUS_BAR_ICON1,
    TAG_BALL_STATUS_BAR_ICON2,
};

const struct CompressedSpriteSheet gBattleWindowLargeSpriteSheetLocalized =
{
    .data = gBattleWindowLargeGfx,
    .size = 4096,
    .tag = TAG_BATTLE_WINDOW_SMALL,
};

const struct CompressedSpriteSheet gBattleWindowSmallSpriteSheetLocalized =
{
    .data = gBattleWindowSmallGfx,
    .size = 4096,
    .tag = TAG_BATTLE_WINDOW_SMALL3,
};

const struct CompressedSpriteSheet gBattleWindowSmall2SpriteSheetsLocalized[2] =
{
    {gBattleWindowSmall2Gfx, 2048, TAG_BATTLE_WINDOW_SMALL},
    {gBattleWindowSmall2Gfx, 2048, TAG_BATTLE_WINDOW_SMALL2},
};

const struct CompressedSpriteSheet gBattleWindowSmall3SpriteSheetsLocalized[2] =
{
    {gBattleWindowSmall3Gfx, 2048, TAG_BATTLE_WINDOW_SMALL3},
    {gBattleWindowSmall3Gfx, 2048, TAG_HEALTHBOX_OPPONENT2_TILE},
};

const struct CompressedSpriteSheet gBattleWindowLarge2SpriteSheetLocalized =
{
    .data = gBattleWindowLarge2Gfx,
    .size = 4096,
    .tag = TAG_BATTLE_WINDOW_LARGE2,
};

const struct CompressedSpriteSheet gBattleWindowBlankSpriteSheetsLocalized[4] =
{
    {gBlankGfxCompressed, 256, TAG_BATTLE_WINDOW_BLANK1},
    {gBlankGfxCompressed, 288, TAG_BATTLE_WINDOW_BLANK2},
    {gBlankGfxCompressed, 256, TAG_BATTLE_WINDOW_BLANK3},
    {gBlankGfxCompressed, 288, TAG_BATTLE_WINDOW_BLANK4},
};

const struct SpritePalette gBattleInterfaceWindowSpritePalettes[2] =
{
    {gBattleInterfaceWindowPalette, TAG_BATTLE_WINDOW_SMALL},
    {gBattleInterfaceHpBarPalette, TAG_BATTLE_WINDOW_HP_PALETTE},
};

static const struct OamData sHealthboxOamData64x32 =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 1,
};

const struct SpriteTemplate sHealthboxPlayerSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_PLAYER1_TILE,
        .paletteTag = TAG_HEALTHBOX_PALETTE,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_HEALTHBOX_PLAYER2_TILE,
        .paletteTag = TAG_HEALTHBOX_PALETTE,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    },
};

const struct SpriteTemplate sHealthboxOpponentSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT1_TILE,
        .paletteTag = TAG_HEALTHBOX_PALETTE,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT2_TILE,
        .paletteTag = TAG_HEALTHBOX_PALETTE,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    },
};

const struct SpriteTemplate sBattleInterfaceSpriteTemplate1 =
{
    .tileTag = TAG_HEALTHBOX_SAFARI_TILE,
    .paletteTag = TAG_HEALTHBOX_PALETTE,
    .oam = &sHealthboxOamData64x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sHealthbarOamData =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 1,
    .priority = 1,
};

const struct SpriteTemplate sHealthbarSpriteTemplates[4] =
{
    {
        .tileTag = TAG_HEALTHBOX_ELEMENT1,
        .paletteTag = TAG_HEALTHBOX_ELEMENT1,
        .oam = &sHealthbarOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar,
    },
    {
        .tileTag = TAG_HEALTHBOX_ELEMENT2,
        .paletteTag = TAG_HEALTHBOX_ELEMENT1,
        .oam = &sHealthbarOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar,
    },
    {
        .tileTag = TAG_HEALTHBOX_ELEMENT3,
        .paletteTag = TAG_HEALTHBOX_ELEMENT1,
        .oam = &sHealthbarOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar,
    },
    {
        .tileTag = TAG_HEALTHBOX_ELEMENT4,
        .paletteTag = TAG_HEALTHBOX_ELEMENT1,
        .oam = &sHealthbarOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar,
    },
};

static const struct Subsprite sHealthboxSubspritesPlayer[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 3, .tileOffset = 0, .priority = 1},
    {.x = 48, .y = 0, .shape = ST_OAM_SQUARE, .size = 2, .tileOffset = 32, .priority = 1},
    {.x = -16, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 48, .priority = 1},
    {.x = 16, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 52, .priority = 1},
    {.x = 48, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 56, .priority = 1},
};

static const struct Subsprite sHealthboxSubspritesOpponent[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 3, .tileOffset = 64, .priority = 1},
    {.x = 48, .y = 0, .shape = ST_OAM_SQUARE, .size = 2, .tileOffset = 96, .priority = 1},
    {.x = -16, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 112, .priority = 1},
    {.x = 16, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 116, .priority = 1},
    {.x = 48, .y = 32, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 120, .priority = 1},
};

static const struct Subsprite sHealthboxSubspritesSafe[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 3, .tileOffset = 0, .priority = 1},
    {.x = 48, .y = 0, .shape = ST_OAM_SQUARE, .size = 2, .tileOffset = 32, .priority = 1},
};

static const struct Subsprite sHealthboxSubspritesSafari[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 3, .tileOffset = 0, .priority = 1},
    {.x = 48, .y = 0, .shape = ST_OAM_SQUARE, .size = 2, .tileOffset = 32, .priority = 1},
};

static const struct Subsprite sHealthbarSubspritesPlayer[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 0, .priority = 1},
    {.x = 16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 4, .priority = 1},
};

static const struct Subsprite sHealthbarSubspritesOpponent[] =
{
    {.x = -16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 0, .priority = 1},
    {.x = 16, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 4, .priority = 1},
    {.x = -32, .y = 0, .shape = ST_OAM_SQUARE, .size = 0, .tileOffset = 8, .priority = 1},
};

static const struct SubspriteTable sHealthboxSubspriteTables[4] =
{
    {ARRAY_COUNT(sHealthboxSubspritesPlayer), sHealthboxSubspritesPlayer},
    {ARRAY_COUNT(sHealthboxSubspritesSafe), sHealthboxSubspritesSafe},
    {ARRAY_COUNT(sHealthboxSubspritesOpponent), sHealthboxSubspritesOpponent},
    {ARRAY_COUNT(sHealthboxSubspritesSafari), sHealthboxSubspritesSafari},
};

const struct SubspriteTable sHealthBar_SubspriteTables[2] =
{
    {ARRAY_COUNT(sHealthbarSubspritesPlayer), sHealthbarSubspritesPlayer},
    {ARRAY_COUNT(sHealthbarSubspritesOpponent), sHealthbarSubspritesOpponent},
};

static const struct Subsprite sStatusSummaryBarSubspritesEnter[] =
{
    {.x = -96, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 0, .priority = 1},
    {.x = -64, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 4, .priority = 1},
    {.x = -32, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 8, .priority = 1},
    {.x = 0, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 12, .priority = 1},
};

static const struct Subsprite sStatusSummaryBarSubspritesExit[] =
{
    {.x = -96, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 0, .priority = 1},
    {.x = -64, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 4, .priority = 1},
    {.x = -32, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 8, .priority = 1},
    {.x = 0, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 8, .priority = 1},
    {.x = 32, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 8, .priority = 1},
    {.x = 64, .y = 0, .shape = ST_OAM_H_RECTANGLE, .size = 1, .tileOffset = 12, .priority = 1},
};

const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Enter =
{
    ARRAY_COUNT(sStatusSummaryBarSubspritesEnter),
    sStatusSummaryBarSubspritesEnter,
};

const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Exit =
{
    ARRAY_COUNT(sStatusSummaryBarSubspritesExit),
    sStatusSummaryBarSubspritesExit,
};

const u8 gUnusedDakuten[] =
    INCBIN_U8("graphics/unused/dakuten.4bpp");

const struct CompressedSpriteSheet gBattleBallStatusBarSpriteSheets[2] =
{
    {gBattleGfx_BallStatusBar, 512, TAG_BALL_STATUS_BAR1},
    {gBattleGfx_BallStatusBar, 512, TAG_BALL_STATUS_BAR2},
};

const struct SpritePalette gBattleBallStatusBarWindowSpritePalettes[2] =
{
    {gBattleInterfaceWindowPalette, TAG_BALL_STATUS_BAR_WINDOW_PALETTE1},
    {gBattleInterfaceWindowPalette, TAG_BALL_STATUS_BAR_WINDOW_PALETTE2},
};

const struct SpritePalette gBattleBallStatusBarHpSpritePalettes[2] =
{
    {gBattleInterfaceHpBarPalette, TAG_BALL_STATUS_BAR_HP_PALETTE1},
    {gBattleInterfaceHpBarPalette, TAG_BALL_STATUS_BAR_HP_PALETTE2},
};

const struct SpriteSheet gBattleBallStatusIconSpriteSheets[2] =
{
    {Tiles_D129AC, 128, TAG_BALL_STATUS_BAR_ICON1},
    {Tiles_D129AC, 128, TAG_BALL_STATUS_BAR_ICON2},
};

static const struct OamData sUnusedStatusSummaryBarOamData =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 1,
};

static const struct OamData sBattleBallStatusIconOamData =
{
    .shape = ST_OAM_SQUARE,
    .size = 0,
    .priority = 1,
};

const struct SpriteTemplate sBattleInterfaceSpriteTemplate2[2] =
{
    {
        .tileTag = TAG_BATTLE_WINDOW_LARGE,
        .paletteTag = TAG_BALL_STATUS_BAR_WINDOW_PALETTE1,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBar_Enter,
    },
    {
        .tileTag = TAG_BALL_STATUS_BAR2,
        .paletteTag = TAG_BALL_STATUS_BAR_WINDOW_PALETTE2,
        .oam = &sHealthboxOamData64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBar_Enter,
    },
};

const struct SpriteTemplate sBattleInterfaceSpriteTemplate3[2] =
{
    {
        .tileTag = TAG_BALL_STATUS_BAR_ICON1,
        .paletteTag = TAG_BALL_STATUS_BAR_HP_PALETTE1,
        .oam = &sBattleBallStatusIconOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBalls_Enter,
    },
    {
        .tileTag = TAG_BALL_STATUS_BAR_ICON2,
        .paletteTag = TAG_BALL_STATUS_BAR_HP_PALETTE2,
        .oam = &sBattleBallStatusIconOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBalls_Enter,
    },
};

const u8 sHealthboxLevelText[] =
    __("{COLOR DARK_GREY}{HIGHLIGHT RED}                        ");

const u8 sEmptyWhiteText_GrayHighlight[] =
    _("{COLOR DARK_GREY}{HIGHLIGHT RED}              ／");

const u8 sHealthboxHpText[] =
    __("{COLOR DARK_GREY}{HIGHLIGHT TRANSPARENT}              ");

const u8 sHealthboxNicknameText[] =
    _("{HIGHLIGHT RED}");

const u16 gBattleInterfaceStatusIcons_DynPal[] =
    INCBIN_U16("graphics/battle_interface/status_icons_dynamic.gbapal");
