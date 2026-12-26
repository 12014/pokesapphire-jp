#ifndef GUARD_MENU_CURSOR_H
#define GUARD_MENU_CURSOR_H

#include "sprite.h"

void MenuCursor_Init(void);
u8 MenuCursor_CreateOutline(u8 a1, u16 a2, u8 a3, u16 a4, u8 a5);
u8 MenuCursor_CreateWithPaletteIndex(u8 a1, u8 a2, u8 a3, u8 a4);
u8 MenuCursor_CreateUsingPaletteColor(u8 a1, u16 a2, u8 a3);
void DestroyMenuCursor(void);
void MenuCursor_SetOutlinePosition(u8 a1, u8 a2);
void MenuCursor_HideOutline(void);
void MenuCursor_SetOutlineSubspriteShape(u8 a1);
void MenuCursor_SetOutlineCallback(void (*callback)(struct Sprite *));
void MenuCursor_SetOutlinePaletteFromColor(u16 a1);
void MenuCursor_DestroyOutlineWindowSprite(void);
void MenuCursor_SetSubspriteShape(int a1);
u8 CreateBlendedOutlineCursor(u8 a1, u16 a2, u8 a3, u16 a4, u8 a5);
void MenuCursor_DestroySecondaryOutline(void);
void MenuCursor_SetSecondaryOutlinePosition(u8 a1, u8 a2);
void MenuCursor_HideSecondaryOutline(void);
void MenuCursor_SetSecondarySubspriteShape(u8 a1);

#endif // GUARD_MENU_CURSOR_H
