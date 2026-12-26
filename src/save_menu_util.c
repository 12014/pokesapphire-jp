#include "global.h"
#include "save_menu_util.h"
#include "event_data.h"
#include "menu.h"
#include "pokedex.h"
#include "region_map.h"
#include "string_util.h"
#include "strings.h"

void PrintPlayerNameAt(s16 left, s16 top);
void PrintPokedexCountAt(s16 left, s16 top);
void PrintPokedexCountOpAt(s16 left, s16 top);
void PrintPlayTimeAt(s16 x, s16 y);
void PrintPlayTimeOpAt(s16 left, s16 top);
void PrintBadgeCountAt(s16 left, s16 top);

extern const u8 gSaveMenuPlayerNameLabel[];
extern const u8 gSaveMenuBadgesLabel[];
extern const u8 gSaveMenuBadgesSuffix[];
extern const u8 gSaveMenuPokedexLabel[];
extern const u8 gSaveMenuPlayTimeLabel[];

EWRAM_DATA struct PokemonStorage gPokemonStorage = {0};

void HandleDrawSaveWindowInfo(s16 left, s16 top)
{
    u32 width = 12;

    // old handle for setting window width?
    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        // print info + dex information.
        Menu_DrawStdWindowFrame(left, top, left + width, top + 11);
        PrintSaveMapName(++left, ++top); // MAP NAME
        PrintSavePlayerName(left, top + 2); // PLAYER
        PrintSaveBadges(left, top + 4); // BADGES
        PrintSavePokedexCount(left, top + 6); // POKEDEX
        PrintSavePlayTime(left, top + 8); // PLAY TIME
    }
    else
    {
        // print everything besides dex.
        Menu_DrawStdWindowFrame(left, top, left + width, top + 9);
        PrintSaveMapName(++left, ++top); // MAP NAME
        PrintSavePlayerName(left, top + 2); // PLAYER
        PrintSaveBadges(left, top + 4); // BADGES
        PrintSavePlayTime(left, top + 6); // PLAY TIME
    }
}

void HandleCloseSaveWindow(u16 left, u16 top)
{
    u32 width = 12;

    // old handle for setting window width?
    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        Menu_EraseWindowRect(left, top, left + width, top + 11);
    else
        Menu_EraseWindowRect(left, top, left + width, top + 9);
}

u8 IsResizeSaveWindowEnabled(void)
{
    if (GetPokedexSeenCount() > 9)
        return TRUE;
    if (StringLength(gSaveBlock2.playerName) > 3)
        return TRUE;
    if (gSaveBlock2.playTimeHours <= 9)
        return FALSE;
    return TRUE;
}

void PrintSavePlayerName(s16 x, s16 y)
{
    u8 name[7];

    memcpy(name, gSaveMenuPlayerNameLabel, sizeof(name));
    Menu_PrintText(name, x, y);
    PrintPlayerNameAt(x + 7, y);
}

void PrintSaveMapName(s16 x, s16 y)
{
    char name[32];

    CopyMapName(name, gMapHeader.regionMapSectionId);
    Menu_PrintText(name, x, y);
}

void PrintSaveBadges(s16 x, s16 y)
{
    u8 label[9];
    u8 suffix[2];

    memcpy(label, gSaveMenuBadgesLabel, sizeof(label));
    memcpy(suffix, gSaveMenuBadgesSuffix, sizeof(suffix));
    Menu_PrintText(label, x, y);
    PrintBadgeCountAt(x + 9, y);
    Menu_PrintText(suffix, x + 10, y);
}

void PrintSavePokedexCount(s16 x, s16 y)
{
    u8 label[8];

    memcpy(label, gSaveMenuPokedexLabel, sizeof(label));
    Menu_PrintText(label, x, y);
    PrintPokedexCountOpAt(x + 7, y);
}

void PrintSavePlayTime(s16 x, s16 y)
{
    u8 label[7];

    memcpy(label, gSaveMenuPlayTimeLabel, sizeof(label));
    Menu_PrintText(label, x, y);
    PrintPlayTimeOpAt(x + 6, y);
}
