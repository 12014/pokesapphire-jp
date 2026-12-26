#ifndef GUARD_MONEY_H
#define GUARD_MONEY_H

bool8 IsEnoughMoney(u32, u32);
void AddMoney(u32 *, u32);
void RemoveMoney(u32 *, u32);
void PrintMoneyAmount(u32 arg0, u8 arg1, u8 x, u8 y);
void UpdateMoneyWindow(u32, u8, u8);
void OpenMoneyWindow(u32, u8, u8);
void CloseMoneyWindow(u8, u8);
bool8 HasEnoughMoneyFor(void);
void PayMoneyFor(void);

#endif // GUARD_MONEY_H
