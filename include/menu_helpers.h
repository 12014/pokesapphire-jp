#ifndef GUARD_MENU_HELPERS_H
#define GUARD_MENU_HELPERS_H

#include "task.h"

struct YesNoFuncTable
{
    void (*yesFunc)(u8);
    void (*noFunc)(u8);
};

// SetVerticalScrollIndicators enums
enum
{
    TOP_ARROW,
    BOTTOM_ARROW,
    LEFT_ARROW, // Bag arrows
    RIGHT_ARROW
};

enum
{
    VISIBLE,
    INVISIBLE
};

void ClearBGTilemapBuffers(void);
void DisplayItemMessageOnField(u8, const u8 *, TaskFunc, u16);
void DoYesNoFuncWithChoice(u8, const struct YesNoFuncTable *);
void PrintStringWithPalette(const u8 *, u8, u8, u8);
void PrintNumberWithPalette(s32, u8, u8, u8, u8, u8);
u8 MenuHelpers_GetLRKeysPressed(void);
u8 MenuHelpers_GetLRKeysRepeated(void);
bool8 MenuHelpers_CanHoldItem(u16);
bool8 MenuHelpers_CanUseMailInLink(u16);
bool8 MenuHelpers_IsLinkActive(void);
void MenuHelpers_ResetVideo(void);
void ClearVideoCallbacks(void);
void ClearVerticalScrollIndicatorPalettes(void);
void MenuHelpers_InitSpriteIds(u8 *, u8);
void CreateScrollIndicatorSprite(u8, u8 *, s16, s16);
void DestroyScrollIndicatorSprite(u8 *);
void DestroyScrollIndicatorSprites(u8 *, u8);
void CreateVerticalScrollIndicators(u8, u16, u16);
void SetVerticalScrollIndicators(u8, bool8);
void DestroyVerticalScrollIndicator(u8);
void LoadScrollIndicatorPalette(void);
void BuyMenuFreeMemory(void);
void StopVerticalScrollIndicators(u8);
void StartVerticalScrollIndicators(u8);
void PauseVerticalScrollIndicator(u8);
void SetVerticalScrollIndicatorPriority(u8, u8);
void PrintTriangleCursorWithPalette(u8, u8, u8);

#endif // GUARD_MENU_HELPERS_H
