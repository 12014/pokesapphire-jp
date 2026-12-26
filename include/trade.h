
#ifndef GUARD_TRADE_H
#define GUARD_TRADE_H

struct TradeWindowStorage {
    /* The Japanese text window occupies 0x24 bytes. */
    u32 reserved[9];
};

struct TradeEwramSubstruct2 {
    /*0x0000*/ u8 filler_0000;
    /*0x0004*/ struct TradeWindowStorage window;
    /*0x0028*/ u8 textWindowBaseTileNum;
    /*0x002c*/ struct Pokemon pokemon;
    /*0x0090*/ u8 unk_009c;
    /*0x0091*/ u8 unk_009d;
    /*0x0092*/ u16 linkData[10];
    /*0x00a6*/ u8 unk_00b2;
    /*0x00a7*/ u8 unk_00b3;
    /*0x00a8*/ u16 unk_00b4;
    /*0x00aa*/ u16 unk_00b6;
    // Sprite indices
    /*0x00ac*/ u8 pokePicSpriteIdxs[2];
    /*0x00ae*/ u8 unk_00ba;
    /*0x00af*/ u8 unk_00bb;
    /*0x00b0*/ u8 unk_00bc;
    /*0x00b1*/ u8 unk_00bd;
    // Timer
    /*0x00b4*/ u32 unk_00c0;
    // Scene index
    /*0x00b8*/ u16 unk_00c4;
    /*0x00ba*/ u8 filler_00c6[0x3c];
    /*0x00f6*/ u8 unk_0102;
    /*0x00f7*/ u8 unk_0103;
    /*0x00f8*/ u16 unk_0104;
    /*0x00fa*/ u16 unk_0106;
    /*0x00fc*/ u16 unk_0108;
    /*0x00fe*/ u16 unk_010a;
    /*0x0100*/ u16 unk_010c;
    /*0x0102*/ s16 unk_010e;
    /*0x0104*/ s16 bg1vofs;
    /*0x0106*/ s16 bg1hofs;
    /*0x0108*/ s16 bg2vofs;
    /*0x010a*/ s16 bg2hofs;
    /*0x010c*/ u16 unk_0118;
    /*0x010e*/ u16 unk_011a;
    /*0x0110*/ u16 unk_011c;
    /*0x0112*/ u8 isLinkTrade;
    /*0x0114*/ u16 tradeSpecies[2];
    /*0x0118*/ u16 unk_0124;
};

extern struct TradeEwramSubstruct2 *gTradeRuntime;
extern const u16 gTradeBackgroundPalette[];
extern const u32 gTradeBackgroundCharacterGfx[];
extern const u16 gTradeBackgroundTilemap[];
extern const u16 gTradeBackgroundCableTilemap[];

void CB2_StartCreateTradeMenu(void);
void HandleStateTradeBackgroundCable(void);
void HandleStateTradeBackgroundCableInitialize(void);
extern const u8 gOtherText_MaleSymbol3[2];
extern const u8 gOtherText_FemaleSymbol3[2];
extern const u8 gOtherText_GenderlessSymbol[2];

void LoadTradeAnimGfx(void);

#endif //POKERUBY_TRADE_H
