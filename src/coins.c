#include "global.h"
#include "coins.h"
#include "menu.h"
#include "string_util.h"
#include "strings.h"

#define MAX_COINS 9999

void UpdateCoinsWindow(s32 coins, u8 x, u8 y)
{
    PrintCoins(coins, 4, x + 2, y + 1);
}

void ShowCoinsWindow(u32 coins, u8 x, u8 y)
{
    Menu_DrawStdWindowFrame(x, y, x + 9, y + 3);
    UpdateCoinsWindow(coins, x, y);
}

void HideCoinsWindow(u8 x, u8 y)
{
    Menu_EraseWindowRect(x, y, x + 9, y + 3);
}

void PrintCoins(s32 coins, u8 b, u8 x, u8 y)
{
    ConvertIntToDecimalStringN(gStringVar1, coins, 1, b);
    Menu_PrintText(gOtherText_Coins2, x, y);
}

u16 GetCoins(void)
{
    return gSaveBlock1.coins;
}

bool8 AddCoins(u16 coins)
{
    u32 newCoins;

    if (GetCoins() >= MAX_COINS)
        return FALSE;
    newCoins = coins + gSaveBlock1.coins;
    if (gSaveBlock1.coins > (u16)newCoins)
        gSaveBlock1.coins = MAX_COINS;
    else
    {
        gSaveBlock1.coins = newCoins;
        if ((u16)newCoins > MAX_COINS)
            gSaveBlock1.coins = MAX_COINS;
    }
    return TRUE;
}

bool8 RemoveCoins(u16 coins)
{
    if (GetCoins() >= coins)
    {
        gSaveBlock1.coins -= coins;
        return TRUE;
    }
    else
        return FALSE;
}
