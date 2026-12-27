#include "global.h"
#include "battle_records.h"
#include "link.h"
#include "battle.h"
#include "battle_tower.h"
#include "overworld.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_card.h"
#include "menu.h"
#include "constants/battle_tower.h"
#include "constants/game_stat.h"

static void ClearLinkBattleRecord(struct LinkBattleRecord *record)
{
    CpuFill16(0, record, sizeof(struct LinkBattleRecord));
    record->name[0] = EOS;
    record->trainerId = 0;
    record->wins = 0;
    record->losses = 0;
    record->draws = 0;
}

static void ClearLinkBattleRecords(struct LinkBattleRecord *records)
{
    s32 i;
    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        ClearLinkBattleRecord(records + i);
    }
    SetGameStat(GAME_STAT_LINK_BATTLE_WINS, 0);
    SetGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 0);
    SetGameStat(GAME_STAT_LINK_BATTLE_DRAWS, 0);
}

static s32 GetLinkBattleRecordTotalBattles(struct LinkBattleRecord *record)
{
    return record->wins + record->losses + record->draws;
}

static s32 FindLinkBattleRecord(struct LinkBattleRecord *records, const u8 *name, u16 trainerId)
{
    s32 i;

    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        if (!StringCompareN(records[i].name, name, PLAYER_NAME_LENGTH) && records[i].trainerId == trainerId)
            return i;
    }

    return LINK_B_RECORDS_COUNT;
}

static void SortLinkBattleRecords(struct LinkBattleRecord *records)
{
    s32 i, j;

    for (i = LINK_B_RECORDS_COUNT - 1; i > 0; i--)
    {
        for (j = i - 1; j >= 0; j--)
        {
            s32 totalBattlesI = GetLinkBattleRecordTotalBattles(&records[i]);
            s32 totalBattlesJ = GetLinkBattleRecordTotalBattles(&records[j]);

            if (totalBattlesI > totalBattlesJ)
            {
                struct LinkBattleRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
}

static void UpdateLinkBattleRecord(struct LinkBattleRecord *record, s32 battleOutcome)
{
    switch (battleOutcome)
    {
    case B_OUTCOME_WON:
        record->wins++;
        if (record->wins > 9999)
            record->wins = 9999;
        break;
    case B_OUTCOME_LOST:
        record->losses++;
        if (record->losses > 9999)
            record->losses = 9999;
        break;
    case B_OUTCOME_DREW:
        record->draws++;
        if (record->draws > 9999)
            record->draws = 9999;
        break;
    }
}

static void UpdateLinkBattleGameStats(s32 battleOutcome)
{
    u8 stat;

    switch (battleOutcome)
    {
    case B_OUTCOME_WON:
        stat = GAME_STAT_LINK_BATTLE_WINS;
        break;
    case B_OUTCOME_LOST:
        stat = GAME_STAT_LINK_BATTLE_LOSSES;
        break;
    case B_OUTCOME_DREW:
        stat = GAME_STAT_LINK_BATTLE_DRAWS;
        break;
    default:
        return;
    }

    if (GetGameStat(stat) < 9999)
        IncrementGameStat(stat);
}

static void UpdateLinkBattleRecords(struct LinkBattleRecord *records, const u8 *name, u16 trainerId, s32 battleOutcome)
{
    s32 index;

    UpdateLinkBattleGameStats(battleOutcome);
    SortLinkBattleRecords(records);
    index = FindLinkBattleRecord(records, name, trainerId);
    if (index == LINK_B_RECORDS_COUNT)
    {
        index = LINK_B_RECORDS_COUNT - 1;
        ClearLinkBattleRecord(&records[index]);
        StringCopyN(records[index].name, name, PLAYER_NAME_LENGTH);
        records[index].trainerId = trainerId;
    }
    UpdateLinkBattleRecord(&records[index], battleOutcome);
    SortLinkBattleRecords(records);
}

void ClearPlayerLinkBattleRecords(void)
{
    ClearLinkBattleRecords(gSaveBlock1.linkBattleRecords);
}

static void IncTrainerCardWins(s32 battler)
{
    u16 *wins = &gTrainerCards[battler].linkBattleWins;
    (*wins)++;
    if (*wins > 9999)
        *wins = 9999;
}

static void IncTrainerCardLosses(s32 battler)
{
    u16 *losses = &gTrainerCards[battler].linkBattleLosses;
    (*losses)++;
    if (*losses > 9999)
        *losses = 9999;
}

static void UpdateTrainerCardWinsLosses(s32 battler)
{
    switch (gBattleOutcome)
    {
    case B_OUTCOME_WON:
        IncTrainerCardWins(BATTLE_OPPOSITE(battler));
        IncTrainerCardLosses(battler);
        break;
    case B_OUTCOME_LOST:
        IncTrainerCardLosses(BATTLE_OPPOSITE(battler));
        IncTrainerCardWins(battler);
        break;
    }
}

void UpdatePlayerLinkBattleRecords(s32 battler)
{
    UpdateTrainerCardWinsLosses(battler);
    UpdateLinkBattleRecords(
        gSaveBlock1.linkBattleRecords,
        gTrainerCards[battler].playerName,
        gTrainerCards[battler].trainerId,
        gBattleOutcome);
}

static void PrintLinkBattleWinsLossesDraws(struct LinkBattleRecord *records)
{
    ConvertIntToDecimalStringN(gStringVar1, GetGameStat(GAME_STAT_LINK_BATTLE_WINS), STR_CONV_MODE_RIGHT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar2, GetGameStat(GAME_STAT_LINK_BATTLE_LOSSES), STR_CONV_MODE_RIGHT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar3, GetGameStat(GAME_STAT_LINK_BATTLE_DRAWS), STR_CONV_MODE_RIGHT_ALIGN, 4);
    Menu_PrintText(gText_TotalRecordWLD, 2, 3);
}

static void PrintLinkBattleRecord(struct LinkBattleRecord *record, u8 y)
{
    if (!record->wins && !record->losses && !record->draws)
    {
        Menu_PrintText(sText_DashesNoPlayer, 3, y);
        Menu_PrintText(sText_DashesNoScore, 11, y);
        Menu_PrintText(sText_DashesNoScore, 17, y);
        Menu_PrintText(sText_DashesNoScore, 23, y);
    }
    else
    {
        StringFillWithTerminator(gStringVar1, PLAYER_NAME_LENGTH + 1);
        StringCopyN(gStringVar1, record->name, PLAYER_NAME_LENGTH);
        Menu_PrintText(gStringVar1, 3, y);
        ConvertIntToDecimalStringN(gStringVar1, record->wins, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 11, y);
        ConvertIntToDecimalStringN(gStringVar1, record->losses, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 17, y);
        ConvertIntToDecimalStringN(gStringVar1, record->draws, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 23, y);
    }
}

void ShowLinkBattleRecords(void)
{
    s32 i;

    Menu_DrawStdWindowFrame(1, 0, 28, 18);
    Menu_PrintText(gText_PlayersBattleResults, 6, 1);

    PrintLinkBattleWinsLossesDraws(gSaveBlock1.linkBattleRecords);
    Menu_PrintText(gText_WinLoseDraw, 12, 6);

    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        PrintLinkBattleRecord(&gSaveBlock1.linkBattleRecords[i], 6 + (i + 1) * 2);
    }
}

static bool32 IsWinStreakActive(u8 lvlMode)
{
    struct BattleTowerData *battleTower = &gSaveBlock2.battleTower;

    switch (battleTower->challengeStatus[lvlMode])
    {
    case BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_PAUSED:
        return TRUE;
    case BATTLE_TOWER_CHALLENGE_STATUS_WON:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES:
        return TRUE;
    case BATTLE_TOWER_CHALLENGE_STATUS_LOST:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL:
        return TRUE;
    default:
        return FALSE;
    }
}

static void TowerPrintStreak(const u8 *str, u16 streak, u8 left, u8 top)
{
    Menu_PrintText(str, left, top);
    if (streak > MAX_STREAK)
        streak = MAX_STREAK;
    ConvertIntToDecimalStringN(gStringVar1, streak, STR_CONV_MODE_RIGHT_ALIGN, 4);
    Menu_PrintText(gText_WinStreak, left + 4, top);
}

static void TowerPrintRecordStreak(u8 lvlMode, u8 left, u8 top)
{
    struct BattleTowerData *battleTower = &gSaveBlock2.battleTower;
    u16 winStreak = battleTower->recordWinStreaks[lvlMode];
    TowerPrintStreak(gText_Record, winStreak, left, top);
}

static u16 TowerGetWinStreak(u8 lvlMode)
{
    u16 winStreak = gSaveBlock2.battleTower.currentWinStreaks[lvlMode];
    if (winStreak > MAX_STREAK)
        return MAX_STREAK;
    else
        return winStreak;
}

static void TowerPrintPrevOrCurrentStreak(u8 lvlMode, u8 left, u8 top)
{
    u16 winStreak = TowerGetWinStreak(lvlMode);
    if (IsWinStreakActive(lvlMode) == TRUE)
        TowerPrintStreak(gText_Current, winStreak, left, top);
    else
        TowerPrintStreak(gText_Prev, winStreak, left, top);
}

void ShowBattleTowerRecords(void)
{
    u16 i;
    Menu_DrawStdWindowFrame(3, 1, 27, 17);
    Menu_PrintText(gText_BattleTowerResults, 5, 2);
    Menu_PrintText(gText_Lv502, 5, 6);
    Menu_PrintText(gText_Lv1002, 5, 12);
    for (i = 5; i < 26; i++)
    {
        Menu_PrintChar(CHAR_HYPHEN, i, 10);
    }
    TowerPrintPrevOrCurrentStreak(BATTLE_TOWER_LVL_50, 13, 6);
    TowerPrintRecordStreak(BATTLE_TOWER_LVL_50, 13, 8);
    TowerPrintPrevOrCurrentStreak(BATTLE_TOWER_LVL_100, 13, 12);
    TowerPrintRecordStreak(BATTLE_TOWER_LVL_100, 13, 14);
}
