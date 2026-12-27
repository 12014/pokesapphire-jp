#ifndef GUARD_TRADE_H
#define GUARD_TRADE_H

#include "window.h"
#include "constants/trade.h"

struct TradeAnimState
{
    /*0x0000*/ u8 filler_0000;
    /*0x0004*/ struct Window window;
    /*0x0028*/ u8 textWindowBaseTileNum;
    /*0x002c*/ struct Pokemon tempMon;
    /*0x0090*/ u8 playerFinishStatus;
    /*0x0091*/ u8 partnerFinishStatus;
    /*0x0092*/ u16 linkData[10];
    /*0x00a6*/ u8 linkTimeoutZero1;
    /*0x00a7*/ u8 linkTimeoutZero2;
    /*0x00a8*/ u16 linkTimeoutTimer;
    /*0x00aa*/ u16 neverRead_AA;
    // Sprite indices
    /*0x00ac*/ u8 monSpriteIds[2];
    /*0x00ae*/ u8 connectionSpriteId1;
    /*0x00af*/ u8 connectionSpriteId2;
    /*0x00b0*/ u8 cableEndSpriteId;
    /*0x00b1*/ u8 scheduleLinkTransfer;
    // Timer
    /*0x00b4*/ u32 timer;
    // Scene index
    /*0x00b8*/ u16 state;
    /*0x00ba*/ u8 filler_00ba[0x3c];
    /*0x00f6*/ u8 releasePokeballSpriteId;
    /*0x00f7*/ u8 bouncingPokeballSpriteId;
    /*0x00f8*/ u16 texX;
    /*0x00fa*/ u16 texY;
    /*0x00fc*/ u16 neverRead_FC;
    /*0x00fe*/ u16 neverRead_FE;
    /*0x0100*/ u16 scrX;
    /*0x0102*/ s16 scrY;
    /*0x0104*/ s16 bg1vofs;
    /*0x0106*/ s16 bg1hofs;
    /*0x0108*/ s16 bg2vofs;
    /*0x010a*/ s16 bg2hofs;
    /*0x010c*/ u16 sXY;
    /*0x010e*/ u16 gbaScale;
    /*0x0110*/ u16 alpha;
    /*0x0112*/ bool8 isLinkTrade;
    /*0x0114*/ u16 monSpecies[2];
    /*0x0118*/ u16 cachedMapMusic;
};

extern struct TradeAnimState *gTradeAnim;
extern struct Mail gTradeMail[PARTY_SIZE];
extern u8 gSelectedTradeMonPositions[2];

extern const u16 gTradePlatform_Tilemap[];

void CB2_StartCreateTradeMenu(void);
void CB2_LinkTrade(void);
void CB2_InitInGameTrade(void);
void DoInGameTradeScene(void);
void LoadTradeAnimGfx(void);

#endif //GUARD_TRADE_H
