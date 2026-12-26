#ifndef GUARD_DATA_H
#define GUARD_DATA_H

#include "sprite.h"
#include "battle.h"

struct ScanlineEffectParams;

struct MonCoords
{
    // This would use a bitfield, but CreateAdditionalMonSpriteForMoveAnim
    // uses it as a u8 and casting won't match.
    u8 coords; // u8 x:4, y:4;
    u8 y_offset;
};

extern const struct OamData gOamData_AffineNormal_ObjNormal_64x64_2;
extern const struct OamData gOamData_AffineNormal_ObjNormal_64x64;
extern const struct SpriteFrameImage gPokemon2SpriteImageTable001[];
extern const struct SpriteFrameImage gPokemon2SpriteImageTable002[];
extern const struct SpriteFrameImage gPokemon2SpriteImageTable003[];
extern const struct SpriteFrameImage gPokemon2SpriteImageTable004[];
extern const union AffineAnimCmd *const gPokemon2SpriteAffineAnimTable001[];
extern const union AffineAnimCmd *const gAffineAnims_BattleSpriteOpponentSide[];

extern const union AffineAnimCmd *const gAffineAnims_BattleSpriteContest[];
extern const union AnimCmd *const gHallOfFameSpriteAnimTable001[];
extern const struct MonCoords gMonFrontPicCoords[];
extern const struct MonCoords gMonBackPicCoords[];
extern const struct CompressedSpriteSheet gMonFrontPicTable[];
extern const struct CompressedSpriteSheet gMonBackPicTable[];
extern const struct CompressedSpritePalette gMonPaletteTable[];
extern const struct CompressedSpritePalette gMonShinyPaletteTable[];
extern const union AnimCmd *const *const gMonFrontSpriteAnimTables[];
extern const union AnimCmd *const *const gMonBackSpriteAnimTables[];
extern const struct MonCoords gTrainerBackPicCoords[];
extern const struct CompressedSpriteSheet gTrainerBackPicTable[];
extern const struct CompressedSpritePalette gTrainerBackPicPaletteTable[];
extern const u8 gEnemyMonElevation[];
extern const struct Trainer gTrainers[];
extern const u8 gTrainerClassNames[][11];
extern const u8 gSpeciesNames[][POKEMON_NAME_DISP_LENGTH + 1];
extern const u8 gMoveNames[][8];
extern const u8 gAbilityNames[][8];
extern const u8 gTypeNames[][5];
extern const struct ScanlineEffectParams gBattleMainData031;
extern const u8 gData2Data001[];
extern const struct CompressedSpriteSheet gSmokescreenImpactSpriteSheet;
extern const struct CompressedSpritePalette gSmokescreenImpactSpritePalette;
extern const struct SpriteTemplate gSmokescreenSpriteTemplate001;
extern u8 *const gMonSpriteGfx_Sprite_ptr[];
//extern u8 (*const gMonSpriteGfx_Sprite_ptr[])[0x800];
extern const struct BattleMove gBattleMoves[];

// data/graphics/trainers/front_pic_coords.inc
extern const struct MonCoords gTrainerFrontPicCoords[];

// data/graphics/trainers/front_pic_table.inc
extern const struct CompressedSpriteSheet gTrainerFrontPicTable[];

// data/graphics/trainers/front_pic_palette_table.inc
extern const struct CompressedSpritePalette gTrainerFrontPicPaletteTable[];

#endif // GUARD_DATA_H
