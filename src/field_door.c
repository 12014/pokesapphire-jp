#include "global.h"
#include "field_door.h"
#include "field_camera.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "task.h"
#include "constants/songs.h"

const u8 sDoorAnimTiles_Littleroot[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Littleroot/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Littleroot/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Littleroot/2.4bpp"),
};

const u16 sDoorAnimBlankPalette01[16] = {0};

const u8 sDoorAnimTiles_BirchsLab[][0x100] =
{
    INCBIN_U8("graphics/door_anims/BirchsLab/0.4bpp"),
    INCBIN_U8("graphics/door_anims/BirchsLab/1.4bpp"),
    INCBIN_U8("graphics/door_anims/BirchsLab/2.4bpp"),
};

const u8 sDoorAnimTiles_FallarborLightRoof[][0x100] =
{
    INCBIN_U8("graphics/door_anims/FallarborLightRoof/0.4bpp"),
    INCBIN_U8("graphics/door_anims/FallarborLightRoof/1.4bpp"),
    INCBIN_U8("graphics/door_anims/FallarborLightRoof/2.4bpp"),
};

const u16 sDoorAnimBlankPalette02[16] = {0};

const u8 sDoorAnimTiles_Lilycove[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Lilycove/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Lilycove/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Lilycove/2.4bpp"),
};

const u16 sDoorAnimBlankPalette03[16] = {0};

const u8 sDoorAnimTiles_LilycoveWooden[][0x100] =
{
    INCBIN_U8("graphics/door_anims/LilycoveWooden/0.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveWooden/1.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveWooden/2.4bpp"),
};

const u16 sDoorAnimBlankPalette04[16] = {0};

const u8 sDoorAnimTiles_General[][0x100] =
{
    INCBIN_U8("graphics/door_anims/General/0.4bpp"),
    INCBIN_U8("graphics/door_anims/General/1.4bpp"),
    INCBIN_U8("graphics/door_anims/General/2.4bpp"),
};

const u8 sDoorAnimTiles_PokeCenter[][0x100] =
{
    INCBIN_U8("graphics/door_anims/PokeCenter/0.4bpp"),
    INCBIN_U8("graphics/door_anims/PokeCenter/1.4bpp"),
    INCBIN_U8("graphics/door_anims/PokeCenter/2.4bpp"),
};

const u8 sDoorAnimTiles_Gym[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Gym/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Gym/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Gym/2.4bpp"),
};

const u8 sDoorAnimTiles_PokeMart[][0x100] =
{
    INCBIN_U8("graphics/door_anims/PokeMart/0.4bpp"),
    INCBIN_U8("graphics/door_anims/PokeMart/1.4bpp"),
    INCBIN_U8("graphics/door_anims/PokeMart/2.4bpp"),
};

const u8 sDoorAnimTiles_RustboroTan[][0x100] =
{
    INCBIN_U8("graphics/door_anims/RustboroTan/0.4bpp"),
    INCBIN_U8("graphics/door_anims/RustboroTan/1.4bpp"),
    INCBIN_U8("graphics/door_anims/RustboroTan/2.4bpp"),
};

const u8 sDoorAnimTiles_RustboroGray[][0x100] =
{
    INCBIN_U8("graphics/door_anims/RustboroGray/0.4bpp"),
    INCBIN_U8("graphics/door_anims/RustboroGray/1.4bpp"),
    INCBIN_U8("graphics/door_anims/RustboroGray/2.4bpp"),
};

const u8 sDoorAnimTiles_Oldale[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Oldale/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Oldale/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Oldale/2.4bpp"),
};

const u16 sDoorAnimBlankPalette05[16] = {0};

const u8 sDoorAnimTiles_Mauville[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Mauville/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Mauville/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Mauville/2.4bpp"),
};

const u16 sDoorAnimBlankPalette06[16] = {0};

const u8 sDoorAnimTiles_Verdanturf[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Verdanturf/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Verdanturf/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Verdanturf/2.4bpp"),
};

const u16 sDoorAnimBlankPalette07[16] = {0};

const u8 sDoorAnimTiles_Slateport[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Slateport/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Slateport/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Slateport/2.4bpp"),
};

const u16 sDoorAnimBlankPalette08[16] = {0};

const u8 sDoorAnimTiles_Dewford[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Dewford/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Dewford/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Dewford/2.4bpp"),
};

const u16 sDoorAnimBlankPalette09[16] = {0};

const u8 sDoorAnimTiles_Contest[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Contest/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Contest/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Contest/2.4bpp"),
};

const u16 sDoorAnimBlankPalette10[16] = {0};

const u8 sDoorAnimTiles_Mossdeep[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Mossdeep/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Mossdeep/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Mossdeep/2.4bpp"),
};

const u16 sDoorAnimBlankPalette11[16] = {0};

const u8 sDoorAnimTiles_SootopolisPeakedRoof[][0x100] =
{
    INCBIN_U8("graphics/door_anims/SootopolisPeakedRoof/0.4bpp"),
    INCBIN_U8("graphics/door_anims/SootopolisPeakedRoof/1.4bpp"),
    INCBIN_U8("graphics/door_anims/SootopolisPeakedRoof/2.4bpp"),
};

const u16 sDoorAnimBlankPalette12[16] = {0};

const u8 sDoorAnimTiles_Sootopolis[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Sootopolis/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Sootopolis/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Sootopolis/2.4bpp"),
};

const u16 sDoorAnimBlankPalette13[16] = {0};

const u8 sDoorAnimTiles_PokemonLeague[][0x100] =
{
    INCBIN_U8("graphics/door_anims/PokemonLeague/0.4bpp"),
    INCBIN_U8("graphics/door_anims/PokemonLeague/1.4bpp"),
    INCBIN_U8("graphics/door_anims/PokemonLeague/2.4bpp"),
};

const u16 sDoorAnimBlankPalette14[16] = {0};

const u8 sDoorAnimTiles_Pacifidlog[][0x100] =
{
    INCBIN_U8("graphics/door_anims/Pacifidlog/0.4bpp"),
    INCBIN_U8("graphics/door_anims/Pacifidlog/1.4bpp"),
    INCBIN_U8("graphics/door_anims/Pacifidlog/2.4bpp"),
};

const u16 sDoorAnimBlankPalette15[16] = {0};

const u8 sDoorAnimTiles_PetalburgGym[][0x100] =
{
    INCBIN_U8("graphics/door_anims/PetalburgGym/0.4bpp"),
    INCBIN_U8("graphics/door_anims/PetalburgGym/1.4bpp"),
    INCBIN_U8("graphics/door_anims/PetalburgGym/2.4bpp"),
};

const u16 sDoorAnimBlankPalette16[16] = {0};

const u8 sDoorAnimTiles_CyclingRoad[][0x100] =
{
    INCBIN_U8("graphics/door_anims/CyclingRoad/0.4bpp"),
    INCBIN_U8("graphics/door_anims/CyclingRoad/1.4bpp"),
    INCBIN_U8("graphics/door_anims/CyclingRoad/2.4bpp"),
};

const u16 sDoorAnimBlankPalette17[16] = {0};

const u8 sDoorAnimTiles_LilycoveDeptStore[][0x100] =
{
    INCBIN_U8("graphics/door_anims/LilycoveDeptStore/0.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveDeptStore/1.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveDeptStore/2.4bpp"),
};

const u16 sDoorAnimBlankPalette18[16] = {0};

const u8 sDoorAnimTiles_SafariZone[][0x100] =
{
    INCBIN_U8("graphics/door_anims/SafariZone/0.4bpp"),
    INCBIN_U8("graphics/door_anims/SafariZone/1.4bpp"),
    INCBIN_U8("graphics/door_anims/SafariZone/2.4bpp"),
};

const u16 sDoorAnimBlankPalette19[16] = {0};

const u8 sDoorAnimTiles_MossdeepSpaceCenter[][0x100] =
{
    INCBIN_U8("graphics/door_anims/MossdeepSpaceCenter/0.4bpp"),
    INCBIN_U8("graphics/door_anims/MossdeepSpaceCenter/1.4bpp"),
    INCBIN_U8("graphics/door_anims/MossdeepSpaceCenter/2.4bpp"),
};

const u16 sDoorAnimBlankPalette20[16] = {0};

const u8 sDoorAnimTiles_CableClub[][0x100] =
{
    INCBIN_U8("graphics/door_anims/CableClub/0.4bpp"),
    INCBIN_U8("graphics/door_anims/CableClub/1.4bpp"),
    INCBIN_U8("graphics/door_anims/CableClub/2.4bpp"),
};

const u16 sDoorAnimBlankPalette21[16] = {0};

const u8 sDoorAnimTiles_AbandonedShip[][0x100] =
{
    INCBIN_U8("graphics/door_anims/AbandonedShip/0.4bpp"),
    INCBIN_U8("graphics/door_anims/AbandonedShip/1.4bpp"),
    INCBIN_U8("graphics/door_anims/AbandonedShip/2.4bpp"),
};

const u16 sDoorAnimBlankPalette22[16] = {0};

const u8 sDoorAnimTiles_FallarborDarkRoof[][0x100] =
{
    INCBIN_U8("graphics/door_anims/FallarborDarkRoof/0.4bpp"),
    INCBIN_U8("graphics/door_anims/FallarborDarkRoof/1.4bpp"),
    INCBIN_U8("graphics/door_anims/FallarborDarkRoof/2.4bpp"),
};

const u16 sDoorAnimBlankPalette23[16] = {0};

const u8 sDoorAnimTiles_AbandonedShipRoom[][0x100] =
{
    INCBIN_U8("graphics/door_anims/AbandonedShipRoom/0.4bpp"),
    INCBIN_U8("graphics/door_anims/AbandonedShipRoom/1.4bpp"),
    INCBIN_U8("graphics/door_anims/AbandonedShipRoom/2.4bpp"),
};

const u16 sDoorAnimBlankPalette24[16] = {0};

const u8 sDoorAnimTiles_LilycoveDeptStoreElevator[][0x100] =
{
    INCBIN_U8("graphics/door_anims/LilycoveDeptStoreElevator/0.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveDeptStoreElevator/1.4bpp"),
    INCBIN_U8("graphics/door_anims/LilycoveDeptStoreElevator/2.4bpp"),
};

const u16 sDoorAnimBlankPalette25[16] = {0};

const u8 sDoorAnimTiles_BattleTowerOld[][0x100] =
{
    INCBIN_U8("graphics/door_anims/BattleTowerOld/0.4bpp"),
    INCBIN_U8("graphics/door_anims/BattleTowerOld/1.4bpp"),
    INCBIN_U8("graphics/door_anims/BattleTowerOld/2.4bpp"),
};

const u16 sDoorAnimBlankPalette26[16] = {0};

const u8 sDoorAnimTiles_BattleTowerElevator[][0x100] =
{
    INCBIN_U8("graphics/door_anims/BattleTowerElevator/0.4bpp"),
    INCBIN_U8("graphics/door_anims/BattleTowerElevator/1.4bpp"),
    INCBIN_U8("graphics/door_anims/BattleTowerElevator/2.4bpp"),
};

const u16 sDoorAnimBlankPalette27[16] = {0};

static const struct DoorAnimFrame gDoorOpenAnimFrames[] =
{
    {4, -1},
    {4, 0},
    {4, 0x100},
    {4, 0x200},
    {0, 0},
};

static const struct DoorAnimFrame gDoorCloseAnimFrames[] =
{
    {4, 0x200},
    {4, 0x100},
    {4, 0},
    {4, -1},
    {0, 0},
};

const u8 sDoorAnimPalettes_General[] = {1, 1, 1, 1, 1, 1, 1, 1}; // door 00
const u8 sDoorAnimPalettes_PokeCenter[] = {1, 1, 1, 1, 1, 1, 1, 1}; // door 01
const u8 sDoorAnimPalettes_Gym[] = {5, 5, 5, 5, 5, 5, 5, 5}; // door 02
const u8 sDoorAnimPalettes_PokeMart[] = {0, 0, 1, 1, 1, 1, 1, 1}; // door 03
const u8 sDoorAnimPalettes_Littleroot[] = {6, 6, 6, 6, 6, 6, 6, 6}; // door 04
const u8 sDoorAnimPalettes_BirchsLab[] = {8, 8, 8, 8, 8, 8, 8, 8}; // door 05
const u8 sDoorAnimPalettes_RustboroTan[] = {11, 11, 11, 11, 11, 11, 11, 11}; // door 06
const u8 sDoorAnimPalettes_RustboroGray[] = {10, 10, 10, 10, 10, 10, 10, 10}; // door 07
const u8 sDoorAnimPalettes_FallarborLightRoof[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 08
const u8 sDoorAnimPalettes_Lilycove[] = {8, 8, 8, 8, 8, 8, 8, 8}; // door 09
const u8 sDoorAnimPalettes_Oldale[] = {9, 9, 9, 9, 9, 9, 9, 9}; // door 10
const u8 sDoorAnimPalettes_Mossdeep[] = {9, 9, 1, 1, 1, 1, 1, 1}; // door 11
const u8 sDoorAnimPalettes_PokemonLeague[] = {8, 8, 8, 8, 8, 8, 8, 8}; // door 12
const u8 sDoorAnimPalettes_Pacifidlog[] = {9, 9, 9, 9, 9, 9, 9, 9}; // door 13
const u8 sDoorAnimPalettes_SootopolisPeakedRoof[] = {6, 6, 6, 6, 6, 6, 6, 6}; // door 14
const u8 sDoorAnimPalettes_Sootopolis[] = {6, 6, 6, 6, 6, 6, 6, 6}; // door 15
const u8 sDoorAnimPalettes_Dewford[] = {0, 0, 5, 5, 5, 5, 5, 5}; // door 16
const u8 sDoorAnimPalettes_Slateport[] = {6, 6, 1, 1, 1, 1, 1, 1}; // door 17
const u8 sDoorAnimPalettes_Mauville[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 18
const u8 sDoorAnimPalettes_Verdanturf[] = {6, 6, 5, 5, 5, 5, 5, 5}; // door 19
const u8 sDoorAnimPalettes_LilycoveWooden[] = {5, 5, 5, 5, 5, 5, 5, 5}; // door 20
const u8 sDoorAnimPalettes_Contest[] = {1, 1, 1, 1, 1, 1, 1, 1}; // door 21
const u8 sDoorAnimPalettes_PetalburgGym[] = {6, 6, 7, 7, 7, 7, 7, 7}; // door 22
const u8 sDoorAnimPalettes_CyclingRoad[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 23
const u8 sDoorAnimPalettes_LilycoveDeptStore[] = {5, 5, 5, 5, 5, 5, 5, 5}; // door 24
const u8 sDoorAnimPalettes_SafariZone[] = {9, 9, 9, 9, 9, 9, 9, 9}; // door 25
const u8 sDoorAnimPalettes_MossdeepSpaceCenter[] = {8, 8, 8, 8, 8, 8, 8, 8}; // door 26
const u8 sDoorAnimPalettes_CableClub[] = {6, 6, 6, 6, 6, 6, 6, 6}; // door 27
const u8 sDoorAnimPalettes_AbandonedShip[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 28
const u8 sDoorAnimPalettes_FallarborDarkRoof[] = {11, 11, 7, 7, 7, 7, 7, 7}; // door 29
const u8 sDoorAnimPalettes_AbandonedShipRoom[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 30
const u8 sDoorAnimPalettes_LilycoveDeptStoreElevator[] = {6, 6, 7, 7, 7, 7, 7, 7}; // door 31
const u8 sDoorAnimPalettes_BattleTowerOld[] = {9, 9, 9, 9, 9, 9, 9, 9}; // door 32
const u8 sDoorAnimPalettes_BattleTowerElevator[] = {7, 7, 7, 7, 7, 7, 7, 7}; // door 33

static const struct DoorGraphics gDoorAnimGraphicsTable[] =
{
    {0x021, 0, sDoorAnimTiles_General, sDoorAnimPalettes_General}, // door 00
    {0x061, 1, sDoorAnimTiles_PokeCenter, sDoorAnimPalettes_PokeCenter}, // door 01
    {0x1CD, 1, sDoorAnimTiles_Gym, sDoorAnimPalettes_Gym}, // door 02
    {0x041, 1, sDoorAnimTiles_PokeMart, sDoorAnimPalettes_PokeMart}, // door 03
    {0x248, 0, sDoorAnimTiles_Littleroot, sDoorAnimPalettes_Littleroot}, // door 04
    {0x249, 0, sDoorAnimTiles_BirchsLab, sDoorAnimPalettes_BirchsLab}, // door 05
    {0x22F, 0, sDoorAnimTiles_RustboroTan, sDoorAnimPalettes_RustboroTan}, // door 06
    {0x21F, 0, sDoorAnimTiles_RustboroGray, sDoorAnimPalettes_RustboroGray}, // door 07
    {0x2A5, 0, sDoorAnimTiles_FallarborLightRoof, sDoorAnimPalettes_FallarborLightRoof}, // door 08
    {0x287, 0, sDoorAnimTiles_Oldale, sDoorAnimPalettes_Oldale}, // door 09
    {0x2AC, 0, sDoorAnimTiles_Mauville, sDoorAnimPalettes_Mauville}, // door 10
    {0x3A1, 0, sDoorAnimTiles_Verdanturf, sDoorAnimPalettes_Verdanturf}, // door 11
    {0x2DC, 0, sDoorAnimTiles_Slateport, sDoorAnimPalettes_Slateport}, // door 12
    {0x225, 0, sDoorAnimTiles_Dewford, sDoorAnimPalettes_Dewford}, // door 13
    {0x1DB, 1, sDoorAnimTiles_Contest, sDoorAnimPalettes_Contest}, // door 14
    {0x246, 0, sDoorAnimTiles_Lilycove, sDoorAnimPalettes_Lilycove}, // door 15
    {0x28E, 0, sDoorAnimTiles_LilycoveWooden, sDoorAnimPalettes_LilycoveWooden}, // door 16
    {0x2A1, 0, sDoorAnimTiles_Mossdeep, sDoorAnimPalettes_Mossdeep}, // door 17
    {0x21C, 0, sDoorAnimTiles_SootopolisPeakedRoof, sDoorAnimPalettes_SootopolisPeakedRoof}, // door 18
    {0x21E, 0, sDoorAnimTiles_Sootopolis, sDoorAnimPalettes_Sootopolis}, // door 19
    {0x21D, 1, sDoorAnimTiles_PokemonLeague, sDoorAnimPalettes_PokemonLeague}, // door 20
    {0x21A, 0, sDoorAnimTiles_Pacifidlog, sDoorAnimPalettes_Pacifidlog}, // door 21
    {0x224, 0, sDoorAnimTiles_PetalburgGym, sDoorAnimPalettes_PetalburgGym}, // door 22
    {0x289, 0, sDoorAnimTiles_CyclingRoad, sDoorAnimPalettes_CyclingRoad}, // door 23
    {0x30C, 1, sDoorAnimTiles_LilycoveDeptStore, sDoorAnimPalettes_LilycoveDeptStore}, // door 24
    {0x32D, 1, sDoorAnimTiles_SafariZone, sDoorAnimPalettes_SafariZone}, // door 25
    {0x2ED, 1, sDoorAnimTiles_MossdeepSpaceCenter, sDoorAnimPalettes_MossdeepSpaceCenter}, // door 26
    {0x264, 1, sDoorAnimTiles_CableClub, sDoorAnimPalettes_CableClub}, // door 27
    {0x22B, 0, sDoorAnimTiles_AbandonedShip, sDoorAnimPalettes_AbandonedShip}, // door 28
    {0x2F7, 0, sDoorAnimTiles_FallarborDarkRoof, sDoorAnimPalettes_FallarborDarkRoof}, // door 29
    {0x297, 0, sDoorAnimTiles_AbandonedShipRoom, sDoorAnimPalettes_AbandonedShipRoom}, // door 30
    {0x285, 1, sDoorAnimTiles_LilycoveDeptStoreElevator, sDoorAnimPalettes_LilycoveDeptStoreElevator}, // door 31
    {0x25D, 1, sDoorAnimTiles_BattleTowerOld, sDoorAnimPalettes_BattleTowerOld}, // door 32
    {0x20E, 1, sDoorAnimTiles_BattleTowerElevator, sDoorAnimPalettes_BattleTowerElevator}, // door 33
    {0, 0, NULL, NULL},
};

bool8 (*const sForcedMovementTestFuncs[])(u8) =
{
    MetatileBehavior_IsTrickHouseSlipperyFloor,
    MetatileBehavior_IsIce_2,
    MetatileBehavior_IsWalkSouth,
    MetatileBehavior_IsWalkNorth,
    MetatileBehavior_IsWalkWest,
    MetatileBehavior_IsWalkEast,
    MetatileBehavior_IsSouthwardCurrent,
    MetatileBehavior_IsNorthwardCurrent,
    MetatileBehavior_IsWestwardCurrent,
    MetatileBehavior_IsEastwardCurrent,
    MetatileBehavior_IsSlideSouth,
    MetatileBehavior_IsSlideNorth,
    MetatileBehavior_IsSlideWest,
    MetatileBehavior_IsSlideEast,
    MetatileBehavior_IsWaterfall,
    MetatileBehavior_IsSecretBaseJumpMat,
    MetatileBehavior_IsSecretBaseSpinMat,
    MetatileBehavior_IsMuddySlope,
};

static void CopyDoorTilesToVram(const void *src)
{
    CpuFastSet(src, (void *)(VRAM + 0x7F00), 0x40);
}

static void door_build_blockdef(u16 *a, u16 b, const u8 *c)
{
    int i;
    u16 unk;

    for (i = 0; i < 4; i++)
    {
        unk = *(c++) << 12;
        a[i] = unk | (b + i);
    }
    for (; i < 8; i++)
    {
        unk = *(c++) << 12;
        a[i] = unk;
    }
}

static void DrawCurrentDoorAnimFrame(u32 x, u32 y, const u8 *c)
{
    u16 arr[8];

    door_build_blockdef(arr, 0x3F8, c);
    DrawDoorMetatileAt(x, y - 1, arr);
    door_build_blockdef(arr, 0x3FC, c + 4);
    DrawDoorMetatileAt(x, y, arr);
}

static void DrawClosedDoorTiles(u32 x, u32 y)
{
    CurrentMapDrawMetatileAt(x, y - 1);
    CurrentMapDrawMetatileAt(x, y);
}

static void DrawDoor(const struct DoorGraphics *gfx, const struct DoorAnimFrame *frame, u32 x, u32 y)
{
    if (frame->offset == 0xFFFF)
        DrawClosedDoorTiles(x, y);
    else
    {
        CopyDoorTilesToVram(gfx->tiles + frame->offset);
        DrawCurrentDoorAnimFrame(x, y, gfx->palette);
    }
}

enum
{
    TD_FRAMELIST = 0,
    TD_GFX = 2,
    TD_FRAME = 4,
    TD_COUNTER,
    TD_X,
    TD_Y
};

static bool32 AnimateDoorFrame(struct DoorGraphics *gfx, struct DoorAnimFrame *frames, s16 *taskData)
{
    if (taskData[TD_COUNTER] == 0)
        DrawDoor(gfx, &frames[taskData[TD_FRAME]], taskData[TD_X], taskData[TD_Y]);
    if (taskData[TD_COUNTER] == frames[taskData[TD_FRAME]].time)
    {
        taskData[TD_COUNTER] = 0;
        taskData[TD_FRAME]++;
        if (frames[taskData[TD_FRAME]].time == 0)
            return FALSE;
        else
            return TRUE;
    }
    taskData[TD_COUNTER]++;
    return TRUE;
}

static void Task_AnimateDoor(u8 taskId)
{
    u16 *taskData = gTasks[taskId].data;
    struct DoorAnimFrame *frames = (struct DoorAnimFrame *)(taskData[TD_FRAMELIST] << 16 | taskData[TD_FRAMELIST + 1]);
    struct DoorGraphics *gfx = (struct DoorGraphics *)(taskData[TD_GFX] << 16 | taskData[TD_GFX + 1]);

    if (AnimateDoorFrame(gfx, frames, taskData) == FALSE)
        DestroyTask(taskId);
}

static const struct DoorAnimFrame *GetLastDoorFrame(const struct DoorAnimFrame *frame, const void *unused)
{
    while (frame->time != 0)
        frame++;
    return frame - 1;
}

static const struct DoorGraphics *GetDoorGraphics(const struct DoorGraphics *gfx, u16 metatileNum)
{
    while (gfx->tiles != NULL)
    {
        if (gfx->metatileNum == metatileNum)
            return gfx;
        gfx++;
    }
    return NULL;
}

static s8 StartDoorAnimationTask(const struct DoorGraphics *gfx, const struct DoorAnimFrame *frames, u32 x, u32 y)
{
    if (FuncIsActiveTask(Task_AnimateDoor) == TRUE)
        return -1;
    else
    {
        u8 taskId = CreateTask(Task_AnimateDoor, 0x50);
        s16 *taskData = gTasks[taskId].data;

        taskData[TD_X] = x;
        taskData[TD_Y] = y;

        taskData[TD_FRAMELIST + 1] = (u32)frames;
        taskData[TD_FRAMELIST] = (u32)frames >> 16;

        taskData[TD_GFX + 1] = (u32)gfx;
        taskData[TD_GFX] = (u32)gfx >> 16;

        return taskId;
    }
}

static void DrawClosedDoor(const struct DoorGraphics *gfx, u32 x, u32 y)
{
    DrawClosedDoorTiles(x, y);
}

static void DrawOpenedDoor(const struct DoorGraphics *gfx, u32 x, u32 y)
{
    gfx = GetDoorGraphics(gfx, MapGridGetMetatileIdAt(x, y));
    if (gfx != NULL)
        DrawDoor(gfx, GetLastDoorFrame(gDoorOpenAnimFrames, gDoorOpenAnimFrames), x, y);
}

static s8 StartDoorOpenAnimation(const struct DoorGraphics *gfx, u32 x, u32 y)
{
    gfx = GetDoorGraphics(gfx, MapGridGetMetatileIdAt(x, y));
    if (gfx == NULL)
        return -1;
    else
        return StartDoorAnimationTask(gfx, gDoorOpenAnimFrames, x, y);
}

static s8 StartDoorCloseAnimation(const struct DoorGraphics *gfx, u32 x, u32 y)
{
    gfx = GetDoorGraphics(gfx, MapGridGetMetatileIdAt(x, y));
    if (gfx == NULL)
        return -1;
    else
        return StartDoorAnimationTask(gfx, gDoorCloseAnimFrames, x, y);
}

static s8 cur_mapdata_get_door_x2_at(const struct DoorGraphics *gfx, u32 x, u32 y)
{
    gfx = GetDoorGraphics(gfx, MapGridGetMetatileIdAt(x, y));
    if (gfx == NULL)
        return -1;
    else
        return gfx->sound;
}

void FieldAnimateDoorOpenDuplicate(u32 x, u32 y)
{
    StartDoorOpenAnimation(gDoorAnimGraphicsTable, x, y);
}

void FieldSetDoorOpened(u32 x, u32 y)
{
    if (MetatileBehavior_IsDoor(MapGridGetMetatileBehaviorAt(x, y)))
        DrawOpenedDoor(gDoorAnimGraphicsTable, x, y);
}

void FieldSetDoorClosed(u32 x, u32 y)
{
    if (MetatileBehavior_IsDoor(MapGridGetMetatileBehaviorAt(x, y)))
        DrawClosedDoor(gDoorAnimGraphicsTable, x, y);
}

s8 FieldAnimateDoorClose(u32 x, u32 y)
{
    if (!MetatileBehavior_IsDoor(MapGridGetMetatileBehaviorAt(x, y)))
        return -1;
    else
        return StartDoorCloseAnimation(gDoorAnimGraphicsTable, x, y);
}

s8 FieldAnimateDoorOpen(u32 x, u32 y)
{
    if (!MetatileBehavior_IsDoor(MapGridGetMetatileBehaviorAt(x, y)))
        return -1;
    else
        return StartDoorOpenAnimation(gDoorAnimGraphicsTable, x, y);
}

bool8 FieldIsDoorAnimationRunning(void)
{
    return FuncIsActiveTask(Task_AnimateDoor);
}

u32 GetDoorSoundEffect(u32 x, u32 y)
{
    if (cur_mapdata_get_door_x2_at(gDoorAnimGraphicsTable, x, y) == 0)
        return SE_DOOR;
    else
        return SE_SLIDING_DOOR;
}
