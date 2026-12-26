
// Includes
#include "global.h"
#include "constants/species.h"
#include "sprite.h"
#include "trig.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"

extern const union AffineAnimCmd gPokemonStorageSystem3SpriteAffineAnim002[];

// Static type declarations

// Static RAM declarations

// Static ROM declarations

static void SetSpriteCallbackDummyHISTORY(struct Sprite *sprite);
static void SetSpriteCallbackPokemonStorage(struct Sprite *sprite, u16 a1);
static void SetSpriteCallbackDummyState(struct Sprite *sprite);
static void SetPokemonStorageSystemPtrSetBattle(struct Sprite *sprite);
static struct Sprite *PSS_SpawnMonIconSprite(u16 species, u32 personality, s16 x, s16 y, u8 priority, u8 subpriority);
static void PSS_DestroyMonIconSprite(struct Sprite *sprite);

// .rodata

extern const struct OamData gOamData_AffineOff_ObjNormal_32x32;
extern const struct SpriteTemplate sPokemonStorageSpriteTemplate1;
extern const union AffineAnimCmd gPokemonStorageSystem3SpriteAffineAnim001[];
extern const union AffineAnimCmd *const gPokemonStorageSystem3SpriteAffineAnimTable001[];

// .text

u8 get_preferred_box(void)
{
    return gPokemonStorage.currentBox;
}

void ResetPSSMonIconSprites(void)
{
    u16 i;

    LoadMonIconPalettes();
    for (i = 0; i < 40; i++)
        gPokemonStorageSystemPtr->unk_10d0[i] = 0;
    for (i = 0; i < 40; i++)
        gPokemonStorageSystemPtr->unk_1120[i] = 0;
    for (i = 0; i < 6; i++)
        gPokemonStorageSystemPtr->unk_1038[i] = NULL;
    for (i = 0; i < 30; i++)
        gPokemonStorageSystemPtr->unk_1050[i] = NULL;
    gPokemonStorageSystemPtr->unk_1034 = NULL;
    gPokemonStorageSystemPtr->unk_0d5c = 0;
}

void HandleSpawnMonIconSpriteFinish(void)
{
    u32 personality = GetMonData(&gPokemonStorageSystemPtr->unk_25b4, MON_DATA_PERSONALITY);
    gPokemonStorageSystemPtr->unk_1034 = PSS_SpawnMonIconSprite(GetMonData(&gPokemonStorageSystemPtr->unk_25b4, MON_DATA_SPECIES2), personality, 0, 0, 1, 7);
    gPokemonStorageSystemPtr->unk_1034->callback = SetPokemonStorageSystemPtrSetBattle;
}

void SpawnBoxIconSprites(u8 boxId)
{
    struct BoxPokemon *box = gPokemonStorage.boxes[boxId];
    u16 i;
    u16 k = 0;
    for (i = 0; i < 5; i++)
    {
        u16 j;
        for (j = 0; j < 6; j++)
        {
            u16 species = GetBoxMonData(box, MON_DATA_SPECIES2);
            if (species != SPECIES_NONE)
                gPokemonStorageSystemPtr->unk_1050[k] = PSS_SpawnMonIconSprite(species, GetBoxMonData(box, MON_DATA_PERSONALITY), 24 * j + 0x64, 24 * i + 0x2c, 2, 18 - j);
            else
                gPokemonStorageSystemPtr->unk_1050[k] = NULL;
            box++;
            k++;
        }
    }
}

void HandleSpawnMonIconSpriteInitialize(u8 monId)
{
    struct BoxPokemon *mon = gPokemonStorage.boxes[get_preferred_box()] + monId;
    u16 species = GetBoxMonData(mon, MON_DATA_SPECIES2);
    if (species != SPECIES_NONE)
    {
        s16 x = 24 * (monId % 6) + 0x64;
        s16 y = 24 * (monId / 6) + 0x2c;
        gPokemonStorageSystemPtr->unk_1050[monId] = PSS_SpawnMonIconSprite(species, GetBoxMonData(mon, MON_DATA_PERSONALITY), x, y, 2, 18 - (monId % 6));
    }
}

static void SetPokemonStorageSystemPtrInitLink(s16 a0)
{
    u16 monId;
    for (monId = 0; monId < 30; monId++)
    {
        if (gPokemonStorageSystemPtr->unk_1050[monId])
        {
            gPokemonStorageSystemPtr->unk_1050[monId]->data[2] = a0;
            gPokemonStorageSystemPtr->unk_1050[monId]->data[4] = 1;
            gPokemonStorageSystemPtr->unk_1050[monId]->callback = SetSpriteCallbackDummyHISTORY;
        }
    }
}

static void SetSpriteCallbackDummyInput(struct Sprite *sprite)
{
    if (sprite->data[1] != 0)
    {
        sprite->data[1]--;
        sprite->x += sprite->data[2];
    }
    else
    {
        gPokemonStorageSystemPtr->unk_1178--;
        sprite->x = sprite->data[3];
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SetSpriteCallbackDummyHISTORY(struct Sprite *sprite)
{
    if (sprite->data[4] != 0)
    {
        sprite->data[4]--;
    }
    else
    {
        sprite->x += sprite->data[2];
        sprite->data[5] = sprite->x + sprite->x2;
        if (sprite->data[5] < 0x45 || sprite->data[5] > 0xfb)
            sprite->callback = SpriteCallbackDummy;
    }
}

static void DestroyMonIconSpriteFinish(u8 col)
{
    u16 i;

    for (i = 0; i < 5; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1050[col])
        {
            PSS_DestroyMonIconSprite(gPokemonStorageSystemPtr->unk_1050[col]);
            gPokemonStorageSystemPtr->unk_1050[col] = NULL;
        }
        col += 6;
    }
}

static u8 HandleSpawnMonIconSpriteUpdate(u8 col, u16 a1, s16 a2)
{
    u16 i;
    u16 x;
    u16 y;
    u8 count;
    u8 x1;
    u16 curX;

    y = 0x2c;
    x = 24 * col + 0x64;
    curX = x - (a1 + 1) * a2;
    x1 = 18 - col;
    count = 0;

    for (i = 0; i < 5; i++)
    {
        u16 species = GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->unk_117d] + col, MON_DATA_SPECIES2);
        if (species != SPECIES_NONE)
        {
            gPokemonStorageSystemPtr->unk_1050[col] = PSS_SpawnMonIconSprite(species, GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->unk_117d] + col, MON_DATA_PERSONALITY), curX, y, 2, x1);
            if (gPokemonStorageSystemPtr->unk_1050[col])
            {
                gPokemonStorageSystemPtr->unk_1050[col]->data[1] = a1;
                gPokemonStorageSystemPtr->unk_1050[col]->data[2] = a2;
                gPokemonStorageSystemPtr->unk_1050[col]->data[3] = x;
                gPokemonStorageSystemPtr->unk_1050[col]->callback = SetSpriteCallbackDummyInput;
                count++;
            }
        }
        col += 6;
        y += 24;
    }
    return count;
}

void SetPokemonStorageSystemPtrCallback(u8 a0, s8 a1)
{
    gPokemonStorageSystemPtr->unk_117c = 0;
    gPokemonStorageSystemPtr->unk_117d = a0;
    gPokemonStorageSystemPtr->unk_117b = a1;
    gPokemonStorageSystemPtr->unk_1172 = 32;
    gPokemonStorageSystemPtr->unk_1176 = -6 * a1;
    gPokemonStorageSystemPtr->unk_1178 = 0;
    if (a1 > 0)
        gPokemonStorageSystemPtr->unk_117a = 0;
    else
        gPokemonStorageSystemPtr->unk_117a = 5;
    gPokemonStorageSystemPtr->unk_1174 = 24 * gPokemonStorageSystemPtr->unk_117a + 0x64;
    SetPokemonStorageSystemPtrInitLink(gPokemonStorageSystemPtr->unk_1176);
}

bool8 IsPokemonStorageSystemPtrFinish(void)
{
    if (gPokemonStorageSystemPtr->unk_1172)
        gPokemonStorageSystemPtr->unk_1172--;
    switch (gPokemonStorageSystemPtr->unk_117c)
    {
        case 0:
            gPokemonStorageSystemPtr->unk_1174 += gPokemonStorageSystemPtr->unk_1176;
            if (gPokemonStorageSystemPtr->unk_1174 < 0x41 || gPokemonStorageSystemPtr->unk_1174 > 0xfb)
            {
                DestroyMonIconSpriteFinish(gPokemonStorageSystemPtr->unk_117a);
                gPokemonStorageSystemPtr->unk_1174 += 24 * gPokemonStorageSystemPtr->unk_117b;
                gPokemonStorageSystemPtr->unk_117c++;
            }
            break;
        case 1:
            gPokemonStorageSystemPtr->unk_1174 += gPokemonStorageSystemPtr->unk_1176;
            gPokemonStorageSystemPtr->unk_1178 += HandleSpawnMonIconSpriteUpdate(gPokemonStorageSystemPtr->unk_117a, gPokemonStorageSystemPtr->unk_1172, gPokemonStorageSystemPtr->unk_1176);
            if ((gPokemonStorageSystemPtr->unk_117b > 0 && gPokemonStorageSystemPtr->unk_117a == 5) || (gPokemonStorageSystemPtr->unk_117b < 0 && gPokemonStorageSystemPtr->unk_117a == 0))
            {
                gPokemonStorageSystemPtr->unk_117c++;
            }
            else
            {
                gPokemonStorageSystemPtr->unk_117a += gPokemonStorageSystemPtr->unk_117b;
                gPokemonStorageSystemPtr->unk_117c = 0;
            }
            break;
        case 2:
            if (gPokemonStorageSystemPtr->unk_1178 == 0)
            {
                gPokemonStorageSystemPtr->unk_1172++;
                return FALSE;
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void HandleSpawnMonIconSprite(bool8 a0)
{
    u16 count;
    u16 i;
    u16 species = GetMonData(gPlayerParty + 0, MON_DATA_SPECIES2);
    u32 personality = GetMonData(gPlayerParty + 0, MON_DATA_PERSONALITY);
    gPokemonStorageSystemPtr->unk_1038[0] = PSS_SpawnMonIconSprite(species, personality, 0x68, 0x40, 1, 11);
    count = 1;
    for (i = 1; i < PARTY_SIZE; i++)
    {
        species = GetMonData(gPlayerParty + i, MON_DATA_SPECIES2);
        if (species != SPECIES_NONE)
        {
            personality = GetMonData(gPlayerParty + i, MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->unk_1038[i] = PSS_SpawnMonIconSprite(species, personality, 0x98, (i - 1) * 24 + 0x10, 1, 11);
            count++;
        }
        else
        {
            gPokemonStorageSystemPtr->unk_1038[i] = NULL;
        }
    }
    if (!a0)
    {
        for (i = 0; i < count; i++)
        {
            // this routine assumes CompactPartySlots has been called
            gPokemonStorageSystemPtr->unk_1038[i]->y -= 0xa0;
            gPokemonStorageSystemPtr->unk_1038[i]->invisible = TRUE;
        }
    }
}

void SetPokemonStorageSystemPtrInitialize(void)
{
    u16 i;
    u16 count;

    gPokemonStorageSystemPtr->unk_1171 = 0;
    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1038[i])
        {
            if (i != count)
            {
                SetSpriteCallbackPokemonStorage(gPokemonStorageSystemPtr->unk_1038[i], count);
                gPokemonStorageSystemPtr->unk_1038[i] = NULL;
                gPokemonStorageSystemPtr->unk_1171++;
            }
            count++;
        }
    }
}

u8 GetPokemonStorageSystemPtr(void)
{
    return gPokemonStorageSystemPtr->unk_1171;
}

static void SetSpriteCallbackPokemonStorage(struct Sprite *sprite, u16 a1)
{
    s16 r3;
    s16 r4;

    sprite->data[1] = a1;
    if (a1 == 0)
    {
        r3 = 0x68;
        r4 = 0x40;
    }
    else
    {
        r3 = 0x98;
        r4 = 24 * (a1 - 1) + 0x10;
    }
    sprite->data[2] = sprite->x << 3;
    sprite->data[3] = sprite->y << 3;
    sprite->data[4] = (r3 * 8 - sprite->data[2]) / 8;
    sprite->data[5] = (r4 * 8 - sprite->data[3]) / 8;
    sprite->data[6] = 8;
    sprite->callback = SetSpriteCallbackDummyState;
}

static void SetSpriteCallbackDummyState(struct Sprite *sprite)
{
    if (sprite->data[6])
    {
        sprite->data[2] += sprite->data[4];
        sprite->data[3] += sprite->data[5];
        sprite->x = sprite->data[2] >> 3;
        sprite->y = sprite->data[3] >> 3;
        sprite->data[6]--;
    }
    else
    {
        if (sprite->data[1] == 0)
        {
            sprite->x = 0x68;
            sprite->y = 0x40;
        }
        else
        {
            sprite->x = 0x98;
            sprite->y = (sprite->data[1] - 1) * 24 + 0x10;
        }
        sprite->callback = SpriteCallbackDummy;
        gPokemonStorageSystemPtr->unk_1038[sprite->data[1]] = sprite;
        gPokemonStorageSystemPtr->unk_1171--;
    }
}

void DestroyMonIconSpriteInitialize(void)
{
    if (gPokemonStorageSystemPtr->unk_1034)
    {
        PSS_DestroyMonIconSprite(gPokemonStorageSystemPtr->unk_1034);
        gPokemonStorageSystemPtr->unk_1034 = NULL;
    }
}

void SetPokemonStorageSystemPtrUpdate(s16 y)
{
    u16 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1038[i])
        {
            s16 yy;
            gPokemonStorageSystemPtr->unk_1038[i]->y += y;
            yy = gPokemonStorageSystemPtr->unk_1038[i]->y + gPokemonStorageSystemPtr->unk_1038[i]->y2 + gPokemonStorageSystemPtr->unk_1038[i]->centerToCornerVecY;
            if (yy < -0x10 || yy > 0xb0)
                gPokemonStorageSystemPtr->unk_1038[i]->invisible = TRUE;
            else
                gPokemonStorageSystemPtr->unk_1038[i]->invisible = FALSE;
        }
    }
}

void DestroyMonIconSpriteUpdate(u8 a0)
{
    if (gPokemonStorageSystemPtr->unk_1038[a0])
    {
        PSS_DestroyMonIconSprite(gPokemonStorageSystemPtr->unk_1038[a0]);
        gPokemonStorageSystemPtr->unk_1038[a0] = NULL;
    }
}

void DestroyMonIconSprite(void)
{
    u16 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1038[i])
        {
            PSS_DestroyMonIconSprite(gPokemonStorageSystemPtr->unk_1038[i]);
            gPokemonStorageSystemPtr->unk_1038[i] = NULL;
        }
    }
}

void SetPokemonStorageSystemPtrInput(u8 a0, u8 a1)
{
    if (a0 == 0)
    {
        gPokemonStorageSystemPtr->unk_1034 = gPokemonStorageSystemPtr->unk_1038[a1];
        gPokemonStorageSystemPtr->unk_1038[a1] = NULL;
    }
    else if (a0 == 1)
    {
        gPokemonStorageSystemPtr->unk_1034 = gPokemonStorageSystemPtr->unk_1050[a1];
        gPokemonStorageSystemPtr->unk_1050[a1] = NULL;
    }
    else
    {
        return;
    }
    gPokemonStorageSystemPtr->unk_1034->callback = SetPokemonStorageSystemPtrSetBattle;
    gPokemonStorageSystemPtr->unk_1034->oam.priority = 1;
    gPokemonStorageSystemPtr->unk_1034->subpriority = 7;
}

void SetPokemonStorageSystemPtrState(u8 a0, u8 a1)
{
    if (a0 == 14)
    {
        gPokemonStorageSystemPtr->unk_1038[a1] = gPokemonStorageSystemPtr->unk_1034;
        gPokemonStorageSystemPtr->unk_1038[a1]->oam.priority = 1;
        gPokemonStorageSystemPtr->unk_1038[a1]->subpriority = 11;
    }
    else
    {
        gPokemonStorageSystemPtr->unk_1050[a1] = gPokemonStorageSystemPtr->unk_1034;
        gPokemonStorageSystemPtr->unk_1050[a1]->oam.priority = 2;
        gPokemonStorageSystemPtr->unk_1050[a1]->subpriority = 18 - (a1 % 6);
    }
    gPokemonStorageSystemPtr->unk_1034->callback = SpriteCallbackDummy;
    gPokemonStorageSystemPtr->unk_1034 = NULL;
}

void SetPokemonStorageSystemPtrLastMoves(u8 a0, u8 a1)
{
    if (a0 == 14)
        gPokemonStorageSystemPtr->unk_10c8 = gPokemonStorageSystemPtr->unk_1038 + a1;
    else
        gPokemonStorageSystemPtr->unk_10c8 = gPokemonStorageSystemPtr->unk_1050 + a1;
    gPokemonStorageSystemPtr->unk_1034->callback = SpriteCallbackDummy;
    gPokemonStorageSystemPtr->unk_1170 = 0;
}

bool8 IsSineTable(void)
{
    if (gPokemonStorageSystemPtr->unk_1170 == 16)
        return FALSE;
    gPokemonStorageSystemPtr->unk_1170++;
    if (gPokemonStorageSystemPtr->unk_1170 & 1)
    {
        (*gPokemonStorageSystemPtr->unk_10c8)->y--;
        gPokemonStorageSystemPtr->unk_1034->y++;
    }
    (*gPokemonStorageSystemPtr->unk_10c8)->x2 = gSineTable[gPokemonStorageSystemPtr->unk_1170 * 8] / 16;
    gPokemonStorageSystemPtr->unk_1034->x2 = -(gSineTable[gPokemonStorageSystemPtr->unk_1170 * 8] / 16);
    if (gPokemonStorageSystemPtr->unk_1170 == 8)
    {
        gPokemonStorageSystemPtr->unk_1034->oam.priority = (*gPokemonStorageSystemPtr->unk_10c8)->oam.priority;
        gPokemonStorageSystemPtr->unk_1034->subpriority = (*gPokemonStorageSystemPtr->unk_10c8)->subpriority;
        (*gPokemonStorageSystemPtr->unk_10c8)->oam.priority = 1;
        (*gPokemonStorageSystemPtr->unk_10c8)->subpriority = 7;
    }
    if (gPokemonStorageSystemPtr->unk_1170 == 16)
    {
        struct Sprite *sprite = gPokemonStorageSystemPtr->unk_1034;
        gPokemonStorageSystemPtr->unk_1034 = *(gPokemonStorageSystemPtr->unk_10c8);
        (*gPokemonStorageSystemPtr->unk_10c8) = sprite;
        gPokemonStorageSystemPtr->unk_1034->callback = SetPokemonStorageSystemPtrSetBattle;
        (*gPokemonStorageSystemPtr->unk_10c8)->callback = SpriteCallbackDummy;
    }
    return TRUE;
}

void InitSpriteAffineAnimInitialize(u8 mode, u8 idx)
{
    switch (mode)
    {
        case 0:
            gPokemonStorageSystemPtr->unk_10cc = gPokemonStorageSystemPtr->unk_1038 + idx;
            break;
        case 1:
            gPokemonStorageSystemPtr->unk_10cc = gPokemonStorageSystemPtr->unk_1050 + idx;
            break;
        case 2:
            gPokemonStorageSystemPtr->unk_10cc = &gPokemonStorageSystemPtr->unk_1034;
            break;
        default:
            return;
    }
    if (*gPokemonStorageSystemPtr->unk_10cc)
    {
        InitSpriteAffineAnim(*gPokemonStorageSystemPtr->unk_10cc);
        (*gPokemonStorageSystemPtr->unk_10cc)->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        (*gPokemonStorageSystemPtr->unk_10cc)->affineAnims = gPokemonStorageSystem3SpriteAffineAnimTable001;
        StartSpriteAffineAnim(*gPokemonStorageSystemPtr->unk_10cc, 0);
    }
}

bool8 IsPokemonStorageSystemPtrCleanup(void)
{
    if (*gPokemonStorageSystemPtr->unk_10cc == NULL || (*gPokemonStorageSystemPtr->unk_10cc)->invisible)
        return FALSE;
    if ((*gPokemonStorageSystemPtr->unk_10cc)->affineAnimEnded)
    {
        (*gPokemonStorageSystemPtr->unk_10cc)->invisible = TRUE;
    }
    return TRUE;
}

void DestroyReleaseMonIcon(void)
{
    if (*gPokemonStorageSystemPtr->unk_10cc)
    {
        FreeOamMatrix((*gPokemonStorageSystemPtr->unk_10cc)->oam.matrixNum);
        PSS_DestroyMonIconSprite(*gPokemonStorageSystemPtr->unk_10cc);
        *gPokemonStorageSystemPtr->unk_10cc = NULL;
    }
}

void StartSpriteAffineAnimInitialize(void)
{
    if (*gPokemonStorageSystemPtr->unk_10cc)
    {
        (*gPokemonStorageSystemPtr->unk_10cc)->invisible = FALSE;
        StartSpriteAffineAnim(*gPokemonStorageSystemPtr->unk_10cc, 1);
    }
}

bool8 IsPokemonStorageSystemPtrInput(void)
{
    if (gPokemonStorageSystemPtr->unk_10cc == NULL)
        return FALSE;
    if ((*gPokemonStorageSystemPtr->unk_10cc)->affineAnimEnded)
        gPokemonStorageSystemPtr->unk_10cc = NULL;
    return TRUE;
}

static void SetPokemonStorageSystemPtrSetBattle(struct Sprite *sprite)
{
    sprite->x = gPokemonStorageSystemPtr->unk_11c0->x;
    sprite->y = gPokemonStorageSystemPtr->unk_11c0->y + gPokemonStorageSystemPtr->unk_11c0->y2 + 4;
}

static u16 PSS_LoadSpeciesIconGfx(u16 a0)
{
    u16 i;
    u16 retval;

    for (i = 0; i < 40; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1120[i] == a0)
            break;
    }
    if (i == 40)
    {
        for (i = 0; i < 40; i++)
        {
            if (gPokemonStorageSystemPtr->unk_1120[i] == 0)
                break;
        }
    }
    if (i != 40)
    {
        gPokemonStorageSystemPtr->unk_1120[i] = a0;
        gPokemonStorageSystemPtr->unk_10d0[i]++;
        retval = i * 16;
        CpuCopy32(gMonIconTable[a0], BG_CHAR_ADDR(4) + 32 * retval, 0x200);
        return retval;
    }
    return 0xFFFF;
}

static void PSS_ForgetSpeciesIcon(u16 a0)
{
    u16 i;

    for (i = 0; i < 40; i++)
    {
        if (gPokemonStorageSystemPtr->unk_1120[i] == a0)
        {
            if (--gPokemonStorageSystemPtr->unk_10d0[i] == 0)
                gPokemonStorageSystemPtr->unk_1120[i] = 0;
            break;
        }
    }
}

static struct Sprite *PSS_SpawnMonIconSprite(u16 species, u32 personality, s16 x, s16 y, u8 priority, u8 subpriority)
{
    struct SpriteTemplate template = sPokemonStorageSpriteTemplate1;
    u16 tileNum;
    u8 spriteId;

    species = mon_icon_convert_unown_species_id(species, personality);
    template.paletteTag = 0xdac0 + gMonIconPaletteIndices[species];
    tileNum = PSS_LoadSpeciesIconGfx(species);
    if (tileNum == 0xFFFF)
        return NULL;
    spriteId = CreateSprite(&template, x, y, subpriority);
    if (spriteId == MAX_SPRITES)
    {
        PSS_ForgetSpeciesIcon(species);
        return NULL;
    }
    gSprites[spriteId].oam.tileNum = tileNum;
    gSprites[spriteId].oam.priority = priority;
    gSprites[spriteId].data[0] = species;
    return gSprites + spriteId;
}

static void PSS_DestroyMonIconSprite(struct Sprite *sprite)
{
    PSS_ForgetSpeciesIcon(sprite->data[0]);
    DestroySprite(sprite);
}

// Includes
#include "ewram.h"
#include "data.h"
#include "constants/moves.h"
#include "palette.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "menu.h"
#include "item.h"
#include "pokemon_summary_screen.h"
#include "sound.h"
#include "constants/songs.h"

// Static type declarations

struct WallpaperTable {
    const u8 *tiles;
    u32 size;
    const u8 *tileMap;
    const u16 *palettes;
};

// Static RAM declarations

EWRAM_DATA struct Pokemon sSavedMovingMon = {};
EWRAM_DATA s8 sBoxCursorArea = 0;
EWRAM_DATA s8 sBoxCursorPosition = 0;
EWRAM_DATA bool8 sIsMonBeingMoved = FALSE;
EWRAM_DATA u8 sMovingMonOrigBoxId = 0;
EWRAM_DATA u8 sMovingMonOrigBoxPos = 0;
EWRAM_DATA u8 sHandCursorPaletteIndex = 0;
EWRAM_DATA u8 sPreviousBoxCursorPosition = 0;
EWRAM_DATA struct sPokemonStorageSystem4Data001 *sStorageCopyRequestQueue = NULL;

struct StorageCopyRequest
{
    const u8 *src;
    u8 *dest;
    u16 rowSize;
    u16 srcStride;
    u16 height;
    u16 unused;
    void (*callback)(struct StorageCopyRequest *);
};

struct MonIconSpriteTemplate
{
    const struct OamData *oam;
    const u8 *image;
    const union AnimCmd *const *anims;
    const union AffineAnimCmd *const *affineAnims;
    void (*callback)(struct Sprite *);
    u16 paletteTag;
};

extern const struct OamData sMonIconOamData;
extern const union AnimCmd *const sMonIconAnims[];
extern const union AffineAnimCmd *const sMonIconAffineAnims[];
extern const u8 *const gMonIconTable[];
extern const u8 gMonIconPaletteIndices[];
extern u8 CreateMonIconSprite(struct MonIconSpriteTemplate *, s16, s16, u8);
extern u8 UpdateMonIconFrame(struct Sprite *);

// Static ROM declarations

void SetPokemonStorageSystemPtrCallback(u8 boxId, s8 a1);
s8 HandleGetPreferredBoxWait(u8 boxId);
void LoadRegionMapGfx(u8 boxId, s8 a1);
void CopyWallpaperTilemap(u16 *buffer, const u16 *tilemap, s8 direction, u8 offset);
void ClearLowestWallpaperTiles(u16 *buffer);
void HandleStorageSystemDrawFontInitialize(u8 boxId);
void HandleStorageSystemDrawFont(u8 boxId, s8 a1);
void FreeSpriteTilesByTagWait(void);
void SetSpriteCallbackDummyBattleParty(struct Sprite *sprite);
void DestroySpriteWait(struct Sprite *sprite);
void HandleCpuCopy16(void);
s16 GetPokemonStorageSystemNameX(u16 width);
void StorageSystem_DrawFontCells(const u8 *src, u8 *dest, u8 bgOverride, u8 width, u8 *buffer);
void SpriteCallbackPokemonStorageArrowPalette(void);
void SetPokemonStorageSystemPtrLinkOpponent(s8 a0);
void SetPokemonStorageSystemPtrWait(void);
void StartSpriteAnimInitialize(void);
void TaskPokemonStorageSystemPtr(struct Sprite *sprite);
bool8 IsIsMonBeingMoved(void);
bool8 IsPokemonStorageSystemPtrUpdate(void);
bool8 MonPlaceChange_Shift(void);
bool8 HandleHELD(void);
bool8 HandleREPT(void);
bool8 HandleHELDInitialize(void);
bool8 HandleREPTInitialize(void);
void SetPokemonStorageSystemPtrBattleGfx(struct Sprite *sprite);
bool8 IsPokemonStorageSystemPtrCallback(void);
bool8 IsPokemonStorageSystemPtrMain(void);
void HandleGetPreferredBoxInitialize(void);
void SetPlacedMon(void);
void HandleExpandBoxMonInitialize(u8 a0, u8 a1);
void SetPlacedMonData(u8 a0, u8 a1);
void HandleZeroBoxMon(u8 a0, u8 a1);
void SetShiftedMonData(u8 a0, u8 a1);
bool8 IsBoxCursorAreaInitialize(void);
void SetBoxCursorPosition(void);
void HandleSavedMovingMon(void);
void SetDisplayMonData(void *pokemon, u8 a1);
bool8 IsBoxCursorArea(void);
void LoadSpriteSheetsInitialize(void);
void SetHandCursorPaletteIndex(void);
s8 InitPokemonStorageSystemPtrInitialize(u8 a0);
void HandleStateStorageSystem(void);
void ProcessStorageTileCopyRequest(struct StorageCopyRequest *);
void HandleDmaFillLarge(struct StorageCopyRequest *);

// .rodata

const u16 gWallpaperPalettes_Forest[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Forest_2[] = INCBIN_U16("graphics/pokemon_storage/forest_frame.gbapal");
const u16 gWallpaperPalettes_Forest_2_3[] = INCBIN_U16("graphics/pokemon_storage/forest_bg.gbapal");

const u8 gWallpaperTiles_Forest[] = INCBIN_U8("graphics/pokemon_storage/forest.4bpp.lz");

const u8 gWallpaperTilemap_Forest[] = INCBIN_U8("graphics/pokemon_storage/forest.bin.lz");

const u16 gWallpaperPalettes_City[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_City_2[] = INCBIN_U16("graphics/pokemon_storage/city_frame.gbapal");
const u16 gWallpaperPalettes_City_2_3[] = INCBIN_U16("graphics/pokemon_storage/city_bg.gbapal");

const u8 gWallpaperTiles_City[] = INCBIN_U8("graphics/pokemon_storage/city.4bpp.lz");

const u8 gWallpaperTilemap_City[] = INCBIN_U8("graphics/pokemon_storage/city.bin.lz");

const u16 gWallpaperPalettes_Desert[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Desert_2[] = INCBIN_U16("graphics/pokemon_storage/desert_frame.gbapal");
const u16 gWallpaperPalettes_Desert_2_3[] = INCBIN_U16("graphics/pokemon_storage/desert_bg.gbapal");

const u8 gWallpaperTiles_Desert[] = INCBIN_U8("graphics/pokemon_storage/desert.4bpp.lz");

const u8 gWallpaperTilemap_Desert[] = INCBIN_U8("graphics/pokemon_storage/desert.bin.lz");

const u16 gWallpaperPalettes_Savanna[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Savanna_2[] = INCBIN_U16("graphics/pokemon_storage/savanna_frame.gbapal");
const u16 gWallpaperPalettes_Savanna_2_3[] = INCBIN_U16("graphics/pokemon_storage/savanna_bg.gbapal");

const u8 gWallpaperTiles_Savanna[] = INCBIN_U8("graphics/pokemon_storage/savanna.4bpp.lz");

const u8 gWallpaperTilemap_Savanna[] = INCBIN_U8("graphics/pokemon_storage/savanna.bin.lz");

const u16 gWallpaperPalettes_Crag[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Crag_2[] = INCBIN_U16("graphics/pokemon_storage/crag_frame.gbapal");
const u16 gWallpaperPalettes_Crag_2_3[] = INCBIN_U16("graphics/pokemon_storage/crag_bg.gbapal");

const u8 gWallpaperTiles_Crag[] = INCBIN_U8("graphics/pokemon_storage/crag.4bpp.lz");

const u8 gWallpaperTilemap_Crag[] = INCBIN_U8("graphics/pokemon_storage/crag.bin.lz");

const u16 gWallpaperPalettes_Volcano[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Volcano_2[] = INCBIN_U16("graphics/pokemon_storage/volcano_frame.gbapal");
const u16 gWallpaperPalettes_Volcano_2_3[] = INCBIN_U16("graphics/pokemon_storage/volcano_bg.gbapal");

const u8 gWallpaperTiles_Volcano[] = INCBIN_U8("graphics/pokemon_storage/volcano.4bpp.lz");
const u32 sPokemonStorageAlignmentPadding = 0; // needed to match but otherwise garbage

const u8 gWallpaperTilemap_Volcano[] = INCBIN_U8("graphics/pokemon_storage/volcano.bin.lz");

const u16 gWallpaperPalettes_Snow[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Snow_2[] = INCBIN_U16("graphics/pokemon_storage/snow_frame.gbapal");
const u16 gWallpaperPalettes_Snow_2_3[] = INCBIN_U16("graphics/pokemon_storage/snow_bg.gbapal");

const u8 gWallpaperTiles_Snow[] = INCBIN_U8("graphics/pokemon_storage/snow.4bpp.lz");

const u8 gWallpaperTilemap_Snow[] = INCBIN_U8("graphics/pokemon_storage/snow.bin.lz");

const u16 gWallpaperPalettes_Cave[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Cave_2[] = INCBIN_U16("graphics/pokemon_storage/cave_frame.gbapal");
const u16 gWallpaperPalettes_Cave_2_3[] = INCBIN_U16("graphics/pokemon_storage/cave_bg.gbapal");

const u8 gWallpaperTiles_Cave[] = INCBIN_U8("graphics/pokemon_storage/cave.4bpp.lz");

const u8 gWallpaperTilemap_Cave[] = INCBIN_U8("graphics/pokemon_storage/cave.bin.lz");

const u16 gWallpaperPalettes_Beach[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Beach_2[] = INCBIN_U16("graphics/pokemon_storage/beach_frame.gbapal");
const u16 gWallpaperPalettes_Beach_2_3[] = INCBIN_U16("graphics/pokemon_storage/beach_bg.gbapal");

const u8 gWallpaperTiles_Beach[] = INCBIN_U8("graphics/pokemon_storage/beach.4bpp.lz");

const u8 gWallpaperTilemap_Beach[] = INCBIN_U8("graphics/pokemon_storage/beach.bin.lz");

const u16 gWallpaperPalettes_Seafloor[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Seafloor_2[] = INCBIN_U16("graphics/pokemon_storage/seafloor_frame.gbapal");
const u16 gWallpaperPalettes_Seafloor_2_3[] = INCBIN_U16("graphics/pokemon_storage/seafloor_bg.gbapal");

const u8 gWallpaperTiles_Seafloor[] = INCBIN_U8("graphics/pokemon_storage/seafloor.4bpp.lz");

const u8 gWallpaperTilemap_Seafloor[] = INCBIN_U8("graphics/pokemon_storage/seafloor.bin.lz");

const u16 gWallpaperPalettes_River[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_River_2[] = INCBIN_U16("graphics/pokemon_storage/river_frame.gbapal");
const u16 gWallpaperPalettes_River_2_3[] = INCBIN_U16("graphics/pokemon_storage/river_bg.gbapal");

const u8 gWallpaperTiles_River[] = INCBIN_U8("graphics/pokemon_storage/river.4bpp.lz");

const u8 gWallpaperTilemap_River[] = INCBIN_U8("graphics/pokemon_storage/river.bin.lz");

const u16 gWallpaperPalettes_Sky[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Sky_2[] = INCBIN_U16("graphics/pokemon_storage/sky_frame.gbapal");
const u16 gWallpaperPalettes_Sky_2_3[] = INCBIN_U16("graphics/pokemon_storage/sky_bg.gbapal");

const u8 gWallpaperTiles_Sky[] = INCBIN_U8("graphics/pokemon_storage/sky.4bpp.lz");

const u8 gWallpaperTilemap_Sky[] = INCBIN_U8("graphics/pokemon_storage/sky.bin.lz");

const u16 gWallpaperPalettes_Polkadot[] = INCBIN_U16("graphics/pokemon_storage/box_bg2.gbapal");
const u16 gWallpaperPalettes_Polkadot_2[] = INCBIN_U16("graphics/pokemon_storage/polkadot_frame.gbapal");
const u16 gWallpaperPalettes_Polkadot_2_3[] = INCBIN_U16("graphics/pokemon_storage/polkadot_bg.gbapal");

const u8 gWallpaperTiles_Polkadot[] = INCBIN_U8("graphics/pokemon_storage/polkadot.4bpp.lz");

const u8 gWallpaperTilemap_Polkadot[] = INCBIN_U8("graphics/pokemon_storage/polkadot.bin.lz");

const u16 gWallpaperPalettes_Pokecenter[] = INCBIN_U16("graphics/pokemon_storage/box_bg2.gbapal");
const u16 gWallpaperPalettes_Pokecenter_2[] = INCBIN_U16("graphics/pokemon_storage/pokecenter_frame.gbapal");
const u16 gWallpaperPalettes_Pokecenter_2_3[] = INCBIN_U16("graphics/pokemon_storage/pokecenter_bg.gbapal");

const u8 gWallpaperTiles_Pokecenter[] = INCBIN_U8("graphics/pokemon_storage/pokecenter.4bpp.lz");

const u8 gWallpaperTilemap_Pokecenter[] = INCBIN_U8("graphics/pokemon_storage/pokecenter.bin.lz");

const u16 gWallpaperPalettes_Machine[] = INCBIN_U16("graphics/pokemon_storage/box_bg3.gbapal");
const u16 gWallpaperPalettes_Machine_2[] = INCBIN_U16("graphics/pokemon_storage/machine_frame.gbapal");
const u16 gWallpaperPalettes_Machine_2_3[] = INCBIN_U16("graphics/pokemon_storage/machine_bg.gbapal");

const u8 gWallpaperTiles_Machine[] = INCBIN_U8("graphics/pokemon_storage/machine.4bpp.lz");

const u8 gWallpaperTilemap_Machine[] = INCBIN_U8("graphics/pokemon_storage/machine.bin.lz");

const u16 gWallpaperPalettes_Plain[] = INCBIN_U16("graphics/pokemon_storage/box_bg4.gbapal");
const u16 gWallpaperPalettes_Plain_2[] = INCBIN_U16("graphics/pokemon_storage/plain_frame.gbapal");
const u16 gWallpaperPalettes_Plain_2_3[] = INCBIN_U16("graphics/pokemon_storage/plain_bg.gbapal");

const u8 gWallpaperTiles_Plain[] = INCBIN_U8("graphics/pokemon_storage/plain.4bpp.lz");

const u8 gWallpaperTilemap_Plain[] = INCBIN_U8("graphics/pokemon_storage/plain.bin.lz");

const u16 gPokemonStorageUnusedTilemap[] = INCBIN_U16("graphics/unused/tilemap_3BAEF8.bin");

const u16 gPokemonStorageWallpaperTextPalettes[][2] = {
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF},
    {0x1CE7, 0x7FFF}
};

const struct WallpaperTable gWallpaperTable[] = {
    {gWallpaperTiles_Forest, 0x3D0, gWallpaperTilemap_Forest, gWallpaperPalettes_Forest}, // Forest
    {gWallpaperTiles_City, 0x208, gWallpaperTilemap_City, gWallpaperPalettes_City}, // City
    {gWallpaperTiles_Desert, 0x2EC, gWallpaperTilemap_Desert, gWallpaperPalettes_Desert}, // Desert
    {gWallpaperTiles_Savanna, 0x220, gWallpaperTilemap_Savanna, gWallpaperPalettes_Savanna}, // Savanna
    {gWallpaperTiles_Crag, 0x350, gWallpaperTilemap_Crag, gWallpaperPalettes_Crag}, // Crag
    {gWallpaperTiles_Volcano, 0x334, gWallpaperTilemap_Volcano, gWallpaperPalettes_Volcano}, // Volcano
    {gWallpaperTiles_Snow, 0x2B8, gWallpaperTilemap_Snow, gWallpaperPalettes_Snow}, // Snow
    {gWallpaperTiles_Cave, 0x344, gWallpaperTilemap_Cave, gWallpaperPalettes_Cave}, // Cave
    {gWallpaperTiles_Beach, 0x384, gWallpaperTilemap_Beach, gWallpaperPalettes_Beach}, // Beach
    {gWallpaperTiles_Seafloor, 0x2B4, gWallpaperTilemap_Seafloor, gWallpaperPalettes_Seafloor}, // Seafloor
    {gWallpaperTiles_River, 0x294, gWallpaperTilemap_River, gWallpaperPalettes_River}, // River
    {gWallpaperTiles_Sky, 0x298, gWallpaperTilemap_Sky, gWallpaperPalettes_Sky}, // Sky
    {gWallpaperTiles_Polkadot, 0x1FC, gWallpaperTilemap_Polkadot, gWallpaperPalettes_Polkadot}, // Polkadot
    {gWallpaperTiles_Pokecenter, 0x3A4, gWallpaperTilemap_Pokecenter, gWallpaperPalettes_Pokecenter}, // Pokecenter
    {gWallpaperTiles_Machine, 0x2F0, gWallpaperTilemap_Machine, gWallpaperPalettes_Machine}, // Machine
    {gWallpaperTiles_Plain, 0xFC, gWallpaperTilemap_Plain, gWallpaperPalettes_Plain} // Plain
};

const u16 PCPal_Arrow[] = INCBIN_U16("graphics/pokemon_storage/arrow.gbapal");
const u8 PCGfx_Arrow[] = INCBIN_U8("graphics/pokemon_storage/arrow.4bpp");

const struct SpriteSheet gPokemonStorageArrowSpriteSheet = {PCGfx_Arrow, 0x80, 6};
const struct SpritePalette gPokemonStorageArrowSpritePalette = {PCPal_Arrow, 0xdacf};

const struct OamData gOamData_AffineOff_ObjNormal_32x16_4 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 2,
    .priority = 2
};

const union AnimCmd gPokemonStorageSystem4SpriteAnim001[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd gPokemonStorageSystem4SpriteAnim002[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

const union AnimCmd *const gPokemonStorageSystem4SpriteAnimTable001[] = {
    gPokemonStorageSystem4SpriteAnim001,
    gPokemonStorageSystem4SpriteAnim002
};

const struct SpriteTemplate sPokemonStorageSpriteTemplate2 = {
    3,
    0xdac8,
    &gOamData_AffineOff_ObjNormal_32x16_4,
    gPokemonStorageSystem4SpriteAnimTable001,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

const struct OamData gOamData_AffineOff_ObjNormal_8x16_2 = {
    .shape = ST_OAM_V_RECTANGLE,
    .priority = 2
};

const union AnimCmd gPokemonStorageSystem4SpriteAnim003[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd gPokemonStorageSystem4SpriteAnim004[] = {
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_END
};

const union AnimCmd *const gPokemonStorageSystem4SpriteAnimTable002[] = {
    gPokemonStorageSystem4SpriteAnim003,
    gPokemonStorageSystem4SpriteAnim004
};

const struct SpriteTemplate sPokemonStorageSpriteTemplate3 = {
    6,
    0xdacf,
    &gOamData_AffineOff_ObjNormal_8x16_2,
    gPokemonStorageSystem4SpriteAnimTable002,
    NULL,
    gDummySpriteAffineAnimTable,
    TaskPokemonStorageSystemPtr
};

const u16 HandCursorPalette[] = INCBIN_U16("graphics/pokemon_storage/hand_cursor.gbapal");
const u16 HandCursorAltPalette[] = INCBIN_U16("graphics/pokemon_storage/hand_cursor_alt_fixed2.gbapal");
const u8 HandCursorTiles[] = INCBIN_U8("graphics/pokemon_storage/hand_cursor.4bpp");
const u8 HandCursorShadowTiles[] = INCBIN_U8("graphics/pokemon_storage/hand_cursor_shadow.4bpp");

bool8 (*const sBoxCursorMovementCallbacks[])(void) = {
    IsIsMonBeingMoved,
    IsPokemonStorageSystemPtrUpdate,
    MonPlaceChange_Shift
};

const struct PokemonStorageSystemFunc sBoxCursorAreaHandlers[] = {
    { HandleHELD, 0 },
    { HandleREPT, 1 },
    { HandleHELDInitialize, 2 },
    { HandleREPTInitialize, 3 },
    { NULL, 0 }
};

const struct SpriteSheet gHandCursorSpriteSheets[] = {
    { HandCursorTiles, 0x800, 0 },
    { HandCursorShadowTiles, 0x80, 1 },
    { NULL, 0, 0 }
};

const struct SpritePalette gHandCursorSpritePalettes[] = {
    { HandCursorPalette, 0xDAC6 },
    { HandCursorAltPalette, 0xDAD1 },
    { NULL, 0 }
};

struct CursorOamEncoding
{
    u32 attr01;
    u32 attr2;
};

#define CURSOR_OAM_ATTR01(size) ((u32)(size) << 30)
#define CURSOR_OAM_ATTR2(tileNum) ((u32)(tileNum))

const union
{
    struct OamData oam;
    struct CursorOamEncoding encoded;
} sHandCursorOamData = {
    .encoded = {
        CURSOR_OAM_ATTR01(2),
        CURSOR_OAM_ATTR2(0x400)
    }
};

const union
{
    struct OamData oam;
    struct CursorOamEncoding encoded;
} sHandCursorShadowOamData = {
    .encoded = {
        CURSOR_OAM_ATTR01(1),
        CURSOR_OAM_ATTR2(0x800)
    }
};

const union AnimCmd sHandCursorIdleAnimation[] = {
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sHandCursorPressAnimation[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd sHandCursorGrabAnimation[] = {
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END
};

const union AnimCmd sHandCursorReleaseAnimation[] = {
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END
};

const union AnimCmd *const sHandCursorAnimationTable[] = {
    sHandCursorIdleAnimation,
    sHandCursorPressAnimation,
    sHandCursorGrabAnimation,
    sHandCursorReleaseAnimation
};

const struct SpriteTemplate sHandCursorSpriteTemplate = {
    0,
    0xDAC6,
    &sHandCursorOamData.oam,
    sHandCursorAnimationTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

const struct SpriteTemplate sHandCursorShadowSpriteTemplate = {
    1,
    0xDAC6,
    &sHandCursorShadowOamData.oam,
    gDummySpriteAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SetPokemonStorageSystemPtrBattleGfx
};

const u8 *const sStorageCursorActionTexts[] = {
    PCText_Cancel2,
    PCText_Deposit,
    PCText_Withdraw,
    PCText_Move,
    PCText_Switch,
    PCText_Place,
    PCText_Summary,
    PCText_Release,
    PCText_Mark,
    PCText_Jump,
    PCText_Wallpaper,
    PCText_Name,
    PCText_Scenery1,
    PCText_Scenery2,
    PCText_Scenery3,
    PCText_Etc,
    PCText_Forest,
    PCText_City,
    PCText_Desert,
    PCText_Savanna,
    PCText_Crag,
    PCText_Volcano,
    PCText_Snow,
    PCText_Cave,
    PCText_Beach,
    PCText_Seafloor,
    PCText_River,
    PCText_Sky,
    PCText_Polka,
    PCText_PokeCenter,
    PCText_Machine,
    PCText_Plain,
};

// .text

void HandleSpawnBoxIconSprites(u8 boxId)
{
    gPokemonStorageSystemPtr->unk_08ba = FALSE;
    gPokemonStorageSystemPtr->unk_08b4 = 0;
    DmaFill32(3, 0, BG_SCREEN_ADDR(26), 0x1000);
    LoadRegionMapGfx(boxId, 0);
    HandleStorageSystemDrawFontInitialize(boxId);
    SpriteCallbackPokemonStorageArrowPalette();
    SpawnBoxIconSprites(boxId);
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(26) | BGCNT_TXT512x256;
}

void SetPokemonStorageSystemPtr(u8 whichBox)
{
    s8 r4 = HandleGetPreferredBoxWait(whichBox);
    LoadRegionMapGfx(whichBox, r4);
    gPokemonStorageSystemPtr->unk_08b6 = r4 * 6;
    gPokemonStorageSystemPtr->unk_08b8 = 0x20;
    gPokemonStorageSystemPtr->unk_08bb = whichBox;
    gPokemonStorageSystemPtr->unk_08bc = r4 > 0 ? 0 : 5;
    gPokemonStorageSystemPtr->unk_08be = r4;
    gPokemonStorageSystemPtr->unk_08c0 = r4 > 0 ? 0x108 : 0x38;
    gPokemonStorageSystemPtr->unk_08c2 = r4 > 0 ? 0 : 5;
    gPokemonStorageSystemPtr->unk_08c4 = r4;
    gPokemonStorageSystemPtr->unk_08c6 = 0;
    gPokemonStorageSystemPtr->unk_08c8 = 2;
    SetPokemonStorageSystemPtrCallback(whichBox, r4);
    HandleStorageSystemDrawFont(whichBox, r4);
    SetPokemonStorageSystemPtrLinkOpponent(r4);
}

bool8 IsPokemonStorageSystemPtrWait(void)
{
    bool8 retVal = IsPokemonStorageSystemPtrFinish();
    if (gPokemonStorageSystemPtr->unk_08b8 != 0)
    {
        gPokemonStorageSystemPtr->unk_08b4 += gPokemonStorageSystemPtr->unk_08b6;
        gPokemonStorageSystemPtr->unk_08b4 &= 0x1ff;
        if (--gPokemonStorageSystemPtr->unk_08b8 == 0)
        {
            FreeSpriteTilesByTagWait();
            SetPokemonStorageSystemPtrWait();
        }
        return TRUE;
    }
    return retVal;
}

s8 HandleGetPreferredBoxWait(u8 boxId)
{
    u8 curBox = get_preferred_box();
    u8 i;

    for (i = 0; curBox != boxId; i++)
    {
        if (++curBox >= 14)
            curBox = 0;
    }
    return i <= 6 ? 1 : -1;
}

void HandleGetPreferredBoxFinish(u8 wallpaperId)
{
    u8 curBox = get_preferred_box();
    gPokemonStorage.wallpaper[curBox] = wallpaperId;
    gPokemonStorageSystemPtr->unk_1032 = 0;
}

bool8 IsPokemonStorageSystemPtr(void)
{
    switch (gPokemonStorageSystemPtr->unk_1032)
    {
        case 0:
            BeginNormalPaletteFade(gPokemonStorageSystemPtr->unk_0d08, 1, 0, 16, FADE_COLOR_WHITE);
            gPokemonStorageSystemPtr->unk_1032++;
            break;
        case 1:
            if (!UpdatePaletteFade())
            {
                u8 curBox = get_preferred_box();
                LoadRegionMapGfx(curBox, 0);
                HandleCpuCopy16();
                BeginNormalPaletteFade(gPokemonStorageSystemPtr->unk_0d08, 1, 16, 0, FADE_COLOR_WHITE);
                gPokemonStorageSystemPtr->unk_1032++;
            }
            break;
        case 2:
            if (!UpdatePaletteFade())
                gPokemonStorageSystemPtr->unk_1032++;
            break;
        case 3:
            return FALSE;
    }
    return TRUE;
}

void LoadRegionMapGfx(u8 boxId, s8 a1)
{
    const struct WallpaperTable *wallpaperTable;

    if (a1)
    {
        gPokemonStorageSystemPtr->unk_08ba = gPokemonStorageSystemPtr->unk_08ba ? FALSE : TRUE;
        ClearLowestWallpaperTiles(BG_SCREEN_ADDR(26));
    }
    wallpaperTable = gWallpaperTable +gPokemonStorage.wallpaper[boxId];
    LoadPalette(wallpaperTable->palettes, gPokemonStorageSystemPtr->unk_08ba * 0x30 + 0x40, 0x60);
    LZ77UnCompWram(wallpaperTable->tileMap, gPokemonStorageSystemPtr->unk_0d62);
    CopyWallpaperTilemap(BG_SCREEN_ADDR(26), gPokemonStorageSystemPtr->unk_0d62, a1, gPokemonStorageSystemPtr->unk_08ba);
    LZ77UnCompVram(wallpaperTable->tiles, BG_CHAR_ADDR(2) + (gPokemonStorageSystemPtr->unk_08ba << 13));
}

/*
    Copies the wallpaper rectangle tilemap to a buffer,
    depending on the wallpaper type.

    - buffer    : Where to copy the wallpaper to.
    - tilemap   : The wallpaper tilemap to copy.
    - direction : The direction of the wallpaper.
    - offset    : The offset of the wallpaper tilemap.

    Also depends on stored BG2 X variable in PSS.
*/
void CopyWallpaperTilemap(u16 *buffer, const u16 *tilemap, s8 direction, u8 offset)
{
    u16 *dest; // For either all of the wallpaper tilemap, or the first half of it.
    u16 *dest2; // The second half of wallpaper tilemap; used in case of two halves.
    u16 *fillDest; // For blanking; used when direction is set.

    u16 x, y; // Temps for copying the tilemap.

    // Temps for copying the tile and palette metadata of the wallpaper.
    u16 tileMeta;
    u16 tileOffset = offset * 256;
    u16 paletteMeta;
    u16 paletteOffset = (offset * 3 + 4) << 12;

    s16 rectWidth; // The width of the wallpaper, or it's first half.
    s16 rectWidth2; // Used in case of two halves.
    s16 rectX = ((gPokemonStorageSystemPtr->unk_08b4 / 8 + 10) + (direction * 24)) & 0x3F;

    s16 fillX; // For blanking; used when direction is set.

    /*
        Bull**** agbcc behavior discovered here
        while attempting to match this function:
        x + (y + z) is NOT the same as x + y + z.
        Even though it SHOULDN'T make a difference.

        Rather, it's the same as x + z + y. That's
        old codegen for you.
    */
    if (rectX < 13)
    {
        // Copy the wallpaper in full.
        rectWidth = 20;
        rectWidth2 = 0;
        dest = buffer + (rectX + 64);
        dest2 = NULL;
    }
    else if (rectX < 32)
    {
        // Split copying the wallpaper into two operations.
        rectWidth = 32 - rectX;
        rectWidth2 = 20 - rectWidth;
        dest = buffer + (rectX + 64);
        dest2 = buffer + 0x440;
    }
    else if (rectX < 45)
    {
        // Copy the wallpaper in full.
        rectWidth = 20;
        rectWidth2 = 0;
        dest = buffer + (rectX + 0x420);
        dest2 = NULL;
    }
    else
    {
        // Split copying the wallpaper into two operations.
        rectWidth = 64 - rectX;
        rectWidth2 = 20 - rectWidth;
        dest = buffer + (rectX + 0x420);
        dest2 = buffer + 0x40;
    }

    for (y = 0; y < 18; y++)
    {
        for(x = 0; x < rectWidth; x++)
        {
            // Get the tile and palette metadata for each
            // 2 bytes, and copy over into the buffer.
            tileMeta = (*tilemap & 0xfff) + tileOffset;
            paletteMeta =  (*tilemap & 0xf000) + paletteOffset;
            dest[x] = paletteMeta | tileMeta;
            tilemap++;
        }
        for(x = 0; x < rectWidth2; x++)
        {
            // Repeat the same process again in case we need
            // to copy halves.
            tileMeta = (*tilemap & 0xfff) + tileOffset;
            paletteMeta =  (*tilemap & 0xf000) + paletteOffset;
            dest2[x] = paletteMeta | tileMeta;
            tilemap++;
        }
        dest += 0x20;
        dest2 += 0x20;
    }

    if (direction != 0)
    {
        fillX = (direction > 0 ? rectX + 20 : rectX - 4) & 0x3F;

        if(fillX < 32)
            fillDest = buffer + (fillX + 0x40);
        else
            fillDest = buffer + (fillX + 0x420);

        for(x = 0; x < 4; x++)
        {
            for(y = 0; y < 18; y++)
            {
                *fillDest = 0; // Blank the buffer.
                fillDest += 0x20;
            }
            // Needs to be one statement, or else it won't match.
            // fillX = ++fillX & 0x3F; matches, but to have consistency
            // with ClearLowestWallpaperTiles, which requires var + 1
            // instead for a similar operation, we'll use that.
            fillX = (fillX + 1) & 0x3F;

            if (fillX < 32)
                fillDest = buffer + (fillX + 0x40);
            else
                fillDest = buffer + (fillX + 0x420);
        }
    }
}

/*
    Clears the lowest line of a wallpaper buffer.
    Depends on stored BG2 X variable in PSS.

    - buffer : Wallpaper buffer.
*/
void ClearLowestWallpaperTiles(u16 *buffer)
{
    u16 x;
    s16 rectX = ((gPokemonStorageSystemPtr->unk_08b4 / 8) + 30) & 0x3F;

    if (rectX < 32)
        buffer += rectX + 0x260;
    else
        buffer += rectX + 0x640;

    for (x = 0; x < 44; x++)
    {
        *buffer++ = 0;
        // Needs to be one statement in order to match.
        rectX = (rectX + 1) & 0x3F;
        if (rectX == 0)
            buffer -= 0x420;
        if (rectX == 32)
            buffer += 0x3e0;
    }
}

const struct SpriteTemplate sPokemonStorageSpriteTemplate2;

void HandleStorageSystemDrawFontInitialize(u8 boxId)
{
    u8 *fontDest = gPokemonStorageSystemPtr->unk_08ca;
    struct SpriteSheet spriteSheet = {gPokemonStorageSystemPtr->unk_08ca, 0x200, 3};
    struct SpritePalette palettes[] = {
        {gPokemonStorageSystemPtr->unk_0ccc, 0xdac8},
        {gPokemonStorageSystemPtr->unk_0ccc, 0xdac9},
        {}
    };
    u16 wallpaper;
    u16 tagIndex;
    u16 spriteId;
    u16 i;
    s16 nameX;
    u8 *nameBuffer;

    wallpaper = gPokemonStorage.wallpaper[boxId];
    gPokemonStorageSystemPtr->unk_0ccc[14] = gPokemonStorageWallpaperTextPalettes[wallpaper][0];
    gPokemonStorageSystemPtr->unk_0ccc[15] = gPokemonStorageWallpaperTextPalettes[wallpaper][1];
    LoadSpritePalettes(palettes);
    gPokemonStorageSystemPtr->unk_0d08 = 0x3f0;
    tagIndex = IndexOfSpritePaletteTag(0xdac8);
    gPokemonStorageSystemPtr->unk_0cec = 0x10e + 16 * tagIndex;
    gPokemonStorageSystemPtr->unk_0d08 |= 0x10000 << tagIndex;
    tagIndex = IndexOfSpritePaletteTag(0xdac9);
    gPokemonStorageSystemPtr->unk_0cee = 0x10e + 16 * tagIndex;
    gPokemonStorageSystemPtr->unk_0d08 |= 0x10000 << tagIndex;
    nameBuffer = (u8 *)gPokemonStorageSystemPtr + 0x20c0;
    StringCopyPadded(nameBuffer, gPokemonStorage.boxNames[boxId], 0, 8);
    StorageSystem_DrawFontCells(nameBuffer, fontDest, 0, 0,
                                gPokemonStorageSystemPtr->unk_08ca + 0x200);
    LoadSpriteSheet(&spriteSheet);
    nameX = GetPokemonStorageSystemNameX(StringLength(gPokemonStorage.boxNames[boxId]));
    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(&sPokemonStorageSpriteTemplate2, nameX + i * 32, 0x1c, 23);
        gPokemonStorageSystemPtr->unk_0cf0[i] = gSprites + spriteId;
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_0cf0[i], i);
    }
    gPokemonStorageSystemPtr->unk_0cca = 0;
}

void HandleStorageSystemDrawFont(u8 boxId, s8 a1)
{
    struct SpriteSheet spriteSheet = {gPokemonStorageSystemPtr->unk_08ca, 0x200, 3};
    struct SpriteTemplate template = sPokemonStorageSpriteTemplate2;
    u16 wallpaperId, palOffset, i;
    s16 x, adjustedX;

    gPokemonStorageSystemPtr->unk_0cca = gPokemonStorageSystemPtr->unk_0cca ? FALSE : TRUE;
    if (gPokemonStorageSystemPtr->unk_0cca == 0)
    {
        spriteSheet.tag = 3;
        palOffset = gPokemonStorageSystemPtr->unk_0cec;
    }
    else
    {
        spriteSheet.tag = 4;
        palOffset = gPokemonStorageSystemPtr->unk_0cec;
        template.tileTag = 4;
        template.paletteTag = 0xdac9;
    }
    StringCopyPadded((u8 *)gPokemonStorageSystemPtr + 0x20c0, gPokemonStorage.boxNames[boxId], 0, 8);
    StorageSystem_DrawFontCells((u8 *)gPokemonStorageSystemPtr + 0x20c0, gPokemonStorageSystemPtr->unk_08ca, 0, 0,
                                gPokemonStorageSystemPtr->unk_08ca + 0x200);
    LoadSpriteSheet(&spriteSheet);
    wallpaperId = gPokemonStorage.wallpaper[boxId];
    LoadPalette(gPokemonStorageWallpaperTextPalettes[wallpaperId], palOffset, 0x04);
    x = GetPokemonStorageSystemNameX(StringLength(gPokemonStorage.boxNames[boxId]));
    adjustedX = x + a1 * 192;
    for (i = 0; i < 2; i++)
    {
        u8 spriteId = CreateSprite(&template, i * 32 + adjustedX, 0x1c, 23);
        gPokemonStorageSystemPtr->unk_0cf8[i] = gSprites + spriteId;
        gPokemonStorageSystemPtr->unk_0cf8[i]->data[0] = (-a1) * 6;
        gPokemonStorageSystemPtr->unk_0cf8[i]->data[1] = i * 32 + x;
        gPokemonStorageSystemPtr->unk_0cf8[i]->data[2] = 1;
        gPokemonStorageSystemPtr->unk_0cf8[i]->callback = SetSpriteCallbackDummyBattleParty;
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_0cf8[i], i);
        gPokemonStorageSystemPtr->unk_0cf0[i]->data[0] = (-a1) * 6;
        gPokemonStorageSystemPtr->unk_0cf0[i]->data[1] = 1;
        gPokemonStorageSystemPtr->unk_0cf0[i]->callback = DestroySpriteWait;
    }
}

void FreeSpriteTilesByTagWait(void)
{
    if (gPokemonStorageSystemPtr->unk_0cca == 0)
        FreeSpriteTilesByTag(4);
    else
        FreeSpriteTilesByTag(3);
    gPokemonStorageSystemPtr->unk_0cf0[0] = gPokemonStorageSystemPtr->unk_0cf8[0];
    gPokemonStorageSystemPtr->unk_0cf0[1] = gPokemonStorageSystemPtr->unk_0cf8[1];
}

void SetSpriteCallbackDummyBattleParty(struct Sprite *sprite)
{
    if (sprite->data[2])
        sprite->data[2]--;
    else if ((sprite->x += sprite->data[0]) == sprite->data[1])
        sprite->callback = SpriteCallbackDummy;
}

void DestroySpriteWait(struct Sprite *sprite)
{
    if (sprite->data[1])
        sprite->data[1]--;
    else
    {
        sprite->x += sprite->data[0];
        sprite->data[2] = sprite->x + sprite->x2;
        if (sprite->data[2] < 0x40 || sprite->data[2] > 0x100)
            DestroySprite(sprite);
    }
}

void HandleCpuCopy16(void)
{
    u8 boxId = get_preferred_box();
    u8 wallpaperId = gPokemonStorage.wallpaper[boxId];
    if (gPokemonStorageSystemPtr->unk_0cca == 0)
        CpuCopy16(gPokemonStorageWallpaperTextPalettes[wallpaperId], gPlttBufferUnfaded + gPokemonStorageSystemPtr->unk_0cec, 4);
    else
        CpuCopy16(gPokemonStorageWallpaperTextPalettes[wallpaperId], gPlttBufferUnfaded + gPokemonStorageSystemPtr->unk_0cee, 4);
}

s16 GetPokemonStorageSystemNameX(u16 width)
{
    return 0xb0 - width * 4;
}

void SpriteCallbackPokemonStorageArrowPalette(void)
{
    u16 i;

    LoadSpriteSheet(&gPokemonStorageArrowSpriteSheet);
    LoadSpritePalette(&gPokemonStorageArrowSpritePalette);
    for (i = 0; i < 2; i++)
    {
        u8 spriteId = CreateSprite(&sPokemonStorageSpriteTemplate3, 0x5c + i * 0x88, 0x1c, 21);
        if (spriteId != MAX_SPRITES)
        {
            struct Sprite *sprite = gSprites + spriteId;
            StartSpriteAnim(sprite, i);
            sprite->data[3] = (i == 0) ? -1 : 1;
            gPokemonStorageSystemPtr->unk_0d00[i] = sprite;
        }
    }
    if (IsBoxCursorAreaInitialize())
        InitPokemonStorageSystemPtr(TRUE);
}

void SetPokemonStorageSystemPtrLinkOpponent(s8 a0)
{
    u16 i;

    for (i = 0; i < 2; i++)
    {
        gPokemonStorageSystemPtr->unk_0d00[i]->x2 = 0;
        gPokemonStorageSystemPtr->unk_0d00[i]->data[0] = 2;
    }
    if (a0 < 0)
    {
        gPokemonStorageSystemPtr->unk_0d00[0]->data[1] = 29;
        gPokemonStorageSystemPtr->unk_0d00[1]->data[1] = 5;
        gPokemonStorageSystemPtr->unk_0d00[0]->data[2] = 0x48;
        gPokemonStorageSystemPtr->unk_0d00[1]->data[2] = 0x48;
    }
    else
    {
        gPokemonStorageSystemPtr->unk_0d00[0]->data[1] = 5;
        gPokemonStorageSystemPtr->unk_0d00[1]->data[1] = 29;
        gPokemonStorageSystemPtr->unk_0d00[0]->data[2] = 0xF8;
        gPokemonStorageSystemPtr->unk_0d00[1]->data[2] = 0xF8;
    }
    gPokemonStorageSystemPtr->unk_0d00[0]->data[7] = 0;
    gPokemonStorageSystemPtr->unk_0d00[1]->data[7] = 1;
}

void SetPokemonStorageSystemPtrWait(void)
{
    u16 i;

    for (i = 0; i < 2; i++)
    {
        gPokemonStorageSystemPtr->unk_0d00[i]->x = 0x88 * i + 0x5c;
        gPokemonStorageSystemPtr->unk_0d00[i]->x2 = 0;
        gPokemonStorageSystemPtr->unk_0d00[i]->invisible = FALSE;
    }
    InitPokemonStorageSystemPtr(TRUE);
}

void InitPokemonStorageSystemPtr(bool8 a0)
{
    u16 i;
    if (a0)
    {
        for (i = 0; i < 2; i++)
        {
            gPokemonStorageSystemPtr->unk_0d00[i]->data[0] = 1;
            gPokemonStorageSystemPtr->unk_0d00[i]->data[1] = 0;
            gPokemonStorageSystemPtr->unk_0d00[i]->data[2] = 0;
            gPokemonStorageSystemPtr->unk_0d00[i]->data[4] = 0;
        }
    }
        else
    {
        for (i = 0; i < 2; i++)
        {
            gPokemonStorageSystemPtr->unk_0d00[i]->data[0] = 0;
        }
    }
}

void TaskPokemonStorageSystemPtr(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
        case 0:
            sprite->x2 = 0;
            break;
        case 1:
            if (++sprite->data[1] > 3)
            {
                sprite->data[1] = 0;
                sprite->x2 += sprite->data[3];
                if (++sprite->data[2] > 5)
                {
                    sprite->data[2] = 0;
                    sprite->x2 = 0;
                }
            }
            break;
        case 2:
            sprite->data[0] = 3;
            break;
        case 3:
            sprite->x -= gPokemonStorageSystemPtr->unk_08b6;
            if (sprite->x < 0x49 || sprite->x > 0xf7)
                sprite->invisible = TRUE;
            if (--sprite->data[1] == 0)
            {
                sprite->x = sprite->data[2];
                sprite->invisible = FALSE;
                sprite->data[0] = 4;
            }
            break;
        case 4:
            sprite->x -= gPokemonStorageSystemPtr->unk_08b6;
            break;
    }
}

struct Sprite *StorageSystem_CreateBoxArrowSprite(u16 x, u16 y, u8 animId, u8 priority, u8 subpriority)
{
    u8 spriteId = CreateSprite(&sPokemonStorageSpriteTemplate3, x, y, subpriority);
    if (spriteId == MAX_SPRITES)
        return NULL;
    animId %= 2;
    StartSpriteAnim(gSprites + spriteId, animId);
    gSprites[spriteId].oam.priority = priority;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    return gSprites + spriteId;
}

void InitCursor(void)
{
    if (gPokemonStorageSystemPtr->unk_0005 != 1)
        sBoxCursorArea = 0;
    else
        sBoxCursorArea = 1;
    sBoxCursorPosition = 0;
    sIsMonBeingMoved = FALSE;
    sMovingMonOrigBoxId = 0;
    sMovingMonOrigBoxPos = 0;
    sHandCursorPaletteIndex = 0;
    InitPreviousBoxCursorPositionInitialize();
    LoadSpriteSheetsInitialize();
    gPokemonStorageSystemPtr->unk_11e2 = 1;
    SetBoxCursorPosition();
}

void SetIsMonBeingMoved(void)
{
    LoadSpriteSheetsInitialize();
    HandleSavedMovingMon();
    gPokemonStorageSystemPtr->unk_11e2 = 1;
    if (sIsMonBeingMoved)
        HandleSpawnMonIconSpriteFinish();
}

void InitIsMonBeingMoved(u8 a0, u8 a1, u16 *a2, u16 *a3)
{
    switch (a0)
    {
        case 0:
            *a2 = (a1 % 6) * 24 + 100;
            *a3 = (a1 / 6) * 24 +  32;
            break;
        case 1:
            if (a1 == 0)
            {
                *a2 = 0x68;
                *a3 = 0x34;
            }
            else if (a1 == 6)
            {
                *a2 = 0x98;
                *a3 = 0x84;
            }
            else
            {
                *a2 = 0x98;
                *a3 = (a1 - 1) * 24 + 4;
            }
            break;
        case 2:
            *a2 = 0xa2;
            *a3 = 0x0c;
            break;
        case 3:
            *a3 = sIsMonBeingMoved ? 8 : 14;
            *a2 = a1 * 0x58 + 0x78;
            break;
        case 4:
            *a2 = 0xa0;
            *a3 = 0x60;
            break;
    }
}

u16 GetBoxMon(void)
{
    switch (sBoxCursorArea)
    {
        case 1:
            return GetMonData(gPlayerParty + sBoxCursorPosition, MON_DATA_SPECIES);
        case 0:
            return GetBoxMonData(gPokemonStorage.boxes[get_preferred_box()] + sBoxCursorPosition, MON_DATA_SPECIES);
        default:
            return SPECIES_NONE;
    }
}

bool8 IsPokemonStorageSystemPtrState(void)
{
    s16 tmp;
    if (gPokemonStorageSystemPtr->unk_11dc == 0)
        return FALSE;
    if (--gPokemonStorageSystemPtr->unk_11dc)
    {
        gPokemonStorageSystemPtr->unk_11c8 += gPokemonStorageSystemPtr->unk_11d0;
        gPokemonStorageSystemPtr->unk_11cc += gPokemonStorageSystemPtr->unk_11d4;
        gPokemonStorageSystemPtr->unk_11c0->x = gPokemonStorageSystemPtr->unk_11c8 >> 8;
        gPokemonStorageSystemPtr->unk_11c0->y = gPokemonStorageSystemPtr->unk_11cc >> 8;
        if (gPokemonStorageSystemPtr->unk_11c0->x > 0x100)
        {
            tmp = gPokemonStorageSystemPtr->unk_11c0->x - 0x100;
            gPokemonStorageSystemPtr->unk_11c0->x = tmp + 0x40;
        }
        if (gPokemonStorageSystemPtr->unk_11c0->x < 0x40)
        {
            tmp = 0x40 - gPokemonStorageSystemPtr->unk_11c0->x;
            gPokemonStorageSystemPtr->unk_11c0->x = 0x100 - tmp;
        }
        if (gPokemonStorageSystemPtr->unk_11c0->y > 0xb0)
        {
            tmp = gPokemonStorageSystemPtr->unk_11c0->y - 0xb0;
            gPokemonStorageSystemPtr->unk_11c0->y = tmp - 0x10;
        }
        if (gPokemonStorageSystemPtr->unk_11c0->y < -0x10)
        {
            tmp = -0x10 - gPokemonStorageSystemPtr->unk_11c0->y;
            gPokemonStorageSystemPtr->unk_11c0->y = 0xb0 - tmp;
        }
        if (gPokemonStorageSystemPtr->unk_11e3 && --gPokemonStorageSystemPtr->unk_11e3 == 0)
            gPokemonStorageSystemPtr->unk_11c0->vFlip = gPokemonStorageSystemPtr->unk_11c0->vFlip ? FALSE : TRUE;
    }
    else
    {
        gPokemonStorageSystemPtr->unk_11c0->x = gPokemonStorageSystemPtr->unk_11d8;
        gPokemonStorageSystemPtr->unk_11c0->y = gPokemonStorageSystemPtr->unk_11da;
        StartSpriteAnimInitialize();
    }
    return TRUE;
}

void SetPokemonStorageSystemPtrMain(u8 a0, u8 a1)
{
    u16 x;
    u16 y;

    InitIsMonBeingMoved(a0, a1, &x, &y);
    gPokemonStorageSystemPtr->unk_11e0 = a0;
    gPokemonStorageSystemPtr->unk_11e1 = a1;
    gPokemonStorageSystemPtr->unk_11d8 = x;
    gPokemonStorageSystemPtr->unk_11da = y;
}

void SetPokemonStorageSystemPtrBattleController(void)
{
    int r7;
    int r0;

    if (gPokemonStorageSystemPtr->unk_11de || gPokemonStorageSystemPtr->unk_11df)
        gPokemonStorageSystemPtr->unk_11dc = 12;
    else
        gPokemonStorageSystemPtr->unk_11dc = 6;
    if (gPokemonStorageSystemPtr->unk_11e3)
        gPokemonStorageSystemPtr->unk_11e3 = gPokemonStorageSystemPtr->unk_11dc >> 1;
    switch (gPokemonStorageSystemPtr->unk_11de)
    {
        default:
            r7 = gPokemonStorageSystemPtr->unk_11da - gPokemonStorageSystemPtr->unk_11c0->y;
            break;
        case -1:
            r7 = gPokemonStorageSystemPtr->unk_11da - 0xc0 - gPokemonStorageSystemPtr->unk_11c0->y;
            break;
        case 1:
            r7 = gPokemonStorageSystemPtr->unk_11da + 0xc0 - gPokemonStorageSystemPtr->unk_11c0->y;
            break;
    }
    switch (gPokemonStorageSystemPtr->unk_11df)
    {
        default:
            r0 = gPokemonStorageSystemPtr->unk_11d8 - gPokemonStorageSystemPtr->unk_11c0->x;
            break;
        case -1:
            r0 = gPokemonStorageSystemPtr->unk_11d8 - 0xc0 - gPokemonStorageSystemPtr->unk_11c0->x;
            break;
        case 1:
            r0 = gPokemonStorageSystemPtr->unk_11d8 + 0xc0 - gPokemonStorageSystemPtr->unk_11c0->x;
            break;
    }
    r7 <<= 8;
    r0 <<= 8;
    gPokemonStorageSystemPtr->unk_11d0 = r0 / gPokemonStorageSystemPtr->unk_11dc;
    gPokemonStorageSystemPtr->unk_11d4 = r7 / gPokemonStorageSystemPtr->unk_11dc;
    gPokemonStorageSystemPtr->unk_11c8 = gPokemonStorageSystemPtr->unk_11c0->x << 8;
    gPokemonStorageSystemPtr->unk_11cc = gPokemonStorageSystemPtr->unk_11c0->y << 8;
}

void StartSpriteAnimFinish(u8 a0, u8 a1)
{
    SetPokemonStorageSystemPtrMain(a0, a1);
    SetPokemonStorageSystemPtrBattleController();
    if (!sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 1);
    if (a0 == 1 && sBoxCursorArea != 1)
    {
        gPokemonStorageSystemPtr->unk_11e2 = a0;
        gPokemonStorageSystemPtr->unk_11c4->invisible = TRUE;
    }
    switch (a0)
    {
        case 0:
            break;
        case 1 ... 3:
            gPokemonStorageSystemPtr->unk_11c4->invisible = TRUE;
            gPokemonStorageSystemPtr->unk_11c4->oam.priority = 1;
            break;
    }
}

void StartSpriteAnimInitialize(void)
{
    sBoxCursorArea = gPokemonStorageSystemPtr->unk_11e0;
    sBoxCursorPosition = gPokemonStorageSystemPtr->unk_11e1;
    if (!sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 0);
    SetBoxCursorPosition();
    switch (sBoxCursorArea)
    {
        case 2:
            InitPokemonStorageSystemPtr(TRUE);
            break;
        case 1:
            gPokemonStorageSystemPtr->unk_11c4->subpriority = 12;
            break;
        case 0:
            gPokemonStorageSystemPtr->unk_11c4->oam.priority = 2;
            gPokemonStorageSystemPtr->unk_11c4->subpriority = 20;
            gPokemonStorageSystemPtr->unk_11c4->invisible = FALSE;
            break;
    }
}

void SetCursorInParty(void)
{
    u8 partyCount;
    if (!sIsMonBeingMoved)
        partyCount = 0;
    else
    {
        partyCount = CalculatePlayerPartyCount();
        if (partyCount > PARTY_SIZE - 1)
            partyCount = PARTY_SIZE - 1;
    }
    if (gPokemonStorageSystemPtr->unk_11c0->vFlip)
        gPokemonStorageSystemPtr->unk_11e3 = 1;
    StartSpriteAnimFinish(1, partyCount);
}

void HandleStatePartyCount(u8 a0)
{
    StartSpriteAnimFinish(0, a0);
}

void InitPreviousBoxCursorPositionInitialize(void)
{
    sPreviousBoxCursorPosition = 0;
}

void InitPreviousBoxCursorPosition(void)
{
    sPreviousBoxCursorPosition = sBoxCursorPosition;
}

u8 GetPreviousBoxCursorPosition(void)
{
    return sPreviousBoxCursorPosition;
}

void SetBoxCursorMovementCallbacks(u8 a0)
{
    gPokemonStorageSystemPtr->unk_12a4 = sBoxCursorMovementCallbacks[a0];
    gPokemonStorageSystemPtr->unk_12a8 = 0;
}

bool8 IsPokemonStorageSystemPtrLastMoves(void)
{
    return gPokemonStorageSystemPtr->unk_12a4();
}

bool8 IsIsMonBeingMoved(void)
{
    switch (gPokemonStorageSystemPtr->unk_12a8)
    {
        case 0:
            if (sIsMonBeingMoved)
                return FALSE;
            StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 2);
            gPokemonStorageSystemPtr->unk_12a8++;
            break;
        case 1:
            if (!IsPokemonStorageSystemPtrCallback())
            {
                StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 3);
                HandleGetPreferredBoxInitialize();
                gPokemonStorageSystemPtr->unk_12a8++;
            }
            break;
        case 2:
            if (!IsPokemonStorageSystemPtrMain())
                gPokemonStorageSystemPtr->unk_12a8++;
            break;
        case 3:
            return FALSE;
    }
    return TRUE;
}

bool8 IsPokemonStorageSystemPtrUpdate(void)
{
    switch (gPokemonStorageSystemPtr->unk_12a8)
    {
        case 0:
            if (!IsPokemonStorageSystemPtrCallback())
            {
                StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 2);
                SetPlacedMon();
                gPokemonStorageSystemPtr->unk_12a8++;
            }
            break;
        case 1:
            if (!IsPokemonStorageSystemPtrMain())
            {
                StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 0);
                gPokemonStorageSystemPtr->unk_12a8++;
            }
            break;
        case 2:
            return FALSE;
    }
    return TRUE;
}

bool8 MonPlaceChange_Shift(void)
{
    switch (gPokemonStorageSystemPtr->unk_12a8)
    {
        case 0:
            switch (sBoxCursorArea)
            {
                case 1:
                    gPokemonStorageSystemPtr->unk_12a9 = 14;
                    break;
                case 0:
                    gPokemonStorageSystemPtr->unk_12a9 = get_preferred_box();
                    break;
                default:
                    return FALSE;
            }
            StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 2);
            SetPokemonStorageSystemPtrLastMoves(gPokemonStorageSystemPtr->unk_12a9, sBoxCursorPosition);
            gPokemonStorageSystemPtr->unk_12a8++;
            break;
        case 1:
            if (!IsSineTable())
            {
                StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 3);
                SetShiftedMonData(gPokemonStorageSystemPtr->unk_12a9, sBoxCursorPosition);
                gPokemonStorageSystemPtr->unk_12a8++;
            }
            break;
        case 2:
            return FALSE;
    }
    return TRUE;
}

bool8 IsPokemonStorageSystemPtrCallback(void)
{
    switch (gPokemonStorageSystemPtr->unk_11c0->y2)
    {
        default:
            gPokemonStorageSystemPtr->unk_11c0->y2++;
            break;
        case 0:
            gPokemonStorageSystemPtr->unk_11c0->y2++;
            break;
        case 8:
            return FALSE;
    }
    return TRUE;
}

bool8 IsPokemonStorageSystemPtrMain(void)
{
    switch (gPokemonStorageSystemPtr->unk_11c0->y2)
    {
        case 0:
            return FALSE;
        default:
            gPokemonStorageSystemPtr->unk_11c0->y2--;
            break;
    }
    return TRUE;
}

void HandleGetPreferredBoxInitialize(void)
{
    switch (sBoxCursorArea)
    {
        case 1:
            HandleExpandBoxMonInitialize(14, sBoxCursorPosition);
            SetPokemonStorageSystemPtrInput(0, sBoxCursorPosition);
            break;
        case 0:
            HandleExpandBoxMonInitialize(get_preferred_box(), sBoxCursorPosition);
            SetPokemonStorageSystemPtrInput(1, sBoxCursorPosition);
            break;
        default:
            return;
    }
    sIsMonBeingMoved = TRUE;
}

void SetPlacedMon(void)
{
    u8 boxId;
    switch (sBoxCursorArea)
    {
        case 1:
            SetPlacedMonData(14, sBoxCursorPosition);
            SetPokemonStorageSystemPtrState(14, sBoxCursorPosition);
            break;
        case 0:
            boxId = get_preferred_box();
            SetPlacedMonData(boxId, sBoxCursorPosition);
            SetPokemonStorageSystemPtrState(boxId, sBoxCursorPosition);
            break;
        default:
            return;
    }
    sIsMonBeingMoved = FALSE;
}

void HandleStateIsMonBeing(void)
{
    SetBoxCursorPosition();
}

void HandleExpandBoxMonInitialize(u8 a0, u8 a1)
{
    if (a0 == 14)
        gPokemonStorageSystemPtr->unk_25b4 = gPlayerParty[sBoxCursorPosition];
    else
        ExpandBoxMon(gPokemonStorage.boxes[a0] + a1, &gPokemonStorageSystemPtr->unk_25b4);
    HandleZeroBoxMon(a0, a1);
    sMovingMonOrigBoxId = a0;
    sMovingMonOrigBoxPos = a1;
}

void SetPlacedMonData(u8 boxId, u8 position)
{
    if (boxId == 14)
    {
        gPlayerParty[position] = gPokemonStorageSystemPtr->unk_25b4;
    }
    else
    {
        BoxMonRestorePP(&gPokemonStorageSystemPtr->unk_25b4.box);
        gPokemonStorage.boxes[boxId][position] = gPokemonStorageSystemPtr->unk_25b4.box;
    }
}

void HandleZeroBoxMon(u8 a0, u8 a1)
{
    if (a0 == 14)
        ZeroMonData(gPlayerParty + a1);
    else
        ZeroBoxMonData(gPokemonStorage.boxes[a0] + a1);
}

void SetShiftedMonData(u8 boxId, u8 position)
{
    if (boxId == 14)
        gPokemonStorageSystemPtr->unk_2618 = gPlayerParty[position];
    else
        ExpandBoxMon(gPokemonStorage.boxes[boxId] + position, &gPokemonStorageSystemPtr->unk_2618);
    SetPlacedMonData(boxId, position);
    gPokemonStorageSystemPtr->unk_25b4 = gPokemonStorageSystemPtr->unk_2618;
    SetDisplayMonData(&gPokemonStorageSystemPtr->unk_25b4, 0);
    sMovingMonOrigBoxId = boxId;
    sMovingMonOrigBoxPos = position;
}

bool8 TryStorePartyMonInBox(u8 boxId)
{
    s16 monIdx = GetIndexOfFirstEmptySpaceInBoxN(boxId);
    if (monIdx == -1)
        return FALSE;
    if (sIsMonBeingMoved)
    {
        SetPlacedMonData(boxId, monIdx);
        DestroyMonIconSpriteInitialize();
        sIsMonBeingMoved = FALSE;
    }
    else
    {
        HandleExpandBoxMonInitialize(14, sBoxCursorPosition);
        SetPlacedMonData(boxId, monIdx);
        DestroyMonIconSpriteUpdate(sBoxCursorPosition);
    }
    if (boxId == get_preferred_box())
        HandleSpawnMonIconSpriteInitialize(monIdx);
    StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 1);
    return TRUE;
}

void StartSpriteAnimWait(void)
{
    StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 0);
    SetBoxCursorPosition();
}

void HandleStringCopy(void)
{
    u8 mode;

    if (sIsMonBeingMoved)
        mode = 2;
    else if (sBoxCursorArea == 1)
        mode = 0;
    else
        mode = 1;
    InitSpriteAffineAnimInitialize(mode, sBoxCursorPosition);
    StringCopy(gPokemonStorageSystemPtr->unk_26e4, gPokemonStorageSystemPtr->unk_11fa);
}

bool8 IsPokemonStorageSystemPtrPrepare(void)
{
    if (!IsPokemonStorageSystemPtrCleanup())
    {
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 0);
        return FALSE;
    }
    return TRUE;
}

void HandleGetPreferredBox(void)
{
    DestroyReleaseMonIcon();
    if (sIsMonBeingMoved)
        sIsMonBeingMoved = FALSE;
    else
    {
        u8 boxId;
        if (sBoxCursorArea == 1)
            boxId = 14;
        else
            boxId = get_preferred_box();
        HandleZeroBoxMon(boxId, sBoxCursorPosition);
    }
    SetBoxCursorPosition();
}

void StartSpriteAnimPrepare(void)
{
    if (sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 3);
}

void HandleExpandBoxMon(void)
{
    u16 knownMoves;
    if (sIsMonBeingMoved)
    {
        gPokemonStorageSystemPtr->unk_2618 = gPokemonStorageSystemPtr->unk_25b4;
        gPokemonStorageSystemPtr->unk_2682 = -1;
        gPokemonStorageSystemPtr->unk_2683 = -1;
    }
    else
    {
        if (sBoxCursorArea == 1)
        {
            gPokemonStorageSystemPtr->unk_2618 = gPlayerParty[sBoxCursorPosition];
            gPokemonStorageSystemPtr->unk_2682 = 14;
        }
        else
        {
            ExpandBoxMon(gPokemonStorage.boxes[gPokemonStorage.currentBox] + sBoxCursorPosition, &gPokemonStorageSystemPtr->unk_2618);
            gPokemonStorageSystemPtr->unk_2682 = gPokemonStorage.currentBox;
        }
        gPokemonStorageSystemPtr->unk_2683 = sBoxCursorPosition;
    }
    gPokemonStorageSystemPtr->unk_267e = 0;
    gPokemonStorageSystemPtr->unk_267f = 0;
    gPokemonStorageSystemPtr->unk_2686[0] = MOVE_SURF;
    gPokemonStorageSystemPtr->unk_2686[1] = MOVE_DIVE;
    gPokemonStorageSystemPtr->unk_2686[2] = NUM_MOVES;
    knownMoves = GetMonData(&gPokemonStorageSystemPtr->unk_2618, MON_DATA_KNOWN_MOVES, gPokemonStorageSystemPtr->unk_2686);
    gPokemonStorageSystemPtr->unk_267e = knownMoves & 1;
    gPokemonStorageSystemPtr->unk_267f = (knownMoves >> 1) & 1;
    if (gPokemonStorageSystemPtr->unk_267e || gPokemonStorageSystemPtr->unk_267f)
        gPokemonStorageSystemPtr->unk_267d = 0;
    else
    {
        gPokemonStorageSystemPtr->unk_267d = 1;
        gPokemonStorageSystemPtr->unk_267c = 1;
    }
    gPokemonStorageSystemPtr->unk_2684 = 0;
}

s8 GetBoxMonInitialize(void)
{
    u16 i;
    u16 knownMoves;

    if (gPokemonStorageSystemPtr->unk_267d)
        return gPokemonStorageSystemPtr->unk_267c;
    switch (gPokemonStorageSystemPtr->unk_2684)
    {
        case 0:
            for (i = 0; i < PARTY_SIZE; i++)
            {
                if (gPokemonStorageSystemPtr->unk_2682 != 14 || gPokemonStorageSystemPtr->unk_2683 != i)
                {
                    knownMoves = GetMonData(gPlayerParty + i, MON_DATA_KNOWN_MOVES, gPokemonStorageSystemPtr->unk_2686);
                    if (knownMoves & 1)
                        gPokemonStorageSystemPtr->unk_267e = 0;
                    if (knownMoves & 2)
                        gPokemonStorageSystemPtr->unk_267f = 0;
                }
            }
            if (gPokemonStorageSystemPtr->unk_267e == 0 && gPokemonStorageSystemPtr->unk_267f == 0)
            {
                gPokemonStorageSystemPtr->unk_267d = 1;
                gPokemonStorageSystemPtr->unk_267c = 1;
            }
            else
            {
                gPokemonStorageSystemPtr->unk_2680 = 0;
                gPokemonStorageSystemPtr->unk_2681 = 0;
                gPokemonStorageSystemPtr->unk_2684++;
            }
            break;
        case 1:
            for (i = 0; i < 5; i++)
            {
                knownMoves = GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->unk_2680] + gPokemonStorageSystemPtr->unk_2681, MON_DATA_KNOWN_MOVES, gPokemonStorageSystemPtr->unk_2686);
                if (knownMoves && (gPokemonStorageSystemPtr->unk_2682 != gPokemonStorageSystemPtr->unk_2680 || gPokemonStorageSystemPtr->unk_2683 != gPokemonStorageSystemPtr->unk_2681))
                {
                    if (knownMoves & 1)
                        gPokemonStorageSystemPtr->unk_267e = 0;
                    if (knownMoves & 2)
                        gPokemonStorageSystemPtr->unk_267f = 0;
                }
                if (++gPokemonStorageSystemPtr->unk_2681 >= 30)
                {
                    gPokemonStorageSystemPtr->unk_2681 = 0;
                    if (++gPokemonStorageSystemPtr->unk_2680 >= 14)
                    {
                        gPokemonStorageSystemPtr->unk_267d = 1;
                        gPokemonStorageSystemPtr->unk_267c = 0;
                        break;
                    }
                }
            }
            if (gPokemonStorageSystemPtr->unk_267e == 0 && gPokemonStorageSystemPtr->unk_267f == 0)
            {
                gPokemonStorageSystemPtr->unk_267d = 1;
                gPokemonStorageSystemPtr->unk_267c = 1;
            }
            break;
    }
    return -1;
}

void InitSavedMovingMon(void)
{
    if (sIsMonBeingMoved)
        sSavedMovingMon = gPokemonStorageSystemPtr->unk_25b4;
}

void SetMovingMonOrigBox(void)
{
    if (sIsMonBeingMoved)
    {
        if (sMovingMonOrigBoxId == 14)
            gPokemonStorageSystemPtr->unk_25b4 = sSavedMovingMon;
        else
            gPokemonStorageSystemPtr->unk_25b4.box = sSavedMovingMon.box;
    }
}

void InitSummaryScreenData(void)
{
    if (sIsMonBeingMoved)
    {
        InitSavedMovingMon();
        gPokemonStorageSystemPtr->unk_2690.pokemon = &sSavedMovingMon;
        gPokemonStorageSystemPtr->unk_268d = 0;
        gPokemonStorageSystemPtr->unk_268c = 0;
        gPokemonStorageSystemPtr->unk_268e = 0;
    }
    else if (sBoxCursorArea == 1)
    {
        gPokemonStorageSystemPtr->unk_2690.pokemon = gPlayerParty;
        gPokemonStorageSystemPtr->unk_268d = sBoxCursorPosition;
        gPokemonStorageSystemPtr->unk_268c = StorageSystemGetPartySize() - 1;
        gPokemonStorageSystemPtr->unk_268e = 0;
    }
    else
    {
        gPokemonStorageSystemPtr->unk_2690.box = gPokemonStorage.boxes[gPokemonStorage.currentBox];
        gPokemonStorageSystemPtr->unk_268d = sBoxCursorPosition;
        gPokemonStorageSystemPtr->unk_268c = 30 - 1;
        gPokemonStorageSystemPtr->unk_268e = 5;
    }
}

void InitBoxCursorPosition(void)
{
    if (sIsMonBeingMoved)
        SetMovingMonOrigBox();
    else
        sBoxCursorPosition = pssData.monIndex;
}

s16 CompactPartySlots(void)
{
    s16 retVal = -1;
    u16 i;
    u16 last;

    for (i = 0, last = 0; i < PARTY_SIZE; i++)
    {
        if ((u16)GetMonData(gPlayerParty + i, MON_DATA_SPECIES) != SPECIES_NONE)
        {
            if (i != last)
                gPlayerParty[last] = gPlayerParty[i];
            last++;
        }
        else if (retVal == -1)
            retVal = i;
    }
    for (; last < PARTY_SIZE; last++)
        ZeroMonData(gPlayerParty + last);
    return retVal;
}

void SetBoxMon(u8 markings)
{
    gPokemonStorageSystemPtr->unk_11f7 = markings;
    if (sIsMonBeingMoved)
        SetMonData(&gPokemonStorageSystemPtr->unk_25b4, MON_DATA_MARKINGS, &markings);
    else
    {
        if (sBoxCursorArea == 1)
            SetMonData(gPlayerParty + sBoxCursorPosition, MON_DATA_MARKINGS, &markings);
        if (sBoxCursorArea == 0)
            SetBoxMonData(gPokemonStorage.boxes[get_preferred_box()] + sBoxCursorPosition, MON_DATA_MARKINGS, &markings);
    }
}

bool8 IsBoxCursorPosition(void)
{
    if (sBoxCursorArea == 1 && !sIsMonBeingMoved && CountAlivePartyMonsExceptOne(sBoxCursorPosition) == 0)
        return TRUE;
    return FALSE;
}

bool8 CanShiftMon(void)
{
    if (sIsMonBeingMoved)
    {
        if (sBoxCursorArea == 1 && CountAlivePartyMonsExceptOne(sBoxCursorPosition) == 0)
        {
            if (gPokemonStorageSystemPtr->unk_11f9 || GetMonData(&gPokemonStorageSystemPtr->unk_25b4, MON_DATA_HP) == 0)
                return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

bool8 IsIsMonBeingMovedInitialize(void)
{
    return sIsMonBeingMoved;
}

bool8 IsBoxCursorAreaInitialize(void)
{
    return sBoxCursorArea == 2 ? TRUE : FALSE;
}

bool8 IsBoxCursorPositionInitialize(void)
{
    return (sBoxCursorArea == 3 && sBoxCursorPosition == 1) ? TRUE : FALSE;
}

void SetBoxCursorPosition(void)
{
    gPokemonStorageSystemPtr->unk_11f6 = sIsMonBeingMoved ? 0 : 1;
    if (!sIsMonBeingMoved)
    {
        switch (sBoxCursorArea)
        {
            case 1:
                if (sBoxCursorPosition < PARTY_SIZE)
                {
                    SetDisplayMonData(gPlayerParty + sBoxCursorPosition, 0);
                    break;
                }
                // fallthrough
            case 2:
            case 3:
                SetDisplayMonData(NULL, 2);
                break;
            case 0:
                SetDisplayMonData(gPokemonStorage.boxes[get_preferred_box()] + sBoxCursorPosition, 1);
                break;
        }
    }
}

void HandleSavedMovingMon(void)
{
    if (sIsMonBeingMoved)
        SetDisplayMonData(&sSavedMovingMon.box, 0);
    else
        SetBoxCursorPosition();
}

void SetDisplayMonData(void *pokemon, u8 a1)
{
    u16 gender = MON_MALE;
    gPokemonStorageSystemPtr->unk_11f2 = 0;
    if (a1 == 0)
    {
        struct Pokemon *pkmn = (struct Pokemon *)pokemon;
        gPokemonStorageSystemPtr->unk_11f0 = GetMonData(pokemon, MON_DATA_SPECIES2);
        if (gPokemonStorageSystemPtr->unk_11f0 != SPECIES_NONE)
        {
            gPokemonStorageSystemPtr->unk_11f9 = GetMonData(pkmn, MON_DATA_IS_EGG);
            GetMonData(pkmn, MON_DATA_NICKNAME, gPokemonStorageSystemPtr->unk_11fa);
            StringGetEnd10(gPokemonStorageSystemPtr->unk_11fa);
            gPokemonStorageSystemPtr->unk_11f8 = GetMonData(pkmn, MON_DATA_LEVEL);
            gPokemonStorageSystemPtr->unk_11f7 = GetMonData(pkmn, MON_DATA_MARKINGS);
            gPokemonStorageSystemPtr->unk_11ec = GetMonData(pkmn, MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->unk_11e8 = GetMonSpritePal(pkmn);
            gender = GetMonGender(pkmn);
            gPokemonStorageSystemPtr->unk_11f2 = GetMonData(pkmn, MON_DATA_HELD_ITEM);
        }
    }
    else if (a1 == 1)
    {
        struct BoxPokemon *boxmon = (struct BoxPokemon *)pokemon;
        gPokemonStorageSystemPtr->unk_11f0 = GetBoxMonData(pokemon, MON_DATA_SPECIES2);
        if (gPokemonStorageSystemPtr->unk_11f0 != SPECIES_NONE)
        {
            u32 otId = GetBoxMonData(boxmon, MON_DATA_OT_ID);
            gPokemonStorageSystemPtr->unk_11f9 = GetBoxMonData(boxmon, MON_DATA_IS_EGG);
            GetBoxMonData(boxmon, MON_DATA_NICKNAME, gPokemonStorageSystemPtr->unk_11fa);
            StringGetEnd10(gPokemonStorageSystemPtr->unk_11fa);
            gPokemonStorageSystemPtr->unk_11f8 = GetLevelFromBoxMonExp(boxmon);
            gPokemonStorageSystemPtr->unk_11f7 = GetBoxMonData(boxmon, MON_DATA_MARKINGS);
            gPokemonStorageSystemPtr->unk_11ec = GetBoxMonData(boxmon, MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->unk_11e8 = GetMonSpritePalFromOtIdPersonality(gPokemonStorageSystemPtr->unk_11f0, otId, gPokemonStorageSystemPtr->unk_11ec);
            gender = GetGenderFromSpeciesAndPersonality(gPokemonStorageSystemPtr->unk_11f0, gPokemonStorageSystemPtr->unk_11ec);
            gPokemonStorageSystemPtr->unk_11f2 = GetBoxMonData(boxmon, MON_DATA_HELD_ITEM);
        }
    }
    else
    {
        gPokemonStorageSystemPtr->unk_11f0 = SPECIES_NONE;
    }
    if (gPokemonStorageSystemPtr->unk_11f0 == SPECIES_NONE)
    {
        StringFill(gPokemonStorageSystemPtr->unk_11fa, CHAR_SPACE, POKEMON_NAME_DISP_LENGTH);
        StringFill(gPokemonStorageSystemPtr->unk_120f, CHAR_SPACE, 8);
        StringFill(gPokemonStorageSystemPtr->unk_1234, CHAR_SPACE, 8);
        StringFill(gPokemonStorageSystemPtr->unk_1259, CHAR_SPACE, 8);
    }
    else if (gPokemonStorageSystemPtr->unk_11f9)
    {
        StringCopyPadded(gPokemonStorageSystemPtr->unk_120f, gPokemonStorageSystemPtr->unk_11fa, CHAR_SPACE, 8);
        StringFill(gPokemonStorageSystemPtr->unk_1234, CHAR_SPACE, 8);
        StringFill(gPokemonStorageSystemPtr->unk_1259, CHAR_SPACE, 8);
    }
    else
    {
        u8 *txtPtr;

        if (gPokemonStorageSystemPtr->unk_11f0 == SPECIES_NIDORAN_F || gPokemonStorageSystemPtr->unk_11f0 == SPECIES_NIDORAN_M)
            gender = MON_GENDERLESS;
        txtPtr = StringCopyPadded(gPokemonStorageSystemPtr->unk_120f, gPokemonStorageSystemPtr->unk_11fa, CHAR_SPACE, POKEMON_NAME_DISP_LENGTH);
        txtPtr = ConvertIntToDecimalStringN(txtPtr, gPokemonStorageSystemPtr->unk_11f8, 1, 3);
        txtPtr = gPokemonStorageSystemPtr->unk_1234;
        *txtPtr++ = CHAR_SPACE;
        *txtPtr++ = CHAR_SLASH;
        txtPtr = StringCopyPadded(txtPtr, gSpeciesNames[gPokemonStorageSystemPtr->unk_11f0], CHAR_SPACE, POKEMON_NAME_DISP_LENGTH);
        *txtPtr++ = EXT_CTRL_CODE_BEGIN;
        *txtPtr++ = EXT_CTRL_CODE_PALETTE;
        switch (gender)
        {
            case MON_MALE:
                *txtPtr++ = 0x0B;
                *txtPtr++ = CHAR_MALE;
                break;
            case MON_FEMALE:
                *txtPtr++ = 0x0C;
                *txtPtr++ = CHAR_FEMALE;
                break;
            default:
                *txtPtr++ = 0x01;
                *txtPtr++ = CHAR_SPACE;
                break;
        }
        *txtPtr++ = EXT_CTRL_CODE_BEGIN;
        *txtPtr++ = EXT_CTRL_CODE_PALETTE;
        *txtPtr++ = 0x01;
        *txtPtr = EOS;
        if (gPokemonStorageSystemPtr->unk_11f2)
            StringCopyPadded(gPokemonStorageSystemPtr->unk_1259, ItemId_GetName(gPokemonStorageSystemPtr->unk_11f2), CHAR_SPACE, 8);
        else
            StringFill(gPokemonStorageSystemPtr->unk_1259, CHAR_SPACE, 8);
    }
}

u8 HandleHELD(void)
{
    u8 r9;
    s8 r8 = sBoxCursorArea;
    s8 r4 = sBoxCursorPosition;

    do
    {
        gPokemonStorageSystemPtr->unk_11de = 0;
        gPokemonStorageSystemPtr->unk_11df = 0;
        gPokemonStorageSystemPtr->unk_11e3 = 0;

        if (JOY_REPT(DPAD_UP))
        {
            r9 = 1;
            if (sBoxCursorPosition >= 6)
            {
                r4 -= 6;
            }
            else
            {
                r8 = 2;
                r4 = 0;
            }
            break;
        }
        if (JOY_REPT(DPAD_DOWN))
        {
            r9 = 1;
            r4 += 6;
            if (r4 >= 30)
            {
                r8 = 3;
                r4 -= 30;
                r4 /= 3;
                gPokemonStorageSystemPtr->unk_11de = 1;
                gPokemonStorageSystemPtr->unk_11e3 = 1;
            }
            break;
        }
        if (JOY_REPT(DPAD_LEFT))
        {
            r9 = 1;
            if (sBoxCursorPosition % 6)
                r4--;
            else
            {
                gPokemonStorageSystemPtr->unk_11df = -1;
                r4 += 5;
            }
            break;
        }
        if (JOY_REPT(DPAD_RIGHT))
        {
            r9 = 1;
            if ((sBoxCursorPosition + 1) % 6)
                r4++;
            else
            {
                gPokemonStorageSystemPtr->unk_11df = 1;
                r4 -= 5;
            }
            break;
        }
        if (JOY_NEW(START_BUTTON))
        {
            r9 = 1;
            r8 = 2;
            r4 = 0;
            break;
        }
        if ((JOY_NEW(A_BUTTON)) && IsBoxCursorArea())
        {
            if (sHandCursorPaletteIndex == 0)
                return 8;
            switch (InitPokemonStorageSystemPtrInitialize(0))
            {
            case 1:
                return 11;
            case 2:
                return 12;
            case 3:
                return 13;
            case 4:
                return 14;
            case 5:
                return 15;
            }
        }
        if (JOY_NEW(B_BUTTON))
            return 16;
        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
        {
            if (JOY_HELD(L_BUTTON))
                return 10;
            if (JOY_HELD(R_BUTTON))
                return 9;
        }
        if (JOY_NEW(SELECT_BUTTON))
        {
            SetHandCursorPaletteIndex();
            return 0;
        }
        r9 = 0;
    } while (0);
    if (r9)
        StartSpriteAnimFinish(r8, r4);
    return r9;
}

u8 HandleREPT(void)
{
    u8 retVal;
    bool8 gotoBox;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        cursorArea = sBoxCursorArea;
        cursorPosition = sBoxCursorPosition;
        gPokemonStorageSystemPtr->unk_11df = 0;
        gPokemonStorageSystemPtr->unk_11de = 0;
        gPokemonStorageSystemPtr->unk_11e3 = 0;
        gotoBox = FALSE;
        retVal = 0;

        if (JOY_REPT(DPAD_UP))
        {
            if (--cursorPosition < 0)
                cursorPosition = 6;
            if (cursorPosition != sBoxCursorPosition)
                retVal = 1;
            break;
        }

        if (JOY_REPT(DPAD_DOWN))
        {
            if (++cursorPosition > 6)
                cursorPosition = 0;
            if (cursorPosition != sBoxCursorPosition)
                retVal = 1;
            break;
        }

        if (JOY_REPT(DPAD_LEFT) && sBoxCursorPosition != 0)
        {
            retVal = 1;
            gPokemonStorageSystemPtr->unk_11e2 = sBoxCursorPosition;
            cursorPosition = 0;
            break;
        }

        if (JOY_REPT(DPAD_RIGHT))
        {
            if (sBoxCursorPosition == 0)
            {
                retVal = 1;
                cursorPosition = gPokemonStorageSystemPtr->unk_11e2;
            }
            else
            {
                retVal = 6;
                cursorArea = 0;
                cursorPosition = 0;
            }
            break;
        }

        if (JOY_NEW(A_BUTTON))
        {
            if (sBoxCursorPosition == 6)
            {
                if (gPokemonStorageSystemPtr->unk_0005 == 1)
                    return 4;

                gotoBox = TRUE;
            }
            else if (IsBoxCursorArea())
            {
                if (!sHandCursorPaletteIndex)
                    return 8;

                switch (InitPokemonStorageSystemPtrInitialize(0))
                {
                case 1:
                    return 11;
                case 2:
                    return 12;
                case 3:
                    return 13;
                case 4:
                    return 14;
                case 5:
                    return 15;
                }
            }
        }

        if (JOY_NEW(B_BUTTON))
        {
            if (gPokemonStorageSystemPtr->unk_0005 == 1)
                return 16;

            gotoBox = TRUE;
        }

        if (gotoBox)
        {
            retVal = 6;
            cursorArea = 0;
            cursorPosition = 0;
            break;
        }

        if (JOY_NEW(SELECT_BUTTON))
        {
            SetHandCursorPaletteIndex();
            return 0;
        }
    } while (0);

    if (retVal != 0)
    {
        StartSpriteAnimFinish(cursorArea, cursorPosition);
    }

    return retVal;
}

u8 HandleHELDInitialize(void)
{
    u8 retVal;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        gPokemonStorageSystemPtr->unk_11df = 0;
        gPokemonStorageSystemPtr->unk_11de = 0;
        gPokemonStorageSystemPtr->unk_11e3 = 0;

        if (JOY_REPT(DPAD_UP))
        {
            retVal = 1;
            cursorArea = 3;
            cursorPosition = 0;
            gPokemonStorageSystemPtr->unk_11e3 = 1;
            break;
        }
        else if (JOY_REPT(DPAD_DOWN))
        {
            retVal = 1;
            cursorArea = 0;
            cursorPosition = 2;
            break;
        }

        if (JOY_HELD(DPAD_LEFT))
            return 10;
        if (JOY_HELD(DPAD_RIGHT))
            return 9;

        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
        {
            if (JOY_HELD(L_BUTTON))
                return 10;
            if (JOY_HELD(R_BUTTON))
                return 9;
        }

        if (JOY_NEW(A_BUTTON))
        {
            InitPokemonStorageSystemPtr(FALSE);
            HandleStateStorageSystem();
            return 7;
        }

        if (JOY_NEW(B_BUTTON))
            return 16;

        if (JOY_NEW(SELECT_BUTTON))
        {
            SetHandCursorPaletteIndex();
            return 0;
        }

        retVal = 0;
    } while (0);

    if (retVal != 0)
    {
        if (cursorArea != 2)
            InitPokemonStorageSystemPtr(FALSE);
        StartSpriteAnimFinish(cursorArea, cursorPosition);
    }

    return retVal;
}

u8 HandleREPTInitialize(void)
{
    u8 retVal;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        cursorArea = sBoxCursorArea;
        cursorPosition = sBoxCursorPosition;
        gPokemonStorageSystemPtr->unk_11df = 0;
        gPokemonStorageSystemPtr->unk_11de = 0;
        gPokemonStorageSystemPtr->unk_11e3 = 0;

        if (JOY_REPT(DPAD_UP))
        {
            retVal = 1;
            cursorArea = 0;
            gPokemonStorageSystemPtr->unk_11de = -1;
            if (sBoxCursorPosition == 0)
                cursorPosition = 24;
            else
                cursorPosition = 29;
            gPokemonStorageSystemPtr->unk_11e3 = 1;
            break;
        }

        if (JOY_REPT(DPAD_DOWN | START_BUTTON))
        {
            retVal = 1;
            cursorArea = 2;
            cursorPosition = 0;
            gPokemonStorageSystemPtr->unk_11e3 = 1;
            break;
        }

        if (JOY_REPT(DPAD_LEFT))
        {
            retVal = 1;
            if (--cursorPosition < 0)
            {
                gPokemonStorageSystemPtr->unk_11df = -1;
                cursorPosition = 1;
            }
            break;
        }

        if (JOY_REPT(DPAD_RIGHT))
        {
            retVal = 1;
            if (++cursorPosition > 1)
            {
                gPokemonStorageSystemPtr->unk_11df = 1;
                cursorPosition = 0;
            }
            break;
        }

        if (JOY_NEW(A_BUTTON))
            return (cursorPosition == 0) ? 5 : 4;
        if (JOY_NEW(B_BUTTON))
            return 16;

        if (JOY_NEW(SELECT_BUTTON))
        {
            SetHandCursorPaletteIndex();
            return 0;
        }

        retVal = 0;
    } while (0);

    if (retVal != 0)
    {
        StartSpriteAnimFinish(cursorArea, cursorPosition);
    }

    return retVal;
}

u8 HandleFuncInitialize(void)
{
    u16 i = 0;
    while (sBoxCursorAreaHandlers[i].func != NULL)
    {
        if (sBoxCursorAreaHandlers[i].unk4 == sBoxCursorArea)
            return sBoxCursorAreaHandlers[i].func();
        i++;
    }

    return 0;
}

void HandleStateStorageSystem(void)
{
    SetPokemonStorageSystemPtrHISTORY();
    HandleStringLength(9);
    HandleStringLength(10);
    HandleStringLength(11);
    HandleStringLength(0);
}


bool8 IsBoxCursorArea(void)
{
    u16 var0;


    SetPokemonStorageSystemPtrHISTORY();
    var0 = GetBoxMon();

    switch (gPokemonStorageSystemPtr->unk_0005)
    {
    case 1:
        if (var0)
            HandleStringLength(1);
        else
            return 0;
        break;
    case 0:
        if (var0)
            HandleStringLength(2);
        else
            return 0;
        break;
    case 2:
        if (sIsMonBeingMoved)
        {
            if (var0)
                HandleStringLength(4);
            else
                HandleStringLength(5);
        }
        else
        {
            if (var0)
                HandleStringLength(3);
            else
                return 0;
        }
        break;
    default:
        return 0;
    }

    HandleStringLength(6);
    if (gPokemonStorageSystemPtr->unk_0005 == 2)
    {
        if (!sBoxCursorArea)
            HandleStringLength(2);
        else
            HandleStringLength(1);
    }

    HandleStringLength(8);
    HandleStringLength(7);
    HandleStringLength(0);
    return 1;
}

void SetPokemonStorageSystemPtrBattleGfx(struct Sprite *sprite)
{
    sprite->x = gPokemonStorageSystemPtr->unk_11c0->x;
    sprite->y = gPokemonStorageSystemPtr->unk_11c0->y + 20;
}

void HandleGetPreferredBoxUpdate(struct Pokemon *mon)
{
    if (sBoxCursorArea == 1)
    {
        mon->box = gPlayerParty[sBoxCursorPosition].box;
    }
    else
    {
        u8 boxId = get_preferred_box();
        mon->box = gPokemonStorage.boxes[boxId][sBoxCursorPosition];
    }
}

void LoadSpriteSheetsInitialize(void)
{
    u16 x, y;
    u8 spriteId;
    int priority, subpriority;
    struct SpriteSheet spriteSheets[3];
    struct SpritePalette spritePalettes[3];

    memcpy(spriteSheets, gHandCursorSpriteSheets, 24);
    memcpy(spritePalettes, gHandCursorSpritePalettes, 24);
    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);
    gPokemonStorageSystemPtr->unk_11e4[0] = IndexOfSpritePaletteTag(0xDAC6);
    gPokemonStorageSystemPtr->unk_11e4[1] = IndexOfSpritePaletteTag(0xDAD1);

    InitIsMonBeingMoved(sBoxCursorArea, sBoxCursorPosition, &x, &y);
    spriteId = CreateSprite(&sHandCursorSpriteTemplate, x, y, 6);
    if (spriteId != MAX_SPRITES)
    {
        gPokemonStorageSystemPtr->unk_11c0 = &gSprites[spriteId];
        gPokemonStorageSystemPtr->unk_11c0->oam.paletteNum = gPokemonStorageSystemPtr->unk_11e4[sHandCursorPaletteIndex];
        if (sIsMonBeingMoved)
            StartSpriteAnim(gPokemonStorageSystemPtr->unk_11c0, 3);
    }
    else
    {
        gPokemonStorageSystemPtr->unk_11c0 = NULL;
    }

    if (sBoxCursorArea == 1)
    {
        subpriority = 12;
        priority = 1;
    }
    else
    {
        subpriority = 20;
        priority = 2;
    }

    spriteId = CreateSprite(&sHandCursorShadowSpriteTemplate, 0, 0, subpriority);
    if (spriteId != MAX_SPRITES)
    {
        gPokemonStorageSystemPtr->unk_11c4 = &gSprites[spriteId];
        gPokemonStorageSystemPtr->unk_11c4->oam.priority = priority;
        if (sBoxCursorArea)
            gPokemonStorageSystemPtr->unk_11c4->invisible = TRUE;
    }
    else
    {
        gPokemonStorageSystemPtr->unk_11c4 = NULL;
    }
}

void SetHandCursorPaletteIndex(void)
{
    sHandCursorPaletteIndex = !sHandCursorPaletteIndex;
    gPokemonStorageSystemPtr->unk_11c0->oam.paletteNum = gPokemonStorageSystemPtr->unk_11e4[sHandCursorPaletteIndex];
}

void SetPokemonStorageSystemPtrHISTORY(void)
{
    gPokemonStorageSystemPtr->unk_11b8 = 0;
    gPokemonStorageSystemPtr->unk_11b9 = 0;
}

void HandleStringLength(u8 arg0)
{
    u8 width;

    if (gPokemonStorageSystemPtr->unk_11b8 < 7)
    {
        struct StorageText *storageText = &gPokemonStorageSystemPtr->unk_1180[gPokemonStorageSystemPtr->unk_11b8];
        storageText->text = sStorageCursorActionTexts[arg0];
        storageText->textId = arg0;
        width = StringLength(storageText->text);
        if (width > gPokemonStorageSystemPtr->unk_11b9)
            gPokemonStorageSystemPtr->unk_11b9 = width;

        gPokemonStorageSystemPtr->unk_11b8++;
    }
}

s8 InitPokemonStorageSystemPtrInitialize(u8 arg0)
{
    if (arg0 >= gPokemonStorageSystemPtr->unk_11b8)
        return -1;
    else
        return gPokemonStorageSystemPtr->unk_1180[arg0].textId;
}

void HandleMenuPrintItems(void)
{
    gPokemonStorageSystemPtr->unk_11bc = 14 - gPokemonStorageSystemPtr->unk_11b8 * 2;
    gPokemonStorageSystemPtr->unk_11ba = 26 - gPokemonStorageSystemPtr->unk_11b9;
    Menu_DrawStdWindowFrame(gPokemonStorageSystemPtr->unk_11ba, gPokemonStorageSystemPtr->unk_11bc, 29, 15);
    Menu_PrintItems(
        gPokemonStorageSystemPtr->unk_11ba + 2,
        gPokemonStorageSystemPtr->unk_11bc + 1,
        gPokemonStorageSystemPtr->unk_11b8,
        gPokemonStorageSystemPtr->unk_1180);
    InitMenu(gPokemonStorageSystemPtr->unk_11ba + 1, gPokemonStorageSystemPtr->unk_11bc + 1, gPokemonStorageSystemPtr->unk_11b8, 0);
}

s16 HandleMenuGetCursorPos(void)
{
    int textId = -2;

    do
    {
        if (!(JOY_NEW(A_BUTTON)))
        {
            if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                textId++;
            }

            if (JOY_NEW(DPAD_UP))
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(-1);
            }
            else if (JOY_NEW(DPAD_DOWN))
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(1);
            }
        }
        else
        {
            textId = Menu_GetCursorPos();
        }

        if (textId != -2)
        {
            Menu_EraseWindowRect(
                gPokemonStorageSystemPtr->unk_11ba,
                gPokemonStorageSystemPtr->unk_11bc,
                29,
                15);
        }
    } while (0);

    if (textId >= 0)
    {
        textId = gPokemonStorageSystemPtr->unk_1180[textId].textId;
    }

    return textId;
}

void SetStorageCopyRequestQueue(struct sPokemonStorageSystem4Data001 *arg0, struct sPokemonStorageSystem4Data002 *arg1, u8 arg2)
{
    sStorageCopyRequestQueue = arg0;
    arg0->unk_00 = arg1;
    arg0->unk_05 = arg2;
    arg0->unk_04 = 0;
}

void HandleCallback(void)
{
    u16 i;
    struct StorageCopyRequest *unkStruct;

    if (sStorageCopyRequestQueue->unk_04)
    {
        for (i = 0; i < sStorageCopyRequestQueue->unk_04; i++)
        {
            unkStruct = &((struct StorageCopyRequest *)sStorageCopyRequestQueue->unk_00)[i];
            unkStruct->callback(unkStruct);
        }

        sStorageCopyRequestQueue->unk_04 = 0;
    }
}

bool8 QueueStorageTileCopyRequestWithStride(u8 *dest, u16 dLeft, u16 dTop, const u8 *src, u16 sLeft, u16 sTop, u16 width, u16 height, u16 srcStride)
{
    struct StorageCopyRequest *unkStruct;

    if (sStorageCopyRequestQueue->unk_04 >= sStorageCopyRequestQueue->unk_05)
        return FALSE;

    unkStruct = &((struct StorageCopyRequest *)sStorageCopyRequestQueue->unk_00)[sStorageCopyRequestQueue->unk_04++];
    unkStruct->rowSize = width * 2;
    unkStruct->dest = dest + (dTop * 32 + dLeft) * 2;
    unkStruct->src = src + (sTop * srcStride + sLeft) * 2;
    unkStruct->height = height;
    unkStruct->srcStride = srcStride;
    unkStruct->callback = ProcessStorageTileCopyRequest;
    return TRUE;
}

void ProcessStorageTileCopyRequest(struct StorageCopyRequest *unkStruct)
{
    u16 i;

    for (i = 0; i < unkStruct->height; i++)
    {
        CpuSet(unkStruct->src, unkStruct->dest, unkStruct->rowSize / 2);
        unkStruct->dest += 64;
        unkStruct->src += unkStruct->srcStride * 2;
    }
}

bool8 IsStorageCopyRequestQueue(void *dest, u16 dLeft, u16 dTop, u16 width, u16 height)
{
    struct StorageCopyRequest *unkStruct;

    if (sStorageCopyRequestQueue->unk_04 >= sStorageCopyRequestQueue->unk_05)
        return FALSE;

    unkStruct = &((struct StorageCopyRequest *)sStorageCopyRequestQueue->unk_00)[sStorageCopyRequestQueue->unk_04++];
    unkStruct->rowSize = width * 2;
    unkStruct->dest = dest + (dTop * 32 + dLeft) * 2;
    unkStruct->height = height;
    unkStruct->callback = HandleDmaFillLarge;
    return TRUE;
}

void HandleDmaFillLarge(struct StorageCopyRequest *unkStruct)
{
    u16 i;

    for (i = 0; i < unkStruct->height; i++)
    {
        Dma3FillLarge_(0, unkStruct->dest, unkStruct->rowSize, 16);
        unkStruct->dest += 64;
    }
}

u8 CreateStorageMonIcon(u16 species, void (*callback)(struct Sprite *), s16 x, s16 y, u8 subpriority)
{
    u8 spriteId;
    struct MonIconSpriteTemplate iconTemplate =
    {
        .oam = &sMonIconOamData,
        .image = gMonIconTable[species],
        .anims = sMonIconAnims,
        .affineAnims = sMonIconAffineAnims,
        .callback = callback,
        .paletteTag = 56000 + gMonIconPaletteIndices[species],
    };

    spriteId = CreateMonIconSprite(&iconTemplate, x, y, subpriority);
    UpdateMonIconFrame(&gSprites[spriteId]);
    return spriteId;
}
