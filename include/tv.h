#ifndef GUARD_TV_H
#define GUARD_TV_H

enum
{
    TVSHOW_FAN_CLUB_LETTER = 1,
    TVSHOW_RECENT_HAPPENINGS,
    TVSHOW_PKMN_FAN_CLUB_OPINIONS,
    TVSHOW_UNKN_SHOWTYPE_04,
    TVSHOW_NAME_RATER_SHOW,
    TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE,
    TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE,
    TVSHOW_POKEMON_TODAY_CAUGHT = 21,
    TVSHOW_SMART_SHOPPER,
    TVSHOW_POKEMON_TODAY_FAILED,
    TVSHOW_FISHING_ADVICE,
    TVSHOW_WORLD_OF_MASTERS,
    TVSHOW_MASS_OUTBREAK = 41,
};

void ClearTVShowData(void);
u8 HandleStateStatePokemonChange(u8 *);
void InitWorldOfMastersShowAttempt(void);
void TryPutPokemonTodayFailedOnTheAir(void);
void GetPlayerTrainerIdInitialize(TVShow *show);
void GetPlayerTrainerIdUpdate(TVShow *show);
void GetPlayerTrainerIdUpdate(TVShow *);
void HandleStateTionTv(void);
void BravoTrainerPokemonProfile_BeforeInterview1(u16);
void BravoTrainerPokemonProfile_BeforeInterview2(u8 contestResult);
void HandleStateContest(void);
void StartMassOutbreak(void);
void HandleStateContestInitialize(void);
void HandleStateContestUpdate(void);
void HandleStateStateReshowBattle(void);
void nullsub_21(void);
void TryStartRandomMassOutbreak(void);
void UpdateTimeBeforeMassOutbreak(u16);
void UpdateMassOutbreakTimeLeft(u16);
void RecordFishingAttemptForTV(u8);
void TryPutFishingAdviceOnAir();
void SetPokemonAnglerSpecies(u16);
void ResolveWorldOfMastersShow(u16);
void TryPutWorldOfMastersOnAir(void);
void TryPutWorldOfMastersOnAir(void);
void TryPutRandomPokeNewsOnAir(void);
int GetFirstEmptyPokeNewsSlot(struct PokeNews *arg0);
extern void ClearPokeNews(void);
void SetSaveBlockPrepare(u8);
bool8 GetPriceReduction(u8);
bool8 IsPriceDiscounted(u8);
bool8 IsAddingPokeNewsDisallowed(u8);
void UpdatePokeNewsCountdown(u16);
size_t HandleStateSpecialVarInitialize(int);
bool8 IsTvShows(u8);
void SortPurchasesByQuantity(void);
void HandleStateTv(void);
void HandleStateStateUBYTE(void);
void HandleStateStateMoveTo(void);
void HandleStateStateTPTR(void);
void HandleStateStateBattlescriptCurr(void);
void HandleStateStateBattlescriptCurr(void);
void HandleStateStateValidateBattle(void);
void HandleStateStateResetBattle(void);
void HandleStateTvShow(TVShow tvShow[], u8 showidx);
void HandleStateTvShow(TVShow tvShow[], u8 showidx);
void SetSaveBlockInitialize(TVShow tvShows[]);
u16 GetRandomDifferentSpeciesSeenByPlayer(u16 species);
void Script_FindFirstEmptyNormalTVShowSlot(void);
s8 HandleStateTvShows(TVShow *);
s8 HandleStateTvShowsInitialize(TVShow tvShow[]);
bool8 BernoulliTrial(u16);
bool8 BernoulliTrial(u16);
u32 GetPlayerTrainerId(void);
void ReceiveTvShowsData(u8 *, u32, u8);
u8 TryMixNormalTVShow(TVShow *tv1, TVShow *tv2, u8 idx);
u8 TryMixRecordMixTVShow(TVShow *tv1, TVShow *tv2, u8 idx);
u8 TryMixOutbreakTVShow(TVShow *tv1, TVShow *tv2, u8 idx);
s8 HandleStateTvShowsUpdate(TVShow tvShows[]);
void DeactivateShowsWithUnseenSpecies(void);
void SetSaveBlockCleanup(u8 showidx);
void DeactivateShowIfNotSeenSpecies(u16 species, u8 showidx);
void DeactivateGameCompleteShowsIfNotUnlocked(void);
bool8 TryMixPokeNewsShow(struct PokeNews *arg0, struct PokeNews *arg1, s8 arg2);
void TVShowConvertInternationalString(u8 *, u8 *, u8);
void DoTVShowTheNameRaterShow(void);
void DoTVShowPokemonTodaySuccessfulCapture(void);
void DoTVShowPokemonTodayFailedCapture(void);
void DoTVShowPokemonFanClubLetter(void);
void DoTVShowRecentHappenings(void);
void DoTVShowPokemonFanClubOpinions(void);
void nullsub_22(void);
void DoTVShowPokemonNewsMassOutbreak(void);
void DoTVShowPokemonAngler(void);
void DoTVShowTheWorldOfMasters(void);
void TVShowDone(void);
void UpdateTVScreensOnMap(int, int);
void ResetGabbyAndTy(void);
void TakeTVShowInSearchOfTrainersOffTheAir(void);
extern u8 GabbyAndTyGetBattleNum(void);
void SetSaveBlockUpdate(void);
void ReceivePokeNewsData(void *, u32, u8);
void DoTVShowBravoTrainerPokemonProfile(void);
void DoTVShowBravoTrainerBattleTowerProfile(void);
void DoTVShowTodaysSmartShopper(void);
void TryPutSmartShopperOnAir(void);
void UpdateTVShowsPerDay(u16);
void GetTVChannelByShow();
void ConvertIntToDecimalStringInitialize(u8, s32);
void HideBattleTowerReporter(void);
void PutPokemonTodayCaughtOnAir(void);
u8 GetTVChannelByShowType(u8);
void CompactPokeNews(void);

#endif // GUARD_TV_H
