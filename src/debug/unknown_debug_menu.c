#include "global.h"
#include "battle_tower.h"
#include "menu.h"

extern u8 gBattleCommunication[];

extern u8 (*gMenuCallback)(void);

static u8 CloseMenuFinish(void);
static u8 HandleMenuProcessInput(void);

const u8 UnknownString_1stRound[] = _("1しゅうめ");
const u8 UnknownString_2ndRound[] = _("2しゅうめ");
const u8 UnknownString_3rdRound[] = _("3しゅうめ");
const u8 UnknownString_4thRound[] = _("4しゅうめ");
const u8 UnknownString_5thRound[] = _("5しゅうめ");
const u8 UnknownString_6thRound[] = _("6しゅうめ");
const u8 UnknownString_7thRound[] = _("7しゅうめ");
const u8 UnknownString_8thRound[] = _("8しゅうめ");


const struct MenuAction sDebugMenuFunctions[] = {
    {UnknownString_1stRound, CloseMenuFinish},
    {UnknownString_2ndRound, CloseMenuFinish},
    {UnknownString_3rdRound, CloseMenuFinish},
    {UnknownString_4thRound, CloseMenuFinish},
    {UnknownString_5thRound, CloseMenuFinish},
    {UnknownString_6thRound, CloseMenuFinish},
    {UnknownString_7thRound, CloseMenuFinish},
    {UnknownString_8thRound, CloseMenuFinish}
};

int InitSogabeDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 16, 18);
    Menu_PrintItems(2, 1, 8, sDebugMenuFunctions);
    InitMenu(1, 1, 8, 0);
    gMenuCallback = HandleMenuProcessInput;
    return 0;
}

static u8 HandleMenuProcessInput(void)
{
    s8 result = Menu_ProcessInput();
    if (result == -2)
    {
        return 0;
    }
    else if (result == -1)
    {
        CloseMenu();
        return 1;
    }
    else
    {
        gBattleCommunication[0] = result;
        gMenuCallback = sDebugMenuFunctions[result].func;
        return 0;
    }
}

static u8 CloseMenuFinish(void)
{
    gSaveBlock2.battleTower.var_4AE[0] = 3;
    gSaveBlock2.battleTower.var_4AE[1] = 3;
    gSaveBlock2.battleTower.curStreakChallengesNum[0] = gBattleCommunication[0] + 1;
    gSaveBlock2.battleTower.curStreakChallengesNum[1] = gBattleCommunication[0] + 1;
    gSaveBlock2.battleTower.curChallengeBattleNum[0] = 1;
    gSaveBlock2.battleTower.curChallengeBattleNum[1] = 1;
    CloseMenu();
    return 1;
}
