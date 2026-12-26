#ifndef GUARD_POKEDEX_H
#define GUARD_POKEDEX_H

#include "sprite.h"

#define HOENN_DEX_COUNT 202
#define NATIONAL_DEX_COUNT 386

void ResetPokedex(void);
void ResetPokedexScrollPositions(void);
void CB2_InitPokedex(void);
u8 DisplayCaughtMonDexPage(u16 dexNum, u32 b, u32 c);
const u8 *GetPokemonCategory(u16);
u16 GetPokedexHeightWeight(u16 dexNum, u8 data);

enum
{
    FLAG_GET_SEEN,
    FLAG_GET_CAUGHT,
    FLAG_SET_SEEN,
    FLAG_SET_CAUGHT
};

s8 GetSetPokedexFlag(u16, u8);

u16 GetNationalPokedexCount(u8);
u16 GetHoennPokedexCount(u8);
bool8 CompletedHoennPokedex(void);
bool16 CompletedNationalPokedex(void);

extern bool8 gUnusedPokedexU8;

struct PokedexEntry
{
    /*0x00*/ u8 categoryName[POKEMON_NAME_DISP_LENGTH + 1];
    /*0x06*/ u16 height; // Decimeters.
    /*0x08*/ u16 weight; // Hectograms.
    /*0x0A*/ u8 padding[2];
    /*0x0C*/ const u8 *descriptionPage1;
    /*0x10*/ u16 unused;
    /*0x12*/ u16 pokemonScale;
    /*0x14*/ u16 pokemonOffset;
    /*0x16*/ u16 trainerScale;
    /*0x18*/ u16 trainerOffset;
};  /* Size: 0x1C. */

extern const struct PokedexEntry gPokedexEntries[];

u16 CreateSizeScreenTrainerPic(u16 gender, s16 x, s16 y, u16 paletteNum);
u16 CreateMonSpriteFromNationalDexNumber(u16 num, s16 x, s16 y, u16 paletteNum);

void PrintFootprint(u16 num, u16 b, u16 c);

#endif // GUARD_POKEDEX_H
