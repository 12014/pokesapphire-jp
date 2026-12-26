#include "global.h"
#include "tv.h"
#include "battle_tower.h"
#include "contest.h"
#include "contest_painting.h"
#include "data.h"
#include "easy_chat.h"
#include "event_data.h"
#include "fieldmap.h"
#include "field_message_box.h"
#include "field_camera.h"
#include "constants/flags.h"
#include "random.h"
#include "string_util.h"
#include "text.h"
#include "constants/species.h"
#include "pokedex.h"
#include "naming_screen.h"
#include "overworld.h"
#include "constants/maps.h"
#include "strings.h"

void StringCopyAlt(u8 *dest, const u8 *src) asm("StringCopy");
#include "battle.h"
#include "link.h"
#include "constants/easy_chat.h"
#include "event_object_movement.h"
#include "field_specials.h"
#include "item.h"
#include "constants/items.h"
#include "link.h"
#include "constants/maps.h"
#include "naming_screen.h"
#include "pokedex.h"
#include "region_map.h"
#include "random.h"
#include "overworld.h"
#include "rtc.h"
#include "script_menu.h"
#include "constants/species.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "ewram.h"
#include "constants/event_objects.h"
#include "constants/moves.h"
#include "constants/region_map_sections.h"
#include "constants/metatile_labels.h"
#include "constants/script_menu.h"

struct UnkTvStruct
{
    s8 var0;
};

struct OutbreakPokemon
{
    /*0x00*/ u16 species;
    /*0x02*/ u16 moves[4];
    /*0x0A*/ u8 level;
    /*0x0B*/ u8 location;
};

struct TVSaleItem {
    u16 item_id;
    u16 item_amount;
};

extern u8 gContestMonPartyIndex;

extern struct TVSaleItem gMartPurchaseHistory[3];

struct UnkTvStruct sTVShowScratch;

extern u16 gSpecialVar_LastTalked;

extern u16 gSpecialVar_ContestCategory;
extern u16 gSpecialVar_ContestRank;
extern u8 gBattleOutcome;
extern u16 gLastUsedItem;

static EWRAM_DATA u16 sPokemonAnglerSpecies = 0;
static EWRAM_DATA u16 sPokemonAnglerAttemptCounters = 0;
static EWRAM_DATA u8 sFindThatGamerWhichGame = 0;
static EWRAM_DATA ALIGNED(4) u8 sTVShowState = 0; // why is this aligned to a 4-byte boundary?

static u8 sTVShowMixingNumPlayers;
static u8 sTVShowNewsMixingNumPlayers;
static s8 sTVShowMixingCurSlot;

const struct OutbreakPokemon gPokeOutbreakSpeciesList[5] =
{
    {
        .species = SPECIES_SURSKIT,
        .moves = {MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_NONE, MOVE_NONE},
        .level = 3,
        .location = MAPSEC_ROUTE_102,
    },
    {
        .species = SPECIES_SURSKIT,
        .moves = {MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_NONE, MOVE_NONE},
        .level = 15,
        .location = MAPSEC_ROUTE_114,
    },
    {
        .species = SPECIES_SURSKIT,
        .moves = {MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_NONE, MOVE_NONE},
        .level = 15,
        .location = MAPSEC_ROUTE_117,
    },
    {
        .species = SPECIES_SURSKIT,
        .moves = {MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_NONE, MOVE_NONE},
        .level = 28,
        .location = MAPSEC_ROUTE_120,
    },
    {
        .species = SPECIES_SKITTY,
        .moves = {MOVE_GROWL, MOVE_TACKLE, MOVE_NONE, MOVE_NONE},
        .level = 15,
        .location = MAPSEC_ROUTE_116,
    },
};

extern const u8 gTVNewsText_EnergyGuru1[];
extern const u8 gTVNewsText_GameCorner1[];
extern const u8 gTVNewsText_LilycoveDepartment1[];
extern const u8 gTVNewsText_EnergyGuru2[];
extern const u8 gTVNewsText_GameCorner2[];
extern const u8 gTVNewsText_LilycoveDepartment2[];
extern const u8 gTVNewsText_EnergyGuru3[];
extern const u8 gTVNewsText_GameCorner3[];
extern const u8 gTVNewsText_LilycoveDepartment3[];
extern const u8 gTVFanClubText1[];
extern const u8 gTVFanClubText2[];
extern const u8 gTVFanClubText3[];
extern const u8 gTVFanClubText4[];
extern const u8 gTVFanClubText5[];
extern const u8 gTVFanClubText6[];
extern const u8 gTVFanClubText7[];
extern const u8 gTVFanClubText8[];
extern const u8 gTVRecentHappeningsText1[];
extern const u8 gTVRecentHappeningsText2[];
extern const u8 gTVRecentHappeningsText3[];
extern const u8 gTVRecentHappeningsText4[];
extern const u8 gTVRecentHappeningsText5[];
extern const u8 gTVRecentHappeningsText6[];
extern const u8 gTVFanClubOpinionsText1[];
extern const u8 gTVFanClubOpinionsText2[];
extern const u8 gTVFanClubOpinionsText3[];
extern const u8 gTVFanClubOpinionsText4[];
extern const u8 gTVFanClubOpinionsText5[];
extern const u8 gTVPokemonOutbreakText[];
extern const u8 gTVPokemonTodayText1[];
extern const u8 gTVPokemonTodayText2[];
extern const u8 gTVPokemonTodayText3[];
extern const u8 gTVPokemonTodayText4[];
extern const u8 gTVPokemonTodayText5[];
extern const u8 gTVPokemonTodayText6[];
extern const u8 gTVPokemonTodayText7[];
extern const u8 gTVPokemonTodayText8[];
extern const u8 gTVPokemonTodayText9[];
extern const u8 gTVPokemonTodayText10[];
extern const u8 gTVPokemonTodayText11[];
extern const u8 gTVPokemonTodayText12[];
extern const u8 gTVSmartShopperText1[];
extern const u8 gTVSmartShopperText2[];
extern const u8 gTVSmartShopperText3[];
extern const u8 gTVSmartShopperText4[];
extern const u8 gTVSmartShopperText5[];
extern const u8 gTVSmartShopperText6[];
extern const u8 gTVSmartShopperText7[];
extern const u8 gTVSmartShopperText8[];
extern const u8 gTVSmartShopperText9[];
extern const u8 gTVSmartShopperText10[];
extern const u8 gTVSmartShopperText11[];
extern const u8 gTVSmartShopperText12[];
extern const u8 gTVSmartShopperText13[];
extern const u8 gTVBravoTrainerText1[];
extern const u8 gTVBravoTrainerText2[];
extern const u8 gTVBravoTrainerText3[];
extern const u8 gTVBravoTrainerText4[];
extern const u8 gTVBravoTrainerText5[];
extern const u8 gTVBravoTrainerText6[];
extern const u8 gTVBravoTrainerText7[];
extern const u8 gTVBravoTrainerText8[];
extern const u8 gTVBravoTrainerText9[];
extern const u8 gTVBravoTrainerBattleTowerText1[];
extern const u8 gTVBravoTrainerBattleTowerText2[];
extern const u8 gTVBravoTrainerBattleTowerText3[];
extern const u8 gTVBravoTrainerBattleTowerText4[];
extern const u8 gTVBravoTrainerBattleTowerText5[];
extern const u8 gTVBravoTrainerBattleTowerText6[];
extern const u8 gTVBravoTrainerBattleTowerText7[];
extern const u8 gTVBravoTrainerBattleTowerText8[];
extern const u8 gTVBravoTrainerBattleTowerText9[];
extern const u8 gTVBravoTrainerBattleTowerText10[];
extern const u8 gTVBravoTrainerBattleTowerText11[];
extern const u8 gTVBravoTrainerBattleTowerText12[];
extern const u8 gTVBravoTrainerBattleTowerText13[];
extern const u8 gTVBravoTrainerBattleTowerText14[];
extern const u8 gTVBravoTrainerBattleTowerText15[];
extern const u8 gTVNameRaterText1[];
extern const u8 gTVNameRaterText2[];
extern const u8 gTVNameRaterText3[];
extern const u8 gTVNameRaterText4[];
extern const u8 gTVNameRaterText5[];
extern const u8 gTVNameRaterText6[];
extern const u8 gTVNameRaterText7[];
extern const u8 gTVNameRaterText8[];
extern const u8 gTVNameRaterText9[];
extern const u8 gTVNameRaterText10[];
extern const u8 gTVNameRaterText11[];
extern const u8 gTVNameRaterText12[];
extern const u8 gTVNameRaterText13[];
extern const u8 gTVNameRaterText14[];
extern const u8 gTVNameRaterText15[];
extern const u8 gTVNameRaterText16[];
extern const u8 gTVNameRaterText17[];
extern const u8 gTVNameRaterText18[];
extern const u8 gTVNameRaterText19[];
extern const u8 gTVPokemonTodayFailedCaptureText1[];
extern const u8 gTVPokemonTodayFailedCaptureText2[];
extern const u8 gTVPokemonTodayFailedCaptureText3[];
extern const u8 gTVPokemonTodayFailedCaptureText4[];
extern const u8 gTVPokemonTodayFailedCaptureText5[];
extern const u8 gTVPokemonTodayFailedCaptureText6[];
extern const u8 gTVPokemonTodayFailedCaptureText7[];
extern const u8 gTVFishingGuruAdviceText1[];
extern const u8 gTVFishingGuruAdviceText2[];
extern const u8 gTVWorldOfMastersText1[];
extern const u8 gTVWorldOfMastersText2[];
extern const u8 gTVWorldOfMastersText3[];
extern const u8 gTVGabbyAndTyText1[];
extern const u8 gTVGabbyAndTyText2[];
extern const u8 gTVGabbyAndTyText3[];
extern const u8 gTVGabbyAndTyText4[];
extern const u8 gTVGabbyAndTyText5[];
extern const u8 gTVGabbyAndTyText6[];
extern const u8 gTVGabbyAndTyText7[];
extern const u8 gTVGabbyAndTyText8[];
extern const u8 gTVGabbyAndTyText9[];

const u8 *const gTVNewsTextGroup1[] =
{
    NULL,
    gTVNewsText_EnergyGuru1,
    gTVNewsText_GameCorner1,
    gTVNewsText_LilycoveDepartment1,
};

const u8 *const gTVNewsTextGroup2[] =
{
    NULL,
    gTVNewsText_EnergyGuru2,
    gTVNewsText_GameCorner2,
    gTVNewsText_LilycoveDepartment2,
};

const u8 *const gTVNewsTextGroup3[] =
{
    NULL,
    gTVNewsText_EnergyGuru3,
    gTVNewsText_GameCorner3,
    gTVNewsText_LilycoveDepartment3,
};

u8 *const gTVStringVarPtrs[] =
{
    gStringVar1,
    gStringVar2,
    gStringVar3,
};

const u8 *const gTVFanClubTextGroup[] =
{
    gTVFanClubText1,
    gTVFanClubText2,
    gTVFanClubText3,
    gTVFanClubText4,
    gTVFanClubText5,
    gTVFanClubText6,
    gTVFanClubText7,
    gTVFanClubText8,
};

const u8 *const gTVRecentHappeningsTextGroup[] =
{
    gTVRecentHappeningsText1,
    gTVRecentHappeningsText2,
    gTVRecentHappeningsText3,
    gTVRecentHappeningsText4,
    gTVRecentHappeningsText5,
    gTVRecentHappeningsText6,
};

const u8 *const gTVFanClubOpinionsTextGroup[] =
{
    gTVFanClubOpinionsText1,
    gTVFanClubOpinionsText2,
    gTVFanClubOpinionsText3,
    gTVFanClubOpinionsText4,
    gTVFanClubOpinionsText5,
};

const u8 *const gTVPokemonOutbreakTextGroup[] =
{
    gTVPokemonOutbreakText,
};

const u8 *const gTVPokemonTodayTextGroup[] =
{
    gTVPokemonTodayText1,
    gTVPokemonTodayText2,
    gTVPokemonTodayText3,
    gTVPokemonTodayText4,
    gTVPokemonTodayText5,
    gTVPokemonTodayText6,
    gTVPokemonTodayText7,
    gTVPokemonTodayText8,
    gTVPokemonTodayText9,
    gTVPokemonTodayText10,
    gTVPokemonTodayText11,
    gTVPokemonTodayText12,
};

const u8 *const gTVSmartShopperTextGroup[] =
{
    gTVSmartShopperText1,
    gTVSmartShopperText2,
    gTVSmartShopperText3,
    gTVSmartShopperText4,
    gTVSmartShopperText5,
    gTVSmartShopperText6,
    gTVSmartShopperText7,
    gTVSmartShopperText8,
    gTVSmartShopperText9,
    gTVSmartShopperText10,
    gTVSmartShopperText11,
    gTVSmartShopperText12,
    gTVSmartShopperText13,
};

const u8 *const gTVBravoTrainerTextGroup[] =
{
    gTVBravoTrainerText1,
    gTVBravoTrainerText2,
    gTVBravoTrainerText3,
    gTVBravoTrainerText4,
    gTVBravoTrainerText5,
    gTVBravoTrainerText6,
    gTVBravoTrainerText7,
    gTVBravoTrainerText8,
    gTVBravoTrainerText9,
};

const u8 *const gTVBravoTrainerBattleTowerTextGroup[] =
{
    gTVBravoTrainerBattleTowerText1,
    gTVBravoTrainerBattleTowerText2,
    gTVBravoTrainerBattleTowerText3,
    gTVBravoTrainerBattleTowerText4,
    gTVBravoTrainerBattleTowerText5,
    gTVBravoTrainerBattleTowerText6,
    gTVBravoTrainerBattleTowerText7,
    gTVBravoTrainerBattleTowerText8,
    gTVBravoTrainerBattleTowerText9,
    gTVBravoTrainerBattleTowerText10,
    gTVBravoTrainerBattleTowerText11,
    gTVBravoTrainerBattleTowerText12,
    gTVBravoTrainerBattleTowerText13,
    gTVBravoTrainerBattleTowerText14,
    gTVBravoTrainerBattleTowerText15,
};

const u8 *const gTVNameRaterTextGroup[] =
{
    gTVNameRaterText1,
    gTVNameRaterText2,
    gTVNameRaterText3,
    gTVNameRaterText4,
    gTVNameRaterText5,
    gTVNameRaterText6,
    gTVNameRaterText7,
    gTVNameRaterText8,
    gTVNameRaterText9,
    gTVNameRaterText10,
    gTVNameRaterText11,
    gTVNameRaterText12,
    gTVNameRaterText13,
    gTVNameRaterText14,
    gTVNameRaterText15,
    gTVNameRaterText16,
    gTVNameRaterText17,
    gTVNameRaterText18,
    gTVNameRaterText19,
};

const u8 *const gTVPokemonTodayFailedCaptureTextGroup[] =
{
    gTVPokemonTodayFailedCaptureText1,
    gTVPokemonTodayFailedCaptureText2,
    gTVPokemonTodayFailedCaptureText3,
    gTVPokemonTodayFailedCaptureText4,
    gTVPokemonTodayFailedCaptureText5,
    gTVPokemonTodayFailedCaptureText6,
    gTVPokemonTodayFailedCaptureText7,
};

const u8 *const gTVFishingGuruAdviceTextGroup[] =
{
    gTVFishingGuruAdviceText1,
    gTVFishingGuruAdviceText2,
};

const u8 *const gTVWorldOfMastersTextGroup[] =
{
    gTVWorldOfMastersText1,
    gTVWorldOfMastersText2,
    gTVWorldOfMastersText3,
};

const u8 *const gTVGabbyAndTyTextGroup[] =
{
    gTVGabbyAndTyText1,
    gTVGabbyAndTyText2,
    gTVGabbyAndTyText3,
    gTVGabbyAndTyText4,
    gTVGabbyAndTyText5,
    gTVGabbyAndTyText6,
    gTVGabbyAndTyText7,
    gTVGabbyAndTyText8,
    gTVGabbyAndTyText9,
};

void ClearTVShowData(void)
{
    u8 showidx;
    u8 extradataidx;
    for (showidx=0; showidx<TV_SHOWS_COUNT; showidx++) {
        gSaveBlock1.tvShows[showidx].common.kind = 0;
        gSaveBlock1.tvShows[showidx].common.active = 0;
        for (extradataidx=0; extradataidx<34; extradataidx++) {
            gSaveBlock1.tvShows[showidx].common.pad02[extradataidx] = 0;
        }
    }
    ClearPokeNews();
}

bool8 IsTvShows(u8);
void SortPurchasesByQuantity(void);

void InterviewBefore_FanClubLetter(void);
void InterviewBefore_RecentHappenings(void);
void InterviewBefore_PkmnFanClubOpinions(void);
void InterviewBefore_Dummy(void);
void InterviewBefore_NameRater(void);
void InterviewBefore_BravoTrainerPkmnProfile(void);
void InterviewBefore_BravoTrainerBTProfile(void);


u8 GetTVChannelByShowType(u8);


void InterviewAfter_FanClubLetter(void);
void InterviewAfter_RecentHappenings(void);
void InterviewAfter_PkmnFanClubOpinions(void);
void InterviewAfter_DummyShow4(void);
void InterviewAfter_BravoTrainerPokemonProfile(void);
void InterviewAfter_BravoTrainerBattleTowerProfile(void);

u8 special_0x44(void)
{
    u8 i;
    u8 j;
    u8 selIdx;
    TVShow *show;

    for (i = 5; i < ARRAY_COUNT(gSaveBlock1.tvShows) - 1; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind == 0)
        {
            break;
        }
    }

    j = Random() % i;
    selIdx = j;

    do
    {
        if (GetTVChannelByShowType(gSaveBlock1.tvShows[j].common.kind) != 4)
        {
            if (gSaveBlock1.tvShows[j].common.active == TRUE)
            {
                return j;
            }
        }
        else
        {
            show = &gSaveBlock1.tvShows[j];
            if (show->massOutbreak.daysLeft == 0 && show->massOutbreak.active == TRUE)
            {
                return j;
            }
        }
        if (j == 0)
        {
            j = ARRAY_COUNT(gSaveBlock1.tvShows) - 2;
        }
        else
        {
            j--;
        }
    } while (j != selIdx);

    return 0xFF;
}

u8 FindNonMassOutbreakActiveTVShow(void);

u8 FindAnyTVShowOnTheAir(void)
{
    u8 retval = special_0x44();

    if (retval == 0xff)
        return 0xff;
    if (gSaveBlock1.outbreakPokemonSpecies != 0 && gSaveBlock1.tvShows[retval].common.kind == TVSHOW_MASS_OUTBREAK)
        return FindNonMassOutbreakActiveTVShow();
    return retval;
}

u8 CheckForBigMovieOrEmergencyNewsOnTV(void);
void SetTVMetatilesOnMap(int, int, u16);
bool8 FindAnyTVNewsOnTheAir(void);
bool8 IsTVShowInSearchOfTrainersAiring(void);

void UpdateTVScreensOnMap(int width, int height)
{
    FlagSet(FLAG_SYS_TV_WATCH);
    switch (CheckForBigMovieOrEmergencyNewsOnTV())
    {
    case 1:
        SetTVMetatilesOnMap(width, height, METATILE_ID(Building, TV_On));
        break;
    case 2:
        break;
    default:
        if (gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_LILYCOVE_CITY_COVE_LILY_MOTEL_1F)
         && gSaveBlock1.location.mapNum == MAP_NUM(MAP_LILYCOVE_CITY_COVE_LILY_MOTEL_1F))
        {
            SetTVMetatilesOnMap(width, height, METATILE_ID(Building, TV_On));
        }
        else if (FlagGet(FLAG_SYS_TV_START) && (FindAnyTVShowOnTheAir() != 0xff || FindAnyTVNewsOnTheAir() != 0xff || IsTVShowInSearchOfTrainersAiring()))
        {
            FlagClear(FLAG_SYS_TV_WATCH);
            SetTVMetatilesOnMap(width, height, METATILE_ID(Building, TV_On));
        }
        break;
    }
}

void SetTVMetatilesOnMap(int width, int height, u16 tileId)
{
    int x;
    int y;

    for (y=0; y<height; y++)
    {
        for (x=0; x<width; x++)
        {
            if (MapGridGetMetatileBehaviorAt(x, y) == 0x86)
                MapGridSetMetatileIdAt(x, y, tileId | MAPGRID_COLLISION_MASK);
        }
    }
}

void TurnOffTVScreen(void)
{
    SetTVMetatilesOnMap(gBackupMapLayout.width, gBackupMapLayout.height, METATILE_ID(Building, TV_Off));
    DrawWholeMapView();
}

u8 GetTVShowType(void)
{
    return gSaveBlock1.tvShows[gSpecialVar_0x8004].common.kind;
}

u8 FindNonMassOutbreakActiveTVShow(void)
{
    u8 showIdx;
    for (showIdx=0; showIdx<24; showIdx++)
    {
        if (gSaveBlock1.tvShows[showIdx].common.kind != 0 && gSaveBlock1.tvShows[showIdx].common.kind != TVSHOW_MASS_OUTBREAK && gSaveBlock1.tvShows[showIdx].common.active == 1)
            return showIdx;
    }
    return 0xff;
}

u8 GetNonMassOutbreakActiveTVShow(void)
{
    TVShow *tvShow;
    tvShow = &gSaveBlock1.tvShows[gSpecialVar_0x8004];
    if (tvShow->common.kind == TVSHOW_MASS_OUTBREAK && gSaveBlock1.outbreakPokemonSpecies)
        return FindNonMassOutbreakActiveTVShow();
    return gSpecialVar_0x8004;
}

void ResetGabbyAndTy(void)
{
    gSaveBlock1.gabbyAndTyData.mon1 = 0;
    gSaveBlock1.gabbyAndTyData.mon2 = 0;
    gSaveBlock1.gabbyAndTyData.lastMove = 0;
    gSaveBlock1.gabbyAndTyData.quote = 0xffff;
    gSaveBlock1.gabbyAndTyData.valA_0 = 0;
    gSaveBlock1.gabbyAndTyData.valA_1 = 0;
    gSaveBlock1.gabbyAndTyData.valA_2 = 0;
    gSaveBlock1.gabbyAndTyData.valA_3 = 0;
    gSaveBlock1.gabbyAndTyData.valA_4 = 0;
    gSaveBlock1.gabbyAndTyData.valA_5 = 0;
    gSaveBlock1.gabbyAndTyData.valB_0 = 0;
    gSaveBlock1.gabbyAndTyData.valB_1 = 0;
    gSaveBlock1.gabbyAndTyData.valB_2 = 0;
    gSaveBlock1.gabbyAndTyData.valB_3 = 0;
    gSaveBlock1.gabbyAndTyData.valB_4 = 0;
    gSaveBlock1.gabbyAndTyData.valB_5 = 0;
    gSaveBlock1.gabbyAndTyData.mapnum = 0;
    gSaveBlock1.gabbyAndTyData.battleNum = 0;
}

void TakeTVShowInSearchOfTrainersOffTheAir(void);

void GabbyAndTyBeforeInterview(void)
{
    u8 i;

    gSaveBlock1.gabbyAndTyData.mon1 = gBattleResults.poke1Species;
    gSaveBlock1.gabbyAndTyData.mon2 = gBattleResults.opponentSpecies;
    gSaveBlock1.gabbyAndTyData.lastMove = gBattleResults.lastUsedMove;
    if (gSaveBlock1.gabbyAndTyData.battleNum != 0xff)
        gSaveBlock1.gabbyAndTyData.battleNum ++;
    gSaveBlock1.gabbyAndTyData.valA_0 = gBattleResults.playerMonWasDamaged;

    if (gBattleResults.playerFaintCounter)
        gSaveBlock1.gabbyAndTyData.valA_1 = 1;
    else
        gSaveBlock1.gabbyAndTyData.valA_1 = 0;

    if (gBattleResults.playerHealInBattleCount)
        gSaveBlock1.gabbyAndTyData.valA_2 = 1;
    else
        gSaveBlock1.gabbyAndTyData.valA_2 = 0;

    if (!gBattleResults.usedMasterBall)
    {
        for (i=0; i<11; i++)
        {
            if (gBattleResults.usedBalls[i] != 0)
            {
                gSaveBlock1.gabbyAndTyData.valA_3 = 1;
                break;
            }
        }
    }
    else
    {
        gSaveBlock1.gabbyAndTyData.valA_3 = 1;
    }

    TakeTVShowInSearchOfTrainersOffTheAir();
    if (gSaveBlock1.gabbyAndTyData.lastMove == 0)
        FlagSet(FLAG_TEMP_1);
}

void GabbyAndTyAfterInterview(void)
{
    gSaveBlock1.gabbyAndTyData.valB_0 = gSaveBlock1.gabbyAndTyData.valA_0;
    gSaveBlock1.gabbyAndTyData.valB_1 = gSaveBlock1.gabbyAndTyData.valA_1;
    gSaveBlock1.gabbyAndTyData.valB_2 = gSaveBlock1.gabbyAndTyData.valA_2;
    gSaveBlock1.gabbyAndTyData.valB_3 = gSaveBlock1.gabbyAndTyData.valA_3;
    gSaveBlock1.gabbyAndTyData.valA_4 = 1;
    gSaveBlock1.gabbyAndTyData.mapnum = gMapHeader.regionMapSectionId;
    IncrementGameStat(GAME_STAT_GOT_INTERVIEWED);
}

void TakeTVShowInSearchOfTrainersOffTheAir(void)
{
    gSaveBlock1.gabbyAndTyData.valA_4 = 0;
}

u8 GabbyAndTyGetBattleNum(void)
{
    if (gSaveBlock1.gabbyAndTyData.battleNum >= 6)
        return (gSaveBlock1.gabbyAndTyData.battleNum % 3) + 6;
    else
        return gSaveBlock1.gabbyAndTyData.battleNum;
}

bool8 IsTVShowInSearchOfTrainersAiring(void)
{
    return gSaveBlock1.gabbyAndTyData.valA_4;
}

bool8 GabbyAndTyGetLastQuote(void)
{
    if (gSaveBlock1.gabbyAndTyData.quote == 0xffff)
        return FALSE;

    EasyChat_GetWordText(gStringVar1, gSaveBlock1.gabbyAndTyData.quote);
    gSaveBlock1.gabbyAndTyData.quote |= 0xffff;
    return TRUE;
}

u8 GabbyAndTyGetLastBattleTrivia(void)
{
    if (!gSaveBlock1.gabbyAndTyData.valB_0)
        return 1;
    if (gSaveBlock1.gabbyAndTyData.valB_3)
        return 2;
    if (gSaveBlock1.gabbyAndTyData.valB_2)
        return 3;
    if (gSaveBlock1.gabbyAndTyData.valB_1)
        return 4;
    return 0;
}

void GetGabbyAndTyLocalIds(void)
{
    switch (GabbyAndTyGetBattleNum())
    {
    case 1:
        gSpecialVar_0x8004 = LOCALID_ROUTE111_GABBY_1;
        gSpecialVar_0x8005 = LOCALID_ROUTE111_TY_1;
        break;
    case 2:
        gSpecialVar_0x8004 = LOCALID_ROUTE118_GABBY_1;
        gSpecialVar_0x8005 = LOCALID_ROUTE118_TY_1;
        break;
    case 3:
        gSpecialVar_0x8004 = LOCALID_ROUTE120_GABBY_1;
        gSpecialVar_0x8005 = LOCALID_ROUTE120_TY_1;
        break;
    case 4:
        gSpecialVar_0x8004 = LOCALID_ROUTE111_GABBY_2;
        gSpecialVar_0x8005 = LOCALID_ROUTE111_TY_2;
        break;
    case 5:
        gSpecialVar_0x8004 = LOCALID_ROUTE118_GABBY_2;
        gSpecialVar_0x8005 = LOCALID_ROUTE118_TY_2;
        break;
    case 6:
        gSpecialVar_0x8004 = LOCALID_ROUTE120_GABBY_2;
        gSpecialVar_0x8005 = LOCALID_ROUTE120_TY_2;
        break;
    case 7:
        gSpecialVar_0x8004 = LOCALID_ROUTE111_GABBY_3;
        gSpecialVar_0x8005 = LOCALID_ROUTE111_TY_3;
        break;
    case 8:
        gSpecialVar_0x8004 = LOCALID_ROUTE118_GABBY_3;
        gSpecialVar_0x8005 = LOCALID_ROUTE118_TY_3;
        break;
    }
}

void InterviewAfter(void)
{
    switch (gSpecialVar_0x8005)
    {
    case TVSHOW_FAN_CLUB_LETTER:
        InterviewAfter_FanClubLetter();
        break;
    case TVSHOW_RECENT_HAPPENINGS:
        InterviewAfter_RecentHappenings();
        break;
    case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
        InterviewAfter_PkmnFanClubOpinions();
        break;
    case TVSHOW_UNKN_SHOWTYPE_04:
        InterviewAfter_DummyShow4();
        break;
    case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
        InterviewAfter_BravoTrainerPokemonProfile();
        break;
    case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
        InterviewAfter_BravoTrainerBattleTowerProfile();
        break;
    }
}

void PutPokemonTodayCaughtOnAir(void)
{
    u8 i;
    u16 total;
    u16 item;

    total = 0;
    TryPutRandomPokeNewsOnAir();
    TryStartRandomMassOutbreak();

    if (gBattleResults.caughtPoke == 0)
    {
        TryPutPokemonTodayFailedOnTheAir();
    }
    else
    {
        InitWorldOfMastersShowAttempt();
        if (BernoulliTrial(0xffff) == 0 && StringCompareWithoutExtCtrlCodes(gSpeciesNames[gBattleResults.caughtPoke], gBattleResults.caughtNick) != 0)
        {
            sTVShowScratch.var0 = HandleStateTvShowsInitialize(gSaveBlock1.tvShows);
            if (sTVShowScratch.var0 != -1 && IsTvShows(TVSHOW_POKEMON_TODAY_CAUGHT) != 1)
            {
                for (i = 0; i < 11; i++)
                    total += gBattleResults.usedBalls[i];
                if (total != 0 || gBattleResults.usedMasterBall != 0)
                {
                    struct TVShowPokemonToday *pokemonToday;

                    total = 0;
                    pokemonToday = &gSaveBlock1.tvShows[sTVShowScratch.var0].pokemonToday;
                    pokemonToday->kind = TVSHOW_POKEMON_TODAY_CAUGHT;
                    pokemonToday->active = total;
                    if (gBattleResults.usedMasterBall != 0)
                    {
                        total = 1;
                        item = ITEM_MASTER_BALL;
                    }
                    else
                    {
                        for (i = 0; i < 11; i++)
                            total += gBattleResults.usedBalls[i];
                        if (total > 0xff)
                            total = 0xff;
                        item = gLastUsedItem;
                    }
                    pokemonToday->var12 = total;
                    pokemonToday->ball = item;
                    StringCopy(pokemonToday->playerName, gSaveBlock2.playerName);
                    StringCopy(pokemonToday->nickname, gBattleResults.caughtNick);
                    pokemonToday->species = gBattleResults.caughtPoke;
                    GetPlayerTrainerIdInitialize((TVShow *)pokemonToday);
                }
            }
        }
    }
}

void InitWorldOfMastersShowAttempt(void)
{
    struct TVShowWorldOfMasters *worldOfMasters = &gSaveBlock1.tvShows[24].worldOfMasters;

    if (worldOfMasters->kind != TVSHOW_WORLD_OF_MASTERS)
    {
        HandleStateTvShow(gSaveBlock1.tvShows, 24);
        worldOfMasters->var06 = GetGameStat(GAME_STAT_STEPS);
        worldOfMasters->kind = TVSHOW_WORLD_OF_MASTERS;
    }
    worldOfMasters->var02++;
    worldOfMasters->var04 = gBattleResults.caughtPoke;
    worldOfMasters->var08 = gBattleResults.poke1Species;
    worldOfMasters->var0a = gMapHeader.regionMapSectionId;
}

void TryPutPokemonTodayFailedOnTheAir(void)
{
    u8 i;
    u16 total;
    u8 zero = 0;

    if (BernoulliTrial(0xffff) == 0)
    {
        for (i = 0, total = 0; i < 11; i++)
            total += gBattleResults.usedBalls[i];
        if (total > 0xff)
            total = 0xff;
        if (total > 2 && (gBattleOutcome == 6 || gBattleOutcome == 1))
        {
            sTVShowScratch.var0 = HandleStateTvShowsInitialize(gSaveBlock1.tvShows);
            if (sTVShowScratch.var0 != -1 && IsTvShows(TVSHOW_POKEMON_TODAY_FAILED) != 1)
            {
                struct TVShowPokemonTodayFailed *pokemonTodayFailed = &gSaveBlock1.tvShows[sTVShowScratch.var0].pokemonTodayFailed;

                zero = 0;
                pokemonTodayFailed->kind = TVSHOW_POKEMON_TODAY_FAILED;
                pokemonTodayFailed->active = zero;
                pokemonTodayFailed->species = gBattleResults.poke1Species;
                pokemonTodayFailed->species2 = gBattleResults.lastOpponentSpecies;
                pokemonTodayFailed->var10 = total;
                pokemonTodayFailed->var11 = gBattleOutcome;
                pokemonTodayFailed->var12 = gMapHeader.regionMapSectionId;
                StringCopy(pokemonTodayFailed->playerName, gSaveBlock2.playerName);
                GetPlayerTrainerIdInitialize((TVShow *)pokemonTodayFailed);
            }
        }
    }
}


void GetPlayerTrainerIdInitialize(TVShow *show)
{
    u32 playerId = GetPlayerTrainerId();

    show->common.srcTrainerId2Lo = playerId & 0xFF;
    show->common.srcTrainerId2Hi = playerId >> 8;
    show->common.srcTrainerIdLo = playerId & 0xFF;
    show->common.srcTrainerIdHi = playerId >> 8;
    show->common.trainerIdLo = playerId & 0xFF;
    show->common.trainerIdHi = playerId >> 8;
}

void GetPlayerTrainerIdUpdate(TVShow *show)
{
    u32 playerId = GetPlayerTrainerId();

    show->common.srcTrainerIdLo = playerId & 0xFF;
    show->common.srcTrainerIdHi = playerId >> 8;
    show->common.trainerIdLo = playerId & 0xFF;
    show->common.trainerIdHi = playerId >> 8;
}

void InterviewAfter_BravoTrainerPokemonProfile(void)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainerSrc = &gSaveBlock1.tvShows[24].bravoTrainer;

    if (bravoTrainerSrc->kind == TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE)
    {
        struct TVShowBravoTrainerPokemonProfiles *bravoTrainerNew = &gSaveBlock1.tvShows[sTVShowScratch.var0].bravoTrainer;

        bravoTrainerNew->kind = TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE;
        bravoTrainerNew->active = 1;
        bravoTrainerNew->species = bravoTrainerSrc->species;
        StringCopy(bravoTrainerNew->playerName, gSaveBlock2.playerName);
        StringCopy(bravoTrainerNew->pokemonNickname, bravoTrainerSrc->pokemonNickname);
        bravoTrainerNew->contestCategory = bravoTrainerSrc->contestCategory;
        bravoTrainerNew->contestRank = bravoTrainerSrc->contestRank;
        bravoTrainerNew->var14 = bravoTrainerSrc->var14;
        bravoTrainerNew->contestResult = bravoTrainerSrc->contestResult;
        bravoTrainerNew->contestCategory = bravoTrainerSrc->contestCategory;
        GetPlayerTrainerIdUpdate((TVShow *)bravoTrainerNew);
    }
}

void BravoTrainerPokemonProfile_BeforeInterview1(u16 a0)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainer = &gSaveBlock1.tvShows[24].bravoTrainer;

    InterviewBefore_BravoTrainerPkmnProfile();
    sTVShowScratch.var0 = HandleStateTvShows(gSaveBlock1.tvShows);
    if (sTVShowScratch.var0 != -1)
    {
        HandleStateTvShow(gSaveBlock1.tvShows, 24);
        bravoTrainer->var14 = a0;
        bravoTrainer->kind = TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE;
    }
}

void BravoTrainerPokemonProfile_BeforeInterview2(u8 contestResult)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainer = &gSaveBlock1.tvShows[24].bravoTrainer;

    sTVShowScratch.var0 = HandleStateTvShows(gSaveBlock1.tvShows);
    if (sTVShowScratch.var0 != -1)
    {
        bravoTrainer->contestResult = contestResult;
        bravoTrainer->contestCategory = gSpecialVar_ContestCategory;
        bravoTrainer->contestRank = (u8)gSpecialVar_ContestRank;
        bravoTrainer->species = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_SPECIES, NULL);
        GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_NICKNAME, bravoTrainer->pokemonNickname);
    }
}

void InterviewAfter_BravoTrainerBattleTowerProfile(void)
{
    struct TVShowBravoTrainerBattleTowerSpotlight *bravoTrainerTower = &gSaveBlock1.tvShows[sTVShowScratch.var0].bravoTrainerTower;

    bravoTrainerTower->kind = TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE;
    bravoTrainerTower->active = 1;
    StringCopy(bravoTrainerTower->trainerName, gSaveBlock2.playerName);
    StringCopy(bravoTrainerTower->enemyTrainerName, gSaveBlock2.battleTower.defeatedByTrainerName);
    bravoTrainerTower->species = gSaveBlock2.battleTower.firstMonSpecies;
    bravoTrainerTower->defeatedSpecies = gSaveBlock2.battleTower.defeatedBySpecies;
    bravoTrainerTower->var16 = GetCurrentBattleTowerWinStreak(gSaveBlock2.battleTower.lastStreakLevelType);
    bravoTrainerTower->var1c = gSaveBlock2.battleTower.battleOutcome;
    if (gSaveBlock2.battleTower.lastStreakLevelType == 0)
        bravoTrainerTower->btLevel = 50;
    else
        bravoTrainerTower->btLevel = 100;
    bravoTrainerTower->var1b = gSpecialVar_0x8004;
    GetPlayerTrainerIdUpdate((TVShow *)bravoTrainerTower);
}

void TryPutSmartShopperOnAir(void)
{
    u8 rval;
    u8 i;

    rval = BernoulliTrial(0x5555);
    if (rval == 0)
    {
        sTVShowScratch.var0 = HandleStateTvShowsInitialize(gSaveBlock1.tvShows);
        if (sTVShowScratch.var0 != -1 && IsTvShows(TVSHOW_SMART_SHOPPER) != 1)
        {
            SortPurchasesByQuantity();
            if (gMartPurchaseHistory[0].item_amount >= 20)
            {
                struct TVShowSmartShopper *smartShopper = &gSaveBlock1.tvShows[sTVShowScratch.var0].smartshopperShow;

                smartShopper->kind = TVSHOW_SMART_SHOPPER;
                smartShopper->active = rval;
                smartShopper->shopLocation = gMapHeader.regionMapSectionId;
                for (i=0; i<3; i++)
                {
                    smartShopper->itemIds[i] = gMartPurchaseHistory[i].item_id;
                    smartShopper->itemAmounts[i] = gMartPurchaseHistory[i].item_amount;
                }
                smartShopper->priceReduced = GetPriceReduction(1);
                StringCopy(smartShopper->playerName, gSaveBlock2.playerName);
                GetPlayerTrainerIdInitialize((TVShow *)smartShopper);
            }
        }
    }
}

void PutNameRaterShowOnTheAir(void)
{
    InterviewBefore_NameRater();
    if (gSpecialVar_Result == 1)
        return;

    GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_NICKNAME, gStringVar1);
    if (StringLength(gSaveBlock2.playerName) > 1 && StringLength(gStringVar1) > 1)
    {
        struct TVShowNameRaterShow *nameRaterShow = &gSaveBlock1.tvShows[sTVShowScratch.var0].nameRaterShow;

        nameRaterShow->kind = TVSHOW_NAME_RATER_SHOW;
        nameRaterShow->active = 1;
        nameRaterShow->species = GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_SPECIES, NULL);
        nameRaterShow->random = Random() % 3;
        nameRaterShow->random2 = Random() % 2;
        nameRaterShow->var1C = GetRandomDifferentSpeciesSeenByPlayer(nameRaterShow->species);
        StringCopy(nameRaterShow->trainerName, gSaveBlock2.playerName);
        GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_NICKNAME, nameRaterShow->pokemonName);
        GetPlayerTrainerIdUpdate((TVShow *)nameRaterShow);
    }
}

void StartMassOutbreak(void)
{
    struct TVShowMassOutbreak *massOutbreak = &gSaveBlock1.tvShows[gSpecialVar_0x8004].massOutbreak;

    gSaveBlock1.outbreakPokemonSpecies = massOutbreak->species;
    gSaveBlock1.outbreakLocationMapNum = massOutbreak->locationMapNum;
    gSaveBlock1.outbreakLocationMapGroup = massOutbreak->locationMapGroup;
    gSaveBlock1.outbreakPokemonLevel = massOutbreak->level;
    gSaveBlock1.outbreakUnk1 = massOutbreak->var02;
    gSaveBlock1.outbreakUnk2 = massOutbreak->var0E;
    gSaveBlock1.outbreakPokemonMoves[0] = massOutbreak->moves[0];
    gSaveBlock1.outbreakPokemonMoves[1] = massOutbreak->moves[1];
    gSaveBlock1.outbreakPokemonMoves[2] = massOutbreak->moves[2];
    gSaveBlock1.outbreakPokemonMoves[3] = massOutbreak->moves[3];
    gSaveBlock1.outbreakUnk4 = massOutbreak->var03;
    gSaveBlock1.outbreakPokemonProbability = massOutbreak->probability;
    gSaveBlock1.outbreakUnk5 = 2;
}

void InterviewAfter_FanClubLetter(void)
{
    struct TVShowFanClubLetter *fanclubLetter = &gSaveBlock1.tvShows[sTVShowScratch.var0].fanclubLetter;

    fanclubLetter->kind = TVSHOW_FAN_CLUB_LETTER;
    fanclubLetter->active = 1;
    StringCopy(fanclubLetter->playerName, gSaveBlock2.playerName);
    fanclubLetter->species = GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_SPECIES, NULL);
    GetPlayerTrainerIdUpdate((TVShow *)fanclubLetter);
}

void InterviewAfter_RecentHappenings(void)
{
    struct TVShowRecentHappenings *recentHappenings = &gSaveBlock1.tvShows[sTVShowScratch.var0].recentHappenings;

    recentHappenings->kind = TVSHOW_RECENT_HAPPENINGS;
    recentHappenings->active = 1;
    StringCopy(recentHappenings->playerName, gSaveBlock2.playerName);
    recentHappenings->var02 = 0;
    GetPlayerTrainerIdUpdate((TVShow *)recentHappenings);
}

void InterviewAfter_PkmnFanClubOpinions(void)
{
    u8 monIndex;
    struct TVShowFanclubOpinions *fanclubOpinions = &gSaveBlock1.tvShows[sTVShowScratch.var0].fanclubOpinions;

    fanclubOpinions->kind = TVSHOW_PKMN_FAN_CLUB_OPINIONS;
    fanclubOpinions->active = 1;
    monIndex = GetLeadMonIndex();
    fanclubOpinions->var04A = GetMonData(&gPlayerParty[monIndex], MON_DATA_FRIENDSHIP, NULL) / 16;
    fanclubOpinions->var04B = gSpecialVar_0x8007;
    StringCopy(fanclubOpinions->playerName, gSaveBlock2.playerName);
    GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_NICKNAME, fanclubOpinions->var10);
    fanclubOpinions->var02 = GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_SPECIES, NULL);
    GetPlayerTrainerIdUpdate((TVShow *)fanclubOpinions);
}

void InterviewAfter_DummyShow4(void)
{
}

void TryStartRandomMassOutbreak(void)
{
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
    {
        u8 i;

        for (i = 0; i < 24; i++)
        {
            if (gSaveBlock1.tvShows[i].massOutbreak.kind == TVSHOW_MASS_OUTBREAK)
                return;
        }
        if (BernoulliTrial(0x147))
            return;

        sTVShowScratch.var0 = HandleStateTvShows(gSaveBlock1.tvShows);
        if (sTVShowScratch.var0 != -1)
        {
            u16 rand = Random();
            u16 val = rand % 5;
            s32 val2 = sTVShowScratch.var0;
            struct TVShowMassOutbreak *massOutbreak = &gSaveBlock1.tvShows[val2].massOutbreak;

            massOutbreak->kind = TVSHOW_MASS_OUTBREAK;
            massOutbreak->active = 1;
            massOutbreak->level = gPokeOutbreakSpeciesList[val].level;
            massOutbreak->var02 = 0;
            massOutbreak->var03 = 0;
            massOutbreak->species = gPokeOutbreakSpeciesList[val].species;
            massOutbreak->var0E = 0;
            massOutbreak->moves[0] = gPokeOutbreakSpeciesList[val].moves[0];
            massOutbreak->moves[1] = gPokeOutbreakSpeciesList[val].moves[1];
            massOutbreak->moves[2] = gPokeOutbreakSpeciesList[val].moves[2];
            massOutbreak->moves[3] = gPokeOutbreakSpeciesList[val].moves[3];
            massOutbreak->locationMapNum = gPokeOutbreakSpeciesList[val].location;
            massOutbreak->locationMapGroup = 0;
            massOutbreak->var12 = 0;
            massOutbreak->probability = 0x32;
            massOutbreak->var15 = 0;
            massOutbreak->daysLeft = 0x01;
            GetPlayerTrainerIdUpdate((TVShow *)massOutbreak);
        }
    }
}

void EndMassOutbreak(void)
{
    gSaveBlock1.outbreakPokemonSpecies = 0;
    gSaveBlock1.outbreakLocationMapNum = 0;
    gSaveBlock1.outbreakLocationMapGroup = 0;
    gSaveBlock1.outbreakPokemonLevel = 0;
    gSaveBlock1.outbreakUnk1 = 0;
    gSaveBlock1.outbreakUnk2 = 0;
    gSaveBlock1.outbreakPokemonMoves[0] = 0;
    gSaveBlock1.outbreakPokemonMoves[1] = 0;
    gSaveBlock1.outbreakPokemonMoves[2] = 0;
    gSaveBlock1.outbreakPokemonMoves[3] = 0;
    gSaveBlock1.outbreakUnk4 = 0;
    gSaveBlock1.outbreakPokemonProbability = 0;
    gSaveBlock1.outbreakUnk5 = 0;
}

void UpdateTVShowsPerDay(u16 arg0)
{
    UpdateTimeBeforeMassOutbreak(arg0);
    UpdateMassOutbreakTimeLeft(arg0);
    UpdatePokeNewsCountdown(arg0);
    ResolveWorldOfMastersShow(arg0);
}

void UpdateTimeBeforeMassOutbreak(u16 arg0)
{
    u8 showidx;

    if (gSaveBlock1.outbreakPokemonSpecies == 0)
    {
        for (showidx=0; showidx<24; showidx++)
        {
            if (gSaveBlock1.tvShows[showidx].massOutbreak.kind == TVSHOW_MASS_OUTBREAK
             && gSaveBlock1.tvShows[showidx].massOutbreak.active == 0x01)
            {
                struct TVShowMassOutbreak *massOutbreak = &gSaveBlock1.tvShows[showidx].massOutbreak;

                if (massOutbreak->daysLeft < arg0)
                    massOutbreak->daysLeft = 0;
                else
                    massOutbreak->daysLeft -= arg0;
                break;
            }
        }
    }
}

void UpdateMassOutbreakTimeLeft(u16 arg0)
{
    if (gSaveBlock1.outbreakUnk5 <= arg0)
        EndMassOutbreak();
    else
        gSaveBlock1.outbreakUnk5 -= arg0;
}

void RecordFishingAttemptForTV(bool8 flag)
{
    u8 var0, var1;

    if (flag)
    {
        var0 = sPokemonAnglerAttemptCounters >> 8;
        if (var0 > 4)
            TryPutFishingAdviceOnAir();
        sPokemonAnglerAttemptCounters &= 0xFF;
        var1 = sPokemonAnglerAttemptCounters & 0xFF;
        if (var1 != 0xFF)
            sPokemonAnglerAttemptCounters++;
    }
    else
    {
        var0 = sPokemonAnglerAttemptCounters & 0xFF;
        if (var0 > 4)
            TryPutFishingAdviceOnAir();
        sPokemonAnglerAttemptCounters &= 0xFF00;
        var1 = sPokemonAnglerAttemptCounters >> 8;
        if (var1 != 0xFF)
            sPokemonAnglerAttemptCounters += 0x100;
    }
}

void TryPutFishingAdviceOnAir(void)
{
    sTVShowScratch.var0 = HandleStateTvShowsInitialize(gSaveBlock1.tvShows);
    if (sTVShowScratch.var0 != -1 && IsTvShows(TVSHOW_FISHING_ADVICE) != 1)
    {
        struct TVShowPokemonAngler *pokemonAngler = &gSaveBlock1.tvShows[sTVShowScratch.var0].pokemonAngler;
        register u8 zero asm("r1") = 0;

        asm(""::"r"(zero));
        pokemonAngler->kind = TVSHOW_FISHING_ADVICE;
        pokemonAngler->active = zero;
        pokemonAngler->var02 = sPokemonAnglerAttemptCounters & 0xFF;
        pokemonAngler->var03 = sPokemonAnglerAttemptCounters >> 8;
        pokemonAngler->var04 = sPokemonAnglerSpecies;
        StringCopy(pokemonAngler->playerName, gSaveBlock2.playerName);
        GetPlayerTrainerIdInitialize((TVShow *)pokemonAngler);
    }
}

void SetPokemonAnglerSpecies(u16 var)
{
    sPokemonAnglerSpecies = var;
}

void TryPutWorldOfMastersOnAir(void);

void ResolveWorldOfMastersShow(u16 arg0)
{
    struct TVShowWorldOfMasters *worldOfMasters = &gSaveBlock1.tvShows[24].worldOfMasters;

    if (worldOfMasters->kind == TVSHOW_WORLD_OF_MASTERS)
    {
        if (worldOfMasters->var02 < 20)
            HandleStateTvShow(gSaveBlock1.tvShows, 0x18);
        else
            TryPutWorldOfMastersOnAir();
    }
}
void TryPutWorldOfMastersOnAir(void)
{
    struct TVShowWorldOfMasters *worldOfMastersSrc = &gSaveBlock1.tvShows[24].worldOfMasters;

    if (BernoulliTrial(0xFFFF) == 0)
    {
        sTVShowScratch.var0 = HandleStateTvShowsInitialize(gSaveBlock1.tvShows);
        if (sTVShowScratch.var0 != -1 && IsTvShows(TVSHOW_WORLD_OF_MASTERS) != 1)
        {
            struct TVShowWorldOfMasters *worldOfMastersDst = &gSaveBlock1.tvShows[sTVShowScratch.var0].worldOfMasters;

            worldOfMastersDst->kind = TVSHOW_WORLD_OF_MASTERS;
            worldOfMastersDst->active = 0;
            worldOfMastersDst->var02 = worldOfMastersSrc->var02;
            worldOfMastersDst->var06 = GetGameStat(GAME_STAT_STEPS) - worldOfMastersSrc->var06;
            worldOfMastersDst->var04 = worldOfMastersSrc->var04;
            worldOfMastersDst->var08 = worldOfMastersSrc->var08;
            worldOfMastersDst->var0a = worldOfMastersSrc->var0a;
            StringCopy(worldOfMastersDst->playerName, gSaveBlock2.playerName);
            GetPlayerTrainerIdInitialize((TVShow *)worldOfMastersDst);
        }
    }
}

void TryPutRandomPokeNewsOnAir(void)
{
    u16 rval;

    if (FlagGet(FLAG_SYS_GAME_CLEAR) != 0)
    {
        sTVShowScratch.var0 = GetFirstEmptyPokeNewsSlot(gSaveBlock1.pokeNews);
        if (sTVShowScratch.var0 != -1 && BernoulliTrial(0x28f) != 1)
        {
            rval = (Random() % 3) + 1;
            if (IsAddingPokeNewsDisallowed(rval) != 1)
            {
                gSaveBlock1.pokeNews[sTVShowScratch.var0].kind = rval;
                gSaveBlock1.pokeNews[sTVShowScratch.var0].days = 4;
                gSaveBlock1.pokeNews[sTVShowScratch.var0].state = 1;
            }
        }
    }
}

int GetFirstEmptyPokeNewsSlot(struct PokeNews *pokeNews)
{
    s8 i;

    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        if (pokeNews[i].kind == 0)
            return i;
    }
    return -1;
}

void ClearPokeNews(void)
{
    u8 i;

    for (i = 0; i < POKE_NEWS_COUNT; i++)
        SetSaveBlockPrepare(i);
}

void SetSaveBlockPrepare(u8 arg0)
{
    gSaveBlock1.pokeNews[arg0].kind = 0;
    gSaveBlock1.pokeNews[arg0].state = 0;
    gSaveBlock1.pokeNews[arg0].days = 0;
}

void CompactPokeNews(void)
{
    u8 i, j;

    for (i = 0; i < 15; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind == 0)
        {
            for (j = i + 1; j < POKE_NEWS_COUNT; j++)
            {
                if (gSaveBlock1.pokeNews[j].kind != 0)
                {
                    gSaveBlock1.pokeNews[i] = gSaveBlock1.pokeNews[j];
                    SetSaveBlockPrepare(j);
                    break;
                }
            }
        }
    }
}

u8 FindAnyTVNewsOnTheAir(void)
{
    u8 i;
    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind != 0
         && gSaveBlock1.pokeNews[i].state == 1
         && gSaveBlock1.pokeNews[i].days < 3)
            return i;
    }
    return 0xFF;
}

void DoPokeNews(void)
{
    u8 i;
    i = FindAnyTVNewsOnTheAir();
    if (i == 0xff)
    {
        gSpecialVar_Result = 0;
        return;
    }
    if (gSaveBlock1.pokeNews[i].days == 0)
    {
        gSaveBlock1.pokeNews[i].state = 2;
        if (gLocalTime.hours < 20)
            ShowFieldMessage(gTVNewsTextGroup2[gSaveBlock1.pokeNews[i].kind]);
        else
            ShowFieldMessage(gTVNewsTextGroup3[gSaveBlock1.pokeNews[i].kind]);
    }
    else
    {
        u16 value = gSaveBlock1.pokeNews[i].days;

        ConvertIntToDecimalStringN(gStringVar1, value, 0, 1);
        gSaveBlock1.pokeNews[i].state = 0;
        ShowFieldMessage(gTVNewsTextGroup1[gSaveBlock1.pokeNews[i].kind]);
    }
    gSpecialVar_Result = 1;
}

bool8 GetPriceReduction(u8 arg0)
{
    u8 i;

    if (arg0 == 0)
        return FALSE;
    for (i=0; i<POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind == arg0)
        {
            if (gSaveBlock1.pokeNews[i].state == 2 && IsPriceDiscounted(arg0) != 0)
                return TRUE;
            else
                return FALSE;
        }
    }
    return FALSE;
}

bool8 IsPriceDiscounted(u8 arg0)
{
    switch (arg0)
    {
    case 1:
        if (gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_SLATEPORT_CITY)
         && gSaveBlock1.location.mapNum == MAP_NUM(MAP_SLATEPORT_CITY)
         && gSpecialVar_LastTalked == 0x1a)
            return TRUE;
        else
            return FALSE;
        break;
    case 3:
        if (gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_LILYCOVE_CITY_DEPARTMENT_STORE_ROOFTOP)
         && gSaveBlock1.location.mapNum == MAP_NUM(MAP_LILYCOVE_CITY_DEPARTMENT_STORE_ROOFTOP))
            return TRUE;
        else
            return FALSE;
        break;
    default:
        return TRUE;
    }
}

bool8 IsAddingPokeNewsDisallowed(u8 arg0)
{
    u8 i;

    if (arg0 == 0)
        return TRUE;
    for (i=0; i<POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind == arg0)
            return TRUE;
    }
    return FALSE;
}

void UpdatePokeNewsCountdown(u16 var0)
{
    u8 i;

    for (i=0; i<POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind)
        {
            if (gSaveBlock1.pokeNews[i].days < var0)
            {
                SetSaveBlockPrepare(i);
            }
            else
            {
                if (!gSaveBlock1.pokeNews[i].state && FlagGet(FLAG_SYS_GAME_CLEAR) == 1)
                    gSaveBlock1.pokeNews[i].state = 1;
                gSaveBlock1.pokeNews[i].days -= var0;
            }
        }
    }
    CompactPokeNews();
}

void CopyContestRankToStringVar(u8 strvaridx, u8 rank)
{
    switch (rank)
    {
    case NORMAL_RANK:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_NORMAL]);
        break;
    case SUPER_RANK:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_SUPER]);
        break;
    case HYPER_RANK:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_HYPER]);
        break;
    case MASTER_RANK:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_MASTER]);
        break;
    }
}

void CopyContestCategoryToStringVar(u8 strvaridx, u8 category)
{
    switch (category)
    {
    case CONTEST_COOL:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_COOL]);
        break;
    case CONTEST_BEAUTY:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_BEAUTY]);
        break;
    case CONTEST_CUTE:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_CUTE]);
        break;
    case CONTEST_SMART:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_SMART]);
        break;
    case CONTEST_TOUGH:
        StringCopy(gTVStringVarPtrs[strvaridx], gStdStrings[STDSTRING_TOUGH]);
        break;
    }
}

void SetContestCategoryStringVarForInterview(void)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainer = &gSaveBlock1.tvShows[gSpecialVar_0x8004].bravoTrainer;

    CopyContestCategoryToStringVar(1, bravoTrainer->contestCategory);
}

void ConvertIntToDecimalStringInitialize(u8 arg0, s32 price)
{
    size_t log10val = HandleStateSpecialVarInitialize(price);

    ConvertIntToDecimalStringN(gTVStringVarPtrs[arg0], price, 0, log10val);
}

size_t HandleStateSpecialVarInitialize(int value)
{
    if (value / 10 == 0)
        return 1;
    else if (value / 100 == 0)
        return 2;
    else if (value / 1000 == 0)
        return 3;
    else if (value / 10000 == 0)
        return 4;
    else if (value / 100000 == 0)
        return 5;
    else if (value / 1000000 == 0)
        return 6;
    else if (value / 10000000 == 0)
        return 7;
    else if (value / 100000000 == 0)
        return 8;
    else
        return 1;
}

void HandleIdGetPrice(u8 arg0, struct TVShowSmartShopper *arg1)
{
    u8 i;
    s32 price;
    price = 0;

    for (i = 0; i < 3; i++)
    {
        if (arg1->itemIds[i])
            price += ItemId_GetPrice(arg1->itemIds[i]) * arg1->itemAmounts[i];
    }
    if (arg1->priceReduced == 1)
        ConvertIntToDecimalStringInitialize(arg0, price >> 1);
    else
        ConvertIntToDecimalStringInitialize(arg0, price);
}

bool8 IsTvShows(u8 showIdx)
{
    u8 i;
    //TVShow *tvShows;
    TVShow *tvShows = gSaveBlock1.tvShows;
    u32 trainerId = GetPlayerTrainerId();

    for (i = 5; i < 24; i++)
    {
        if (tvShows[i].common.kind == showIdx)
        {
            if ((trainerId & 0xFF) == tvShows[i].common.trainerIdLo && ((trainerId >> 8) & 0xFF) == tvShows[i].common.trainerIdHi)
                return TRUE;
        }
    }
    return FALSE;
}

void SortPurchasesByQuantity(void)
{
    u8 i, j;
    u16 tmpId, tmpAmount;

    for (i = 0; i < 2; i++)
    {
        for (j = i + 1; j < 3; j++)
        {
            if (gMartPurchaseHistory[i].item_amount < gMartPurchaseHistory[j].item_amount)
            {
                tmpId = gMartPurchaseHistory[i].item_id;
                tmpAmount = gMartPurchaseHistory[i].item_amount;
                gMartPurchaseHistory[i].item_id = gMartPurchaseHistory[j].item_id;
                gMartPurchaseHistory[i].item_amount = gMartPurchaseHistory[j].item_amount;
                gMartPurchaseHistory[j].item_id = tmpId;
                gMartPurchaseHistory[j].item_amount = tmpAmount;
            }
        }
    }
}

void SetSpecialVar(u8 showType)
{
    u8 i;

    for (i = 0; i < 5; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind == showType)
        {
            if(gSaveBlock1.tvShows[i].common.active == 1)
            {
                gSpecialVar_Result = 1;
            }
            else
            {
                HandleStateTvShow(gSaveBlock1.tvShows, i);
                SetSaveBlockInitialize(gSaveBlock1.tvShows);
                Script_FindFirstEmptyNormalTVShowSlot();
            }
            return;
        }
    }
    Script_FindFirstEmptyNormalTVShowSlot();
}

void InterviewBefore(void)
{
    gSpecialVar_Result = FALSE;
    switch (gSpecialVar_0x8005)
    {
    case TVSHOW_FAN_CLUB_LETTER:
        InterviewBefore_FanClubLetter();
        break;
    case TVSHOW_RECENT_HAPPENINGS:
        InterviewBefore_RecentHappenings();
        break;
    case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
        InterviewBefore_PkmnFanClubOpinions();
        break;
    case TVSHOW_UNKN_SHOWTYPE_04:
        InterviewBefore_Dummy();
        break;
    case TVSHOW_NAME_RATER_SHOW:
        InterviewBefore_NameRater();
        break;
    case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
        InterviewBefore_BravoTrainerPkmnProfile();
        break;
    case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
        InterviewBefore_BravoTrainerBTProfile();
        break;
    }
}

void InterviewBefore_FanClubLetter(void)
{
    struct TVShowFanClubLetter *fanclubLetter;

    SetSpecialVar(TVSHOW_FAN_CLUB_LETTER);
    if (gSpecialVar_Result == 0)
    {
        StringCopy(gStringVar1, gSpeciesNames[GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_SPECIES, 0)]);
        fanclubLetter = &gSaveBlock1.tvShows[sTVShowScratch.var0].fanclubLetter;
        HandleStateStateBattleParty(fanclubLetter->pad04, 6);
    }
}

void InterviewBefore_RecentHappenings(void)
{
    struct TVShowRecentHappenings *recentHappenings;

    SetSpecialVar(TVSHOW_RECENT_HAPPENINGS);
    if (gSpecialVar_Result == 0)
    {
        recentHappenings = &gSaveBlock1.tvShows[sTVShowScratch.var0].recentHappenings;
        HandleStateStateBattleParty(recentHappenings->var04, 6);
    }
}

void InterviewBefore_PkmnFanClubOpinions(void)
{
    struct TVShowFanclubOpinions *fanclubOpinions;

    SetSpecialVar(TVSHOW_PKMN_FAN_CLUB_OPINIONS);
    if (gSpecialVar_Result == 0)
    {
        StringCopy(gStringVar1, gSpeciesNames[GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_SPECIES, 0)]);
        GetMonData(&gPlayerParty[GetLeadMonIndex()], MON_DATA_NICKNAME, gStringVar2);
        StringGetEnd10(gStringVar2);
        fanclubOpinions = &gSaveBlock1.tvShows[sTVShowScratch.var0].fanclubOpinions;
        HandleStateStateBattleParty(fanclubOpinions->var1C, 2);
    }
}

void InterviewBefore_Dummy(void)
{
    gSpecialVar_Result = 1;
}

void InterviewBefore_NameRater(void)
{
    SetSpecialVar(TVSHOW_NAME_RATER_SHOW);
}

void InterviewBefore_BravoTrainerPkmnProfile(void)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainer;

    SetSpecialVar(TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE);
    if (gSpecialVar_Result == 0)
    {
        bravoTrainer = &gSaveBlock1.tvShows[sTVShowScratch.var0].bravoTrainer;
        HandleStateStateBattleParty(bravoTrainer->var04, 2);
    }
}

void InterviewBefore_BravoTrainerBTProfile(void)
{
    struct TVShowBravoTrainerBattleTowerSpotlight *bravoTrainerTower;

    SetSpecialVar(TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE);
    if (gSpecialVar_Result == 0)
    {
        bravoTrainerTower = &gSaveBlock1.tvShows[sTVShowScratch.var0].bravoTrainerTower;
        HandleStateStateBattleParty(bravoTrainerTower->var18, 1); // wrong struct ident, fix later
    }
}

u8 NicknameDiffersFromSpeciesName(u8 monIndex)
{
    u32 species;

    GetMonData(&gPlayerParty[monIndex], MON_DATA_NICKNAME, &gStringVar1);
    species = GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES, NULL);
    if (StringCompareWithoutExtCtrlCodes(gSpeciesNames[species], gStringVar1) == 0)
        return FALSE;

    return TRUE;
}

u8 LeadMonNicknamed(void)
{
    return NicknameDiffersFromSpeciesName(GetLeadMonIndex());
}

void HandleStateTvShow(TVShow tvShow[], u8 showidx)
{
    u8 idx;

    tvShow[showidx].common.kind = 0;
    tvShow[showidx].common.active = 0;
    for (idx = 0; idx < 34; idx++)
        tvShow[showidx].common.pad02[idx] = 0;
}

void SetSaveBlockInitialize(TVShow tvShow[])
{
    u8 showidx;
    u8 showidx2;

    for (showidx = 0; showidx < 4; showidx++)
    {
        if (tvShow[showidx].common.kind == 0)
        {
            for (showidx2 = showidx + 1; showidx2 < 5; showidx2++)
            {
                if (tvShow[showidx2].common.kind != 0)
                {
                    tvShow[showidx] = tvShow[showidx2];
                    HandleStateTvShow(tvShow, showidx2);
                    break;
                }
            }
        }
    }
    for (showidx = 5; showidx < 24; showidx++)
    {
        if (tvShow[showidx].common.kind == 0)
        {
            for (showidx2 = showidx + 1; showidx2 < 24; showidx2++)
            {
                if (tvShow[showidx2].common.kind != 0)
                {
                    tvShow[showidx] = tvShow[showidx2];
                    HandleStateTvShow(gSaveBlock1.tvShows, showidx2);
                    break;
                }
            }
        }
    }
}

u16 GetRandomDifferentSpeciesAndNameSeenByPlayer(u8 arg0, u16 arg1)
{
    u16 retval = GetRandomDifferentSpeciesSeenByPlayer(arg1);

    StringCopy(gTVStringVarPtrs[arg0], gSpeciesNames[retval]);
    return retval;
}

u16 GetRandomDifferentSpeciesSeenByPlayer(u16 species)
{
    u16 rspecies;
    u16 cspecies;

    rspecies = (Random() % (NUM_SPECIES - 1)) + 1;
    cspecies = rspecies;
    while (GetSetPokedexFlag(SpeciesToNationalPokedexNum(cspecies), 0) != 1 || cspecies == species)
    {
        if (cspecies == SPECIES_BULBASAUR)
            cspecies = NUM_SPECIES - 1;
        else
            cspecies --;
        if (cspecies == rspecies)
        {
            cspecies = species;
            return cspecies;
        }
    }
    return cspecies;
}

void Script_FindFirstEmptyNormalTVShowSlot(void)
{
    sTVShowScratch.var0 = HandleStateTvShows(gSaveBlock1.tvShows);
    gSpecialVar_0x8006 = sTVShowScratch.var0;
    if (sTVShowScratch.var0 == -1)
        gSpecialVar_Result = 1;
    else
        gSpecialVar_Result = 0;
}

s8 HandleStateTvShows(TVShow tvShow[])
{
    u8 idx;

    for (idx = 0; idx < 5; idx++)
    {
        if (tvShow[idx].common.kind == 0)
            return idx;
    }
    return -1;
}

s8 HandleStateTvShowsInitialize(TVShow tvShow[])
{
    s8 idx;

    for (idx = 5; idx < 24; idx++)
    {
        if (tvShow[idx].common.kind == 0)
            return idx;
    }
    return -1;
}

bool8 BernoulliTrial(u16 value)
{
    if (Random() <= value)
        return FALSE;
    return TRUE;
}

void GetRandomWordFromShow(TVShow *arg0)
{
    u8 i = Random() % 6;

    while (1)
    {
        if (i == 6)
            i = 0;
        if (arg0->recentHappenings.var04[i] != 0xFFFF)
            break;
        i++;
    }
    EasyChat_GetWordText(gStringVar3, arg0->recentHappenings.var04[i]);
}

u8 HandleStateRecentHappenings(struct TVShowNameRaterShow *arg0)
{
    u16 flagsum = 0;
    u8 i = 0;

    if (arg0->pokemonName[0] != 0xFF)
    {
        while (i < 11 && arg0->pokemonName[i] != 0xFF)
        {
            flagsum += arg0->pokemonName[i];
            i++;
        }
    }
    return flagsum & 0x7;
}


void GetNicknameSubstring(u8 arg0, u8 arg1, u8 arg2, u16 arg3, u16 arg4, struct TVShowNameRaterShow *tvShow)
{
    u8 flags[3];
    u16 nameLength;
    u8 i;

    for (i = 0; i < 3; i++)
        flags[i] = EOS;

    if (arg3 == 0)
    {
        nameLength = StringLength(tvShow->trainerName);
        if (arg2 == 0)
        {
            flags[0] = tvShow->trainerName[arg1];
        }
        else if (arg2 == 1)
        {
            flags[0] = tvShow->trainerName[nameLength - arg1];
        }
        else if (arg2 == 2) {
            flags[0] = tvShow->trainerName[arg1];
            flags[1] = tvShow->trainerName[arg1 + 1];
        }
        else
        {
            flags[0] = tvShow->trainerName[nameLength - (arg1 + 2)];
            flags[1] = tvShow->trainerName[nameLength - (arg1 + 1)];
        }
    }
    else if (arg3 == 1)
    {
        nameLength = StringLength(tvShow->pokemonName);
        if (arg2 == 0)
        {
            flags[0] = tvShow->pokemonName[arg1];
        }
        else if (arg2 == 1)
        {
            flags[0] = tvShow->pokemonName[nameLength - arg1];
        }
        else if (arg2 == 2)
        {
            flags[0] = tvShow->pokemonName[arg1];
            flags[1] = tvShow->pokemonName[arg1 + 1];
        }
        else
        {
            flags[0] = tvShow->pokemonName[nameLength - (arg1 + 2)];
            flags[1] = tvShow->pokemonName[nameLength - (arg1 + 1)];
        }
    }
    else
    {
        nameLength = StringLength(gSpeciesNames[arg4]);
        if (arg2 == 0)
        {
            flags[0] = gSpeciesNames[arg4][arg1];
        }
        else if (arg2 == 1)
        {
            flags[0] = gSpeciesNames[arg4][nameLength - arg1];
        }
        else if (arg2 == 2)
        {
            flags[0] = gSpeciesNames[arg4][arg1];
            flags[1] = gSpeciesNames[arg4][arg1 + 1];
        }
        else
        {
            flags[0] = gSpeciesNames[arg4][nameLength - (arg1 + 2)];
            flags[1] = gSpeciesNames[arg4][nameLength - (arg1 + 1)];
        }
    }
    StringCopy(gTVStringVarPtrs[arg0], flags);
}

bool8 TV_IsScriptShowKindAlreadyInQueue(void)
{
    u8 i;

    for (i = 0; i < 5; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind == gSpecialVar_0x8004)
            return TRUE;
    }
    return FALSE;
}

bool8 TV_PutNameRaterShowOnTheAirIfNicnkameChanged(void)
{
    GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_NICKNAME, &gStringVar1);
    if (!StringCompareWithoutExtCtrlCodes(gStringVar3, gStringVar1))
        return FALSE;
    PutNameRaterShowOnTheAir();
    return TRUE;
}

void ChangePokemonNickname_CB(void);

void ChangePokemonNickname(void)
{
    u16 spec;
    u16 gender;
    u32 pval;

    GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_NICKNAME, &gStringVar3);
    GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_NICKNAME, &gStringVar2);
    spec = GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_SPECIES, 0);
    gender = GetMonGender(&(gPlayerParty[gSpecialVar_0x8004]));
    pval = GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_PERSONALITY, 0);
    DoNamingScreen(3, gStringVar2, spec, gender, pval, ChangePokemonNickname_CB);
}

void ChangePokemonNickname_CB(void)
{
    SetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_NICKNAME, gStringVar2);
    CB2_ReturnToFieldContinueScriptPlayMapMusic();
}

void TV_CopyNicknameToStringVar1AndEnsureTerminated(void)
{
    GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_NICKNAME, &gStringVar1);
    StringGetEnd10(gStringVar1);
}

void TV_CheckMonOTIDEqualsPlayerID(void)
{
    if (GetPlayerTrainerId() == GetMonData(&(gPlayerParty[gSpecialVar_0x8004]), MON_DATA_OT_ID, 0))
        gSpecialVar_Result = 0;
    else
        gSpecialVar_Result = 1;
}

u8 GetTVChannelByShowType(u8 arg0)
{
    if (arg0 == 0)
        return 0;
    else if (arg0 > 0 && arg0 <= 20)
        return 2;
    else if (arg0 > 20 && arg0 <= 40)
        return 3;
    else if (arg0 > 40 && arg0 <= 60)
        return 4;
    else
        return 0;
}

u32 GetPlayerTrainerId(void)
{
    return (gSaveBlock2.playerTrainerId[3] << 24) | (gSaveBlock2.playerTrainerId[2] << 16) | (gSaveBlock2.playerTrainerId[1] << 8) | (gSaveBlock2.playerTrainerId[0]);
}

u8 CheckForBigMovieOrEmergencyNewsOnTV(void)
{
    if (gSaveBlock1.location.mapGroup != MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
        return 0;
    if (gSaveBlock2.playerGender == MALE)
    {
        if (gSaveBlock1.location.mapNum != MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
            return 0;
    }
    else
    {
        if (gSaveBlock1.location.mapNum != MAP_NUM(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F))
            return 0;
    }
    if (FlagGet(FLAG_SYS_TV_LATI) == 1)
        return 1;
    if (FlagGet(FLAG_SYS_TV_HOME) == 1)
        return 2;
    return 1;
}

void GetMomOrDadStringForTVMessage(void)
{
    if (gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
    {
        if (gSaveBlock2.playerGender == MALE)
        {
            if (gSaveBlock1.location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
            {
                StringCopy(gStringVar1, gOtherText_Mom);
                VarSet(VAR_TEMP_3, 1);
            }
        }
        else
        {
            if (gSaveBlock1.location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F))
            {
                StringCopy(gStringVar1, gOtherText_Mom);
                VarSet(VAR_TEMP_3, 1);
            }
        }
    }
    if (VarGet(VAR_TEMP_3) == 1)
    {
        StringCopy(gStringVar1, gOtherText_Mom);
    }
    else if (VarGet(VAR_TEMP_3) == 2)
    {
        StringCopy(gStringVar1, gOtherText_Dad);
    }
    else if (VarGet(VAR_TEMP_3) > 2)
    {
        if (VarGet(VAR_TEMP_3) % 2 == 0)
            StringCopy(gStringVar1, gOtherText_Mom);
        else
            StringCopy(gStringVar1, gOtherText_Dad);
    }
    else
    {
        if (Random() % 2 != 0)
        {
            StringCopy(gStringVar1, gOtherText_Mom);
            VarSet(VAR_TEMP_3, 1);
        }
        else
        {
            StringCopy(gStringVar1, gOtherText_Dad);
            VarSet(VAR_TEMP_3, 2);
        }
    }
}

void HideBattleTowerReporter(void)
{
    VarSet(VAR_BRAVO_TRAINER_BATTLE_TOWER_ON, 0);
    RemoveObjectEventByLocalIdAndMap(LOCALID_TOWER_LOBBY_REPORTER, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
}

void SetMixedTVShows(TVShow arg0[TV_SHOWS_COUNT], TVShow arg1[TV_SHOWS_COUNT], TVShow arg2[TV_SHOWS_COUNT], TVShow arg3[TV_SHOWS_COUNT]);

void SetSaveBlockUpdate(void);
void DeactivateShowsWithUnseenSpecies(void);
void DeactivateGameCompleteShowsIfNotUnlocked(void);

void ReceiveTvShowsData(u8 * arg0, u32 arg1, u8 arg2)
{
    u8 i;
    union TVShow (*tvShows)[TV_SHOWS_COUNT];

    for (i = 0; i < 4; i++)
        memcpy(eRecordMixTvShows[i], &arg0[i * arg1], TV_SHOWS_COUNT * sizeof(TVShow));
    tvShows = eRecordMixTvShows;
    switch (arg2)
    {
    case 0:
        SetMixedTVShows(gSaveBlock1.tvShows, tvShows[1], tvShows[2], tvShows[3]);
        break;
    case 1:
        SetMixedTVShows(tvShows[0], gSaveBlock1.tvShows, tvShows[2], tvShows[3]);
        break;
    case 2:
        SetMixedTVShows(tvShows[0], tvShows[1], gSaveBlock1.tvShows, tvShows[3]);
        break;
    case 3:
        SetMixedTVShows(tvShows[0], tvShows[1], tvShows[2], gSaveBlock1.tvShows);
        break;
    }
    SetSaveBlockInitialize(gSaveBlock1.tvShows);
    SetSaveBlockUpdate();
    SetSaveBlockInitialize(gSaveBlock1.tvShows);
    DeactivateShowsWithUnseenSpecies();
    DeactivateGameCompleteShowsIfNotUnlocked();
}

s8 HandleStateTvShowsUpdate(TVShow tvShows[]);
bool8 TryMixTVShow(TVShow * tv1[TV_SHOWS_COUNT], TVShow * tv2[TV_SHOWS_COUNT], u8 idx);
u8 TryMixNormalTVShow(TVShow *tv1, TVShow *tv2, u8 idx);
u8 TryMixRecordMixTVShow(TVShow *tv1, TVShow *tv2, u8 idx);
u8 TryMixOutbreakTVShow(TVShow *tv1, TVShow *tv2, u8 idx);

void SetMixedTVShows(TVShow arg0[TV_SHOWS_COUNT], TVShow arg1[TV_SHOWS_COUNT], TVShow arg2[TV_SHOWS_COUNT], TVShow arg3[TV_SHOWS_COUNT])
{
    u8 i, j;
    TVShow **argslist[4];

    argslist[0] = &arg0;
    argslist[1] = &arg1;
    argslist[2] = &arg2;
    argslist[3] = &arg3;
    sTVShowMixingNumPlayers = GetLinkPlayerCount();
    while (1)
    {
        for (i=0; i<sTVShowMixingNumPlayers; i++)
        {
            if (i == 0)
                sFindThatGamerWhichGame = i;
            sTVShowMixingCurSlot = HandleStateTvShowsUpdate(argslist[i][0]);
            if (sTVShowMixingCurSlot == -1)
            {
                sFindThatGamerWhichGame++;
                if (sFindThatGamerWhichGame == sTVShowMixingNumPlayers)
                    return;
            }
            else
            {
                for (j=0; j<sTVShowMixingNumPlayers-1; j++)
                {
                    sTVShowScratch.var0 = HandleStateTvShowsInitialize(argslist[(i + j + 1) % sTVShowMixingNumPlayers][0]);
                    if (sTVShowScratch.var0 != -1
                     && TryMixTVShow(&argslist[(i + j + 1) % sTVShowMixingNumPlayers][0], &argslist[i][0], (i + j + 1) % sTVShowMixingNumPlayers) == 1)
                        break;
                }
                if (j == sTVShowMixingNumPlayers - 1)
                    HandleStateTvShow(argslist[i][0], sTVShowMixingCurSlot);
            }
        }
    }
}

bool8 TryMixTVShow(TVShow * arg1[TV_SHOWS_COUNT], TVShow * arg2[TV_SHOWS_COUNT], u8 idx)
{
    u8 value;
    u8 switchval;
    TVShow *tv1;
    TVShow *tv2;

    tv1 = *arg1;
    tv2 = *arg2;
    value = FALSE;
    switchval = GetTVChannelByShowType(tv2[sTVShowMixingCurSlot].common.kind);
    switch (switchval)
    {
    case 2:
        value = TryMixNormalTVShow(&tv1[sTVShowScratch.var0], &tv2[sTVShowMixingCurSlot], idx);
        break;
    case 3:
        value = TryMixRecordMixTVShow(&tv1[sTVShowScratch.var0], &tv2[sTVShowMixingCurSlot], idx);
        break;
    case 4:
        value = TryMixOutbreakTVShow(&tv1[sTVShowScratch.var0], &tv2[sTVShowMixingCurSlot], idx);
        break;
    }
    if (value == TRUE)
    {
        HandleStateTvShow(tv2, sTVShowMixingCurSlot);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

u8 TryMixNormalTVShow(TVShow *tv1, TVShow *tv2, u8 idx)
{
    u32 linkTrainerId = GetLinkPlayerTrainerId(idx);

    if ((linkTrainerId & 0xFF) == tv2->common.trainerIdLo && ((linkTrainerId >> 8) & 0xFF) == tv2->common.trainerIdHi)
        return FALSE;
    tv2->common.trainerIdLo = tv2->common.srcTrainerIdLo;
    tv2->common.trainerIdHi = tv2->common.srcTrainerIdHi;
    tv2->common.srcTrainerIdLo = linkTrainerId & 0xFF;
    tv2->common.srcTrainerIdHi = linkTrainerId >> 8;
    *tv1 = *tv2;
    tv1->common.active = 1;
    return TRUE;
}

u8 TryMixRecordMixTVShow(TVShow *tv1, TVShow *tv2, u8 idx)
{
    u32 linkTrainerId = GetLinkPlayerTrainerId(idx);
    if ((linkTrainerId & 0xFF) == tv2->common.srcTrainerIdLo && ((linkTrainerId >> 8) & 0xFF) == tv2->common.srcTrainerIdHi)
        return FALSE;
    if ((linkTrainerId & 0xFF) == tv2->common.trainerIdLo && ((linkTrainerId >> 8) & 0xFF) == tv2->common.trainerIdHi)
        return FALSE;
    tv2->common.srcTrainerIdLo = tv2->common.srcTrainerId2Lo;
    tv2->common.srcTrainerIdHi = tv2->common.srcTrainerId2Hi;
    tv2->common.srcTrainerId2Lo = linkTrainerId & 0xFF;
    tv2->common.srcTrainerId2Hi = linkTrainerId >> 8;
    *tv1 = *tv2;
    tv1->common.active = 1;
    return TRUE;
}

u8 TryMixOutbreakTVShow(TVShow *tv1, TVShow *tv2, u8 idx)
{
    u32 linkTrainerId = GetLinkPlayerTrainerId(idx);
    if ((linkTrainerId & 0xFF) == tv2->common.trainerIdLo && ((linkTrainerId >> 8) & 0xFF) == tv2->common.trainerIdHi)
        return FALSE;
    tv2->common.trainerIdLo = tv2->common.srcTrainerIdLo;
    tv2->common.trainerIdHi = tv2->common.srcTrainerIdHi;
    tv2->common.srcTrainerIdLo = linkTrainerId & 0xFF;
    tv2->common.srcTrainerIdHi = linkTrainerId >> 8;
    *tv1 = *tv2;
    tv1->common.active = 1;
    tv1->common.var16[0] = 1;
    return TRUE;
}

s8 HandleStateTvShowsUpdate(TVShow tvShows[])
{
    u8 i;
    for (i = 0; i < 24; i++)
    {
        if (tvShows[i].common.active == 0 && (u8)(tvShows[i].common.kind - 1) < 60)
            return i;
    }
    return -1;
}

void DeactivateShowsWithUnseenSpecies(void)
{
    u16 i;
    u16 j;

    for (i = 0; i < 24; i++)
    {
        switch (gSaveBlock1.tvShows[i].common.kind)
        {
            case 0:
            case TVSHOW_RECENT_HAPPENINGS:
            case TVSHOW_SMART_SHOPPER:
            case TVSHOW_MASS_OUTBREAK:
                break;
            case TVSHOW_FAN_CLUB_LETTER:
                j = (&gSaveBlock1.tvShows[i])->fanclubLetter.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
                j = (&gSaveBlock1.tvShows[i])->fanclubOpinions.var02;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_UNKN_SHOWTYPE_04:
                j = (&gSaveBlock1.tvShows[i])->unkShow04.var06;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_NAME_RATER_SHOW:
                j = (&gSaveBlock1.tvShows[i])->nameRaterShow.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                j = (&gSaveBlock1.tvShows[i])->nameRaterShow.var1C;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
                j = (&gSaveBlock1.tvShows[i])->bravoTrainer.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
                j = (&gSaveBlock1.tvShows[i])->bravoTrainerTower.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                j = (&gSaveBlock1.tvShows[i])->bravoTrainerTower.defeatedSpecies;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_POKEMON_TODAY_CAUGHT:
                j = (&gSaveBlock1.tvShows[i])->pokemonToday.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_POKEMON_TODAY_FAILED:
                j = (&gSaveBlock1.tvShows[i])->pokemonTodayFailed.species;
                DeactivateShowIfNotSeenSpecies(j, i);
                j = (&gSaveBlock1.tvShows[i])->pokemonTodayFailed.species2;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_FISHING_ADVICE:
                j = (&gSaveBlock1.tvShows[i])->pokemonAngler.var04;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            case TVSHOW_WORLD_OF_MASTERS:
                j = (&gSaveBlock1.tvShows[i])->worldOfMasters.var08;
                DeactivateShowIfNotSeenSpecies(j, i);
                j = (&gSaveBlock1.tvShows[i])->worldOfMasters.var04;
                DeactivateShowIfNotSeenSpecies(j, i);
                break;
            default:
                SetSaveBlockCleanup(i);
        }
    }
}

void SetSaveBlockCleanup(u8 showidx)
{
    gSaveBlock1.tvShows[showidx].common.active = 0;
}

void DeactivateShowIfNotSeenSpecies(u16 species, u8 showidx)
{
    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), 0) == 0)
        gSaveBlock1.tvShows[showidx].common.active = 0;
}

void DeactivateGameCompleteShowsIfNotUnlocked(void)
{
    u16 i;

    if (FlagGet(FLAG_SYS_GAME_CLEAR) == TRUE)
        return;
    for (i = 0; i < 24; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind == TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE)
            gSaveBlock1.tvShows[i].common.active = 0;
        else if (gSaveBlock1.tvShows[i].common.kind == TVSHOW_MASS_OUTBREAK)
            gSaveBlock1.tvShows[i].common.active = 0;
    }
}

void GetTVChannelByShow(void)
{
    u8 i;

    for (i = 0; i < 5; i++)
    {
        if (GetTVChannelByShowType(gSaveBlock1.tvShows[i].common.kind) == 2)
            gSaveBlock1.tvShows[i].common.active = 0;
    }
}

void SetSaveBlockUpdate(void)
{
    s8 showIdx;
    s8 count;
    count = 0;

    for (showIdx = 5; showIdx < 24; showIdx++)
    {
        if (gSaveBlock1.tvShows[showIdx].common.kind == 0)
            count++;
    }
    for (showIdx = 0; showIdx < 5 - count; showIdx++)
        HandleStateTvShow(gSaveBlock1.tvShows, showIdx+5);
}

void SetMixedPokeNews(struct PokeNews[POKE_NEWS_COUNT], struct PokeNews[POKE_NEWS_COUNT], struct PokeNews[POKE_NEWS_COUNT], struct PokeNews[POKE_NEWS_COUNT]);
void ClearInvalidPokeNews(void);
void ClearPokeNewsIfGameNotComplete(void);
s8 HandleStateTVShowMixing(struct PokeNews[POKE_NEWS_COUNT], u8);
void InitTryMixPokeNewsShow(struct PokeNews *[POKE_NEWS_COUNT], struct PokeNews *[POKE_NEWS_COUNT]);

void ReceivePokeNewsData(void * a0, u32 a1, u8 a2)
{
    struct PokeNews (* pokeNews)[POKE_NEWS_COUNT];
    u8 i;

    for (i = 0; i < 4; i++)
        memcpy(eRecordMixPokeNews[i], a0 + i * a1, 64);
    
    pokeNews = eRecordMixPokeNews;
    switch (a2)
    {
    case 0:
        SetMixedPokeNews(gSaveBlock1.pokeNews, pokeNews[1], pokeNews[2], pokeNews[3]);
        break;
    case 1:
        SetMixedPokeNews(pokeNews[0], gSaveBlock1.pokeNews, pokeNews[2], pokeNews[3]);
        break;
    case 2:
        SetMixedPokeNews(pokeNews[0], pokeNews[1], gSaveBlock1.pokeNews, pokeNews[3]);
        break;
    case 3:
        SetMixedPokeNews(pokeNews[0], pokeNews[1], pokeNews[2], gSaveBlock1.pokeNews);
        break;
    }
    ClearInvalidPokeNews();
    ClearPokeNewsIfGameNotComplete();
}

void SetMixedPokeNews(struct PokeNews a0[POKE_NEWS_COUNT], struct PokeNews a1[POKE_NEWS_COUNT], struct PokeNews a2[POKE_NEWS_COUNT], struct PokeNews a3[POKE_NEWS_COUNT])
{
    u8 i;
    u8 j;
    u8 k;
    struct PokeNews ** arglist[4];

    arglist[0] = &a0;
    arglist[1] = &a1;
    arglist[2] = &a2;
    arglist[3] = &a3;
    sTVShowNewsMixingNumPlayers = GetLinkPlayerCount();
    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        for (j = 0; j < sTVShowNewsMixingNumPlayers; j++)
        {
            sTVShowMixingCurSlot = HandleStateTVShowMixing(*arglist[j], i);
            if (sTVShowMixingCurSlot != -1)
            {
                for (k = 0; k < sTVShowNewsMixingNumPlayers-1; k++)
                {
                    sTVShowScratch.var0 = GetFirstEmptyPokeNewsSlot(*arglist[(j + k + 1) % sTVShowNewsMixingNumPlayers]);
                    if (sTVShowScratch.var0 != -1)
                        InitTryMixPokeNewsShow(arglist[(j + k + 1) % sTVShowNewsMixingNumPlayers], arglist[j]);
                }
            }
        }
    }
}

void InitTryMixPokeNewsShow(struct PokeNews *arg0[POKE_NEWS_COUNT], struct PokeNews *arg1[POKE_NEWS_COUNT])
{
    struct PokeNews *str0;
    struct PokeNews *str1;

    str0 = arg0[0];
    str1 = arg1[0];
    str1 += sTVShowMixingCurSlot;
    TryMixPokeNewsShow(str0, str1, sTVShowScratch.var0);
}

bool8 TryMixPokeNewsShow(struct PokeNews *arg0, struct PokeNews *arg1, s8 arg2)
{
    u8 i;

    if (arg1->kind == 0)
        return FALSE;
    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        if (arg0[i].kind == arg1->kind)
            return FALSE;
    }
    arg0[arg2].kind = arg1->kind;
    arg0[arg2].state = 1;
    arg0[arg2].days = arg1->days;
    return TRUE;
}

s8 HandleStateTVShowMixing(struct PokeNews *arg0, u8 arg1)
{
    if (arg0[arg1].kind == 0)
        return -1;
    return arg1;
}

void ClearInvalidPokeNews(void)
{
    u8 i;

    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind > 3)
            SetSaveBlockPrepare(i);
    }
    CompactPokeNews();
}

void ClearPokeNewsIfGameNotComplete(void)
{
    u8 i;

    if (FlagGet(FLAG_SYS_GAME_CLEAR) != 1)
    {
        for (i = 0; i < POKE_NEWS_COUNT; i++)
            gSaveBlock1.pokeNews[i].state = 0;
    }
}

void DoTVShow(void)
{
    if (gSaveBlock1.tvShows[gSpecialVar_0x8004].common.active != 0)
    {
        switch (gSaveBlock1.tvShows[gSpecialVar_0x8004].common.kind)
        {
        case TVSHOW_FAN_CLUB_LETTER:
            DoTVShowPokemonFanClubLetter();
            break;
        case TVSHOW_RECENT_HAPPENINGS:
            DoTVShowRecentHappenings();
            break;
        case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
            DoTVShowPokemonFanClubOpinions();
            break;
        case TVSHOW_UNKN_SHOWTYPE_04:
            nullsub_22();
            break;
        case TVSHOW_MASS_OUTBREAK:
            DoTVShowPokemonNewsMassOutbreak();
            break;
        case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
            DoTVShowBravoTrainerPokemonProfile();
            break;
        case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
            DoTVShowBravoTrainerBattleTowerProfile();
            break;
        case TVSHOW_POKEMON_TODAY_CAUGHT:
            DoTVShowPokemonTodaySuccessfulCapture();
            break;
        case TVSHOW_SMART_SHOPPER:
            DoTVShowTodaysSmartShopper();
            break;
        case TVSHOW_NAME_RATER_SHOW:
            DoTVShowTheNameRaterShow();
            break;
        case TVSHOW_POKEMON_TODAY_FAILED:
            DoTVShowPokemonTodayFailedCapture();
            break;
        case TVSHOW_FISHING_ADVICE:
            DoTVShowPokemonAngler();
            break;
        case TVSHOW_WORLD_OF_MASTERS:
            DoTVShowTheWorldOfMasters();
            break;
        }
    }
}

#define TVShowConvertInternationalString(dest, src, language) StringCopy(dest, src)

void DoTVShowBravoTrainerPokemonProfile(void)
{
    struct TVShowBravoTrainerPokemonProfiles *bravoTrainer = &gSaveBlock1.tvShows[gSpecialVar_0x8004].bravoTrainer;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch(state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        CopyContestCategoryToStringVar(1, bravoTrainer->contestCategory);
        CopyContestRankToStringVar(2, bravoTrainer->contestRank);
        if (!StringCompareWithoutExtCtrlCodes(gSpeciesNames[bravoTrainer->species], bravoTrainer->pokemonNickname))
            sTVShowState = 8;
        else
            sTVShowState = 1;
        break;
    case 1:
        StringCopy(gStringVar1, gSpeciesNames[bravoTrainer->species]);
        StringCopy10(gStringVar2, bravoTrainer->pokemonNickname);
        CopyContestCategoryToStringVar(2, bravoTrainer->contestCategory);
        sTVShowState = 2;
        break;
    case 2:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        if (bravoTrainer->contestResult == 0) // placed first
            sTVShowState = 3;
        else
            sTVShowState = 4;
        break;
    case 3:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        EasyChat_GetWordText(gStringVar2, bravoTrainer->var04[0]);
        ConvertIntToDecimalStringInitialize(2, bravoTrainer->contestResult + 1);
        sTVShowState = 5;
        break;
    case 4:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        EasyChat_GetWordText(gStringVar2, bravoTrainer->var04[0]);
        ConvertIntToDecimalStringInitialize(2, bravoTrainer->contestResult + 1);
        sTVShowState = 5;
        break;
    case 5:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        CopyContestCategoryToStringVar(1, bravoTrainer->contestCategory);
        EasyChat_GetWordText(gStringVar3, bravoTrainer->var04[1]);
        if (bravoTrainer->var14)
            sTVShowState = 6;
        else
            sTVShowState = 7;
        break;
    case 6:
        StringCopy(gStringVar1, gSpeciesNames[bravoTrainer->species]);
        StringCopy(gStringVar2, gMoveNames[bravoTrainer->var14]);
        EasyChat_GetWordText(gStringVar3, bravoTrainer->var04[1]);
        sTVShowState = 7;
        break;
    case 7:
        TVShowConvertInternationalString(gStringVar1, bravoTrainer->playerName, bravoTrainer->language);
        StringCopy(gStringVar2, gSpeciesNames[bravoTrainer->species]);
        TVShowDone();
        break;
    case 8:
        StringCopy(gStringVar1, gSpeciesNames[bravoTrainer->species]);
        sTVShowState = 2;
        break;
    }
    ShowFieldMessage(gTVBravoTrainerTextGroup[state]);
}

void DoTVShowBravoTrainerBattleTowerProfile(void)
{
    struct TVShowBravoTrainerBattleTowerSpotlight *bravoTrainerTower = &gSaveBlock1.tvShows[gSpecialVar_0x8004].bravoTrainerTower;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch(state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->trainerName, bravoTrainerTower->language);
        StringCopy(gStringVar2, gSpeciesNames[bravoTrainerTower->species]);
        if (bravoTrainerTower->var16 >= 7)
            sTVShowState = 1;
        else
            sTVShowState = 2;
        break;
    case 1:
        ConvertIntToDecimalStringInitialize(0, bravoTrainerTower->btLevel);
        ConvertIntToDecimalStringInitialize(1, bravoTrainerTower->var16);
        if (bravoTrainerTower->var1c == 1)
            sTVShowState = 3;
        else
            sTVShowState = 4;
        break;
    case 2:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        ConvertIntToDecimalStringInitialize(1, bravoTrainerTower->var16 + 1);
        if (bravoTrainerTower->var1b == 0)
            sTVShowState = 5;
        else
            sTVShowState = 6;
        break;
    case 3:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        StringCopy(gStringVar2, gSpeciesNames[bravoTrainerTower->defeatedSpecies]);
        if (bravoTrainerTower->var1b == 0)
            sTVShowState = 5;
        else
            sTVShowState = 6;
        break;
    case 4:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        StringCopy(gStringVar2, gSpeciesNames[bravoTrainerTower->defeatedSpecies]);
        if (bravoTrainerTower->var1b == 0)
            sTVShowState = 5;
        else
            sTVShowState = 6;
        break;
    case 5:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        sTVShowState = 11;
        break;
    case 6:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        sTVShowState = 11;
        break;
    case 7:
        sTVShowState = 11;
        break;
    case 8:
    case 9:
    case 10:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->trainerName, bravoTrainerTower->language);
        sTVShowState = 11;
        break;
    case 11:
        EasyChat_GetWordText(gStringVar1, bravoTrainerTower->var18[0]);
        if (bravoTrainerTower->var1b == 0)
            sTVShowState = 12;
        else
            sTVShowState = 13;
        break;
    case 12:
    case 13:
        EasyChat_GetWordText(gStringVar1, bravoTrainerTower->var18[0]);
        TVShowConvertInternationalString(gStringVar2, bravoTrainerTower->trainerName, bravoTrainerTower->language);
        TVShowConvertInternationalString(gStringVar3, bravoTrainerTower->enemyTrainerName, bravoTrainerTower->language);
        sTVShowState = 14;
        break;
    case 14:
        TVShowConvertInternationalString(gStringVar1, bravoTrainerTower->trainerName, bravoTrainerTower->language);
        StringCopy(gStringVar2, gSpeciesNames[bravoTrainerTower->species]);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVBravoTrainerBattleTowerTextGroup[state]);
}

void DoTVShowTodaysSmartShopper(void)
{
    struct TVShowSmartShopper *smartShopper = &gSaveBlock1.tvShows[gSpecialVar_0x8004].smartshopperShow;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch(state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, smartShopper->playerName, smartShopper->language);
        GetMapSectionName(gStringVar2, smartShopper->shopLocation, 0);
        if (smartShopper->itemAmounts[0] >= 0xff)
            sTVShowState = 11;
        else
            sTVShowState = 1;
        break;
    case 1:
        TVShowConvertInternationalString(gStringVar1, smartShopper->playerName, smartShopper->language);
        StringCopy(gStringVar2, ItemId_GetName(smartShopper->itemIds[0]));
        ConvertIntToDecimalStringInitialize(2, smartShopper->itemAmounts[0]);
        sTVShowState += (Random() % 4) + 1;
        break;
    case 2:
    case 4:
    case 5:
        if (smartShopper->itemIds[1] != 0)
            sTVShowState = 6;
        else
            sTVShowState = 10;
        break;
    case 3:
        ConvertIntToDecimalStringInitialize(2, smartShopper->itemAmounts[0] + 1);
        if (smartShopper->itemIds[1] != 0)
            sTVShowState = 6;
        else
            sTVShowState = 10;
        break;
    case 6:
        StringCopy(gStringVar2, ItemId_GetName(smartShopper->itemIds[1]));
        ConvertIntToDecimalStringInitialize(2, smartShopper->itemAmounts[1]);
        if (smartShopper->itemIds[2] != 0)
            sTVShowState = 7;
        else if (smartShopper->priceReduced == 1)
            sTVShowState = 8;
        else
            sTVShowState = 9;
        break;
    case 7:
        StringCopy(gStringVar2, ItemId_GetName(smartShopper->itemIds[2]));
        ConvertIntToDecimalStringInitialize(2, smartShopper->itemAmounts[2]);
        if (smartShopper->priceReduced == 1)
            sTVShowState = 8;
        else
            sTVShowState = 9;
        break;
    case 8:
        if (smartShopper->itemAmounts[0] < 0xff)
            sTVShowState = 9;
        else
            sTVShowState = 12;
        break;
    case 9:
        HandleIdGetPrice(1, smartShopper);
        TVShowDone();
        break;
    case 10:
        if (smartShopper->priceReduced == 1)
            sTVShowState = 8;
        else
            sTVShowState = 9;
        break;
    case 11:
        TVShowConvertInternationalString(gStringVar1, smartShopper->playerName, smartShopper->language);
        StringCopy(gStringVar2, ItemId_GetName(smartShopper->itemIds[0]));
        if (smartShopper->priceReduced == 1)
            sTVShowState = 8;
        else
            sTVShowState = 12;
        break;
    case 12:
        TVShowConvertInternationalString(gStringVar1, smartShopper->playerName, smartShopper->language);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVSmartShopperTextGroup[state]);
}

void DoTVShowTheNameRaterShow(void)
{
    u8 state;
    struct TVShowNameRaterShow *nameRaterShow = &gSaveBlock1.tvShows[gSpecialVar_0x8004].nameRaterShow;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, nameRaterShow->trainerName, nameRaterShow->language);
        StringCopy(gStringVar2, gSpeciesNames[nameRaterShow->species]);
        StringCopy10(gStringVar3, nameRaterShow->pokemonName);
        sTVShowState = HandleStateRecentHappenings(nameRaterShow) + 1;
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (nameRaterShow->random == 0)
            sTVShowState = 9;
        else if (nameRaterShow->random == 1)
            sTVShowState = 10;
        else if (nameRaterShow->random == 2)
            sTVShowState = 11;
        break;
    case 2:
        TVShowConvertInternationalString(gStringVar1, nameRaterShow->trainerName, nameRaterShow->language);
        if (nameRaterShow->random == 0)
            sTVShowState = 9;
        else if (nameRaterShow->random == 1)
            sTVShowState = 10;
        else if (nameRaterShow->random == 2)
            sTVShowState = 11;
        break;
    case 9:
    case 10:
    case 11:
        StringCopy10(gStringVar1, nameRaterShow->pokemonName);
        GetNicknameSubstring(1, 0, 0, 1, 0, nameRaterShow);
        GetNicknameSubstring(2, 1, 0, 1, 0, nameRaterShow);
        sTVShowState = 12;
        break;
    case 12:
        if (nameRaterShow->random2 == 0)
            sTVShowState = 13;
        else
            sTVShowState = 15;
        break;
    case 13:
        StringCopy(gStringVar1, nameRaterShow->trainerName);
        GetNicknameSubstring(1, 0, 2, 0, 0, nameRaterShow);
        GetNicknameSubstring(2, 0, 3, 1, 0, nameRaterShow);
        sTVShowState = 14;
        break;
    case 14:
        GetNicknameSubstring(1, 0, 2, 1, 0, nameRaterShow);
        GetNicknameSubstring(2, 0, 3, 0, 0, nameRaterShow);
        sTVShowState = 18;
        break;
    case 15:
        GetNicknameSubstring(0, 0, 2, 1, 0, nameRaterShow);
        StringCopy(gStringVar2, gSpeciesNames[nameRaterShow->species]);
        GetNicknameSubstring(2, 0, 3, 2, nameRaterShow->species, nameRaterShow);
        sTVShowState = 16;
        break;
    case 16:
        GetNicknameSubstring(0, 0, 2, 2, nameRaterShow->species, nameRaterShow);
        GetNicknameSubstring(2, 0, 3, 1, 0, nameRaterShow);
        sTVShowState = 17;
        break;
    case 17:
        GetNicknameSubstring(0, 0, 2, 1, 0, nameRaterShow);
        StringCopy(gStringVar2, gSpeciesNames[nameRaterShow->var1C]);
        GetNicknameSubstring(2, 0, 3, 2, nameRaterShow->var1C, nameRaterShow);
        sTVShowState = 18;
        break;
    case 18:
        StringCopy10(gStringVar1, nameRaterShow->pokemonName);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVNameRaterTextGroup[state]);
}

void DoTVShowPokemonTodaySuccessfulCapture(void)
{
    struct TVShowPokemonToday *pokemonToday = &gSaveBlock1.tvShows[gSpecialVar_0x8004].pokemonToday;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, pokemonToday->playerName, pokemonToday->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonToday->species]);
        StringCopy10(gStringVar3, pokemonToday->nickname);
        if (pokemonToday->ball == ITEM_MASTER_BALL)
            sTVShowState = 5;
        else
            sTVShowState = 1;
        break;
    case 1:
        sTVShowState = 2;
        break;
    case 2:
        StringCopy(gStringVar2, ItemId_GetName(pokemonToday->ball));
        ConvertIntToDecimalStringInitialize(2, pokemonToday->var12);
        if (pokemonToday->var12 < 4)
            sTVShowState = 3;
        else
            sTVShowState = 4;
        break;
    case 3:
        TVShowConvertInternationalString(gStringVar1, pokemonToday->playerName, pokemonToday->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonToday->species]);
        StringCopy10(gStringVar3, pokemonToday->nickname);
        sTVShowState = 6;
        break;
    case 4:
        sTVShowState = 6;
        break;
    case 5:
        TVShowConvertInternationalString(gStringVar1, pokemonToday->playerName, pokemonToday->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonToday->species]);
        sTVShowState = 6;
        break;
    case 6:
        TVShowConvertInternationalString(gStringVar1, pokemonToday->playerName, pokemonToday->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonToday->species]);
        StringCopy10(gStringVar3, pokemonToday->nickname);
        sTVShowState += (Random() % 4) + 1;
        break;
    case 7:
    case 8:
        StringCopy(gStringVar1, gSpeciesNames[pokemonToday->species]);
        StringCopy10(gStringVar2, pokemonToday->nickname);
        GetRandomDifferentSpeciesAndNameSeenByPlayer(2, pokemonToday->species);
        sTVShowState = 11;
        break;
    case 9:
    case 10:
        StringCopy(gStringVar1, gSpeciesNames[pokemonToday->species]);
        StringCopy10(gStringVar2, pokemonToday->nickname);
        sTVShowState = 11;
        break;
    case 11:
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVPokemonTodayTextGroup[state]);
}

void DoTVShowPokemonTodayFailedCapture(void)
{
    struct TVShowPokemonTodayFailed *pokemonTodayFailed = &gSaveBlock1.tvShows[gSpecialVar_0x8004].pokemonTodayFailed;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, pokemonTodayFailed->playerName, pokemonTodayFailed->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonTodayFailed->species]);
        sTVShowState = 1;
        break;
    case 1:
        TVShowConvertInternationalString(gStringVar1, pokemonTodayFailed->playerName, pokemonTodayFailed->language);
        GetMapSectionName(gStringVar2, pokemonTodayFailed->var12, 0);
        StringCopy(gStringVar3, gSpeciesNames[pokemonTodayFailed->species2]);
        if (pokemonTodayFailed->var11 == 1)
            sTVShowState = 3;
        else
            sTVShowState = 2;
        break;
    case 2:
    case 3:
        TVShowConvertInternationalString(gStringVar1, pokemonTodayFailed->playerName, pokemonTodayFailed->language);
        ConvertIntToDecimalStringInitialize(1, pokemonTodayFailed->var10);
        if ((Random() % 3) == 0)
            sTVShowState = 5;
        else
            sTVShowState = 4;
        break;
    case 4:
    case 5:
        TVShowConvertInternationalString(gStringVar1, pokemonTodayFailed->playerName, pokemonTodayFailed->language);
        sTVShowState = 6;
        break;
    case 6:
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVPokemonTodayFailedCaptureTextGroup[state]);
}

void DoTVShowPokemonFanClubLetter(void)
{
    struct TVShowFanClubLetter *fanclubLetter = &gSaveBlock1.tvShows[gSpecialVar_0x8004].fanclubLetter;
    u8 state;
    u16 rval;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, fanclubLetter->playerName, fanclubLetter->language);
        StringCopy(gStringVar2, gSpeciesNames[fanclubLetter->species]);
        sTVShowState = 50;
        break;
    case 1:
        rval = (Random() % 4) + 1;
        if (rval == 1)
            sTVShowState = 2;
        else
            sTVShowState = rval + 2;
        break;
    case 2:
        sTVShowState = 51;
        break;
    case 3:
        sTVShowState += (Random() % 3) + 1;
        break;
    case 4:
    case 5:
    case 6:
        GetRandomWordFromShow((TVShow *)fanclubLetter);
        sTVShowState = 7;
        break;
    case 7:
        rval = (Random() % 0x1f) + 0x46;
        ConvertIntToDecimalStringInitialize(2, rval);
        TVShowDone();
        break;
    case 50:
        ConvertEasyChatWordsToString(gStringVar4, fanclubLetter->pad04, 2, 2);
        ShowFieldMessage(gStringVar4);
        sTVShowState = 1;
        return;
    case 51:
        ConvertEasyChatWordsToString(gStringVar4, fanclubLetter->pad04, 2, 2);
        ShowFieldMessage(gStringVar4);
        sTVShowState = 3;
        return;
    }
    ShowFieldMessage(gTVFanClubTextGroup[state]);
}

void DoTVShowRecentHappenings(void)
{
    struct TVShowRecentHappenings *recentHappenings = &gSaveBlock1.tvShows[gSpecialVar_0x8004].recentHappenings;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, recentHappenings->playerName, recentHappenings->language);
        GetRandomWordFromShow((TVShow *)recentHappenings);
        sTVShowState = 50;
        break;
    case 1:
        sTVShowState += 1 + (Random() % 3);
        break;
    case 2:
    case 3:
    case 4:
        sTVShowState = 5;
        break;
    case 5:
        TVShowDone();
        break;
    case 50:
        ConvertEasyChatWordsToString(gStringVar4, recentHappenings->var04, 2, 2);
        ShowFieldMessage(gStringVar4);
        sTVShowState = 1;
        return;
    }
    ShowFieldMessage(gTVRecentHappeningsTextGroup[state]);
}

void DoTVShowPokemonFanClubOpinions(void)
{
    struct TVShowFanclubOpinions *fanclubOpinions = &gSaveBlock1.tvShows[gSpecialVar_0x8004].fanclubOpinions;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, fanclubOpinions->playerName, fanclubOpinions->language);
        StringCopy(gStringVar2, gSpeciesNames[fanclubOpinions->var02]);
        StringCopy10(gStringVar3, fanclubOpinions->var10);
        sTVShowState = fanclubOpinions->var04B + 1;
        break;
    case 1:
    case 2:
    case 3:
        TVShowConvertInternationalString(gStringVar1, fanclubOpinions->playerName, fanclubOpinions->language);
        StringCopy(gStringVar2, gSpeciesNames[fanclubOpinions->var02]);
        EasyChat_GetWordText(gStringVar3, fanclubOpinions->var1C[0]);
        sTVShowState = 4;
        break;
    case 4:
        TVShowConvertInternationalString(gStringVar1, fanclubOpinions->playerName, fanclubOpinions->language);
        EasyChat_GetWordText(gStringVar3, fanclubOpinions->var1C[1]);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVFanClubOpinionsTextGroup[state]);
}

void nullsub_22(void)
{
}

void DoTVShowPokemonNewsMassOutbreak(void)
{
    struct TVShowMassOutbreak *massOutbreak = &gSaveBlock1.tvShows[gSpecialVar_0x8004].massOutbreak;

    GetMapSectionName(gStringVar1, massOutbreak->locationMapNum, 0);
    StringCopy(gStringVar2, gSpeciesNames[massOutbreak->species]);
    TVShowDone();
    StartMassOutbreak();
    ShowFieldMessage(gTVPokemonOutbreakTextGroup[sTVShowState]);
}

void DoTVShowInSearchOfTrainers(void)
{
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        GetMapSectionName(gStringVar1, gSaveBlock1.gabbyAndTyData.mapnum, 0);
        if (gSaveBlock1.gabbyAndTyData.battleNum > 1)
            sTVShowState = 1;
        else
            sTVShowState = 2;
        break;
    case 1:
        sTVShowState = 2;
        break;
    case 2:
        if (gSaveBlock1.gabbyAndTyData.valA_0 == 0)
            sTVShowState = 4;
        else if (gSaveBlock1.gabbyAndTyData.valA_3 != 0)
            sTVShowState = 5;
        else if (gSaveBlock1.gabbyAndTyData.valA_2 != 0)
            sTVShowState = 6;
        else if (gSaveBlock1.gabbyAndTyData.valA_1 != 0)
            sTVShowState = 7;
        else
            sTVShowState = 3;
        break;
    case 3:
        StringCopy(gStringVar1, gSpeciesNames[gSaveBlock1.gabbyAndTyData.mon1]);
        StringCopy(gStringVar2, gMoveNames[gSaveBlock1.gabbyAndTyData.lastMove]);
        StringCopy(gStringVar3, gSpeciesNames[gSaveBlock1.gabbyAndTyData.mon2]);
        sTVShowState = 8;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        sTVShowState = 8;
        break;
    case 8:
        EasyChat_GetWordText(gStringVar1, gSaveBlock1.gabbyAndTyData.quote);
        StringCopy(gStringVar2, gSpeciesNames[gSaveBlock1.gabbyAndTyData.mon1]);
        StringCopy(gStringVar3, gSpeciesNames[gSaveBlock1.gabbyAndTyData.mon2]);
        gSpecialVar_Result = 1;
        sTVShowState = 0;;
        TakeTVShowInSearchOfTrainersOffTheAir();
        break;
    }
    ShowFieldMessage(gTVGabbyAndTyTextGroup[state]);
}

void DoTVShowPokemonAngler(void)
{
    struct TVShowPokemonAngler *pokemonAngler = &gSaveBlock1.tvShows[gSpecialVar_0x8004].pokemonAngler;
    u8 state;

    gSpecialVar_Result = 0;
    if (pokemonAngler->var02 < pokemonAngler->var03)
        sTVShowState = 0;
    else
        sTVShowState = 1;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, pokemonAngler->playerName, pokemonAngler->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonAngler->var04]);
        ConvertIntToDecimalStringInitialize(2, pokemonAngler->var03);
        TVShowDone();
        break;
    case 1:
        TVShowConvertInternationalString(gStringVar1, pokemonAngler->playerName, pokemonAngler->language);
        StringCopy(gStringVar2, gSpeciesNames[pokemonAngler->var04]);
        ConvertIntToDecimalStringInitialize(2, pokemonAngler->var02);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVFishingGuruAdviceTextGroup[state]);
}

void DoTVShowTheWorldOfMasters(void)
{
    struct TVShowWorldOfMasters *worldOfMasters = &gSaveBlock1.tvShows[gSpecialVar_0x8004].worldOfMasters;
    u8 state;

    gSpecialVar_Result = 0;
    state = sTVShowState;
    switch (state)
    {
    case 0:
        TVShowConvertInternationalString(gStringVar1, worldOfMasters->playerName,
                                         worldOfMasters->language);
        ConvertIntToDecimalStringInitialize(1, worldOfMasters->var06);
        ConvertIntToDecimalStringInitialize(2, worldOfMasters->var02);
        sTVShowState = 1;
        break;
    case 1:
        StringCopy(gStringVar1, gSpeciesNames[worldOfMasters->var08]);
        sTVShowState = 2;
        break;
    case 2:
        TVShowConvertInternationalString(gStringVar1, worldOfMasters->playerName,
                                         worldOfMasters->language);
        GetMapSectionName(gStringVar2, worldOfMasters->var0a, 0);
        StringCopy(gStringVar3, gSpeciesNames[worldOfMasters->var04]);
        TVShowDone();
        break;
    }
    ShowFieldMessage(gTVWorldOfMastersTextGroup[state]);
}

void TVShowDone(void)
{
    gSpecialVar_Result = 1;
    sTVShowState = 0;
    gSaveBlock1.tvShows[gSpecialVar_0x8004].common.active = 0;
}

void ResetTVShowState(void)
{
    sTVShowState = 0;
}
