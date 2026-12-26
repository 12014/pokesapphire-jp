#ifndef GUARD_DATA_TRADE_H
#define GUARD_DATA_TRADE_H

struct TradeAssetInterleaveHeader
{
    u32 monIconBufferSize;
    u32 interleavedDataSize;
    u32 headerSize;
    u32 menuGfxSize;
    u32 partyTilemapCount;
    u32 menuTilemapRows;
    u32 stripesTilemapSize;
};

const struct TradeAssetInterleaveHeader sScriptAssetInterleaveHeader =
{
    .monIconBufferSize = 0x0890,
    .interleavedDataSize = 0x3AC0,
    .headerSize = 0x001C,
    .menuGfxSize = 0x0530,
    .partyTilemapCount = 0x24,
    .menuTilemapRows = 0x64,
    .stripesTilemapSize = 0x04D8
};

const u16 gTradeMenuPalette[] =
    INCBIN_U16("graphics/trade/trade_menu.gbapal");
const u32 gTradeMenuGfx[] =
    INCBIN_U32("graphics/trade/trade_menu.4bpp");
const u16 gTradeMenuTilemap[] =
    INCBIN_U16("graphics/trade/trade_menu_map.bin");
const u16 gTradePartyBoxTilemap[] =
    INCBIN_U16("graphics/trade/trade_party_map.bin");
const u16 gTradeStripesBG2Tilemap[] =
    INCBIN_U16("graphics/trade/trade_stripes_bg2_map.bin");
const u16 gTradeStripesBG3Tilemap[] =
    INCBIN_U16("graphics/trade/trade_stripes_bg3_map.bin");


extern const u16 gTradeMenuPalette[];
extern const u8 sText_Cancel[];
extern const u8 sText_ChooseAPkmn[];
extern const u8 sText_Summary[];
extern const u8 sText_Trade[];
extern const u8 sText_CancelTrade[];
extern const u8 sText_PressBButtonToQuit[];
void Task_DrawSelectionSummary(u8);
void Task_DrawSelectionTrade(u8);

const u8 sTradeMenuTilemap001[] __attribute__((aligned(1))) = INCBIN_U8("data/trade_entities/sTradeMenuTilemap001.bin");
const u16 gTradeMonBoxTilemap[] = INCBIN_U16("graphics/trade/mon_box_map.bin");
const u32 gTradeSelectedMonTiles[] = INCBIN_U32("graphics/trade/selected_mon_sprite.4bpp");
const u8 sTradeSelectedMonTilesAlignment[12] __attribute__((aligned(1))) = {};
const u32 gTradeMonBoxTiles[] = INCBIN_U32("graphics/trade/mon_box_tiles.4bpp");
const u8 sTradeMonBoxTilesAlignment[8] __attribute__((aligned(1))) = {};
const u8 sTradeMenuTilemap002[] __attribute__((aligned(1))) = INCBIN_U8("data/trade_entities/sTradeMenuTilemap002.bin");
const u8 sTradeMenuTilemap003[] __attribute__((aligned(1))) = INCBIN_U8("data/trade_entities/sTradeMenuTilemap003.bin");
const struct OamData sTradeMenuTextOam =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 2,
    .priority = 1
};

const union AnimCmd sAnim_TradeMenuText0[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(0, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeMenuText1[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(8, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeMenuText2[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(16, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeMenuText3[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(24, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeMenuText4[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(32, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeMenuText5[] __attribute__((aligned(1))) = { ANIMCMD_FRAME(40, 5), ANIMCMD_END };

const union AnimCmd *const sAnims_TradeMenuText[] __attribute__((aligned(1))) = {
    sAnim_TradeMenuText0,
    sAnim_TradeMenuText1,
    sAnim_TradeMenuText2,
    sAnim_TradeMenuText3,
    sAnim_TradeMenuText4,
    sAnim_TradeMenuText5,
};
const u16 TradeScreenTextPalette[] __attribute__((aligned(1))) = INCBIN_U16("graphics/trade/text1.gbapal");
const u16 UnrefTradeScreenTextPalette[] __attribute__((aligned(1))) = INCBIN_U16("graphics/trade/text2.gbapal");
const struct SpriteSheet gTradeMonTileBufferSpriteSheets[] =
{
    { .data = gSharedMem + 118784, .size = 256, .tag = 200 },
    { .data = gSharedMem + 119040, .size = 256, .tag = 201 },
    { .data = gSharedMem + 119296, .size = 256, .tag = 202 },
    { .data = gSharedMem + 119552, .size = 256, .tag = 203 },
    { .data = gSharedMem + 119808, .size = 256, .tag = 204 },
    { .data = gSharedMem + 120064, .size = 256, .tag = 205 },
    { .data = gSharedMem + 120320, .size = 256, .tag = 206 },
    { .data = gSharedMem + 120576, .size = 256, .tag = 207 },
    { .data = gSharedMem + 120832, .size = 256, .tag = 208 },
    { .data = gSharedMem + 121088, .size = 256, .tag = 209 },
    { .data = gSharedMem + 121344, .size = 256, .tag = 210 },
    { .data = gSharedMem + 121600, .size = 256, .tag = 211 },
    { .data = gSharedMem + 121856, .size = 256, .tag = 212 },
};
const struct SpritePalette gSpritePalette_TradeScreenText =
{
    .data = TradeScreenTextPalette,
    .tag = 4925,
};

extern const struct OamData sTradeMenuTextOam;
extern const union AnimCmd *const sAnims_TradeMenuText[];

const struct SpriteTemplate sTradeMenuTextSpriteTemplate =
{
    .tileTag = 200,
    .paletteTag = 4925,
    .oam = &sTradeMenuTextOam,
    .anims = sAnims_TradeMenuText,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
const struct OamData sTradeCursorOam =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 1
};
const union AnimCmd sAnim_TradeCursorNormal[] = { ANIMCMD_FRAME(0, 5), ANIMCMD_END };
const union AnimCmd sAnim_TradeCursorCancel[] = { ANIMCMD_FRAME(32, 5), ANIMCMD_END };
const union AnimCmd *const sAnims_TradeCursor[] =
{
    sAnim_TradeCursorNormal,
    sAnim_TradeCursorCancel
};
const struct SpriteSheet sSelectedMonSpriteSheet =
{
    .data = (const u8 *)gTradeSelectedMonTiles,
    .size = 2048,
    .tag = 300
};
const struct SpritePalette sSelectedMonSpritePalette =
{
    .data = &gTradeMenuPalette[48],
    .tag = 2345
};
extern const struct OamData sTradeCursorOam;
extern const union AnimCmd *const sAnims_TradeCursor[];

const struct SpriteTemplate sTradeCursorSpriteTemplate =
{
    .tileTag = 300,
    .paletteTag = 2345,
    .oam = &sTradeCursorOam,
    .anims = sAnims_TradeCursor,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
const u8 sText_Cancel[] __attribute__((aligned(1))) = _("やめる");
const u8 sText_ChooseAPkmn[] __attribute__((aligned(1))) = _("ポケモンを　えらんで　ください");
const u8 sText_Summary[] __attribute__((aligned(1))) = _("つよさをみる");
const u8 sText_Trade[] __attribute__((aligned(1))) = _("こうかんにだす");
const u8 sText_CancelTrade[] __attribute__((aligned(1))) = _("こうかん　を　やめますか？");
const u8 sText_PressBButtonToQuit[] __attribute__((aligned(1))) = _("Bボタン　で　もどります");
const u8 *const sTradeActionTexts[] __attribute__((aligned(1))) = {
    sText_Cancel,
    sText_ChooseAPkmn,
    sText_Summary,
    sText_Trade,
    sText_CancelTrade,
    sText_PressBButtonToQuit,
};
const u8 gTradeNextSelectedMonTable[][4][6] __attribute__((aligned(1))) = {
    { { 4,  2, 12, 12,  0,  0}, { 2,  4, 12, 12,  0,  0}, { 7,  6,  1,  0,  0,  0}, { 1,  6,  7,  0,  0,  0} },
    { { 5,  3, 12, 12,  0,  0}, { 3,  5, 12, 12,  0,  0}, { 0,  7,  6,  1,  0,  0}, { 6,  7,  0,  1,  0,  0} },
    { { 0,  0,  0,  0,  0,  0}, { 4,  0,  0,  0,  0,  0}, { 9,  8,  7,  6,  0,  0}, { 3,  1,  0,  0,  0,  0} },
    { { 1,  1,  1,  1,  0,  0}, { 5,  1,  1,  1,  0,  0}, { 2,  9,  8,  7,  0,  0}, { 8,  9,  6,  6,  0,  0} },
    { { 2,  2,  2,  2,  0,  0}, { 0,  0,  0,  0,  0,  0}, {11, 10,  9,  8,  7,  6}, { 5,  3,  1,  0,  0,  0} },
    { { 3,  3,  3,  3,  0,  0}, { 1,  1,  1,  1,  0,  0}, { 4,  4,  4,  4,  0,  0}, {10,  8,  6,  0,  0,  0} },
    { {10,  8, 12,  0,  0,  0}, { 8, 10, 12,  0,  0,  0}, { 1,  0,  0,  0,  0,  0}, { 7,  0,  1,  0,  0,  0} },
    { {12,  0,  0,  0,  0,  0}, { 9, 12,  0,  0,  0,  0}, { 6,  0,  0,  0,  0,  0}, { 0,  0,  0,  0,  0,  0} },
    { { 6,  0,  0,  0,  0,  0}, {10,  6,  0,  0,  0,  0}, { 3,  2,  1,  0,  0,  0}, { 9,  7,  0,  0,  0,  0} },
    { { 7,  0,  0,  0,  0,  0}, {11, 12,  0,  0,  0,  0}, { 8,  0,  0,  0,  0,  0}, { 2,  1,  0,  0,  0,  0} },
    { { 8,  0,  0,  0,  0,  0}, { 6,  0,  0,  0,  0,  0}, { 5,  4,  3,  2,  1,  0}, {11,  9,  7,  0,  0,  0} },
    { { 9,  0,  0,  0,  0,  0}, {12,  0,  0,  0,  0,  0}, {10,  0,  0,  0,  0,  0}, { 4,  2,  0,  0,  0,  0} },
    { {11,  9,  7,  6,  0,  0}, { 7,  6,  0,  0,  0,  0}, {12,  0,  0,  0,  0,  0}, {12,  0,  0,  0,  0,  0} },
};
const u8 gTradeMonSpriteCoords[][2] __attribute__((aligned(1))) = {
    { 1,  5}, { 8,  5}, { 1, 10}, { 8, 10}, { 1, 15}, { 8, 15},
    {16,  5}, {23,  5}, {16, 10}, {23, 10}, {16, 15}, {23, 15},
    {23, 18}
};
const u8 gTradeLevelDisplayCoords[][2] __attribute__((aligned(1))) = {
    {5,4},{12,4},{5,9},{12,9},{5,14},{12,14},
    {20,4},{27,4},{20,9},{27,9},{20,14},{27,14}
};
const u8 gTradeMonBoxCoords[][2] __attribute__((aligned(1))) = {
    {1,3},{8,3},{1,8},{8,8},{1,13},{8,13},
    {16,3},{23,3},{16,8},{23,8},{16,13},{23,13}
};
const u8 gTradeUnknownSpriteCoords[][2][2] __attribute__((aligned(1))) = {
    {{60,10},{180,10}}, {{48,10},{168,10}}
};
const u8 sText_Summary2[] __attribute__((aligned(1))) = _("ステータスをみる");
const u8 sText_Trade2[] __attribute__((aligned(1))) = _("こうかんにだす");
const u8 sText_CommunicationStandby[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}つうしんたいきちゅう！\nしばらくおまちください");
const u8 sText_TheTradeHasBeenCanceled[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}こうかんは\nキャンセル　されました！");
const u8 sText_YourPkmnCantBeTraded[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}そのポケモンを　こうかんすると\nせんとうできなくなっちゃうよ！");
const u8 sText_OtherTrainersPkmnCantBeTraded[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}これでこうかんすると　あいてが\nせんとうできなくなっちゃうよ！");
const u8 sText_WaitingForYourFriend[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}ともだちの　しゅうりょうを\nまっています……");
const u8 sText_YourFriendWantsToTrade[] __attribute__((aligned(1))) = _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}ともだちは　ポケモンの\nこうかんを　したいようです！");
const u8 *const sTradeStatusMessages[] =
{
    sText_CommunicationStandby,
    sText_TheTradeHasBeenCanceled,
    sText_YourPkmnCantBeTraded,
    sText_OtherTrainersPkmnCantBeTraded,
    sText_WaitingForYourFriend,
    sText_YourFriendWantsToTrade,
};
const u8 gTradeMessageWindowRects[][4] =
{
    {8, 7, 22, 12},
    {8, 7, 22, 12},
    {6, 7, 24, 12},
    {6, 7, 24, 12},
    {8, 7, 22, 12},
    {7, 7, 23, 12},
};
const u8 gOtherText_Terminator[] __attribute__((aligned(1))) = _("と　");
const u8 sTradeTextTo[] __attribute__((aligned(1))) = _("を　こうかんしますか？");
const struct MenuAction2 sTradeSelectionMenuActions[] =
{
    { sText_Summary2, Task_DrawSelectionSummary },
    { sText_Trade2, Task_DrawSelectionTrade },
};
const u8 sTradeWindowClearRects[][2] =
{
    {0, 14},
    {15, 29},
};
const u8 sTradeMoveLabelPositions[][2] =
{
    {3, 5},
    {3, 7},
    {18, 5},
    {18, 7},
};
const u8 sTradeTextMoveListStart[] __attribute__((aligned(1))) = _("");
const u8 gOtherText_MaleSymbol3[] __attribute__((aligned(1))) = _("♂");
const u8 gOtherText_FemaleSymbol3[] __attribute__((aligned(1))) = _("♀");
const u8 gOtherText_GenderlessSymbol[] __attribute__((aligned(1))) = _("$");
const u8 sTradeTextMoves[] __attribute__((aligned(1))) = _("わざ");
const u8 sTradeTextMoveListSeparator[] __attribute__((aligned(1))) = _("\n");
const u8 sTradeTextSpace[] __attribute__((aligned(1))) = _("／");
const u8 sTradeTextLevel[] __attribute__((aligned(1))) = _("Lv");
const u8 sTradeTextEgg[] __attribute__((aligned(1))) = _("ーーー");
const u8 gOtherText_FourQuestions[] __attribute__((aligned(1))) = _("？？？？");
const u8 gTradeDebugSendCountText[] __attribute__((aligned(1))) =
    _("かいめの　そうしん");
const u8 gTradeDebugReceiveCountText[] __attribute__((aligned(1))) =
    _("　　　かいめの　じゅしん");
const u8 gTradeDebugPokemonIconSetText[] __attribute__((aligned(1))) =
    _("　　　ポケモンアイコンセット");
const u8 gTradeDebugObjTextSetText[] __attribute__((aligned(1))) =
    _("　OBJテキストセット");
const u8 gTradeDebugCellSetText[] __attribute__((aligned(1))) =
    _("　　セルセット");
const u8 gTradeDebugObjTextAddText[] __attribute__((aligned(1))) =
    _("　　　　　　　OBJテキストADD");
const u8 gTradeDebugSystemMessageAddText[] __attribute__((aligned(1))) =
    _("　　システムメッセージADD");
const u8 gTradeDebugBackgroundSetText[] __attribute__((aligned(1))) =
    _("はいけいセット");
const u8 gTradeDebugTradeSuccessText[] __attribute__((aligned(1))) =
    _("　　　　　こうかんせいりつ　　　　　");
const u8 gTradeDebugTradeFailureText[] __attribute__((aligned(1))) =
    _("だめだたらしいよ　　　　　");
const u8 sTradeMoveColumnPositions[][2] =
{
    {4, 3},
    {19, 3},
    {0, 0},
};
const u16 gTradeBallPalette[] __attribute__((aligned(1))) = INCBIN_U16("graphics/trade/ball.gbapal");
const u32 gTradeBallTiles[] __attribute__((aligned(1))) = INCBIN_U32("graphics/trade/ball.4bpp");
const u16 gTradeBackgroundPalette[] __attribute__((aligned(1))) = INCBIN_U16("graphics/trade/trade_bg_combined.gbapal");
const u32 gTradeBackgroundCharacterGfx[] __attribute__((aligned(1))) = INCBIN_U32("graphics/trade/trade_gba_shadow.4bpp");
const u32 gTradePokeballSymbolGfx[] __attribute__((aligned(1))) = INCBIN_U32("graphics/trade/pokeball_symbol.8bpp");
const u16 gTradeBackgroundTilemap[] __attribute__((aligned(1))) = INCBIN_U16("data/trade_entities/gTradeBackgroundTilemap.bin");
const u16 gTradeBackgroundCableTilemap[] __attribute__((aligned(1))) = INCBIN_U16("data/trade_entities/gTradeBackgroundCableTilemap.bin");
const u16 gTradeCableCloseupTilemap[] __attribute__((aligned(1))) = INCBIN_U16("data/trade_entities/gTradeCableCloseupTilemap.bin");


void SpriteCB_BouncingPokeball(struct Sprite *);
void SpriteCB_LinkMonGlow(struct Sprite *);
void SpriteCB_LinkMonShadow(struct Sprite *);
void SpriteCB_CableEndSending(struct Sprite *);
void SpriteCB_GbaScreen(struct Sprite *);

extern const u32 gTradeBallTiles[];
extern const u16 gTradeBallPalette[];

const u16 sTradeCableCloseupTilemapTail[] =
    INCBIN_U16("graphics/trade/trade_middle_map_prefix.bin");

const u16 sTradePokeballSymbolTilemap[] =
    INCBIN_U16("data/trade_entities/gTradePokeballSymbolTilemap.bin");

const u16 sTradeUnusedPalette1[] =
    INCBIN_U16("graphics/trade/trade_unused_palette1.gbapal");
const u16 sTradeCableEndPalette[] =
    INCBIN_U16("graphics/trade/cable_end.gbapal");
const u16 sTradeUnusedPalette2[] =
    INCBIN_U16("graphics/trade/trade_unused_palette2.gbapal");
const u16 sTradeUnusedPalette3[] =
    INCBIN_U16("graphics/trade/trade_unused_palette3.gbapal");
const u16 sTradeLinkMonPalette[] =
    INCBIN_U16("graphics/trade/glow.gbapal");

const u32 sTradeLinkMonGlowTiles[] =
    INCBIN_U32("graphics/trade/glow1.4bpp");
const u32 sTradeLinkMonShadowTiles[] =
    INCBIN_U32("graphics/trade/glow2.4bpp");
const u32 sTradeCableEndTiles[] =
    INCBIN_U32("graphics/trade/cable_end.4bpp");
const u32 sTradeGbaScreenTiles[] =
    INCBIN_U32("graphics/trade/gba_screen.4bpp");
const u32 sTradeGbaAffineTiles[] =
    INCBIN_U32("graphics/trade/gba_affine.8bpp");
const u16 sTradeGbaAffineTilemap[] =
    INCBIN_U16("data/trade_entities/gTradeGbaAffineTilemap.bin");

const struct OamData sTradePokeballOam =
{
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .size = 1
};

const union AnimCmd sAnim_TradePokeballSpinOnce[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(4, 3),
    ANIMCMD_FRAME(8, 3),
    ANIMCMD_FRAME(12, 3),
    ANIMCMD_FRAME(16, 3),
    ANIMCMD_FRAME(20, 3),
    ANIMCMD_FRAME(24, 3),
    ANIMCMD_FRAME(28, 3),
    ANIMCMD_FRAME(32, 3),
    ANIMCMD_FRAME(36, 3),
    ANIMCMD_FRAME(40, 3),
    ANIMCMD_FRAME(44, 3),
    ANIMCMD_LOOP(1),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

const union AnimCmd sAnim_TradePokeballSpinTwice[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(4, 3),
    ANIMCMD_FRAME(8, 3),
    ANIMCMD_FRAME(12, 3),
    ANIMCMD_FRAME(16, 3),
    ANIMCMD_FRAME(20, 3),
    ANIMCMD_FRAME(24, 3),
    ANIMCMD_FRAME(28, 3),
    ANIMCMD_FRAME(32, 3),
    ANIMCMD_FRAME(36, 3),
    ANIMCMD_FRAME(40, 3),
    ANIMCMD_FRAME(44, 3),
    ANIMCMD_LOOP(2),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_TradePokeball[] =
{
    sAnim_TradePokeballSpinOnce,
    sAnim_TradePokeballSpinTwice
};

const union AffineAnimCmd sAffineAnim_TradePokeballNormal[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 0, 1),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd sAffineAnim_TradePokeballSquish[] =
{
    AFFINEANIMCMD_FRAME(-8, 0, 0, 20),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd sAffineAnim_TradePokeballUnsquish[] =
{
    AFFINEANIMCMD_FRAME(96, 256, 0, 0),
    AFFINEANIMCMD_FRAME(0, 0, 0, 5),
    AFFINEANIMCMD_FRAME(8, 0, 0, 20),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const sAffineAnims_TradePokeball[] =
{
    sAffineAnim_TradePokeballNormal,
    sAffineAnim_TradePokeballSquish,
    sAffineAnim_TradePokeballUnsquish
};

const struct SpriteSheet sTradePokeballSpriteSheet =
{
    .data = (const u8 *)gTradeBallTiles,
    .size = 1536,
    .tag = 5557
};

const struct SpritePalette sTradePokeballSpritePalette =
{
    .data = gTradeBallPalette,
    .tag = 5558
};

const struct SpriteTemplate sTradePokeballSpriteTemplate =
{
    .tileTag = 5557,
    .paletteTag = 5558,
    .oam = &sTradePokeballOam,
    .anims = sAnims_TradePokeball,
    .images = NULL,
    .affineAnims = sAffineAnims_TradePokeball,
    .callback = SpriteCB_BouncingPokeball
};

const struct OamData sTradeLinkMonGlowOam =
{
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = ST_OAM_OBJ_BLEND,
    .size = 2,
    .priority = 1
};

const union AnimCmd sAnim_TradeLinkMonGlow[] =
{
    ANIMCMD_FRAME(0, 5, .hFlip = TRUE, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_TradeLinkMonGlow[] =
{
    sAnim_TradeLinkMonGlow
};

const union AffineAnimCmd sAffineAnim_TradeLinkMonGlow[] =
{
    AFFINEANIMCMD_FRAME(-10, -10, 0, 5),
    AFFINEANIMCMD_FRAME(10, 10, 0, 5),
    AFFINEANIMCMD_JUMP(0)
};

const union AffineAnimCmd *const sAffineAnims_TradeLinkMonGlow[] =
{
    sAffineAnim_TradeLinkMonGlow
};

const struct SpriteSheet sTradeGlow1SpriteSheet =
{
    .data = (const u8 *)sTradeLinkMonGlowTiles,
    .size = 512,
    .tag = 5550
};

const struct SpritePalette sTradeLinkMonSpritePalette =
{
    .data = sTradeLinkMonPalette,
    .tag = 5551
};

const struct SpritePalette sTradeCableEndSpritePalette =
{
    .data = sTradeCableEndPalette,
    .tag = 5555
};

const struct SpriteTemplate sTradeLinkMonGlowSpriteTemplate =
{
    .tileTag = 5550,
    .paletteTag = 5551,
    .oam = &sTradeLinkMonGlowOam,
    .anims = sAnims_TradeLinkMonGlow,
    .images = NULL,
    .affineAnims = sAffineAnims_TradeLinkMonGlow,
    .callback = SpriteCB_LinkMonGlow
};

const struct OamData sTradeLinkMonShadowOam =
{
    .shape = ST_OAM_V_RECTANGLE,
    .size = 2,
    .priority = 1
};

const union AnimCmd sAnim_TradeLinkMonShadow0[] =
{
    ANIMCMD_FRAME(0, 5, .hFlip = TRUE, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sAnim_TradeLinkMonShadow1[] =
{
    ANIMCMD_FRAME(8, 5, .hFlip = TRUE, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_TradeLinkMonShadow[] =
{
    sAnim_TradeLinkMonShadow0,
    sAnim_TradeLinkMonShadow1
};

const struct SpriteSheet sTradeLinkMonShadowSpriteSheet =
{
    .data = (const u8 *)sTradeLinkMonShadowTiles,
    .size = 768,
    .tag = 5552
};

const struct SpriteTemplate sTradeLinkMonShadowSpriteTemplate =
{
    .tileTag = 5552,
    .paletteTag = 5551,
    .oam = &sTradeLinkMonShadowOam,
    .anims = sAnims_TradeLinkMonShadow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_LinkMonShadow
};

const struct OamData sTradeCableEndOam =
{
    .shape = ST_OAM_V_RECTANGLE,
    .size = 2,
    .priority = 1
};

const union AnimCmd sAnim_TradeCableEnd[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_TradeCableEnd[] =
{
    sAnim_TradeCableEnd
};

const struct SpriteSheet sTradeCableEndSpriteSheet =
{
    .data = (const u8 *)sTradeCableEndTiles,
    .size = 256,
    .tag = 5554
};

const struct SpriteTemplate sTradeCableEndSpriteTemplate =
{
    .tileTag = 5554,
    .paletteTag = 5555,
    .oam = &sTradeCableEndOam,
    .anims = sAnims_TradeCableEnd,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CableEndSending
};

const struct OamData sTradeGbaScreenOam =
{
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 1
};

const union AnimCmd sAnim_TradeGbaScreen[] =
{
    ANIMCMD_FRAME(0, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(32, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(64, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(96, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(64, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(32, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(0, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_LOOP(8),
    ANIMCMD_END
};

const union AnimCmd *const sAnims_TradeGbaScreen[] =
{
    sAnim_TradeGbaScreen
};

const struct SpriteSheet sTradeGbaScreenSpriteSheet =
{
    .data = (const u8 *)sTradeGbaScreenTiles,
    .size = 4096,
    .tag = 5556
};

const struct SpriteTemplate sTradeGbaScreenSpriteTemplate =
{
    .tileTag = 5556,
    .paletteTag = 5555,
    .oam = &sTradeGbaScreenOam,
    .anims = sAnims_TradeGbaScreen,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_GbaScreen
};

const u16 sTradeGlowPaletteAnimTable[] =
{
    RGB(18, 24, 31),
    RGB(18, 24, 31),
    RGB(18, 24, 31),
    RGB(31, 31, 31),
    RGB(31, 31, 31),
    RGB(31, 31, 31),
    RGB(18, 24, 31),
    RGB(18, 24, 31),
    RGB(18, 24, 31),
    RGB(31, 31, 31),
    RGB(31, 31, 31),
    RGB(31, 31, 31)
};

const union AffineAnimCmd sAffineAnim_TradeCrossingMon[] =
{
    AFFINEANIMCMD_FRAME(-256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0)
};

const union AffineAnimCmd *const sAffineAnims_TradeCrossingMon[] =
{
    sAffineAnim_TradeCrossingMon
};

const struct InGameTrade sIngameTrades[] =
{
    {
        .name = _("ポテマル"),
        .species = SPECIES_MAKUHITA,
        .ivs = {5, 5, 4, 4, 4, 4},
        .secondAbility = TRUE,
        .otId = 49562,
        .stats = {5, 5, 5, 5, 30},
        .personality = 40000,
        .heldItem = ITEM_X_ATTACK,
        .mailNum = 255,
        .otName = _("モーリン"),
        .otGender = MALE,
        .sheen = 10,
        .playerSpecies = SPECIES_SLAKOTH
    },
    {
        .name = _("ベル"),
        .species = SPECIES_SKITTY,
        .ivs = {5, 4, 4, 5, 4, 4},
        .secondAbility = FALSE,
        .otId = 2259,
        .stats = {5, 5, 30, 5, 5},
        .personality = 1233792535,
        .heldItem = ITEM_GLITTER_MAIL,
        .mailNum = 0,
        .otName = _("ユキポン"),
        .otGender = FEMALE,
        .sheen = 10,
        .playerSpecies = SPECIES_PIKACHU
    },
    {
        .name = _("モモちゃん"),
        .species = SPECIES_CORSOLA,
        .ivs = {4, 4, 5, 4, 4, 5},
        .secondAbility = TRUE,
        .otId = 50183,
        .stats = {5, 30, 5, 5, 5},
        .personality = 1284967295,
        .heldItem = ITEM_TROPIC_MAIL,
        .mailNum = 1,
        .otName = _("サトチン"),
        .otGender = FEMALE,
        .sheen = 10,
        .playerSpecies = SPECIES_BELLOSSOM
    }
};

const u16 sIngameTradeMail[] =
{
    10777, 2048, 3072, 2632, 315, 5132, 5673, 4158, 65535, 0,
    9808, 4155, 3072, 9859, 5699, 4158, 10974, 5654, 4146, 0,
    13580, 10243, 822, 4383, 3396, 0, 65280,
};

const u8 sTradeTextWillBeSent[] =
    _("{STR_VAR_1}に　{STR_VAR_2}を　おくります！");
const u8 sTradeTextByeBye[] =
    _("ばいばい　{STR_VAR_2}！");
const u8 sTradeTextSentOverPoke[] =
    _("{STR_VAR_1}から　{STR_VAR_3}が　おくられてきた！");
const u8 sTradeTextTakeGoodCare[] =
    _("{STR_VAR_3}を　かわいがって　あげてね！");

const s8 sTradeBallVerticalVelocityTable[] =
{
    0, 0, 1, 0, 1, 0, 1, 1,
    1, 1, 2, 2, 2, 2, 3, 3,
    3, 3, 4, 4, 4, 4, -4, -4,
    -4, -3, -3, -3, -3, -2, -2, -2,
    -2, -1, -1, -1, -1, 0, -1, 0,
    -1, 0, 0, 0, 0, 0, 1, 0,
    1, 0, 1, 1, 1, 1, 2, 2,
    2, 2, 3, 3, 3, 3, 4, 4,
    4, 4, -4, -3, -3, -2, -2, -1,
    -1, -1, 0, -1, 0, 0, 0, 0,
    0, 0, 1, 0, 1, 1, 1, 2,
    2, 3, 3, 4, -4, -3, -2, -1,
    -1, -1, 0, 0, 0, 0, 1, 0,
    1, 1, 2, 3, 0, 0, 0
};

#endif // GUARD_DATA_TRADE_H
