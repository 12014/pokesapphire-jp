#ifndef GUARD_FONTS_H
#define GUARD_FONTS_H

extern const u32 gFont3JapaneseGlyphs[];
extern const u8 gFont4JapaneseGlyphs[];

void CopyFont3JapaneseGlyphs(const u8 *text, u8 *tileDest, u8 replaceTransparentPixels, u16 tileRowStride, u8 bgColor, u8 *tileBuffer);
void CopyFont3JapaneseText(const u8 *text, u8 *tileDest, u8 replaceTransparentPixels, u8 bgColor, u8 *tileBuffer);

#endif // GUARD_FONTS_H
