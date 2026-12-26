#include "global.h"
#include "fieldmap.h"
#include "palette.h"
#include "overworld.h"
#include "script.h"
#include "secret_base.h"
#include "tv.h"
#include "constants/metatile_behaviors.h"

struct ConnectionFlags
{
    u8 south:1;
    u8 north:1;
    u8 west:1;
    u8 east:1;
};

struct Coords32
{
    s32 x;
    s32 y;
};

EWRAM_DATA static u16 gBackupMapData[MAX_MAP_DATA_SIZE] = {0};
EWRAM_DATA struct MapHeader gMapHeader = {0};
EWRAM_DATA struct Camera gCamera = {0};
EWRAM_DATA static struct ConnectionFlags gMapConnectionFlags = {0};

struct BackupMapLayout gBackupMapLayout;

static const struct ConnectionFlags sDummyConnectionFlags = {0};

#define TILE_ATTRIBUTES(unused, surfable, wildEncounter) (((wildEncounter) ? 1 : 0) | ((surfable) ? 2 : 0) | ((unused) ? 4 : 0))

const u8 sTileBitAttributes[MB_UNUSED_EF + 1] =
{
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_NORMAL
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_WALL
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_TALL_GRASS
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_LONG_GRASS
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_04
    TILE_ATTRIBUTES(FALSE, FALSE, TRUE),  // MB_UNUSED_05
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_UNUSED_DEEP_SAND
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SHORT_GRASS
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_UNUSED_CAVE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_LONG_GRASS_SOUTH_EDGE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_NO_RUNNING
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_INDOOR_ENCOUNTER
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_MOUNTAIN_TOP
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_GLITTER_MATTTLE_PYRAMID_WARP
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_MOSSDEEP_GYM_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_MT_PYRE_HOLE
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_POND_WATER
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_SEMI_DEEP_WATER
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_UNUSED_DEEP_WATER
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_WATERFALL
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_SOOTOPOLIS_DEEP_WATER
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_OCEAN_WATER
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PUDDLE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SHALLOW_WATER
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_SOOTOPOLIS_DEEP_WATER
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_NO_SURFACING
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_SOOTOPOLIS_DEEP_WATER_2
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_STAIRS_OUTSIDE_ABANDONED_SHIP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SHOAL_CAVE_ENTRANCE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_1D
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_1E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_1F
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ICE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SAND
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_SEAWEED
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_23
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_ASHGRASS
    TILE_ATTRIBUTES(TRUE, FALSE, TRUE),   // MB_FOOTPRINTS
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_THIN_ICE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_CRACKED_ICE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_HOT_SPRINGS
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_LAVARIDGE_GYM_B1F_WARP
    TILE_ATTRIBUTES(TRUE, TRUE, TRUE),    // MB_SEAWEED_NO_SURFACING
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_REFLECTION_UNDER_BRIDGE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_2C
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_2D
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_2E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_2F
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_EAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_WEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_NORTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_SOUTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_NORTHEAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_NORTHWEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_SOUTHEAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_SOUTHWEST
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_JUMP_EAST
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_JUMP_WEST
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_JUMP_NORTH
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_JUMP_SOUTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_JUMP_NORTHEAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_JUMP_NORTHWEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_JUMP_SOUTHEAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_JUMP_SOUTHWEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_WALK_EAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_WALK_WEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_WALK_NORTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_WALK_SOUTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SLIDE_EAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SLIDE_WEST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SLIDE_NORTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SLIDE_SOUTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_TRICK_HOUSE_PUZZLE_8_FLOOR
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_49
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_4A
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_4B
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_4C
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_4D
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_4E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_4F
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_UNUSED_EASTWARD_CURRENT
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_WESTWARD_CURRENT
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_NORTHWARD_CURRENT
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_SOUTHWARD_CURRENT
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_54
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_55
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_56
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_57
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_58
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_59
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5A
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5B
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5C
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5D
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_5F
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_NON_ANIMATED_DOOR
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_LADDER
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_EAST_ARROW_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_WEST_ARROW_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_NORTH_ARROW_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SOUTH_ARROW_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_CRACKED_FLOOR_HOLE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_AQUA_HIDEOUT_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_LAVARIDGE_GYM_1F_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ANIMATED_DOOR
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UP_ESCALATOR
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_DOWN_ESCALATOR
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_WATER_DOOR
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_WATER_SOUTH_ARROW_WARP
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_DEEP_SOUTH_WARP
    TILE_ATTRIBUTES(TRUE, TRUE, FALSE),   // MB_UNUSED_6F
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_WARP_OR_BRIDGE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_UNUSED_71
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ROUTE120_NORTH_BRIDGE_1
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ROUTE120_NORTH_BRIDGE_2
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PACIFIDLOG_VERTICAL_LOG_1
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PACIFIDLOG_VERTICAL_LOG_2
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PACIFIDLOG_HORIZONTAL_LOG_1
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PACIFIDLOG_HORIZONTAL_LOG_2
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_FORTREE_BRIDGE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_79
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROUTE120_SOUTH_BRIDGE_1
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROUTE120_SOUTH_BRIDGE_2
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROUTE120_NORTH_BRIDGE_3
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROUTE120_NORTH_BRIDGE_4
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_7E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROUTE110_BRIDGE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_COUNTER
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_81
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_82
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_PC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_LINK_BATTLE_RECORDS
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_REGION_MAP
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_TELEVISION
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_POKEBLOCK_FEEDER
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_88
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SLOT_MACHINE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_ROULETTE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_CLOSED_SOOTOPOLIS_DOOR
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_TRICK_HOUSE_PUZZLE_DOOR
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_PETALBURG_GYM_DOOR
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_RUNNING_SHOES_MANUAL
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_QUESTIONNAIRE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_RED_CAVE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_RED_CAVE_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_BROWN_CAVE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_BROWN_CAVE_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_YELLOW_CAVE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_YELLOW_CAVE_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_TREE_1
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_TREE_1_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_SHRUB
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_SHRUB_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_BLUE_CAVE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_BLUE_CAVE_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_TREE_2
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SPOT_TREE_2_OPEN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_9E
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_9F
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_BERRY_TREE_SOIL
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A1
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A2
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A3
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A4
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A5
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A6
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A7
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A8
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_A9
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AA
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AB
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AD
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_AF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_PC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_RECORD_MIXING_SECRET_BASE_PC
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_UNUSED
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_BLOCK_DECORATION
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_DECORATION
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_LARGE_MAT_EDGE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_B6
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_NORTH_WALL
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_BALLOON
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_IMPASSABLE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_GLITTER_MAT
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_JUMP_MAT
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_SPIN_MAT
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_MUSIC_NOTE_MAT
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_BREAKABLE_DOOR
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SECRET_BASE_SAND_ORNAMENT
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_SOUTH_AND_NORTH
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_IMPASSABLE_WEST_AND_EAST
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_HOLE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_LARGE_MAT_CENTER
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_SECRET_BASE_SHIELD_OR_TOY_TV
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_PLAYER_ROOM_PC_ON
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_C6
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_C7
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_C8
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_C9
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CA
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CB
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CD
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_CF
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_MUDDY_SLOPE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_BUMPY_SLOPE
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_CRACKED_FLOOR
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ISOLATED_VERTICAL_RAIL
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_ISOLATED_HORIZONTAL_RAIL
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_VERTICAL_RAIL
    TILE_ATTRIBUTES(TRUE, FALSE, FALSE),  // MB_HORIZONTAL_RAIL
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_D7
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_D8
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_D9
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DA
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DB
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DD
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_DF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_PICTURE_BOOK_SHELF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_BOOKSHELF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_POKEMON_CENTER_BOOKSHELF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_VASE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_TRASH_CAN
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_SHOP_SHELF
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_BLUEPRINT
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_E7
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_E8
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_E9
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_EA
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_EB
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_EC
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_ED
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE), // MB_UNUSED_EE
    TILE_ATTRIBUTES(FALSE, FALSE, FALSE)  // MB_UNUSED_EF
};


static void InitMapLayoutData(struct MapHeader *mapHeader);
static void InitBackupMapLayoutData(const u16 *map, u16 width, u16 height);
static void FillSouthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillNorthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillWestConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void FillEastConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset);
static void InitBackupMapLayoutConnections(struct MapHeader *mapHeader);
static void LoadSavedMapView(void);
static const struct MapConnection *GetIncomingConnection(u8 direction, int x, int y);
static bool8 IsPosInIncomingConnectingMap(u8 direction, int x, int y, const struct MapConnection *connection);
static bool8 IsCoordInIncomingConnectingMap(int coord, int srcMax, int destMax, int offset);

#define GetBorderBlockAt(x, y)({                                                                   \
    u16 block;                                                                                     \
    int i;                                                                                         \
    UNUSED const u16 *border = gMapHeader.mapLayout->border; /* Read again below */                \
                                                                                                   \
    i = (x + 1) & 1;                                                                               \
    i += ((y + 1) & 1) * 2;                                                                        \
                                                                                                   \
    block = gMapHeader.mapLayout->border[i] | MAPGRID_COLLISION_MASK;                              \
})

#define AreCoordsWithinMapGridBounds(x, y) (x >= 0 && x < gBackupMapLayout.width && y >= 0 && y < gBackupMapLayout.height)

#define GetMapGridBlockAt(x, y) (AreCoordsWithinMapGridBounds(x, y) ? gBackupMapLayout.map[x + gBackupMapLayout.width * y] : GetBorderBlockAt(x, y))

const struct MapHeader *const GetMapHeaderFromConnection(const struct MapConnection *connection)
{
    return Overworld_GetMapHeaderByGroupAndId(connection->mapGroup, connection->mapNum);
}

void InitMap(void)
{
    InitMapLayoutData(&gMapHeader);
    SetOccupiedSecretBaseEntranceMetatiles(gMapHeader.events);
    RunOnLoadMapScript();
}

void InitMapFromSavedGame(void)
{
    InitMapLayoutData(&gMapHeader);
    InitSecretBaseAppearance(FALSE);
    SetOccupiedSecretBaseEntranceMetatiles(gMapHeader.events);
    LoadSavedMapView();
    RunOnLoadMapScript();
    UpdateTVScreensOnMap(gBackupMapLayout.width, gBackupMapLayout.height);
}

static void InitMapLayoutData(struct MapHeader *mapHeader)
{
    struct MapLayout const *mapLayout;
    int width;
    int height;
    mapLayout = mapHeader->mapLayout;
    CpuFastFill16(MAPGRID_UNDEFINED, gBackupMapData, sizeof(gBackupMapData));
    gBackupMapLayout.map = gBackupMapData;
    width = mapLayout->width + MAP_OFFSET_W;
    gBackupMapLayout.width = width;
    height = mapLayout->height + MAP_OFFSET_H;
    gBackupMapLayout.height = height;
    if (width * height <= MAX_MAP_DATA_SIZE)
    {
        InitBackupMapLayoutData(mapLayout->map, mapLayout->width, mapLayout->height);
        InitBackupMapLayoutConnections(mapHeader);
    }
}

static void InitBackupMapLayoutData(const u16 *map, u16 width, u16 height)
{
    u16 *dest;
    int y;
    dest = gBackupMapLayout.map;
    dest += gBackupMapLayout.width * 7 + MAP_OFFSET;
    for (y = 0; y < height; y++)
    {
        CpuCopy16(map, dest, width * 2);
        dest += width + MAP_OFFSET_W;
        map += width;
    }
}

static void InitBackupMapLayoutConnections(struct MapHeader *mapHeader)
{
    int count = mapHeader->connections->count;
    const struct MapConnection *connection = mapHeader->connections->connections;
    int i;

    gMapConnectionFlags = sDummyConnectionFlags;
    for (i = 0; i < count; i++, connection++)
    {
        struct MapHeader const *cMap = GetMapHeaderFromConnection(connection);
        u32 offset = connection->offset;

        switch (connection->direction)
        {
        case CONNECTION_SOUTH:
            FillSouthConnection(mapHeader, cMap, offset);
            gMapConnectionFlags.south = TRUE;
            break;
        case CONNECTION_NORTH:
            FillNorthConnection(mapHeader, cMap, offset);
            gMapConnectionFlags.north = TRUE;
            break;
        case CONNECTION_WEST:
            FillWestConnection(mapHeader, cMap, offset);
            gMapConnectionFlags.west = TRUE;
            break;
        case CONNECTION_EAST:
            FillEastConnection(mapHeader, cMap, offset);
            gMapConnectionFlags.east = TRUE;
            break;
        }
    }
}

static void FillConnection(int x, int y, struct MapHeader const *connectedMapHeader, int x2, int y2, int width, int height)
{
    int i;
    const u16 *src;
    u16 *dest;
    int mapWidth;

    mapWidth = connectedMapHeader->mapLayout->width;
    src = &connectedMapHeader->mapLayout->map[mapWidth * y2 + x2];
    dest = &gBackupMapLayout.map[gBackupMapLayout.width * y + x];

    for (i = 0; i < height; i++)
    {
        CpuCopy16(src, dest, width * 2);
        dest += gBackupMapLayout.width;
        src += mapWidth;
    }
}

static void FillSouthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x, y;
    int x2;
    int width;
    int cWidth;

    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        x = offset + MAP_OFFSET;
        y = mapHeader->mapLayout->height + MAP_OFFSET;
        if (x < 0)
        {
            x2 = -x;
            x += cWidth;
            if (x < gBackupMapLayout.width)
                width = x;
            else
                width = gBackupMapLayout.width;
            x = 0;
        }
        else
        {
            x2 = 0;
            if (x + cWidth < gBackupMapLayout.width)
                width = cWidth;
            else
                width = gBackupMapLayout.width - x;
        }
        FillConnection(
            x, y,
            connectedMapHeader,
            x2, /*y2*/ 0,
            width, /*height*/ MAP_OFFSET);
    }
}

static void FillNorthConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x;
    int x2, y2;
    int width;
    int cWidth, cHeight;

    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        cHeight = connectedMapHeader->mapLayout->height;
        x = offset + MAP_OFFSET;
        y2 = cHeight - MAP_OFFSET;
        if (x < 0)
        {
            x2 = -x;
            x += cWidth;
            if (x < gBackupMapLayout.width)
                width = x;
            else
                width = gBackupMapLayout.width;
            x = 0;
        }
        else
        {
            x2 = 0;
            if (x + cWidth < gBackupMapLayout.width)
                width = cWidth;
            else
                width = gBackupMapLayout.width - x;
        }

        FillConnection(
            x, /*y*/ 0,
            connectedMapHeader,
            x2, y2,
            width, /*height*/ 7);

    }
}


static void FillWestConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int y;
    int x2, y2;
    int height;
    int cWidth, cHeight;
    if (connectedMapHeader)
    {
        cWidth = connectedMapHeader->mapLayout->width;
        cHeight = connectedMapHeader->mapLayout->height;
        y = offset + MAP_OFFSET;
        x2 = cWidth - MAP_OFFSET;
        if (y < 0)
        {
            y2 = -y;
            if (y + cHeight < gBackupMapLayout.height)
                height = y + cHeight;
            else
                height = gBackupMapLayout.height;
            y = 0;
        }
        else
        {
            y2 = 0;
            if (y + cHeight < gBackupMapLayout.height)
                height = cHeight;
            else
                height = gBackupMapLayout.height - y;
        }

        FillConnection(
            /*x*/ 0, y,
            connectedMapHeader,
            x2, y2,
            /*width*/ MAP_OFFSET, height);
    }
}

static void FillEastConnection(struct MapHeader const *mapHeader, struct MapHeader const *connectedMapHeader, s32 offset)
{
    int x, y;
    int y2;
    int height;
    int cHeight;
    if (connectedMapHeader)
    {
        cHeight = connectedMapHeader->mapLayout->height;
        x = mapHeader->mapLayout->width + MAP_OFFSET;
        y = offset + MAP_OFFSET;
        if (y < 0)
        {
            y2 = -y;
            if (y + cHeight < gBackupMapLayout.height)
                height = y + cHeight;
            else
                height = gBackupMapLayout.height;
            y = 0;
        }
        else
        {
            y2 = 0;
            if (y + cHeight < gBackupMapLayout.height)
                height = cHeight;
            else
                height = gBackupMapLayout.height - y;
        }

        FillConnection(
            x, y,
            connectedMapHeader,
            /*x2*/ 0, y2,
            /*width*/ MAP_OFFSET + 1, height);
    }
}

u8 MapGridGetElevationAt(int x, int y)
{
    u16 block = GetMapGridBlockAt(x, y);

    if (block == MAPGRID_UNDEFINED)
        return 0;

    return block >> MAPGRID_ELEVATION_SHIFT;
}

u8 MapGridGetCollisionAt(int x, int y)
{
    u16 block = GetMapGridBlockAt(x, y);

    if (block == MAPGRID_UNDEFINED)
        return TRUE;

    return (block & MAPGRID_COLLISION_MASK) >> MAPGRID_COLLISION_SHIFT;
}

u32 MapGridGetMetatileIdAt(int x, int y)
{
    u16 block = GetMapGridBlockAt(x, y);

    if (block == MAPGRID_UNDEFINED)
        return GetBorderBlockAt(x, y) & MAPGRID_METATILE_ID_MASK;

    return block & MAPGRID_METATILE_ID_MASK;
}

u32 MapGridGetMetatileBehaviorAt(int x, int y)
{
    u16 metatile = MapGridGetMetatileIdAt(x, y);
    return GetMetatileAttributesById(metatile) & METATILE_ATTR_BEHAVIOR_MASK;
}

u8 MapGridGetMetatileLayerTypeAt(int x, int y)
{
    u16 metatile = MapGridGetMetatileIdAt(x, y);
    return (GetMetatileAttributesById(metatile) & METATILE_ATTR_LAYER_MASK) >> METATILE_ATTR_LAYER_SHIFT;
}

void MapGridSetMetatileIdAt(int x, int y, u16 metatile)
{
    int i;
    if (AreCoordsWithinMapGridBounds(x, y))
    {
        i = x + y * gBackupMapLayout.width;
        gBackupMapLayout.map[i] = (gBackupMapLayout.map[i] & MAPGRID_ELEVATION_MASK) | (metatile & ~MAPGRID_ELEVATION_MASK);
    }
}

void MapGridSetMetatileEntryAt(int x, int y, u16 metatile)
{
    int i;
    if (AreCoordsWithinMapGridBounds(x, y))
    {
        i = x + gBackupMapLayout.width * y;
        gBackupMapLayout.map[i] = metatile;
    }
}

u16 GetMetatileAttributesById(u16 metatile)
{
    const u16 *attributes;
    if (metatile < NUM_METATILES_IN_PRIMARY)
    {
        attributes = gMapHeader.mapLayout->primaryTileset->metatileAttributes;
        return attributes[metatile];
    }
    else if (metatile < NUM_METATILES_TOTAL)
    {
        attributes = gMapHeader.mapLayout->secondaryTileset->metatileAttributes;
        return attributes[metatile - NUM_METATILES_IN_PRIMARY];
    }
    else
    {
        return MB_INVALID;
    }
}

void SaveMapView(void)
{
    int i, j;
    int x, y;
    u16 *mapView;
    int width;
    mapView = gSaveBlock1.mapView;
    width = gBackupMapLayout.width;
    x = gSaveBlock1.pos.x;
    y = gSaveBlock1.pos.y;
    for (i = y; i < y + MAP_OFFSET_H; i++)
    {
        for (j = x; j < x + MAP_OFFSET_W; j++)
            *mapView++ = gBackupMapData[width * i + j];
    }
}

static bool32 SavedMapViewIsEmpty(void)
{
    u16 i;
    u32 marker = 0;

#ifndef UBFIX
    // BUG: This loop extends past the bounds of the mapView array. Its size is only 0x100.
    for (i = 0; i < 0x200; i++)
#else
    for (i = 0; i < ARRAY_COUNT(gSaveBlock1.mapView); i++)
#endif
        marker |= gSaveBlock1.mapView[i];

    if (marker == 0)
        return TRUE;

    return FALSE;
}

static void ClearSavedMapView(void)
{
    CpuFill16(0, gSaveBlock1.mapView, sizeof(gSaveBlock1.mapView));
}

static void LoadSavedMapView(void)
{
    int i, j;
    int x, y;
    u16 *mapView;
    int width;
    mapView = gSaveBlock1.mapView;
    if (!SavedMapViewIsEmpty())
    {
        width = gBackupMapLayout.width;
        x = gSaveBlock1.pos.x;
        y = gSaveBlock1.pos.y;
        for (i = y; i < y + MAP_OFFSET_H; i++)
        {
            for (j = x; j < x + MAP_OFFSET_W; j++)
                gBackupMapData[width * i + j] = *mapView++;
        }
        ClearSavedMapView();
    }
}

static void MoveMapViewToBackup(u8 direction)
{
    u16 *mapView;
    int width;
    int x0, y0;
    int x2, y2;
    u16 *src, *dest;
    int srci, desti;
    int r9, r8;
    int x, y;
    int i, j;
    mapView = gSaveBlock1.mapView;
    width = gBackupMapLayout.width;
    r9 = 0;
    r8 = 0;
    x0 = gSaveBlock1.pos.x;
    y0 = gSaveBlock1.pos.y;
    x2 = MAP_OFFSET_W;
    y2 = MAP_OFFSET_H;
    switch (direction)
    {
    case CONNECTION_NORTH:
        y0 += 1;
        y2 = MAP_OFFSET_H - 1;
        break;
    case CONNECTION_SOUTH:
        r8 = 1;
        y2 = MAP_OFFSET_H - 1;
        break;
    case CONNECTION_WEST:
        x0 += 1;
        x2 = MAP_OFFSET_W - 1;
        break;
    case CONNECTION_EAST:
        r9 = 1;
        x2 = MAP_OFFSET_W - 1;
        break;
    }
    for (y = 0; y < y2; y++)
    {
        i = 0;
        j = 0;
        for (x = 0; x < x2; x++)
        {
            desti = width * (y + y0);
            srci = (y + r8) * MAP_OFFSET_W + r9;
            src = &mapView[srci + i];
            dest = &gBackupMapData[x0 + desti + j];
            *dest = *src;
            i++;
            j++;
        }
    }
    ClearSavedMapView();
}

int GetMapBorderIdAt(int x, int y)
{
    if (GetMapGridBlockAt(x, y) == MAPGRID_UNDEFINED)
        return CONNECTION_INVALID;

    if (x >= (gBackupMapLayout.width - (MAP_OFFSET + 1)))
    {
        if (!gMapConnectionFlags.east)
            return CONNECTION_INVALID;

        return CONNECTION_EAST;
    }
    else if (x < MAP_OFFSET)
    {
        if (!gMapConnectionFlags.west)
            return CONNECTION_INVALID;

        return CONNECTION_WEST;
    }
    else if (y >= (gBackupMapLayout.height - MAP_OFFSET))
    {
        if (!gMapConnectionFlags.south)
            return CONNECTION_INVALID;

        return CONNECTION_SOUTH;
    }
    else if (y < MAP_OFFSET)
    {
        if (!gMapConnectionFlags.north)
            return CONNECTION_INVALID;

        return CONNECTION_NORTH;
    }
    else
    {
        return CONNECTION_NONE;
    }
}

int GetPostCameraMoveMapBorderId(int x, int y)
{
    return GetMapBorderIdAt(gSaveBlock1.pos.x + MAP_OFFSET + x, gSaveBlock1.pos.y + MAP_OFFSET + y);
}

bool32 CanCameraMoveInDirection(int direction)
{
    int x, y;
    x = gSaveBlock1.pos.x + MAP_OFFSET + gDirectionToVectors[direction].x;
    y = gSaveBlock1.pos.y + MAP_OFFSET + gDirectionToVectors[direction].y;

    if (GetMapBorderIdAt(x, y) == CONNECTION_INVALID)
        return FALSE;

    return TRUE;
}

static void SetPositionFromConnection(const struct MapConnection *connection, int direction, int x, int y)
{
    const struct MapHeader *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (direction)
    {
    case CONNECTION_EAST:
        gSaveBlock1.pos.x = -x;
        gSaveBlock1.pos.y -= connection->offset;
        break;
    case CONNECTION_WEST:
        gSaveBlock1.pos.x = mapHeader->mapLayout->width;
        gSaveBlock1.pos.y -= connection->offset;
        break;
    case CONNECTION_SOUTH:
        gSaveBlock1.pos.x -= connection->offset;
        gSaveBlock1.pos.y = -y;
        break;
    case CONNECTION_NORTH:
        gSaveBlock1.pos.x -= connection->offset;
        gSaveBlock1.pos.y = mapHeader->mapLayout->height;
        break;
    }
}

bool8 CameraMove(int x, int y)
{
    int direction;
    const struct MapConnection *connection;
    int old_x, old_y;
    gCamera.active = FALSE;
    direction = GetPostCameraMoveMapBorderId(x, y);
    if (direction == CONNECTION_NONE || direction == CONNECTION_INVALID)
    {
        gSaveBlock1.pos.x += x;
        gSaveBlock1.pos.y += y;
    }
    else
    {
        SaveMapView();
        old_x = gSaveBlock1.pos.x;
        old_y = gSaveBlock1.pos.y;
        connection = GetIncomingConnection(direction, gSaveBlock1.pos.x, gSaveBlock1.pos.y);
        SetPositionFromConnection(connection, direction, x, y);
        LoadMapFromCameraTransition(connection->mapGroup, connection->mapNum);
        gCamera.active = TRUE;
        gCamera.x = old_x - gSaveBlock1.pos.x;
        gCamera.y = old_y - gSaveBlock1.pos.y;
        gSaveBlock1.pos.x += x;
        gSaveBlock1.pos.y += y;
        MoveMapViewToBackup(direction);
    }
    return gCamera.active;
}

static const struct MapConnection *GetIncomingConnection(u8 direction, int x, int y)
{
    int count;
    int i;
    const struct MapConnection *connection;
    const struct MapConnections *connections = gMapHeader.connections;

#ifdef UBFIX // UB: Multiple possible null dereferences
    if (connections == NULL || connections->connections == NULL)
        return NULL;
#endif
    count = connections->count;
    connection = connections->connections;
    for (i = 0; i < count; i++, connection++)
    {
        if (connection->direction == direction && IsPosInIncomingConnectingMap(direction, x, y, connection) == TRUE)
            return connection;
    }
    return NULL;
}

static bool8 IsPosInIncomingConnectingMap(u8 direction, int x, int y, const struct MapConnection *connection)
{
    const struct MapHeader *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (direction)
    {
    case CONNECTION_SOUTH:
    case CONNECTION_NORTH:
        return IsCoordInIncomingConnectingMap(x, gMapHeader.mapLayout->width, mapHeader->mapLayout->width, connection->offset);
    case CONNECTION_WEST:
    case CONNECTION_EAST:
        return IsCoordInIncomingConnectingMap(y, gMapHeader.mapLayout->height, mapHeader->mapLayout->height, connection->offset);
    }
    return FALSE;
}

static bool8 IsCoordInIncomingConnectingMap(int coord, int srcMax, int destMax, int offset)
{
    int offset2;
    offset2 = offset;

    if (offset2 < 0)
        offset2 = 0;

    if (destMax + offset < srcMax)
        srcMax = destMax + offset;

    if (offset2 <= coord && coord <= srcMax)
        return TRUE;

    return FALSE;
}

static int IsCoordInConnectingMap(int coord, int max)
{
    if (coord >= 0 && coord < max)
        return TRUE;

    return FALSE;
}

static int IsPosInConnectingMap(const struct MapConnection *connection, int x, int y)
{
    const struct MapHeader *mapHeader;
    mapHeader = GetMapHeaderFromConnection(connection);
    switch (connection->direction)
    {
    case CONNECTION_SOUTH:
    case CONNECTION_NORTH:
        return IsCoordInConnectingMap(x - connection->offset, mapHeader->mapLayout->width);
    case CONNECTION_WEST:
    case CONNECTION_EAST:
        return IsCoordInConnectingMap(y - connection->offset, mapHeader->mapLayout->height);
    }
    return FALSE;
}

const struct MapConnection *GetMapConnectionAtPos(s16 x, s16 y)
{
    int count;
    const struct MapConnection *connection;
    int i;
    u8 direction;
    if (!gMapHeader.connections)
    {
        return NULL;
    }
    else
    {
        count = gMapHeader.connections->count;
        connection = gMapHeader.connections->connections;
        for (i = 0; i < count; i++, connection++)
        {
            direction = connection->direction;
            if ((direction == CONNECTION_DIVE || direction == CONNECTION_EMERGE)
             || (direction == CONNECTION_NORTH && y > MAP_OFFSET - 1)
             || (direction == CONNECTION_SOUTH && y < gMapHeader.mapLayout->height + MAP_OFFSET)
             || (direction == CONNECTION_WEST && x > MAP_OFFSET - 1)
             || (direction == CONNECTION_EAST && x < gMapHeader.mapLayout->width + MAP_OFFSET))
            {
                continue;
            }
            if (IsPosInConnectingMap(connection, x - MAP_OFFSET, y - MAP_OFFSET) == TRUE)
            {
                return connection;
            }
        }
    }
    return NULL;
}

void SetCameraFocusCoords(u16 x, u16 y)
{
    gSaveBlock1.pos.x = x - MAP_OFFSET;
    gSaveBlock1.pos.y = y - MAP_OFFSET;
}

void GetCameraFocusCoords(u16 *x, u16 *y)
{
    *x = gSaveBlock1.pos.x + MAP_OFFSET;
    *y = gSaveBlock1.pos.y + MAP_OFFSET;
}

static UNUSED void SetCameraCoords(u16 x, u16 y)
{
    gSaveBlock1.pos.x = x;
    gSaveBlock1.pos.y = y;
}

void GetCameraCoords(u16 *x, u16 *y)
{
    *x = gSaveBlock1.pos.x;
    *y = gSaveBlock1.pos.y;
}

static void CopyTilesetToVram(const struct Tileset *tileset, void *dest)
{
    if (tileset)
    {
        if (!tileset->isCompressed)
            CpuFastCopy(tileset->tiles, dest, 512 * TILE_SIZE_4BPP); // Number of primary and secondary tiles are assumed to be the same
        else
            LZ77UnCompVram(tileset->tiles, dest);
    }
}

static void LoadTilesetPalette(const struct Tileset *tileset, int destOffset, int size)
{
    if (tileset)
    {
        if (tileset->isSecondary == FALSE)
        {
            u16 black = RGB_BLACK;
            LoadPalette(&black, destOffset, PLTT_SIZEOF(1));
            LoadPalette(tileset->palettes[0] + 1, destOffset + 1, size - PLTT_SIZEOF(1));
        }
        else if (tileset->isSecondary == TRUE)
        {
            LoadPalette(tileset->palettes[NUM_PALS_IN_PRIMARY], destOffset, size);
        }
        else
        {
            LZ77UnCompVram(tileset->palettes, (void*)EWRAM);
            LoadPalette((void*)EWRAM, destOffset, size);
        }
    }
}

void CopyPrimaryTilesetToVram(const struct MapLayout *mapLayout)
{
    void *dest = (void*)(BG_VRAM);
    CopyTilesetToVram(mapLayout->primaryTileset, dest);
}

void CopySecondaryTilesetToVram(const struct MapLayout *mapLayout)
{
    void *dest = (void*)(BG_VRAM + NUM_TILES_IN_PRIMARY * TILE_SIZE_4BPP);
    CopyTilesetToVram(mapLayout->secondaryTileset, dest);
}

static void LoadPrimaryTilesetPalette(const struct MapLayout *mapLayout)
{
    LoadTilesetPalette(mapLayout->primaryTileset, BG_PLTT_ID(0), NUM_PALS_IN_PRIMARY * PLTT_SIZE_4BPP);
}

void LoadSecondaryTilesetPalette(const struct MapLayout *mapLayout)
{
    LoadTilesetPalette(mapLayout->secondaryTileset, BG_PLTT_ID(NUM_PALS_IN_PRIMARY), (NUM_PALS_TOTAL - NUM_PALS_IN_PRIMARY) * PLTT_SIZE_4BPP);
}

void CopyMapTilesetsToVram(const struct MapLayout *mapLayout)
{
    if (mapLayout)
    {
        CopyPrimaryTilesetToVram(mapLayout);
        CopySecondaryTilesetToVram(mapLayout);
    }
}

void LoadMapTilesetPalettes(const struct MapLayout *mapLayout)
{
    if (mapLayout)
    {
        LoadPrimaryTilesetPalette(mapLayout);
        LoadSecondaryTilesetPalette(mapLayout);
    }
}
