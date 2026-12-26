#ifndef GUARD_ITEM_MENU_ICONS_H
#define GUARD_ITEM_MENU_ICONS_H

u8 CreateBerrySprite(u8 berryId, s16 x, s16 y);
void FreeSpritePaletteByTagInitialize(void);
u8 CreateSpinningBerrySprite(u8 berryId, u8 x, u8 y, bool8 animate);
u8 GetMenuTemplate(s16 x);

#endif // GUARD_ITEM_MENU_ICONS_H
