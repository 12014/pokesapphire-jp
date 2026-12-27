#ifndef GUARD_MONEY_H
#define GUARD_MONEY_H

bool8 IsEnoughMoney(u32 budget, u32 cost);
void AddMoney(u32 *moneyPtr, u32 toAdd);
void RemoveMoney(u32 *moneyPtr, u32 toSub);
bool8 IsEnoughForCostInVar0x8005(void);
void SubtractMoneyFromVar0x8005(void);
void PrintMoneyAmount(u32 amount, u8 fieldWidth, u8 x, u8 y);
void ChangeAmountInMoneyBox(u32 amount, u8 x, u8 y);
void DrawMoneyBox(u32 amount, u8 x, u8 y);
void HideMoneyBox(u8 x, u8 y);

#endif // GUARD_MONEY_H
