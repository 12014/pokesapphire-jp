#ifndef GUARD_WINDOW_H
#define GUARD_WINDOW_H

struct WindowTemplate
{
    u8 bg;
    u8 charBaseIndex;
    u8 mapBaseIndex;
    u8 priority;
    u8 paletteNum;
    u8 fgColor;
    u8 bgColor;
    u8 shadowColor;
    u8 fontId;
    u8 textMode;
    u32 tileDataAddress;
    u32 tilemapAddress;
    u16 *tilemap;
};

struct Window
{
    /*0x00*/ const struct WindowTemplate *template;
    /*0x04*/ u16 state;
    /*0x06*/ u16 downArrowCounter;
    /*0x08*/ u8 scrollLineToggle;
    /*0x09*/ u8 delayCounter;
    /*0x0A*/ u8 textMode;
    /*0x0B*/ u8 fontId;
    /*0x0C*/ u8 fgColor;
    /*0x0D*/ u8 bgColor;
    /*0x0E*/ u8 shadowColor;
    /*0x0F*/ u8 paletteNum;
    /*0x10*/ const u8 *text;
    /*0x14*/ u16 textIndex;
    /*0x16*/ u16 tileDataStartOffset;
    /*0x18*/ u16 tileDataOffset;
    /*0x1A*/ u8 tilemapLeft;
    /*0x1B*/ u8 cursorX;
    /*0x1C*/ u8 tilemapTop;
    /*0x1D*/ u8 cursorY;
    /*0x20*/ void *tileData;
};

#endif // GUARD_WINDOW_H
