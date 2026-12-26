#define STRING_UTIL_NEED_DECIMAL_HELPER

#include "global.h"
#include "international_string_util.h"
#include "string_util.h"
#include "text.h"
#include "main.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/easy_chat.h"
#include "link.h"
#include "strings.h"
#include "graphics.h"
#include "palette.h"
#include "task.h"
#include "menu.h"
#include "text_window.h"
#include "pokemon_icon.h"
#include "cable_club.h"
#include "party_menu.h"
#include "constants/songs.h"
#include "sound.h"
#include "data.h"
#include "pokemon_summary_screen.h"
#include "overworld.h"
#include "battle_anim_internal.h"
#include "daycare.h"
#include "event_data.h"
#include "load_save.h"
#include "save.h"
#include "script.h"
#include "field_screen_effect.h"
#include "decompress.h"
#include "mail.h"
#include "evolution_scene.h"
#include "pokeball.h"
#include "pokedex.h"
#include "field_effect.h"
#include "util.h"
#include "battle_interface.h"
#include "trade.h"
#include "battle_anim.h"
#include "sprite.h"
#include "ewram.h"
#include <string.h>

struct InGameTrade {
    /*0x00*/ u8 name[11];
    /*0x0C*/ u16 species;
    /*0x0E*/ u8 ivs[6];
    /*0x14*/ bool8 secondAbility;
    /*0x18*/ u32 otId;
    /*0x1C*/ u8 stats[5];
    /*0x24*/ u32 personality;
    /*0x28*/ u16 heldItem;
    /*0x2A*/ u8 mailNum;
    /*0x2B*/ u8 otName[11];
    /*0x36*/ u8 otGender;
    /*0x37*/ u8 sheen;
    /*0x38*/ u16 playerSpecies;
};


extern const u16 gTradeBackgroundPalette[];
extern const u32 gTradeBackgroundCharacterGfx[];
extern const u32 gTradePokeballSymbolGfx[];
extern const u16 gTradeBackgroundTilemap[];
extern const u16 gTradeBallPalette[];
extern const u16 sTradePokeballSymbolTilemap[];
extern const u16 sTradeCableEndPalette[];
extern const u16 sTradeLinkMonPalette[];
extern const u32 sTradeLinkMonGlowTiles[];
extern const u32 sTradeLinkMonShadowTiles[];
extern const u32 sTradeCableEndTiles[];
extern const u32 sTradeGbaScreenTiles[];
extern const u32 sTradeGbaAffineTiles[];
extern const u16 sTradeGbaAffineTilemap[];
extern const union AffineAnimCmd sAffineAnim_TradePokeballNormal[];

extern const u8 sText_Cancel[];
extern const u8 sText_ChooseAPkmn[];
extern const u8 sText_Summary[];
extern const u8 sText_Trade[];
extern const u8 sText_CancelTrade[];
extern const u8 sText_PressBButtonToQuit[];
extern const u8 sText_CommunicationStandby[];
extern const u8 sText_TheTradeHasBeenCanceled[];
extern const u8 sText_YourPkmnCantBeTraded[];
extern const u8 sText_OtherTrainersPkmnCantBeTraded[];
extern const u8 sText_WaitingForYourFriend[];
extern const u8 sText_YourFriendWantsToTrade[];
extern const u8 sText_Summary2[];
extern const u8 sText_Trade2[];
extern const u8 sTradeTextTo[];
extern const u8 sTradeTextMoveListStart[];
extern const u8 sTradeTextMoves[];
extern const u8 sTradeTextMoveListSeparator[];
extern const u8 sTradeTextSpace[];
extern const u8 sTradeTextLevel[];
extern const u8 sTradeTextEgg[];
extern const u8 gOtherText_FourQuestions[];

extern const struct OamData sTradePokeballOam;
extern const union AnimCmd sAnim_TradePokeballSpinOnce[];
extern const union AnimCmd sAnim_TradePokeballSpinTwice[];
extern const union AnimCmd *const sAnims_TradePokeball[];
extern const union AffineAnimCmd sAffineAnim_TradePokeballNormal[];
extern const union AffineAnimCmd sAffineAnim_TradePokeballSquish[];
extern const union AffineAnimCmd sAffineAnim_TradePokeballUnsquish[];
extern const union AffineAnimCmd *const sAffineAnims_TradePokeball[];

extern const struct SpriteSheet sTradePokeballSpriteSheet;
extern const struct SpritePalette sTradePokeballSpritePalette;
extern const struct SpriteTemplate sTradePokeballSpriteTemplate;
extern const struct SpriteSheet sTradeGlow1SpriteSheet;
extern const struct SpritePalette sTradeLinkMonSpritePalette;
extern const struct SpritePalette sTradeCableEndSpritePalette;
extern const struct OamData sTradeLinkMonGlowOam;
extern const struct OamData sTradeCableEndOam;
extern const struct OamData sTradeGbaScreenOam;
extern const union AnimCmd sAnim_TradeLinkMonGlow[];
extern const union AnimCmd sAnim_TradeLinkMonShadow0[];
extern const union AnimCmd sAnim_TradeLinkMonShadow1[];
extern const union AnimCmd sAnim_TradeCableEnd[];
extern const union AnimCmd sAnim_TradeGbaScreen[];
extern const union AnimCmd *const sAnims_TradeLinkMonGlow[];
extern const union AnimCmd *const sAnims_TradeCableEnd[];
extern const union AnimCmd *const sAnims_TradeGbaScreen[];
extern const struct SpriteSheet sTradeLinkMonShadowSpriteSheet;
extern const struct SpriteSheet sTradeCableEndSpriteSheet;
extern const struct SpriteSheet sTradeGbaScreenSpriteSheet;
extern const struct SpriteTemplate sTradeLinkMonGlowSpriteTemplate;
extern const struct SpriteTemplate sTradeLinkMonShadowSpriteTemplate;
extern const struct SpriteTemplate sTradeCableEndSpriteTemplate;
extern const struct SpriteTemplate sTradeGbaScreenSpriteTemplate;
extern const u16 sTradeGlowPaletteAnimTable[];

extern const struct InGameTrade sIngameTrades[];
extern const u16 sIngameTradeMail[];
extern const u8 sTradeTextWillBeSent[];
extern const u8 sTradeTextByeBye[];
extern const u8 sTradeTextSentOverPoke[];
extern const u8 sTradeTextTakeGoodCare[];
extern const s8 sTradeBallVerticalVelocityTable[];

#define sTradeGbaAffineTilesTailRemainder \
    ((const u8 *)sTradeGbaAffineTiles + 5332)

void StorageSystem_DrawFontCells(const u8 *src, u8 *dest, u8 bgOverride, u8 width, u8 *buffer);
void DrawBottomRowText(const u8 *str, u8 *dest, u8 widthInTiles);

extern const u8 gMoveNames[][8];

#define Trade_SendData(ptr) (SendBlock(bitmask_all_link_players_but_self(), ptr->linkData, 20))

struct UnkStructC {
    /*0x00*/ u16 words[9];
    /*0x10*/ u8 string[8];
    /*0x1A*/ u8 otId[4];
    /*0x1E*/ u16 species;
    /*0x20*/ u16 heldItem;
};

struct UnkStructD {
    /*0x00*/ u8 filler_00[8];
    /*0x08*/ void *vramAddr;
    /*0x0c*/ u8 filler_0c[4];
    /*0x10*/ u8 unk_10;
    /*0x12*/ u16 unk_12[0x400];
};

struct UnkStructE {
    /*0x00*/ u8 unk_00;
    /*0x02*/ u16 unk_02;
    /*0x04*/ u8 unk_04;
};

struct TradeEwramSubstruct {
    /*0x0000*/ u8 unk_0000;
    /*0x0001*/ u8 unk_0001;
    /*0x0004*/ struct TradeWindowStorage window;
    /*0x0028*/ u8 partyIcons[2][6];
    /*0x0034*/ u8 tradeMenuCursorSpriteIdx;
    /*0x0035*/ u8 tradeMenuCursorPosition;
    /*0x0036*/ u8 partyCounts[2];
    /*0x0038*/ u8 tradeMenuOptionsActive[13];
    /*0x0045*/ u8 unk_0051[2][6];
    /*0x0051*/ u8 unk_005d[2][6];
    /*0x0051*/ u8 unk_0069[2][6];
    /*0x0069*/ u8 unk_0075;
    /*0x006a*/ u8 filler_0076[4];
    /*0x006e*/ u8 unk_007a;
    /*0x006f*/ u8 unk_007b;
    /*0x0070*/ u8 unk_007c;
    /*0x0071*/ u8 unk_007d;
    /*0x0072*/ u16 unk_007e;
    /*0x0074*/ u8 unk_0080[2];
    /*0x0076*/ u8 unk_0082[2];
    /*0x0078*/ u8 unk_0084;
    /*0x0079*/ u8 unk_0085;
    /*0x007a*/ u8 unk_0086;
    /*0x007b*/ u8 unk_0087;
    /*0x007c*/ u8 filler_0088[2];
    /*0x007e*/ u8 unk_008a;
    /*0x0080*/ u16 linkData[20];
    /*0x00a8*/ u8 unk_00b4;
    /*0x00a9*/ u8 unk_00b5[11];
    /*0x00b4*/ u8 filler_00c0[8];
    /*0x00bc*/ struct UnkStructD unk_00c8;
    /*0x08d0*/ struct UnkStructE unk_08dc[4];
    /*0x08f0*/ u8 filler_08fc[0x710];
};

struct TradeEwramSubstruct2 *gTradeRuntime;

#define TRADE_WINDOW_A ((struct Window *)&gTradeWindowState->window)
#define TRADE_WINDOW_B ((struct Window *)&gTradeRuntime->window)
#define TRADE_WINDOW_TEMPLATE 23

static u8 sTradeSyncState[8];

struct UnkStructF {
    u8 filler_0000[9];
    u8 unk_0009;
    u8 filler_000a[0xff6];
};

struct TradeEwramStruct {
    /*0x00000*/ u8 filler_00000[0x7000];
    /*0x07000*/ struct TradeEwramSubstruct unk_07000;
    /*0x08000*/ struct UnkStructF unk_08000;
    /*0x09000*/ u8 filler_09000[0x4000];
    /*0x0d000*/ u8 tileBuffers[13][256];
    /*0x0dd00*/ u8 filler_0dd00[0x1300];
    /*0x0f000*/ struct TradeEwramSubstruct2 unk_0f000;
};

static void CB2_CreateTradeMenu(void);
static void nullsub_5(u8, u8);
static void InitTradeTilemapBuffer(struct UnkStructD *, void *);
static void VBlankCB_TradeMenu(void);
static void PrintTradeMessage(u8);
static bool8 BufferTradeParties(void);
static void SaveTradeGiftRibbons(void);
static bool8 LoadUISpriteGfx(void);
static void ComputePartyTradeableFlags(u8);
static void PrintPartyNicknames(u8);
static void SetActiveMenuOptions(void);
static void LoadTradeBgGfx(u8);
static void ComputePartyHPBarLevels(u8);
static void SetTradePartyHPBarSprites(void);
static void CB1_UpdateLink(void);
static void CB2_TradeMenu(void);
static void UploadTradeTilemapIfNeeded(struct UnkStructD *);
void CB2_LinkTrade(void);
static void RunTradeMenuCallback(void);
static void DoQueuedActions(void);
static void DrawSelectedMonScreen(u8);
static void PrintPartyLevelsAndGenders(u8);
static void MarkTradeTilemapForUpload(struct UnkStructD *);
void Task_DrawSelectionSummary(u8) __attribute__((unused));
void Task_DrawSelectionTrade(u8) __attribute__((unused));
static void SetSelectedMon(u8);
static void QueueAction(u16, u8);
void PrintTradePartnerPartyNicknames(void);
static u8 CheckValidityOfTradeMons(const u8 *, u8, u8);
static void RedrawPartyWindow(u8);
u8 GetMonNicknameWidth(u8 *, u8, u8);
static void CopyTradeTilemapToBufferAndRequestUpload(struct UnkStructD *, u8, u8, const u16 *, u8, u8, u16);
void BufferMovesString(u8 *, u8, u8);
void PrintLevelAndGender(u8, u8, u8, u8, u8, u8);
static void SpriteCB_BouncingPokeballDepartEnd(struct Sprite *);
static bool8 DoTradeAnim(void);
static void CB2_WaitTradeComplete(void);
static u8 TradeGetMultiplayerId(void);
static void CB2_ReturnToTradeMenuAfterLinkTrade(void);
static void Task_InGameTrade(u8);
static void GetInGameTradeMail(struct MailStruct *, const struct InGameTrade *);
static void CB2_SaveAndEndTrade(void);
void SpriteCB_BouncingPokeball(struct Sprite *) __attribute__((unused));
static void SpriteCB_BouncingPokeballDepart(struct Sprite *);
static void SetTradeSequenceBgGpuRegs(u8);
void SpriteCB_LinkMonGlow(struct Sprite *) __attribute__((unused));
void SpriteCB_LinkMonShadow(struct Sprite *) __attribute__((unused));
void SpriteCB_CableEndSending(struct Sprite *) __attribute__((unused));
void SpriteCB_GbaScreen(struct Sprite *) __attribute__((unused));
static void SpriteCB_BouncingPokeballArrive(struct Sprite *);
static void CheckPartnersMonForRibbons(void);
static void CB2_InGameTrade(void);
static void BufferInGameTradeMonName(void);
static void LoadTradeSequenceSpriteSheetsAndPalettes(void);
static void SetTradeSceneStrings(void);
void CB2_UpdateLinkTrade(void);

extern const u8 gSpeciesNamesJapanese[][POKEMON_NAME_DISP_LENGTH + 1];
extern const u32 gTradeBallTiles[];
extern const u16 gTradeBallPalette[];

u8 CreateTradePokeballSprite(u8, u8, u8, u8, u8, u8, u8, u32);
void HandleOverworldPlaySpecialMap(void);
void LoadMonIconPalettes(void);
u8 TradeSave_Init(void);
bool8 TradeSave_WriteSector(void);
u8 TradeSave_ReplaceLastSector(void);
u8 TradeSave_SetLastSectorSignature(void);

extern const u8 gOtherText_LinkStandby2[];

EWRAM_DATA u8 *sMenuTextTileBuffers[13] = {0};
EWRAM_DATA struct MailStruct sTradeMail[6] = {0};
EWRAM_DATA u8 sTradeMenuCursorState[2] = {0};

struct TradeEwramSubstruct *gTradeWindowState;

extern const union AffineAnimCmd *const sAffineAnims_TradeCrossingMon[];

extern const u32 sTradeData004[];

extern const u16 gTradeMovesBoxTilemap[];

extern const u16 gTradePartyBoxTilemap[];

extern const u16 gTradeStripesBG2Tilemap[];

extern const u16 gTradeStripesBG3Tilemap[];

extern const struct OamData sTradeMenuTextOam;

extern const union AnimCmd sAnim_TradeMenuText0[];

extern const union AnimCmd sAnim_TradeMenuText1[];

extern const union AnimCmd sAnim_TradeMenuText2[];

extern const union AnimCmd sAnim_TradeMenuText3[];

extern const union AnimCmd sAnim_TradeMenuText4[];

extern const union AnimCmd sAnim_TradeMenuText5[];

extern const union AnimCmd *const sAnims_TradeMenuText[];

extern const u16 TradeScreenTextPalette[];

extern const u16 UnrefTradeScreenTextPalette[];

extern const struct SpriteSheet gTradeMonTileBufferSpriteSheets[];

extern const struct SpritePalette gSpritePalette_TradeScreenText;

extern const struct SpriteTemplate sTradeMenuTextSpriteTemplate;

extern const struct OamData sTradeCursorOam;

extern const union AnimCmd sAnim_TradeCursorNormal[];

extern const union AnimCmd sAnim_TradeCursorCancel[];

extern const union AnimCmd *const sAnims_TradeCursor[];

extern const struct SpriteSheet gTradeSelectedMonSpriteSheet;

extern const struct SpritePalette gTradeSelectedMonSpritePalette;

extern const struct SpriteTemplate sTradeCursorSpriteTemplate;

extern const u8 *const sTradeActionTexts[];

// This is used to determine the next mon to select when the D-Pad is
// pressed in a given direction.
// Note that the mons are laid out like this.
// 0-5 are the player's party and 6-11 are the trading partner's party.
// 12 is the cancel button.
//  0  1  6  7
//  2  3  8  9
//  4  5 10 11
//          12

extern const u8 gTradeNextSelectedMonTable[][4][6];

extern const u8 gTradeMonSpriteCoords[][2];

extern const u8 gTradeLevelDisplayCoords[][2];

extern const u8 gTradeMonBoxCoords[][2];

extern const u8 gTradeUnknownSpriteCoords[][2][2];

extern const u8 *const sTradeStatusMessages[];

extern const u8 gTradeMessageWindowRects[][4];

extern const struct MenuAction2 sTradeSelectionMenuActions[];

extern const u8 sTradeWindowClearRects[][2];

extern const u8 sTradeMoveLabelPositions[][2];

extern const u8 gOtherText_Terminator[];

extern const u8 sTradeTextMoves[];
extern const u8 sTradeTextSpace[];
extern const u8 sTradeTextLevel[];
extern const u8 sTradeTextEgg[];
extern const u8 sTradeTextTo[];
extern const u8 sTradeTextMoveListStart[];
extern const u8 sTradeTextMoveListSeparator[];
extern const u8 sTradeMoveColumnPositions[][2];

extern const u8 gTradeGenderMaleMirror[];

extern const u8 gTradeGenderFemaleMirror[];

extern const u8 gTradeGenderlessMirror[];

extern const u8 sUnusedTradeLegacyData003[][13];

extern const u8 gTradeData001[];

extern const u8 sTradeData001[];

extern const u8 sUnusedTradeLegacyData002[];

extern const u8 sTradeMoveValuePositions[][2];

extern const u16 gTradeBallPalette[];

extern const u32 gTradeBallTiles[];

extern const u16 gTradeUnknownPaletteMirror[][16];

extern const u32 gTradeUnknownTilesMirror[];

extern const u32 gTradeShadowTiles[];

extern const u32 gTradePokeballSymbolGfx[];

extern const u16 gTradeCableCloseupTilemap[];

extern const u16 sTradePokeballSymbolTilemap[];

extern const u16 sTradeData007[];

extern const u16 sTradeCableEndPalette[];

extern const u16 sUnusedTradeLegacyData008[];

extern const u16 sUnusedTradeLegacyData006[16];

extern const u16 sTradeLinkMonPalette[];

extern const u32 sTradeLinkMonGlowTiles[];

extern const u32 sTradeLinkMonShadowTiles[];

extern const u32 sTradeCableEndTiles[];

extern const u32 sTradeGbaScreenTiles[];

extern const u32 sTradeGbaAffineTiles[];

extern const u16 sTradeGbaAffineTilemap[];

extern const struct OamData sUnusedTradePokeballOam;

extern const union AnimCmd sUnusedTradePokeballAnimOnce[];

extern const union AnimCmd sUnusedTradePokeballAnimTwice[];

extern const union AnimCmd *const sUnusedAnims_TradePokeball[];

extern const union AffineAnimCmd sUnusedTradeAffinePokeballNormal[];

extern const union AffineAnimCmd sUnusedTradeAffinePokeballSquish[];

extern const union AffineAnimCmd sUnusedTradeAffinePokeballUnsquish[];

extern const union AffineAnimCmd *const sUnusedAffineAnims_TradePokeball[];

extern const struct SpriteSheet sUnusedTradePokeballSpriteSheet;

extern const struct SpritePalette sUnusedTradePokeballSpritePalette;

extern const struct SpriteTemplate sUnusedTradePokeballSpriteTemplate;

extern const struct OamData sUnusedTradeLinkMonGlowOam;

extern const union AnimCmd sUnusedTradeLinkMonGlowAnim[];

extern const union AnimCmd *const sUnusedAnims_TradeLinkMonGlow[];

extern const union AffineAnimCmd sUnusedTradeLinkMonAffine[];

extern const union AffineAnimCmd *const sUnusedAffineAnims_TradeLinkMon[];

extern const struct SpriteSheet sUnusedTradeGlow1SpriteSheet;

extern const struct SpritePalette sUnusedTradeLinkMonSpritePalette;

extern const struct SpritePalette sUnusedTradeCableEndSpritePalette;

extern const struct SpriteTemplate sUnusedTradeLinkMonGlowSpriteTemplate;

extern const struct OamData sUnusedTradeLinkMonShadowOam;

extern const union AnimCmd sUnusedTradeCableEndAnim0[];

extern const union AnimCmd sUnusedTradeCableEndAnim1[];

extern const union AnimCmd *const sUnusedAnims_TradeCableEnd[];

extern const struct SpriteSheet sUnusedTradeGlow2SpriteSheet;

extern const struct SpriteTemplate sUnusedTradeLinkMonShadowSpriteTemplate;

extern const struct OamData sUnusedTradeCableEndOam;

extern const union AnimCmd sUnusedTradeLinkMonShadowAnim[];

extern const union AnimCmd *const sUnusedAnims_TradeLinkMonShadow[];

extern const struct SpriteSheet sUnusedTradeCableEndSpriteSheet;

extern const struct SpriteTemplate sUnusedTradeCableEndSpriteTemplate;

extern const struct OamData sUnusedTradeGbaScreenOam;

extern const union AnimCmd sUnusedTradeGbaScreenAnim[];

extern const union AnimCmd *const sUnusedAnims_TradeGbaScreen[];

extern const struct SpriteSheet sUnusedTradeGbaScreenSpriteSheet;

extern const struct SpriteTemplate sUnusedTradeGbaScreenSpriteTemplate;

extern const u16 sUnusedTradeGlowPaletteAnimTable[];

extern const union AffineAnimCmd sUnusedTradeLinkMonAffine2[];

extern const union AffineAnimCmd *const sUnusedAffineAnims_TradeLinkMon2[];

extern const struct InGameTrade sUnusedIngameTrades[];

extern const u16 sUnusedIngameTradeMail[][10];

extern const s8 sUnusedTradeBallVerticalVelocityTable[];


// .text

void CB2_StartCreateTradeMenu(void)
{
    SetMainCallback2(CB2_CreateTradeMenu);
}

static void CB2_CreateTradeMenu(void)
{
    int i;
    u8 mpId;
    u16 slen;
    int language;
    struct SpriteTemplate spriteTemplate;

    switch (gMain.state)
    {
        case  0:
            gTradeWindowState = &sTradeData009.unk_07000;
            ResetSpriteData();
            FreeAllSpritePalettes();
            ResetTasks();
            InitTradeTilemapBuffer(&gTradeWindowState->unk_00c8, BG_SCREEN_ADDR(5));
            SetVBlankCallback(VBlankCB_TradeMenu);
            InitMenuWindow(6);
            Text_LoadWindowTemplate(TRADE_WINDOW_TEMPLATE);
            Text_InitWindowWithTemplate(TRADE_WINDOW_A, TRADE_WINDOW_TEMPLATE);
            gTradeWindowState->unk_007a = TextWindow_SetBaseTileNum(20);
            TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)TRADE_WINDOW_A);
            Menu_EraseScreen();
            LoadMonIconPalettes();
            gTradeWindowState->unk_0075 = 0;
            gTradeWindowState->unk_007b = 0;
            gTradeWindowState->unk_007c = 0;
            gTradeWindowState->unk_0080[0] = 0;
            gTradeWindowState->unk_0080[1] = 0;
            gTradeWindowState->unk_0086 = 0;
            gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_00b4 = 0;
            sTradeSyncState[0] = 0;
            gMain.state ++;
            PrintTradeMessage(0);
            CpuFill16(0, sTradeData009.tileBuffers, sizeof(sTradeData009.tileBuffers));
            for (i = 0; i < 13; i ++)
                sMenuTextTileBuffers[i] = sTradeData009.tileBuffers[i];
            break;
        case  1:
            gLinkType = 0x1122;
            OpenLink();
            for (i = 0; i < PARTY_SIZE; i ++)
                CreateMon(&gEnemyParty[i], 0, 0, 0x20, FALSE, 0, FALSE, 0);
            gMain.state ++;
            gTradeWindowState->unk_00b4 = 0;
            CreateTask(Task_WaitForTradePartner, 1);
            break;
        case  2:
            gTradeWindowState->unk_00b4 ++;
            if (gTradeWindowState->unk_00b4 > 11)
            {
                gTradeWindowState->unk_00b4 = 0;
                gMain.state ++;
            }
            break;
        case  3:
            if (GetLinkPlayerCount_2() >= Link_GetSavedPlayerCount())
            {
                if (IsLinkMaster())
                {
                    if (++gTradeWindowState->unk_00b4 > 30)
                    {
                        Link_AdvanceStateIfMaster();
                        gMain.state ++;
                    }
                }
                else
                    gMain.state ++;
            }
            break;
        case  4:
            if (gReceivedRemoteLinkPlayers == 1 && IsLinkPlayerDataExchangeComplete() == TRUE)
            {
                CalculatePlayerPartyCount();
                gMain.state ++;
            }
            break;
        case  5:
            if (BufferTradeParties())
            {
                SaveTradeGiftRibbons();
                gMain.state ++;
            }
            break;
        case  6:
            CalculateEnemyPartyCount();
            Text_FillWindowRectDefPalette(TRADE_WINDOW_A, 0, 0, 0, 29, 19);
            REG_DISPCNT = 0;
            gTradeWindowState->partyCounts[0] = gPlayerPartyCount;
            gTradeWindowState->partyCounts[1] = gEnemyPartyCount;
            for (i = 0; i < gTradeWindowState->partyCounts[0]; i ++)
                gTradeWindowState->partyIcons[0][i] = CreateMonIcon(GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2), SpriteCB_PokemonIcon, gTradeMonSpriteCoords[i][0] * 8 + 14, gTradeMonSpriteCoords[i][1] * 8 - 12, TRUE, GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY));
            for (i = 0; i < gTradeWindowState->partyCounts[1]; i ++)
                gTradeWindowState->partyIcons[1][i] = CreateMonIcon(GetMonData(&gEnemyParty[i], MON_DATA_SPECIES2, NULL), SpriteCB_PokemonIcon, gTradeMonSpriteCoords[6 + i][0] * 8 + 14, gTradeMonSpriteCoords[6 + i][1] * 8 - 12, TRUE, GetMonData(&gEnemyParty[i], MON_DATA_PERSONALITY));
            nullsub_5(2, 0);
            gMain.state ++;
            break;
        case  7:
            LoadHeldItemIconGraphics();
            CreateHeldItemIcons(&gTradeWindowState->partyCounts[0], gTradeWindowState->partyIcons[0], 0);
            gMain.state ++;
            break;
        case  8:
            CreateHeldItemIcons(&gTradeWindowState->partyCounts[0], gTradeWindowState->partyIcons[0], 1);
            gMain.state ++;
            break;
        case  9:
            StorageSystem_DrawFontCells(gSaveBlock2.playerName, sMenuTextTileBuffers[0], 0, 0, gSharedMem);
            mpId = GetMultiplayerId();
            StorageSystem_DrawFontCells(gLinkPlayers[mpId ^ 1].name, sMenuTextTileBuffers[3], 0, 0, gSharedMem);
            StorageSystem_DrawFontCells(sTradeActionTexts[0], sMenuTextTileBuffers[6], 0, 0, gSharedMem);
            DrawBottomRowText(sTradeActionTexts[1], sMenuTextTileBuffers[7], 24);
            nullsub_5(3, 0);
            gMain.state ++;
            gTradeWindowState->unk_00b4 = 0;
            break;
        case 10:
            nullsub_5(4, 0);
            if (LoadUISpriteGfx())
                gMain.state ++;
            break;
        case 11:
            slen = StringLength(gSaveBlock2.playerName);
            language = slen <= 5 ? 0 : 1;
            for (i = 0; i < 3; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i;
                CreateSprite(&spriteTemplate, gTradeUnknownSpriteCoords[language][0][0] + 32 * i, gTradeUnknownSpriteCoords[language][0][1], 1);
            }
            mpId = GetMultiplayerId();
            slen = StringLength(gLinkPlayers[mpId ^ 1].name);
            language = slen <= 5 ? 0 : 1;
            for (i = 0; i < 3; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i + 3;
                CreateSprite(&spriteTemplate, gTradeUnknownSpriteCoords[language][1][0] + 32 * i, gTradeUnknownSpriteCoords[language][1][1], 1);
            }
            nullsub_5(5, 0);
            gMain.state ++;
            break;
        case 12:
            spriteTemplate = sTradeMenuTextSpriteTemplate;
            spriteTemplate.tileTag += 6;
            CreateSprite(&spriteTemplate, 0xe0, 0x98, 1);
            for (i = 0; i < 6; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i + 7;
                CreateSprite(&spriteTemplate, 0x18 + 32 * i, 0x96, 1);
            }
            gTradeWindowState->tradeMenuCursorSpriteIdx = CreateSprite(&sTradeCursorSpriteTemplate, gTradeMonSpriteCoords[0][0] * 8 + 32, gTradeMonSpriteCoords[0][1] * 8, 2);
            gTradeWindowState->tradeMenuCursorPosition = 0;
            gMain.state ++;
            nullsub_5(6, 0);
            break;
        case 13:
            ComputePartyTradeableFlags(0);
            PrintPartyNicknames(0);
            gTradeWindowState->unk_0000 = 0;
            gTradeWindowState->unk_0001 = 0;
            SetActiveMenuOptions();
            gMain.state ++;
            nullsub_5(7, 0);
            PlayBGM(MUS_SCHOOL);
            break;
        case 14:
            ComputePartyTradeableFlags(1);
            PrintPartyNicknames(1);
            gMain.state ++;
            // fallthrough
        case 15:
            LoadTradeBgGfx(0);
            gMain.state ++;
            break;
        case 16:
            LoadTradeBgGfx(1);
            gMain.state ++;
            break;
        case 17:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gMain.state ++;
            break;
        case 18:
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
            gMain.state ++;
            break;
        case 19:
            ComputePartyHPBarLevels(0);
            gMain.state ++;
            break;
        case 20:
            ComputePartyHPBarLevels(1);
            SetTradePartyHPBarSprites();
            gMain.state ++;
            break;
        case 21:
            if (!gPaletteFade.active)
            {
                gMain.callback1 = CB1_UpdateLink;
                SetMainCallback2(CB2_TradeMenu);
                sTradeSyncState[0] = 0;
            }
            break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_ReturnToTradeMenu(void)
{
    int i;
    struct UnkStructF *unkStructF;
    u8 mpId;
    u16 slen;
    int language;
    struct SpriteTemplate spriteTemplate;

    switch (gMain.state)
    {
        case  0:
            gTradeWindowState = &sTradeData009.unk_07000;
            ResetSpriteData();
            FreeAllSpritePalettes();
            ResetTasks();
            InitTradeTilemapBuffer(&gTradeWindowState->unk_00c8, BG_SCREEN_ADDR(5));
            SetVBlankCallback(VBlankCB_TradeMenu);
            InitMenuWindow(6);
            Text_LoadWindowTemplate(TRADE_WINDOW_TEMPLATE);
            Text_InitWindowWithTemplate(TRADE_WINDOW_A, TRADE_WINDOW_TEMPLATE);
            gTradeWindowState->unk_007a = TextWindow_SetBaseTileNum(20);
            TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)TRADE_WINDOW_A);
            Menu_EraseScreen();
            LoadMonIconPalettes();
            gTradeWindowState->unk_0075 = 0;
            gTradeWindowState->unk_007b = 0;
            gTradeWindowState->unk_007c = 0;
            gTradeWindowState->unk_0080[0] = 0;
            gTradeWindowState->unk_0080[1] = 0;
            gTradeWindowState->unk_0086 = 0;
            gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_00b4 = 0;
            sTradeSyncState[0] = 0;
            gMain.state ++;
            for (i = 0; i < 13; i ++)
                sMenuTextTileBuffers[i] = sTradeData009.tileBuffers[i];
            break;
        case  1:
            gMain.state ++;
            gTradeWindowState->unk_00b4 = 0;
            break;
        case  2:
            gMain.state ++;
            break;
        case  3:
            gMain.state ++;
            break;
        case  4:
            CalculatePlayerPartyCount();
            gMain.state ++;
            break;
        case  5:
            gMain.state ++;
            break;
        case  6:
            CalculateEnemyPartyCount();
            REG_DISPCNT = 0;
            gTradeWindowState->partyCounts[0] = gPlayerPartyCount;
            gTradeWindowState->partyCounts[1] = gEnemyPartyCount;
            PrintPartyNicknames(0);
            PrintPartyNicknames(1);
            for (i = 0; i < gTradeWindowState->partyCounts[0]; i ++)
                gTradeWindowState->partyIcons[0][i] = CreateMonIcon(GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2, NULL), SpriteCB_PokemonIcon, gTradeMonSpriteCoords[i][0] * 8 + 14, gTradeMonSpriteCoords[i][1] * 8 - 12, TRUE, GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY));
            for (i = 0; i < gTradeWindowState->partyCounts[1]; i ++)
                gTradeWindowState->partyIcons[1][i] = CreateMonIcon(GetMonData(&gEnemyParty[i], MON_DATA_SPECIES2, NULL), SpriteCB_PokemonIcon, gTradeMonSpriteCoords[6 + i][0] * 8 + 14, gTradeMonSpriteCoords[6 + i][1] * 8 - 12, TRUE, GetMonData(&gEnemyParty[i], MON_DATA_PERSONALITY));
            nullsub_5(2, 0);
            gMain.state ++;
            break;
        case  7:
            LoadHeldItemIconGraphics();
            CreateHeldItemIcons(&gTradeWindowState->partyCounts[0], gTradeWindowState->partyIcons[0], 0);
            gMain.state ++;
            break;
        case  8:
            CreateHeldItemIcons(&gTradeWindowState->partyCounts[0], gTradeWindowState->partyIcons[0], 1);
            gMain.state ++;
            break;
        case  9:
            StorageSystem_DrawFontCells(gSaveBlock2.playerName, sMenuTextTileBuffers[0], 0, 0, gSharedMem);
            mpId = GetMultiplayerId();
            StorageSystem_DrawFontCells(gLinkPlayers[mpId ^ 1].name, sMenuTextTileBuffers[3], 0, 0, gSharedMem);
            StorageSystem_DrawFontCells(sTradeActionTexts[0], sMenuTextTileBuffers[6], 0, 0, gSharedMem);
            DrawBottomRowText(sTradeActionTexts[1], sMenuTextTileBuffers[7], 24);
            nullsub_5(3, 0);
            gMain.state ++;
            gTradeWindowState->unk_00b4 = 0;
            break;
        case 10:
            nullsub_5(4, 0);
            if (LoadUISpriteGfx())
            {
                gMain.state ++;
            }
            break;
        case 11:
            slen = StringLength(gSaveBlock2.playerName);
            language = slen <= 5 ? 0 : 1;
            for (i = 0; i < 3; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i;
                CreateSprite(&spriteTemplate, gTradeUnknownSpriteCoords[language][0][0] + 32 * i, gTradeUnknownSpriteCoords[language][0][1], 1);
            }
            mpId = GetMultiplayerId();
            slen = StringLength(gLinkPlayers[mpId ^ 1].name);
            language = slen <= 5 ? 0 : 1;
            for (i = 0; i < 3; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i + 3;
                CreateSprite(&spriteTemplate, gTradeUnknownSpriteCoords[language][1][0] + 32 * i, gTradeUnknownSpriteCoords[language][1][1], 1);
            }
            nullsub_5(5, 0);
            gMain.state ++;
            break;
        case 12:
            spriteTemplate = sTradeMenuTextSpriteTemplate;
            spriteTemplate.tileTag += 6;
            CreateSprite(&spriteTemplate, 0xe0, 0x98, 1);
            for (i = 0; i < 6; i ++)
            {
                spriteTemplate = sTradeMenuTextSpriteTemplate;
                spriteTemplate.tileTag += i + 7;
                CreateSprite(&spriteTemplate, 0x18 + 32 * i, 0x96, 1);
            }
            unkStructF = &sTradeData009.unk_08000;
            if (gTradeWindowState->tradeMenuCursorPosition < 6)
                gTradeWindowState->tradeMenuCursorPosition = unkStructF->unk_0009;
            else
                gTradeWindowState->tradeMenuCursorPosition = unkStructF->unk_0009 + 6;
            gTradeWindowState->tradeMenuCursorSpriteIdx = CreateSprite(&sTradeCursorSpriteTemplate, gTradeMonSpriteCoords[gTradeWindowState->tradeMenuCursorPosition][0] * 8 + 32, gTradeMonSpriteCoords[gTradeWindowState->tradeMenuCursorPosition][1] * 8, 2);
            gMain.state = 15;
            nullsub_5(6, 0);
            break;
        case 15:
            LoadTradeBgGfx(0);
            gMain.state ++;
            break;
        case 16:
            LoadTradeBgGfx(1);
            gTradeWindowState->unk_0000 = 0;
            gTradeWindowState->unk_0001 = 0;
            SetActiveMenuOptions();
            nullsub_5(7, 0);
            gMain.state ++;
            break;
        case 17:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gMain.state ++;
            break;
        case 18:
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
            gMain.state ++;
            break;
        case 19:
            gMain.state ++;
            break;
        case 20:
            SetTradePartyHPBarSprites();
            gMain.state ++;
            break;
        case 21:
            if (!gPaletteFade.active)
            {
                SetMainCallback2(CB2_TradeMenu);
                sTradeSyncState[0] = 0;
            }
            break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_TradeMenu(void)
{
    UploadTradeTilemapIfNeeded(&gTradeWindowState->unk_00c8);
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

/*static*/ void CB_FadeToStartTrade(void)
{
    if (++gTradeWindowState->unk_00b4 >= 16)
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTradeWindowState->unk_007b = 10;
    }
}

/*static*/ void CB_WaitToStartTrade(void)
{
    if (!gPaletteFade.active)
    {
        sTradeMenuCursorState[0] = gTradeWindowState->tradeMenuCursorPosition;
        sTradeMenuCursorState[1] = gTradeWindowState->unk_008a;
        SetCloseLinkCallback();
        gTradeWindowState->unk_007b = 13;
    }
}

/*static*/ void CB_StartLinkTrade(void)
{
    if (!gReceivedRemoteLinkPlayers)
    {
        gMain.callback1 = NULL;
        SetMainCallback2(CB2_LinkTrade);
    }
}

static void CB2_TradeMenu(void)
{
    RunTradeMenuCallback();
    DoQueuedActions();
    DrawSelectedMonScreen(0);
    DrawSelectedMonScreen(1);
    REG_BG2HOFS = gTradeWindowState->unk_0000++;
    REG_BG3HOFS = gTradeWindowState->unk_0001--;
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void LoadTradeBgGfx(u8 a0)
{
    int i;

    switch (a0)
    {
        case 0:
        {
            for (i = 0; i < 48; i ++)
            {
                gPlttBufferUnfaded[i] = gTradeMenuPalette[i];
                gPlttBufferFaded[i] = gTradeMenuPalette[i];
            }
            DmaCopyLarge16(3, gTradeMenuGfx, (void *)BG_VRAM, 0x1280, 0x1000);
            for (i = 0; i < 0x400; i ++)
                gTradeWindowState->unk_00c8.unk_12[i] = gTradeMenuTilemap[i];
            DmaCopy16Defvars(3, gTradeStripesBG2Tilemap, BG_SCREEN_ADDR(6), 0x800);
            break;
        }
        case 1:
            DmaCopy16Defvars(3, gTradeStripesBG3Tilemap, BG_SCREEN_ADDR(7), 0x800);
            PrintPartyLevelsAndGenders(0);
            PrintPartyLevelsAndGenders(1);
            MarkTradeTilemapForUpload(&gTradeWindowState->unk_00c8);
            REG_BG0CNT &= ~0x03; // BGCNT_PRIORITY(0)
            REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(5);
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(6);
            REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_SCREENBASE(7);
            REG_BG0HOFS = 0;
            REG_BG1HOFS = 0;
            REG_BG2HOFS = 0;
            REG_BG3HOFS = 0;
            REG_BG0VOFS = 0;
            REG_BG1VOFS = 0;
            REG_BG2VOFS = 0;
            REG_BG3VOFS = 0;
            break;
    }
}

void SetActiveMenuOptions(void)
{
    int i;
    for (i = 0; i < PARTY_SIZE; i ++)
    {
        if (i < gTradeWindowState->partyCounts[0])
        {
            gSprites[gTradeWindowState->partyIcons[0][i]].invisible = FALSE;
            gTradeWindowState->tradeMenuOptionsActive[i] = TRUE;
        }
        else
        {
            gTradeWindowState->tradeMenuOptionsActive[i] = FALSE;
        }
        if (i < gTradeWindowState->partyCounts[1])
        {
            gSprites[gTradeWindowState->partyIcons[1][i]].invisible = FALSE;
            gTradeWindowState->tradeMenuOptionsActive[i + 6] = TRUE;
        }
        else
        {
            gTradeWindowState->tradeMenuOptionsActive[i + 6] = FALSE;
        }
    }
    gTradeWindowState->tradeMenuOptionsActive[12] = TRUE;
}

static void nullsub_5(u8 a0, u8 a1) {}

// why not just use memcpy?
static void Trade_Memcpy(void *dataDest, void *dataSrc, u32 size)
{
    u8 *dest = dataDest;
    u8 *src = dataSrc;
    int i;
    for (i = 0; i < size; i ++) dest[i] = src[i];
}

static bool8 BufferTradeParties(void)
{
    u8 mpId = GetMultiplayerId();

    SetLinkDebugValues(gTradeWindowState->unk_0075 / 100, gTradeWindowState->unk_0075 % 100);
    switch (gTradeWindowState->unk_0075)
    {
        case  0:
            Trade_Memcpy(gBlockSendBuffer, &gPlayerParty[0], 2 * sizeof(struct Pokemon));
            gTradeWindowState->unk_0075 ++;
            break;
        case  1:
            if (IsLinkTaskFinished())
            {
                if (GetBlockReceivedStatus() == 0)
                {
                    gTradeWindowState->unk_0075 ++;
                }
                else
                {
                    ResetBlockReceivedFlags();
                    gTradeWindowState->unk_0075 ++;
                }
            }
            break;
        case  2:
            if (mpId == 0)
            {
                Link_RequestBlock(1);
            }
            gTradeWindowState->unk_0075 ++;
            break;
        case  3:
            if (GetBlockReceivedStatus() == 3)
            {
                Trade_Memcpy(&gEnemyParty[0], gBlockRecvBuffer[mpId ^ 1], 2 * sizeof(struct Pokemon));
                ResetBlockReceivedFlags();
                gTradeWindowState->unk_0075 ++;
            }
            break;
        case  4:
            Trade_Memcpy(gBlockSendBuffer, &gPlayerParty[2], 2 * sizeof(struct Pokemon));
            gTradeWindowState->unk_0075 ++;
            break;
        case  5:
            if (mpId == 0)
            {
                Link_RequestBlock(1);
            }
            gTradeWindowState->unk_0075 ++;
            break;
        case  6:
            if (GetBlockReceivedStatus() == 3)
            {
                Trade_Memcpy(&gEnemyParty[2], gBlockRecvBuffer[mpId ^ 1], 2 * sizeof(struct Pokemon));
                ResetBlockReceivedFlags();
                gTradeWindowState->unk_0075 ++;
            }
            break;
        case  7:
            Trade_Memcpy(gBlockSendBuffer, &gPlayerParty[4], 2 * sizeof(struct Pokemon));
            gTradeWindowState->unk_0075 ++;
            break;
        case  8:
            if (mpId == 0)
            {
                Link_RequestBlock(1);
            }
            gTradeWindowState->unk_0075 ++;
            break;
        case  9:
            if (GetBlockReceivedStatus() == 3)
            {
                Trade_Memcpy(&gEnemyParty[4], gBlockRecvBuffer[mpId ^ 1], 2 * sizeof(struct Pokemon));
                ResetBlockReceivedFlags();
                gTradeWindowState->unk_0075 ++;
            }
            break;
        case 10:
            Trade_Memcpy(gBlockSendBuffer, &gSaveBlock1.mail[0], 6 * sizeof(struct MailStruct) + 4);
            gTradeWindowState->unk_0075 ++;
            break;
        case 11:
            if (mpId == 0)
            {
                Link_RequestBlock(3);
            }
            gTradeWindowState->unk_0075 ++;
            break;
        case 12:
            if (GetBlockReceivedStatus() == 3)
            {
                Trade_Memcpy(&sTradeMail[0], gBlockRecvBuffer[mpId ^ 1], 6 * sizeof(struct MailStruct));
                ResetBlockReceivedFlags();
                gTradeWindowState->unk_0075 ++;
            }
            break;
        case 13:
            Trade_Memcpy(gBlockSendBuffer, gSaveBlock1.giftRibbons, 11);
            gTradeWindowState->unk_0075 ++;
            break;
        case 14:
            if (mpId == 0)
            {
                Link_RequestBlock(4);
            }
            gTradeWindowState->unk_0075 ++;
            break;
        case 15:
            if (GetBlockReceivedStatus() == 3)
            {
                Trade_Memcpy(gTradeWindowState->unk_00b5, gBlockRecvBuffer[mpId ^ 1], 11);
                ResetBlockReceivedFlags();
                gTradeWindowState->unk_0075 ++;
            }
            break;
        case 16:
            return TRUE;
    }
    return FALSE;
}

static void Trade_PrintSelectionPrompt(void)
{
    u8 string[25];
    u8 playerNickname[POKEMON_NAME_LENGTH];
    u8 partnerNickname[POKEMON_NAME_LENGTH];

    GetMonData(&gPlayerParty[gTradeWindowState->tradeMenuCursorPosition], MON_DATA_NICKNAME, string);
    StringCopy10(playerNickname, string);
    GetMonData(&gEnemyParty[gTradeWindowState->unk_008a % 6], MON_DATA_NICKNAME, string);
    StringCopy10(partnerNickname, string);
    StringCopy(string, playerNickname);
    StringAppend(string, gOtherText_Terminator);
    StringAppend(string, partnerNickname);
    StringAppend(string, sTradeTextTo);
    DrawBottomRowText(string, (u8 *)(BG_CHAR_ADDR(4) + (gTradeWindowState->unk_007e << 5)), 24);
}

static void Leader_ReadLinkBuffer(u8 mpId, u8 a1)
{
    if (a1 & 1)
    {
        switch (gBlockRecvBuffer[mpId][0])
        {
            case 0xeeaa:
                gTradeWindowState->unk_0084 = 2;
                break;
            case 0xaabb:
                gTradeWindowState->unk_0084 = 1;
                break;
            case 0xbbbb:
                gTradeWindowState->unk_0086 = 1;
                break;
            case 0xbbcc:
                gTradeWindowState->unk_0086 = 2;
                break;
        }
        ResetBlockReceivedFlag(0);
    }
    if (a1 & 2)
    {
        switch (gBlockRecvBuffer[1][0])
        {
            case 0xeeaa:
                gTradeWindowState->unk_0085 = 2;
                break;
            case 0xaabb:
                gTradeWindowState->unk_008a = gBlockRecvBuffer[1][1] + 6;
                gTradeWindowState->unk_0085 = 1;
                break;
            case 0xbbbb:
                gTradeWindowState->unk_0087 = 1;
                break;
            case 0xbbcc:
                gTradeWindowState->unk_0087 = 2;
                break;
        }
        ResetBlockReceivedFlag(1);
    }
}

static void Follower_ReadLinkBuffer(u8 mpId, u8 status)
{
    if (status & 1)
    {
        switch (gBlockRecvBuffer[0][0])
        {
            case 0xeebb:
                BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                PrintTradeMessage(4);
                gTradeWindowState->unk_007b = 11;
                break;
            case 0xeecc:
                PrintTradeMessage(5);
                gTradeWindowState->unk_007b = 8;
                break;
            case 0xdddd:
                gTradeWindowState->unk_008a = gBlockRecvBuffer[0][1] + 6;
                SetSelectedMon(gTradeWindowState->tradeMenuCursorPosition);
                SetSelectedMon(gTradeWindowState->unk_008a);
                gTradeWindowState->unk_007b = 7;
                break;
            case 0xccdd:
                BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                gTradeWindowState->unk_007b = 10;
                break;
            case 0xddee:
                PrintTradeMessage(1);
                gTradeWindowState->unk_007b = 8;
                break;
        }
        ResetBlockReceivedFlag(0);
    }
    if (status & 2)
    {
        ResetBlockReceivedFlag(1);
    }
}

static void Leader_HandleCommunication(void)
{
    if (gTradeWindowState->unk_0084 && gTradeWindowState->unk_0085)
    {
        if (gTradeWindowState->unk_0084 == 1 && gTradeWindowState->unk_0085 == 1)
        {
            gTradeWindowState->unk_007b = 6;
            gTradeWindowState->linkData[0] = 0xdddd;
            gTradeWindowState->linkData[1] = gTradeWindowState->tradeMenuCursorPosition;
            QueueAction(5, 0);
            gTradeWindowState->unk_0084 = gTradeWindowState->unk_0085 = 0;
        }
        else if (gTradeWindowState->unk_0084 == 1 && gTradeWindowState->unk_0085 == 2)
        {
            PrintTradeMessage(1);
            gTradeWindowState->linkData[0] = 0xeecc;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            gTradeWindowState->unk_0086 = gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_0084 = gTradeWindowState->unk_0085 = 0;
            gTradeWindowState->unk_007b = 8;
        }
        else if (gTradeWindowState->unk_0084 == 2 && gTradeWindowState->unk_0085 == 1)
        {
            PrintTradeMessage(5);
            gTradeWindowState->linkData[0] = 0xddee;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            gTradeWindowState->unk_0086 = gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_0084 = gTradeWindowState->unk_0085 = 0;
            gTradeWindowState->unk_007b = 8;
        }
        else if (gTradeWindowState->unk_0084 == 2 && gTradeWindowState->unk_0085 == 2)
        {
            gTradeWindowState->linkData[0] = 0xeebb;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeWindowState->unk_0084 = gTradeWindowState->unk_0085 = 0;
            gTradeWindowState->unk_007b = 11;
        }
    }
    if (gTradeWindowState->unk_0086 && gTradeWindowState->unk_0087)
    {
        if (gTradeWindowState->unk_0086 == 1 && gTradeWindowState->unk_0087 == 1)
        {
            gTradeWindowState->linkData[0] = 0xccdd;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            gTradeWindowState->unk_0086 = 0;
            gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_007b = 9;
        }
        if (gTradeWindowState->unk_0086 == 2 || gTradeWindowState->unk_0087 == 2)
        {
            PrintTradeMessage(1);
            gTradeWindowState->linkData[0] = 0xddee;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            gTradeWindowState->unk_0086 = 0;
            gTradeWindowState->unk_0087 = 0;
            gTradeWindowState->unk_007b = 8;
        }
    }
}

static void CB1_UpdateLink(void)
{
    u8 mpId = GetMultiplayerId();
    u8 status;
    if ((status = GetBlockReceivedStatus()))
    {
        if (mpId == 0)
            Leader_ReadLinkBuffer(mpId, status);
        else
            Follower_ReadLinkBuffer(mpId, status);
        ResetBlockReceivedFlags();
    }
    if (mpId == 0)
        Leader_HandleCommunication();
}

static u8 GetNewCursorPosition(u8 oldPosition, u8 direction)
{
    int i;
    u8 newPosition = 0;
    for (i = 0; i < PARTY_SIZE; i ++)
    {
        if (gTradeWindowState->tradeMenuOptionsActive[gTradeNextSelectedMonTable[oldPosition][direction][i]] == TRUE)
        {
            newPosition = gTradeNextSelectedMonTable[oldPosition][direction][i];
            break;
        }
    }
    return newPosition;
}

static void TradeMenuMoveCursor(u8 *tradeMenuCursorPosition, u8 direction)
{
    u8 newPosition = GetNewCursorPosition(*tradeMenuCursorPosition, direction);
    if (newPosition == 12) // CANCEL
    {
        StartSpriteAnim(&gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx], 1);
        gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].x = 0xe8;
        gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].y = 0xa0;
    }
    else
    {
        StartSpriteAnim(&gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx], 0);
        gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].x = gTradeMonSpriteCoords[newPosition][0] * 8 + 32;
        gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].y = gTradeMonSpriteCoords[newPosition][1] * 8;
    }
    if (*tradeMenuCursorPosition != newPosition)
    {
        PlaySE(SE_SELECT);
    }
    *tradeMenuCursorPosition = newPosition;
}

static void SetReadyToTrade(void)
{
    PrintTradeMessage(0);
    gTradeWindowState->unk_007b = 5;
    if (GetMultiplayerId() == 1)
    {
        gTradeWindowState->linkData[0] = 0xaabb;
        gTradeWindowState->linkData[1] = gTradeWindowState->tradeMenuCursorPosition;
        Trade_SendData(gTradeWindowState);
    }
    else
    {
        gTradeWindowState->unk_0084 = 1;
    }
}

static void CB_ProcessMenuInput(void)
{
    int i;
    if (JOY_REPT(DPAD_UP))
    {
        TradeMenuMoveCursor(&gTradeWindowState->tradeMenuCursorPosition, 0);
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        TradeMenuMoveCursor(&gTradeWindowState->tradeMenuCursorPosition, 1);
    }
    else if (JOY_REPT(DPAD_LEFT))
    {
        TradeMenuMoveCursor(&gTradeWindowState->tradeMenuCursorPosition, 2);
    }
    else if (JOY_REPT(DPAD_RIGHT))
    {
        TradeMenuMoveCursor(&gTradeWindowState->tradeMenuCursorPosition, 3);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (gTradeWindowState->tradeMenuCursorPosition < PARTY_SIZE)
        {
            TextWindow_DrawStdFrame((struct TextPrinterWindow *)TRADE_WINDOW_A, 18, 14, 28, 19);
            Menu_PrintItems(20, 15, 2, (const struct MenuAction *)sTradeSelectionMenuActions);
            InitMenu(19, 15, 2, 0);
            gTradeWindowState->unk_007b = 1;
        }
        else if (gTradeWindowState->tradeMenuCursorPosition < 2 * PARTY_SIZE)
        {
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeWindowState->unk_007b = 2;
        }
        else if (gTradeWindowState->tradeMenuCursorPosition == 2 * PARTY_SIZE)
        {
            TextWindow_DrawStdFrame((struct TextPrinterWindow *)TRADE_WINDOW_A, 24, 14, 29, 19);
            InitYesNoMenu(24, 14);
            gTradeWindowState->unk_007b = 4;
            DrawBottomRowText(sTradeActionTexts[4], BG_CHAR_ADDR(4) + 32 * gTradeWindowState->unk_007e, 24);
        }
    }
    if (JOY_NEW(R_BUTTON))
    {
        for (i = 0; i < 10; i ++)
        {
            gTradeWindowState->linkData[i] = i;
        }
        Trade_SendData(gTradeWindowState);
    }
}

static void RedrawChooseAPokemonWindow(void)
{
    PrintTradePartnerPartyNicknames();
    gTradeWindowState->unk_007b = 0;
    gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].invisible = FALSE;
    DrawBottomRowText(sTradeActionTexts[1], BG_CHAR_ADDR(4) + 32 * gTradeWindowState->unk_007e, 24);
}

static void CB_ProcessSelectedMonInput(void)
{
    if (JOY_REPT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(-1);
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(+1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (Menu_GetCursorPos() == 0)
        {
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeWindowState->unk_007b = 2;
        }
        else if (CheckValidityOfTradeMons(gTradeWindowState->unk_0051[0], gTradeWindowState->partyCounts[0], gTradeWindowState->tradeMenuCursorPosition) == 0)
        {
            QueueAction(3, 2);
            gTradeWindowState->unk_007b = 8;
        }
        else
        {
            SetReadyToTrade();
            gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].invisible = TRUE;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RedrawChooseAPokemonWindow();
    }
}

static void CB_ChooseMonAfterButtonPress(void)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RedrawChooseAPokemonWindow();
    }
}

static void CB_ShowTradeMonSummaryScreen(void)
{
    if (!gPaletteFade.active)
    {
        if (gTradeWindowState->tradeMenuCursorPosition < PARTY_SIZE)
        {
            ShowPokemonSummaryScreen(gPlayerParty, gTradeWindowState->tradeMenuCursorPosition, gTradeWindowState->partyCounts[0] - 1, CB2_ReturnToTradeMenu, PSS_MODE_NO_MOVE_ORDER_EDIT);
        }
        else
        {
            ShowPokemonSummaryScreen(gEnemyParty, gTradeWindowState->tradeMenuCursorPosition - 6, gTradeWindowState->partyCounts[1] - 1, CB2_ReturnToTradeMenu, PSS_MODE_NO_MOVE_ORDER_EDIT);
        }
    }
}

u8 Trade_SumPartyFlags(const u8 *src, u8 partyCount)
{
    u8 sum = 0;
    int i;
    for (i = 0; i < partyCount; i ++)
        sum += src[i];
    return sum;
}

static u8 CheckValidityOfTradeMons(const u8 *src, u8 partyCount, u8 tradeMenuCursorPosition)
{
    u8 retval = 0;
    int i;
    for (i = 0; i < partyCount; i ++)
    {
        if (tradeMenuCursorPosition != i)
        {
            retval += src[i];
        }
    }
    return retval;
}

static void CheckTradeValidityAndSendSelection(void)
{
    u8 unk_0051[12];
    int i;
    for (i = 0; i < gTradeWindowState->partyCounts[0]; i ++)
    {
        unk_0051[i] = gTradeWindowState->unk_0051[0][i];
    }
    if (CheckValidityOfTradeMons(unk_0051, gTradeWindowState->partyCounts[0], gTradeWindowState->tradeMenuCursorPosition) == 0)
    {
        QueueAction(3, 2);
        gTradeWindowState->linkData[0] = 0xbbcc;
        QueueAction(0xb4, 0);
    }
    else
    {
        QueueAction(3, 1);
        gTradeWindowState->linkData[0] = 0xbbbb;
        if (IsLinkTaskFinished())
        {
            Trade_SendData(gTradeWindowState);
        }
    }
}

static void CB_ProcessConfirmTradeInput(void)
{
    if (JOY_REPT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(-1);
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(+1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (Menu_GetCursorPos() == 0)
        {
            CheckTradeValidityAndSendSelection();
        }
        else
        {
            QueueAction(3, 1);
            if (IsLinkTaskFinished())
            {
                gTradeWindowState->linkData[0] = 0xbbcc;
                Trade_SendData(gTradeWindowState);
            }
        }
        gTradeWindowState->unk_007b = 100;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        QueueAction(3, 1);
        if (Menu_GetCursorPos() == 0)
        {
            gTradeWindowState->unk_007c = Menu_MoveCursor(+1);
        }
        gTradeWindowState->linkData[0] = 0xbbcc;
        Trade_SendData(gTradeWindowState);
        gTradeWindowState->unk_007b = 100;
    }
}

static void CB_ProcessCancelTradeInput(void)
{
    if (JOY_REPT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(-1);
    }
    else if (JOY_REPT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        gTradeWindowState->unk_007c = Menu_MoveCursor(+1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (Menu_GetCursorPos() == 0)
        {
            PrintTradeMessage(4);
            gTradeWindowState->linkData[0] = 0xeeaa;
            gTradeWindowState->linkData[1] = 0;
            QueueAction(5, 0);
            gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].invisible = TRUE;
            gTradeWindowState->unk_007b = 100;
        }
        else
        {
            RedrawChooseAPokemonWindow();
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        RedrawChooseAPokemonWindow();
    }
}

static void CB_SetSelectedMons(void)
{
    if (GetMultiplayerId() == 0)
    {
        SetSelectedMon(gTradeWindowState->tradeMenuCursorPosition);
        SetSelectedMon(gTradeWindowState->unk_008a);
    }
    gTradeWindowState->unk_007b = 7;
}

static void CB_PrintIsThisTradeOkay(void)
{
    if (gTradeWindowState->unk_0080[0] == 5 && gTradeWindowState->unk_0080[1] == 5)
    {
        Trade_PrintSelectionPrompt();
        gTradeWindowState->unk_007b = 14;
    }
}

static void DisplayMessageAndContinueTask(void)
{
    gTradeWindowState->unk_00b4++;
    if (gTradeWindowState->unk_00b4 > 120)
    {
        TextWindow_DrawStdFrame((struct TextPrinterWindow *)TRADE_WINDOW_A, 24, 14, 29, 19);
        InitYesNoMenu(24, 14);
        gTradeWindowState->unk_00b4 = 0;
        gTradeWindowState->unk_007b = 3;
    }
}

static void CB_HandleTradeCanceled(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        RedrawPartyWindow(0);
        RedrawPartyWindow(1);
        gTradeWindowState->unk_007b = 0;
        gSprites[gTradeWindowState->tradeMenuCursorSpriteIdx].invisible = FALSE;
    }
}

static void CB_InitExitCanceledTrade(void)
{
    if (!gPaletteFade.active)
    {
        SetCloseLinkCallback();
        gTradeWindowState->unk_007b = 12;
    }
}

static void CB_ExitCanceledTrade(void)
{
    if (gReceivedRemoteLinkPlayers == 0)
    {
        SetMainCallback2(CB2_ReturnToFieldFromTrade);
    }
}

static void RunTradeMenuCallback(void)
{
    switch (gTradeWindowState->unk_007b)
    {
        case  0:
            CB_ProcessMenuInput();
            break;
        case  1:
            CB_ProcessSelectedMonInput();
            break;
        case  2:
            CB_ShowTradeMonSummaryScreen();
            break;
        case  3:
            CB_ProcessConfirmTradeInput();
            break;
        case  4:
            CB_ProcessCancelTradeInput();
            break;
        case  6:
            CB_SetSelectedMons();
            break;
        case  7:
            CB_PrintIsThisTradeOkay();
            break;
        case  8:
            CB_HandleTradeCanceled();
            break;
        case  9:
            CB_FadeToStartTrade();
            break;
        case 10:
            CB_WaitToStartTrade();
            break;
        case 11:
            CB_InitExitCanceledTrade();
            break;
        case 12:
            CB_ExitCanceledTrade();
            break;
        case 13:
            CB_StartLinkTrade();
            break;
        case 14:
            DisplayMessageAndContinueTask();
            break;
        case 15:
            CB_ChooseMonAfterButtonPress();
            break;
    }
}

static void SetSelectedMon(u8 a0)
{
    u8 v0 = a0 / 6;
    if (gTradeWindowState->unk_0080[v0] == 0)
    {
        gTradeWindowState->unk_0080[v0] = 1;
        gTradeWindowState->unk_0082[v0] = a0;
    }
}

static void DrawSelectedMonScreen(u8 whichParty)
{
    u8 selectedMonParty;
    u8 partyIdx;
    u8 i;
    u8 selectedMonIdx;
    s8 nameStringWidth;
    u8 nickname[20];
    u8 movesString[37];

    selectedMonIdx = gTradeWindowState->unk_0082[whichParty];
    selectedMonParty = 1;
    if (selectedMonIdx < PARTY_SIZE)
        selectedMonParty = 0;
    partyIdx = selectedMonIdx % PARTY_SIZE;
    nameStringWidth = 0;

    switch (gTradeWindowState->unk_0080[whichParty])
    {
        case 1:
            for (i = 0; i < gTradeWindowState->partyCounts[whichParty]; i ++)
                gSprites[gTradeWindowState->partyIcons[selectedMonParty][i]].invisible = TRUE;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].invisible = FALSE;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].data[0] = 20;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].data[2] = ((gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE][0] + gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE + 1][0]) / 2) * 8 + 14;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].data[4] = gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE][1] * 8 - 12;
            StoreSpriteCallbackInData(&gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]], SpriteCB_PokemonIcon);
            gTradeWindowState->unk_0080[whichParty] ++;
            Trade_MoveSelectedMonToTarget(&gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]]);
            Text_FillWindowRectDefPalette(TRADE_WINDOW_A, 0, sTradeWindowClearRects[selectedMonParty][0], 0, sTradeWindowClearRects[selectedMonParty][1], 19);
            CopyTradeTilemapToBufferAndRequestUpload(&gTradeWindowState->unk_00c8, 15 * whichParty, 0, gTradePartyBoxTilemap + 0xFF, 15, 17, 0);
            if (selectedMonParty == 0)
                PrintTradePartnerPartyNicknames();
            break;
        case 2:
            if (gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].callback == SpriteCB_PokemonIcon)
                gTradeWindowState->unk_0080[whichParty] ++;
            break;
        case 3:
            CopyTradeTilemapToBufferAndRequestUpload(&gTradeWindowState->unk_00c8, selectedMonParty * 15, 0, gTradePartyBoxTilemap, 15, 17, 0);
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].x = ((gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE][0] + gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE + 1][0]) / 2) * 8 + 14;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].y = gTradeMonSpriteCoords[selectedMonParty * PARTY_SIZE][1] * 8 - 12;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].x2 = 0;
            gSprites[gTradeWindowState->partyIcons[selectedMonParty][partyIdx]].y2 = 0;
            nameStringWidth = GetMonNicknameWidth(nickname, selectedMonParty, partyIdx);
            if (nameStringWidth > 10)
                nameStringWidth = -1;
            else
                nameStringWidth = 0;
            Text_InitWindowAndPrintText(TRADE_WINDOW_A, nickname, gTradeWindowState->unk_007a + selectedMonParty * PARTY_SIZE * 32, sTradeMoveLabelPositions[selectedMonParty * 2][0] + nameStringWidth, sTradeMoveLabelPositions[selectedMonParty * 2][1]);
            BufferMovesString(movesString, selectedMonParty, partyIdx);
            Text_InitWindowAndPrintText(TRADE_WINDOW_A, sTradeTextMoves, gTradeWindowState->unk_007a + selectedMonParty * PARTY_SIZE * 32 + 32, sTradeMoveLabelPositions[selectedMonParty * 2 + 1][0], sTradeMoveLabelPositions[selectedMonParty * 2 + 1][1] + 1);
            Text_InitWindowAndPrintText(TRADE_WINDOW_A, movesString, gTradeWindowState->unk_007a + selectedMonParty * PARTY_SIZE * 32 + 38, sTradeMoveLabelPositions[selectedMonParty * 2 + 1][0] + 3, sTradeMoveLabelPositions[selectedMonParty * 2 + 1][1] + 1);
            gTradeWindowState->unk_0080[whichParty] ++;
            break;
        case 4:
            DrawBottomRowText(sTradeActionTexts[5], (u8 *)(BG_CHAR_ADDR(4) + (gTradeWindowState->unk_007e << 5)), 24);
            PrintLevelAndGender(whichParty, partyIdx, sTradeMoveColumnPositions[whichParty][0] + 4, sTradeMoveColumnPositions[whichParty][1] + 1, sTradeMoveColumnPositions[whichParty][0], sTradeMoveColumnPositions[whichParty][1]);
            gTradeWindowState->unk_0080[whichParty] ++;
            break;
    }
}

u8 *AppendGenderSymbol(u8 *, u8);

u8 GetMonNicknameWidth(u8 *str, u8 whichParty, u8 partyIdx)
{
    u8 gender;
    u8 monLevel;
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    if (whichParty == 0)
    {
        GetMonData(&gPlayerParty[partyIdx], MON_DATA_NICKNAME, nickname);
        StringCopy10(str, nickname);
        gender = GetMonGender(&gPlayerParty[partyIdx]);
        monLevel = GetMonData(&gPlayerParty[partyIdx], MON_DATA_LEVEL);
    }
    else
    {
        GetMonData(&gEnemyParty[partyIdx], MON_DATA_NICKNAME, nickname);
        StringCopy10(str, nickname);
        gender = GetMonGender(&gEnemyParty[partyIdx]);
        monLevel = GetMonData(&gEnemyParty[partyIdx], MON_DATA_LEVEL);
    }
    if (gTradeWindowState->unk_005d[whichParty][partyIdx % PARTY_SIZE] == 0)
        AppendGenderSymbol(str, gender);
    StringAppend(str, sTradeTextSpace);
    if (gTradeWindowState->unk_005d[whichParty][partyIdx % PARTY_SIZE] == 0)
    {
        StringAppend(str, sTradeTextLevel);
        ConvertIntToDecimalStringN(nickname, monLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(str, nickname);
    }
    else
    {
        StringAppend(str, sTradeTextEgg);
    }
    return StringLength(str);
}

void BufferMovesString(u8 *a0, u8 whichParty, u8 whichPokemon)
{
    u16 i;
    u16 moves[4];
    if (gTradeWindowState->unk_005d[whichParty][whichPokemon] == 0)
    {
        for (i = 0; i < 4; i ++)
        {
            if (whichParty == 0)
                moves[i] = GetMonData(&gPlayerParty[whichPokemon], MON_DATA_MOVE1 + i, NULL);
            else
                moves[i] = GetMonData(&gEnemyParty[whichPokemon], MON_DATA_MOVE1 + i, NULL);
        }
        StringCopy(a0, sTradeTextMoveListStart);
        for (i = 0; i < 4; i ++)
        {
            if (moves[i] != 0)
            {
                StringAppend(a0, gMoveNames[moves[i]]);
            }
            StringAppend(a0, sTradeTextMoveListSeparator);
        }
    }
    else
    {
        StringCopy(a0, sTradeTextMoveListStart);
        StringAppend(a0, gOtherText_FourQuestions);
    }
}

static void PrintPartyNicknames(u8 whichParty)
{
    u8 i;
    u8 gender;
    u8 nickname[20];
    u8 str[20];

    for (i = 0; i < gTradeWindowState->partyCounts[whichParty]; i ++)
    {
        if (whichParty == 0)
        {
            GetMonData(&gPlayerParty[i], MON_DATA_NICKNAME, nickname);
            StringCopy10(str, nickname);
            gender = GetMonGender(&gPlayerParty[i]);
        }
        else
        {
            GetMonData(&gEnemyParty[i], MON_DATA_NICKNAME, nickname);
            StringCopy10(str, nickname);
            gender = GetMonGender(&gEnemyParty[i]);
        }
        if (gTradeWindowState->unk_005d[whichParty][i] == 0)
            AppendGenderSymbol(str, gender);
        Text_InitWindowAndPrintText(TRADE_WINDOW_A, str, gTradeWindowState->unk_007a + 20 * PARTY_SIZE * whichParty + 20 * i, gTradeMonSpriteCoords[i + PARTY_SIZE * whichParty][0], gTradeMonSpriteCoords[i + PARTY_SIZE * whichParty][1]);
    }
}

void PrintLevelAndGender(u8 whichParty, u8 monIdx, u8 x, u8 y, u8 winLeft, u8 winTop)
{
    u8 level;

    CopyTradeTilemapToBufferAndRequestUpload(&gTradeWindowState->unk_00c8, winLeft, winTop, gTradeMonBoxTilemap, 6, 3, 0);
    if (whichParty == 0)
        level = GetMonData(&gPlayerParty[monIdx], MON_DATA_LEVEL, NULL);
    else
        level = GetMonData(&gEnemyParty[monIdx], MON_DATA_LEVEL, NULL);
    if (gTradeWindowState->unk_005d[whichParty][monIdx] == 0)
    {
        if (level / 10 != 0)
            gTradeWindowState->unk_00c8.unk_12[x + y * 32] = level / 10 + 0x60;
        gTradeWindowState->unk_00c8.unk_12[x + y * 32 + 1] = level % 10 + 0x70;
    }
    else
    {
        gTradeWindowState->unk_00c8.unk_12[x + y * 32 - 32] = gTradeWindowState->unk_00c8.unk_12[x + y * 32 - 33];
        gTradeWindowState->unk_00c8.unk_12[x + y * 32 - 31] = gTradeWindowState->unk_00c8.unk_12[x + y * 32 - 36] | 0x400;
    }
}

static void PrintPartyLevelsAndGenders(u8 whichParty)
{
    int i;
    for (i = 0; i < gTradeWindowState->partyCounts[whichParty]; i++)
    {
        int loc = i + whichParty * 6;
        PrintLevelAndGender(whichParty, i, gTradeLevelDisplayCoords[loc][0], gTradeLevelDisplayCoords[loc][1], gTradeMonBoxCoords[loc][0], gTradeMonBoxCoords[loc][1]);
    }
}

static void ShowTradePartyMonIcons(u8 whichParty)
{
    int i;
    for (i = 0; i < gTradeWindowState->partyCounts[whichParty]; i ++)
    {
        gSprites[gTradeWindowState->partyIcons[whichParty][i]].invisible = FALSE;
        gSprites[gTradeWindowState->partyIcons[whichParty][i]].x = gTradeMonSpriteCoords[6 * whichParty + i][0] * 8 + 14;
        gSprites[gTradeWindowState->partyIcons[whichParty][i]].y = gTradeMonSpriteCoords[6 * whichParty + i][1] * 8 - 12;
        gSprites[gTradeWindowState->partyIcons[whichParty][i]].x2 = 0;
        gSprites[gTradeWindowState->partyIcons[whichParty][i]].y2 = 0;
    }
}

void PrintTradePartnerPartyNicknames(void)
{
    Text_FillWindowRectDefPalette(TRADE_WINDOW_A, 0, sTradeWindowClearRects[1][0], 0, sTradeWindowClearRects[1][1], 19);
    PrintPartyNicknames(1);
}

static void RedrawPartyWindow(u8 whichParty)
{
    if (whichParty == 0)
    {
        Text_FillWindowRectDefPalette(TRADE_WINDOW_A, 0, sTradeWindowClearRects[0][0], 0, sTradeWindowClearRects[0][1], 19);
        CopyTradeTilemapToBufferAndRequestUpload(&gTradeWindowState->unk_00c8, 0, 0, gTradePartyBoxTilemap + 0xFF, 15, 17, 0);
        PrintPartyLevelsAndGenders(0);
        PrintPartyNicknames(0);
        ShowTradePartyMonIcons(0);
        MarkTradeTilemapForUpload(&gTradeWindowState->unk_00c8);
    }
    else
    {
        Text_FillWindowRectDefPalette(TRADE_WINDOW_A, 0, sTradeWindowClearRects[1][0], 0, sTradeWindowClearRects[1][1], 19);
        CopyTradeTilemapToBufferAndRequestUpload(&gTradeWindowState->unk_00c8, 15, 0, gTradePartyBoxTilemap + 0xFF, 15, 17, 0);
        PrintPartyLevelsAndGenders(1);
        PrintPartyNicknames(1);
        ShowTradePartyMonIcons(1);
        MarkTradeTilemapForUpload(&gTradeWindowState->unk_00c8);
    }
    DrawBottomRowText(sTradeActionTexts[1], BG_CHAR_ADDR(4) + 32 * gTradeWindowState->unk_007e, 24);
    gTradeWindowState->unk_0080[whichParty] = 0;
}

static void MarkTradeTilemapForUpload(struct UnkStructD *unkStructD)
{
    unkStructD->unk_10 = 1;
}

static void UploadTradeTilemapIfNeeded(struct UnkStructD *unkStructD)
{
    if (unkStructD->unk_10)
    {
        CpuCopy16(unkStructD->unk_12, unkStructD->vramAddr, sizeof(unkStructD->unk_12));
        unkStructD->unk_10 = 0;
    }
}

static void InitTradeTilemapBuffer(struct UnkStructD *unkStructD, void *dest)
{
    unkStructD->unk_10 = 0;
    unkStructD->vramAddr = dest;
}

static void CopyTradeTilemapToBufferAndRequestUpload(struct UnkStructD *arg0, u8 left, u8 top, const u16 *tilemap, u8 width, u8 height, u16 sp8) {
    int y, x;

    for (y = 0; y < height; y++)
    {

        for (x = 0; x < width; x++)
        {
            arg0->unk_12[(top * 32 + left) + y * 32 + x] = tilemap[width * y + x] | sp8;
        }
    }

    arg0->unk_10 = 1;
}

void Task_DrawSelectionSummary(u8 unused)
{
    Menu_EraseScreen();
}

void Task_DrawSelectionTrade(u8 unused)
{
    Menu_EraseScreen();
}

static void PrintTradeMessage(u8 a0)
{
    TextWindow_DrawStdFrame((struct TextPrinterWindow *)TRADE_WINDOW_A, gTradeMessageWindowRects[a0][0], gTradeMessageWindowRects[a0][1], gTradeMessageWindowRects[a0][2], gTradeMessageWindowRects[a0][3]);
    Text_InitWindowAndPrintText(TRADE_WINDOW_A, sTradeStatusMessages[a0], 0x180 + gTradeWindowState->unk_007a, gTradeMessageWindowRects[a0][0] + 1, gTradeMessageWindowRects[a0][1] + 1);
}

static void QueueAction(u16 delay, u8 actionId)
{
    int i;
    for (i = 0; i < (int)ARRAY_COUNT(gTradeWindowState->unk_08dc); i ++)
    {
        if (gTradeWindowState->unk_08dc[i].unk_00 == FALSE)
        {
            gTradeWindowState->unk_08dc[i].unk_02 = delay;
            gTradeWindowState->unk_08dc[i].unk_04 = actionId;
            gTradeWindowState->unk_08dc[i].unk_00 = TRUE;
            break;
        }
    }
}

static void DoQueuedActions(void)
{
    int i;
    for (i = 0; i < 4; i ++)
    {
        if (gTradeWindowState->unk_08dc[i].unk_00)
        {
            if (gTradeWindowState->unk_08dc[i].unk_02 != 0)
            {
                gTradeWindowState->unk_08dc[i].unk_02 --;
                continue;
            }
            switch (gTradeWindowState->unk_08dc[i].unk_04)
            {
                case 0:
                    Trade_SendData(gTradeWindowState);
                    break;
                case 1:
                    PrintTradeMessage(0);
                    break;
                case 2:
                    PrintTradeMessage(2);
                    break;
                case 3:
                    PrintTradeMessage(3);
                    break;
                case 4:
                    PrintTradeMessage(3);
                    break;
                case 5:
                    PrintTradeMessage(3);
                    break;
            }
            gTradeWindowState->unk_08dc[i].unk_00 = 0;
        }
    }
}

NAKED
static bool8 LoadUISpriteGfx(void)
{
    asm_unified("\tpush {lr}\n"
                    "\tldr r1, .L_011 @ =gTradeWindowState\n"
                    "\tldr r0, [r1]\n"
                    "\tadds r0, 0xA8\n"
                    "\tldrb r0, [r0]\n"
                    "\tadds r2, r1, 0\n"
                    "\tcmp r0, 0x10\n"
                    "\tbls .Ltrade_010\n"
                    "\tb .L_052\n"
                    ".Ltrade_010:\n"
                    "\tlsls r0, 2\n"
                    "\tldr r1, .Ltrade_012 @ =.Ltrade_013\n"
                    "\tadds r0, r1\n"
                    "\tldr r0, [r0]\n"
                    "\tmov pc, r0\n"
                    "\t.align 2, 0\n"
                    ".L_011: .4byte gTradeWindowState\n"
                    ".Ltrade_012: .4byte .Ltrade_013\n"
                    ".Ltrade_013: .4byte .Ltrade_014\n"
                    "\t.4byte .Ltrade_016\n"
                    "\t.4byte .Ltrade_018\n"
                    "\t.4byte .Ltrade_020\n"
                    "\t.4byte .Ltrade_022\n"
                    "\t.4byte .Ltrade_024\n"
                    "\t.4byte .L_026\n"
                    "\t.4byte .Ltrade_028\n"
                    "\t.4byte .Ltrade_031\n"
                    "\t.4byte .Ltrade_033\n"
                    "\t.4byte .Ltrade_035\n"
                    "\t.4byte .Ltrade_037\n"
                    "\t.4byte .Ltrade_039\n"
                    "\t.4byte .Ltrade_041\n"
                    "\t.4byte .Ltrade_043\n"
                    "\t.4byte .Ltrade_045\n"
                    "\t.4byte .Ltrade_051\n"
                    ".Ltrade_014:\n"
                    "\tldr r0, .Ltrade_015\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_015: .4byte gTradeMonTileBufferSpriteSheets + 0\n"
                    ".Ltrade_016:\n"
                    "\tldr r0, .Ltrade_017\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_017: .4byte gTradeMonTileBufferSpriteSheets + 8\n"
                    ".Ltrade_018:\n"
                    "\tldr r0, .Ltrade_019\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_019: .4byte gTradeMonTileBufferSpriteSheets + 16\n"
                    ".Ltrade_020:\n"
                    "\tldr r0, .Ltrade_021\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_021: .4byte gTradeMonTileBufferSpriteSheets + 24\n"
                    ".Ltrade_022:\n"
                    "\tldr r0, .Ltrade_023\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_023: .4byte gTradeMonTileBufferSpriteSheets + 32\n"
                    ".Ltrade_024:\n"
                    "\tldr r0, .Ltrade_025\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_025: .4byte gTradeMonTileBufferSpriteSheets + 40\n"
                    ".L_026:\n"
                    "\tldr r0, .Ltrade_027\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_027: .4byte gTradeMonTileBufferSpriteSheets + 48\n"
                    ".Ltrade_028:\n"
                    "\tldr r0, .Ltrade_029\n"
                    "\tbl LoadSpriteSheet\n"
                    "\tldr r1, .Ltrade_030 @ =gTradeWindowState\n"
                    "\tldr r1, [r1]\n"
                    "\tadds r2, r1, 0\n"
                    "\tadds r2, 0x72\n"
                    "\tstrh r0, [r2]\n"
                    "\tb .Ltrade_048\n"
                    "\t.align 2, 0\n"
                    ".Ltrade_029: .4byte gTradeMonTileBufferSpriteSheets + 56\n"
                    ".Ltrade_030: .4byte gTradeWindowState\n"
                    ".Ltrade_031:\n"
                    "\tldr r0, .Ltrade_032\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_032: .4byte gTradeMonTileBufferSpriteSheets + 64\n"
                    ".Ltrade_033:\n"
                    "\tldr r0, .Ltrade_034\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_034: .4byte gTradeMonTileBufferSpriteSheets + 72\n"
                    ".Ltrade_035:\n"
                    "\tldr r0, .Ltrade_036\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_036: .4byte gTradeMonTileBufferSpriteSheets + 80\n"
                    ".Ltrade_037:\n"
                    "\tldr r0, .Ltrade_038\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_038: .4byte gTradeMonTileBufferSpriteSheets + 88\n"
                    ".Ltrade_039:\n"
                    "\tldr r0, .Ltrade_040\n"
                    "\tb .Ltrade_046\n"
                    ".Ltrade_040: .4byte gTradeMonTileBufferSpriteSheets + 96\n"
                    ".Ltrade_041:\n"
                    "\tldr r0, .Ltrade_042 @ =gSpritePalette_TradeScreenText\n"
                    "\tbl LoadSpritePalette\n"
                    "\tb .Ltrade_047\n"
                    "\t.align 2, 0\n"
                    ".Ltrade_042: .4byte gSpritePalette_TradeScreenText\n"
                    ".Ltrade_043:\n"
                    "\tldr r0, .Ltrade_044 @ =sSelectedMonSpritePalette\n"
                    "\tbl LoadSpritePalette\n"
                    "\tb .Ltrade_047\n"
                    "\t.align 2, 0\n"
                    ".Ltrade_044: .4byte sSelectedMonSpritePalette\n"
                    ".Ltrade_045:\n"
                    "\tldr r0, .Ltrade_049 @ =sSelectedMonSpriteSheet\n"
                    ".Ltrade_046:\n"
                    "\tbl LoadSpriteSheet\n"
                    ".Ltrade_047:\n"
                    "\tldr r0, .Ltrade_050 @ =gTradeWindowState\n"
                    "\tldr r1, [r0]\n"
                    ".Ltrade_048:\n"
                    "\tadds r1, 0xA8\n"
                    "\tldrb r0, [r1]\n"
                    "\tadds r0, 0x1\n"
                    "\tstrb r0, [r1]\n"
                    "\tb .L_052\n"
                    "\t.align 2, 0\n"
                    ".Ltrade_049: .4byte sSelectedMonSpriteSheet\n"
                    ".Ltrade_050: .4byte gTradeWindowState\n"
                    ".Ltrade_051:\n"
                    "\tldr r0, [r2]\n"
                    "\tadds r0, 0xA8\n"
                    "\tmovs r1, 0\n"
                    "\tstrb r1, [r0]\n"
                    "\tmovs r0, 1\n"
                    "\tb .Ltrade_053\n"
                    ".L_052:\n"
                    "\tmovs r0, 0\n"
                    ".Ltrade_053:\n"
                    "\tpop {r1}\n"
                    "\tbx r1");
}

NAKED
void DrawBottomRowText(const u8 *str, u8 *dest, u8 widthInTiles)
{
    asm_unified("\tpush {r4, r5, r6, lr}\n"
                    "\tsub sp, 0x24\n"
                    "\tadds r5, r0, 0\n"
                    "\tadds r6, r1, 0\n"
                    "\tlsls r2, 24\n"
                    "\tlsrs r4, r2, 24\n"
                    "\tadd r0, sp, 0x4\n"
                    "\tmovs r1, 0\n"
                    "\tadds r2, r4, 0\n"
                    "\tbl StringFill\n"
                    "\tmovs r2, 0\n"
                    ".Ltrade_054:\n"
                    "\tcmp r2, r4\n"
                    "\tbge .Ltrade_056\n"
                    "\tldrb r1, [r5]\n"
                    "\tadds r0, r1, 0\n"
                    "\tcmp r0, 0xFF\n"
                    "\tbeq .Ltrade_056\n"
                    "\tadd r0, sp, 0x4\n"
                    ".Ltrade_055:\n"
                    "\tstrb r1, [r0]\n"
                    "\tadds r2, 0x1\n"
                    "\tcmp r2, r4\n"
                    "\tbge .Ltrade_056\n"
                    "\tadds r0, r5, r2\n"
                    "\tldrb r1, [r0]\n"
                    "\tadds r0, r1, 0\n"
                    "\tcmp r0, 0xFF\n"
                    "\tbeq .Ltrade_056\n"
                    "\tmov r0, sp\n"
                    "\tadds r0, r0, r2\n"
                    "\tadds r0, 0x4\n"
                    "\tb .Ltrade_055\n"
                    ".Ltrade_056:\n"
                    "\tldr r0, .Ltrade_057\n"
                    "\tstr r0, [sp]\n"
                    "\tadd r0, sp, 0x4\n"
                    "\tadds r1, r6, 0\n"
                    "\tmovs r2, 0\n"
                    "\tmovs r3, 0\n"
                    "\tbl StorageSystem_DrawFontCells\n"
                    "\tadd sp, 0x24\n"
                    "\tpop {r4, r5, r6}\n"
                    "\tpop {r0}\n"
                    "\tbx r0\n"
                    "\t.align 2, 0\n"
                    ".Ltrade_057: .4byte 0x02000000");
}

// replacing [who] with [0]/[1] depending on case compiles better code
static void ComputePartyTradeableFlags(u8 who)
{
    struct Pokemon *pokemon;
    int i;

    switch (who)
    {
        case 0:
            for (i = 0; i < gTradeWindowState->partyCounts[who]; i++)
            {
                pokemon = &gPlayerParty[i];
                if (GetMonData(pokemon, MON_DATA_IS_EGG) == TRUE)
                {
                    gTradeWindowState->unk_0051[who][i] = 0;
                    gTradeWindowState->unk_005d[who][i] = 1;
                }
                else if (GetMonData(pokemon, MON_DATA_HP) == 0)
                {
                    gTradeWindowState->unk_0051[who][i] = 0;
                    gTradeWindowState->unk_005d[who][i] = 0;
                }
                else
                {
                    gTradeWindowState->unk_0051[who][i] = 1;
                    gTradeWindowState->unk_005d[who][i] = 0;
                }
            }
            break;
        case 1:
            for (i = 0; i < gTradeWindowState->partyCounts[who]; i++)
            {
                pokemon = &gEnemyParty[i];
                if (GetMonData(pokemon, MON_DATA_IS_EGG) == TRUE)
                {
                    gTradeWindowState->unk_0051[who][i] = 0;
                    gTradeWindowState->unk_005d[who][i] = 1;
                }
                else if (GetMonData(pokemon, MON_DATA_HP) == 0)
                {
                    gTradeWindowState->unk_0051[who][i] = 0;
                    gTradeWindowState->unk_005d[who][i] = 0;
                }
                else
                {
                    gTradeWindowState->unk_0051[who][i] = 1;
                    gTradeWindowState->unk_005d[who][i] = 0;
                }
            }
            break;
    }
}

static void ComputePartyHPBarLevels(u8 who)
{
    u16 i;
    u16 curHp;
    u16 maxHp;
    switch (who)
    {
        case 0:
            for (i = 0; i < gTradeWindowState->partyCounts[0]; i ++)
            {
                curHp = GetMonData(&gPlayerParty[i], MON_DATA_HP);
                maxHp = GetMonData(&gPlayerParty[i], MON_DATA_MAX_HP);
                gTradeWindowState->unk_0069[0][i] = GetHPBarLevel(curHp, maxHp);
            }
            break;
        case 1:
            for (i = 0; i < gTradeWindowState->partyCounts[1]; i ++)
            {
                curHp = GetMonData(&gEnemyParty[i], MON_DATA_HP);
                maxHp = GetMonData(&gEnemyParty[i], MON_DATA_MAX_HP);
                gTradeWindowState->unk_0069[1][i] = GetHPBarLevel(curHp, maxHp);
            }
            break;
    }
}

static void SetTradePartyHPBarSprites(void)
{
    int i, j;
    for (i = 0; i < 2; i ++)
    {
        for (j = 0; j < gTradeWindowState->partyCounts[i]; j ++)
        {
            SetPartyHPBarSprite(&gSprites[gTradeWindowState->partyIcons[i][j]], 4 - gTradeWindowState->unk_0069[i][j]);
        }
    }
}

static void SaveTradeGiftRibbons(void)
{
    int i;
    for (i = 0; i < 11; i ++)
        if (gSaveBlock1.giftRibbons[i] == 0 && gTradeWindowState->unk_00b5[i] != 0)
            gSaveBlock1.giftRibbons[i] = gTradeWindowState->unk_00b5[i];
}

void SpriteCB_LinkMonGlow(struct Sprite *sprite)
{
    if (++ sprite->data[0] == 10)
    {
        PlaySE(SE_BALL);
        sprite->data[0] = 0;
    }
}

void SpriteCB_LinkMonShadow(struct Sprite *sprite)
{
    if (sprite->data[1] == 0)
    {
        if (++ sprite->data[0] == 12)
            sprite->data[0] = 0;
        LoadPalette(&sTradeGlowPaletteAnimTable[sprite->data[0]], 16 * (sprite->oam.paletteNum + 16) + 4, 2);
    }
}

void SpriteCB_CableEndSending(struct Sprite *sprite)
{
    sprite->data[0] ++;
    sprite->y2 ++;
    if (sprite->data[0] == 10)
        DestroySprite(sprite);
}

static void SpriteCB_CableEndReceiving(struct Sprite *sprite)
{
    sprite->data[0] ++;
    sprite->y2 --;
    if (sprite->data[0] == 10)
        DestroySprite(sprite);
}

void SpriteCB_GbaScreen(struct Sprite *sprite)
{
    if (++ sprite->data[0] == 15)
    {
        PlaySE(SE_M_MINIMIZE);
        sprite->data[0] = 0;
    }
}

static void SetTradeBGAffine(void)
{
    struct BgAffineDstData affine;
    DoBgAffineSet(&affine, gTradeRuntime->unk_0104 << 8, gTradeRuntime->unk_0106 << 8, gTradeRuntime->unk_010c, gTradeRuntime->unk_010e, gTradeRuntime->unk_0118, gTradeRuntime->unk_0118, gTradeRuntime->unk_011c);
    REG_BG2PA = affine.pa;
    REG_BG2PB = affine.pb;
    REG_BG2PC = affine.pc;
    REG_BG2PD = affine.pd;
    REG_BG2X = affine.dx;
    REG_BG2Y = affine.dy;
}

static void SetTradeGpuRegs(void)
{
    u16 dispcnt;

    REG_BG1VOFS = gTradeRuntime->bg1vofs;
    REG_BG1HOFS = gTradeRuntime->bg1hofs;

    /*
        A u16 cast allows for REG_DISPCNT storage to be swapped.
        This is required for the function to match.

        You can see this less obfuscated in FireRed and Emerald,
        since they use gflib's GPU manager for this instead.
    */
    dispcnt = (*(u16 *)REG_ADDR_DISPCNT);
    if ((dispcnt & 7) == DISPCNT_MODE_0)
    {
        REG_BG2VOFS = gTradeRuntime->bg2vofs;
        REG_BG2HOFS = gTradeRuntime->bg2hofs;
    }
    else
    {
        SetTradeBGAffine();
    }
}

static void VBlankCB_TradeAnim(void)
{
    SetTradeGpuRegs();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void ClearLinkTimeoutTimer(void)
{
    gTradeRuntime->unk_00b4 = 0;
    gTradeRuntime->unk_00b2 = 0;
    gTradeRuntime->unk_00b3 = 0;
}

void UpdateLinkTimeoutTimer(void)
{
    if (gTradeRuntime->unk_00b2 == gTradeRuntime->unk_00b3)
    {
        gTradeRuntime->unk_00b4 ++;
    }
    else
    {
        gTradeRuntime->unk_00b4 = 0;
    }
    if (gTradeRuntime->unk_00b4 > 0xb4)
    {
        gTradeRuntime->unk_00b4 = 0;
        gTradeRuntime->unk_00b3 = 0;
        gTradeRuntime->unk_00b2 = 0;
    }
    gTradeRuntime->unk_00b3 = gTradeRuntime->unk_00b2;
}

static u8 TradeGetMultiplayerId(void)
{
    if (gReceivedRemoteLinkPlayers)
        return GetMultiplayerId();
    return 0;
}

static void LoadTradeMonPic(u8 whichParty, u8 a1)
{
    u8 v0;
    struct Pokemon *pokemon;
    u16 species;
    u32 personality;

    v0 = 0;
    pokemon = NULL;
    if (whichParty == 0)
    {
        pokemon = &gPlayerParty[sTradeMenuCursorState[0]];
        v0 = 1;
    }
    if (whichParty == 1)
    {
        pokemon = &gEnemyParty[sTradeMenuCursorState[1] % 6];
        v0 = 3;
    }
    switch (a1)
    {
        case 0:
            species = GetMonData(pokemon, MON_DATA_SPECIES2);
            personality = GetMonData(pokemon, MON_DATA_PERSONALITY);
            HandleLoadSpecialPokePic(&gMonFrontPicTable[species], gMonFrontPicCoords[species].coords, gMonFrontPicCoords[species].y_offset, gSharedMem, gMonSpriteGfx_Sprite_ptr[whichParty * 2 + 1], species, personality);
            LoadCompressedObjectPalette(GetMonSpritePalStruct(pokemon));
            gTradeRuntime->tradeSpecies[whichParty] = species;
            break;
        case 1:
            SetMultiuseSpriteTemplateToPokemon(GetMonSpritePalStruct(pokemon)->tag, v0);
            gTradeRuntime->pokePicSpriteIdxs[whichParty] = CreateSprite(&gCreatingSpriteTemplate, 0x78, 0x3c, 0x6);
            gSprites[gTradeRuntime->pokePicSpriteIdxs[whichParty]].invisible = TRUE;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[whichParty]].callback = SpriteCallbackDummy;
            break;
    }
}

void CB2_LinkTrade(void)
// Link trade init
{
    switch (gMain.state)
    {
        case 0:
            REG_DISPCNT = 0;
            ResetTasks();
            CloseLink();
            gTradeRuntime = &sTradeData009.unk_0f000;
            ResetSpriteData();
            FreeAllSpritePalettes();
            SetVBlankCallback(VBlankCB_TradeAnim);
            ClearLinkTimeoutTimer();
            Text_LoadWindowTemplate(23);
            Text_InitWindowWithTemplate(TRADE_WINDOW_B, 23);
            gTradeRuntime->textWindowBaseTileNum = TextWindow_SetBaseTileNum(2);
            //
            // start of nonmatching here?
            TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)TRADE_WINDOW_B);
            Menu_EraseScreen();
            gLinkType = 0x1144;
            gMain.state++;
            LZDecompressVram(gBattleTextboxTiles, (void *)VRAM);
            LZDecompressWram(gBattleTextboxTilemap, gSharedMem);
            DmaCopy16Defvars(3, gSharedMem, BG_SCREEN_ADDR(5), 0x500);
            LoadCompressedPalette(gBattleTextboxPalette, 0, 32);
            {
                register struct TradeEwramSubstruct2 **tradeBase asm("r5") = &gTradeRuntime;

                asm volatile(
                    "\tldr r1, [%0]\n"
                    "\t.short 0x1c08\n"
                    "\t.short 0x30aa\n"
                    "\tmovs r2, #0\n"
                    "\t.short 0x8002\n"
                    "\t.short 0x300e\n"
                    "\t.short 0x8002\n"
                    "\tmovs r0, #0x89\n"
                    "\t.short 0x0040\n"
                    "\t.short 0x1809\n"
                    "\tmovs r0, #1\n"
                    "\t.short 0x7008\n"
                    "\t.short 0x682c\n"
                    "\t.short 0x1c20\n"
                    "\t.short 0x30f8\n"
                    "\tmovs r1, #0x40\n"
                    "\t.short 0x8001\n"
                    "\t.short 0x3002\n"
                    "\t.short 0x8001\n"
                    "\t.short 0x3002\n"
                    "\t.short 0x8002\n"
                    "\t.short 0x3002\n"
                    "\t.short 0x8002\n"
                    "\tmovs r3, #0x80\n"
                    "\t.short 0x005b\n"
                    "\t.short 0x18e1\n"
                    "\tmovs r0, #0x78\n"
                    "\t.short 0x8008\n"
                    "\t.short 0x308a\n"
                    "\t.short 0x1821\n"
                    "\tmovs r0, #0x50\n"
                    "\t.short 0x8008\n"
                    "\tmovs r1, #0x86\n"
                    "\t.short 0x0049\n"
                    "\t.short 0x1860\n"
                    "\t.short 0x8003\n"
                    "\t.short 0x3104\n"
                    "\t.short 0x1860\n"
                    "\t.short 0x8002\n"
                    :
                    : "r"(tradeBase)
                    : "r0", "r1", "r2", "r3", "memory");
            }
            break;
        case 1:
            OpenLink();
            gMain.state ++;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 2:
            if (++ gTradeRuntime->unk_00c0 > 60)
            {
                gTradeRuntime->unk_00c0 = 0;
                gMain.state ++;
            }
            break;
        case 3:
            if (IsLinkMaster())
            {
                if (GetLinkPlayerCount_2() >= Link_GetSavedPlayerCount() && ++ gTradeRuntime->unk_00c0 > 30)
                {
                    Link_AdvanceStateIfMaster();
                    gMain.state ++;
                }
            }
            else
            {
                gMain.state ++;
            }
            break;
        case 4:
            UpdateLinkTimeoutTimer();
            if (gReceivedRemoteLinkPlayers == TRUE && IsLinkPlayerDataExchangeComplete() == TRUE) gMain.state ++;
            break;
        case 5:
            gTradeRuntime->unk_009c = 0;
            gTradeRuntime->unk_009d = 0;
            gTradeRuntime->unk_00bd = 0;
            LoadTradeMonPic(0, 0);
            gMain.state ++;
            break;
        case 6:
            LoadTradeMonPic(0, 1);
            gMain.state ++;
            break;
        case 7:
            LoadTradeMonPic(1, 0);
            gMain.state ++;
            break;
        case 8:
            LoadTradeMonPic(1, 1);
            gMain.state ++;
            break;
        case 9:
            LoadTradeSequenceSpriteSheetsAndPalettes();
            LoadSpriteSheet(&sTradePokeballSpriteSheet);
            LoadSpritePalette(&sTradePokeballSpritePalette);
            REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(5);
            gMain.state ++;
            break;
        case 10:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gMain.state ++;
            break;
        case 11:
            SetTradeSequenceBgGpuRegs(5);
            SetTradeSequenceBgGpuRegs(0);
            SetTradeSceneStrings();
            gMain.state ++;
            break;
        case 12:
            if (!gPaletteFade.active)
            {
                SetMainCallback2(CB2_UpdateLinkTrade);
            }
            break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

// In-game trade init
void CB2_InitInGameTrade(void)
{
    u8 otName[11];
    switch (gMain.state)
    {
        case 0:
            sTradeMenuCursorState[0] = gSpecialVar_0x8005;
            sTradeMenuCursorState[1] = 6;
            StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
            GetMonData(&gEnemyParty[0], MON_DATA_OT_NAME, otName);
            StringCopy(gLinkPlayers[1].name, otName);
            REG_DISPCNT = 0;
            ResetTasks();
            gTradeRuntime = &sTradeData009.unk_0f000;
            ResetSpriteData();
            FreeAllSpritePalettes();
            SetVBlankCallback(VBlankCB_TradeAnim);
            ClearLinkTimeoutTimer();
            Text_LoadWindowTemplate(44);
            Text_InitWindowWithTemplate(TRADE_WINDOW_B, 44);
            gTradeRuntime->textWindowBaseTileNum = TextWindow_SetBaseTileNum(2);
            TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)TRADE_WINDOW_B);
            Menu_EraseScreen();
            gLinkType = 0x1144;
            gTradeRuntime->isLinkTrade = FALSE;
            gTradeRuntime->unk_00b6 = 0;
            gTradeRuntime->unk_00c4 = 0;
            gTradeRuntime->unk_0104 = 0x40;
            gTradeRuntime->unk_0106 = 0x40;
            gTradeRuntime->unk_0108 = 0;
            gTradeRuntime->unk_010a = 0;
            gTradeRuntime->unk_010c = 0x78;
            gTradeRuntime->unk_010e = 0x50;
            gTradeRuntime->unk_0118 = 0x100;
            gTradeRuntime->unk_011c = 0;
            gTradeRuntime->unk_00c0 = 0;
            gMain.state = 5;
            break;
        case 5:
            LoadTradeMonPic(0, 0);
            gMain.state ++;
            break;
        case 6:
            LoadTradeMonPic(0, 1);
            gMain.state ++;
            break;
        case 7:
            LoadTradeMonPic(1, 0);
            gMain.state ++;
            break;
        case 8:
            LoadTradeMonPic(1, 1);
            gMain.state ++;
            break;
        case 9:
            LoadTradeSequenceSpriteSheetsAndPalettes();
            LoadSpriteSheet(&sTradePokeballSpriteSheet);
            LoadSpritePalette(&sTradePokeballSpritePalette);
            REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(5);
            gMain.state ++;
            break;
        case 10:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gMain.state ++;
            break;
        case 11:
            SetTradeSequenceBgGpuRegs(5);
            SetTradeSequenceBgGpuRegs(0);
            SetTradeSceneStrings();
            gMain.state ++;
            break;
        case 12:
            if (!gPaletteFade.active)
            {
                SetMainCallback2(CB2_InGameTrade);
            }
            break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void UpdatePokedexForReceivedMon(u8 partyIdx)
{
    struct Pokemon *pokemon = &gPlayerParty[partyIdx];
    if (!GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        u16 species = SpeciesToNationalPokedexNum(GetMonData(pokemon, MON_DATA_SPECIES, NULL));
        GetSetPokedexFlag(species, 2);
        GetSetPokedexFlag(species, 3);
    }
}

static void TryEnableNationalDexFromLinkPartner(void)
{
    u8 mpId = GetMultiplayerId();
    if (gLinkPlayers[mpId ^ 1].lp_field_2 == 0x8000)
        EnableNationalPokedex();
}

static void TradeMons(u8 a0, u8 a1)
{
    u8 friendship;
    struct Pokemon *playerPokemon = &gPlayerParty[a0];
    u16 playerMail = GetMonData(playerPokemon, MON_DATA_MAIL);

    struct Pokemon *friendPokemon = &gEnemyParty[a1];
    u16 friendMail = GetMonData(friendPokemon, MON_DATA_MAIL);

    if (playerMail != 0xff)
        ClearMailStruct(&gSaveBlock1.mail[playerMail]);

    // This is where the actual trade happens!!
    gTradeRuntime->pokemon = *playerPokemon;
    *playerPokemon = *friendPokemon;
    *friendPokemon = gTradeRuntime->pokemon;

    friendship = 70;
    if (!GetMonData(playerPokemon, MON_DATA_IS_EGG))
        SetMonData(playerPokemon, MON_DATA_FRIENDSHIP, &friendship);

    if (friendMail != 0xff)
        GiveMailToMon2(playerPokemon, &sTradeMail[friendMail]);

    UpdatePokedexForReceivedMon(a0);
    if (gReceivedRemoteLinkPlayers)
        TryEnableNationalDexFromLinkPartner();
}

static void HandleLinkDataSend(void)
{
    switch (gTradeRuntime->unk_00bd)
    {
        case 1:
            if (IsLinkTaskFinished())
            {
                Trade_SendData(gTradeRuntime);
                gTradeRuntime->unk_00bd ++;
            }
            // fallthrough
        case 2:
            gTradeRuntime->unk_00bd = 0;
            break;
    }
}

static void CB2_InGameTrade(void)
{
    DoTradeAnim();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void SetTradeSequenceBgGpuRegs(u8 a0)
{
    int i;
    u16 *buffer;
    switch (a0)
    {
        case 0:
            gTradeRuntime->bg2vofs = 0;
            gTradeRuntime->bg2hofs = 0xb4;
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(18) | BGCNT_TXT512x256;
            LoadPalette(gTradeBackgroundPalette, 0x10, 0xa0);
            DmaCopyLarge16(3, gTradeBackgroundCharacterGfx, BG_CHAR_ADDR(1), 0x1300, 0x1000);
            DmaCopy16Defvars(3, gTradeBackgroundTilemap, BG_SCREEN_ADDR(18), 0x1000);
            break;
        case 1:
            gTradeRuntime->bg1hofs = 0;
            gTradeRuntime->bg1vofs = 0x15c;
            REG_BG1VOFS = 0x15c;
            REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(5) | BGCNT_TXT256x512;

            DmaCopy16Defvars(3, gTradeBackgroundCableTilemap, BG_SCREEN_ADDR(5), 0x1000);
            DmaCopyLarge16(3, gTradeBackgroundCharacterGfx, BG_CHAR_ADDR(0), 0x1300, 0x1000);
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
            break;
        case 2:
            gTradeRuntime->bg1vofs = 0;
            gTradeRuntime->bg1hofs = 0;
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
            DmaCopy16Defvars(3, gTradeCableCloseupTilemap, BG_SCREEN_ADDR(5), 0x800);
            break;
        case 3:
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
            gTradeRuntime->unk_0104 = 0x40;
            gTradeRuntime->unk_0106 = 0x40;
            gTradeRuntime->unk_010c = 0x78;
            gTradeRuntime->unk_010e = -0x46;
            gTradeRuntime->unk_011c = 0;
            DmaCopyLarge16(3, gTradePokeballSymbolGfx, BG_CHAR_ADDR(1), 0x1a00, 0x1000);
            DmaCopy16Defvars(3, sTradePokeballSymbolTilemap, BG_SCREEN_ADDR(18), 0x100);
            break;
        case 4:
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_256COLOR | BGCNT_SCREENBASE(18);
            gTradeRuntime->unk_0104 = 0x40;
            gTradeRuntime->unk_0106 = 0x5c;
            gTradeRuntime->unk_0118 = 0x20;
            gTradeRuntime->unk_011a = 0x400;
            gTradeRuntime->unk_011c = 0;
            DmaCopyLarge16(3, sTradeGbaAffineTiles, BG_CHAR_ADDR(1), 0x2040, 0x1000);
            DmaCopy16Defvars(3, sTradeGbaAffineTilemap, BG_SCREEN_ADDR(18), 0x100);
            break;
        case 5:
            gTradeRuntime->bg1vofs = 0;
            gTradeRuntime->bg1hofs = 0;
            REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(5);
            LZDecompressVram(gBattleTextboxTiles, BG_CHAR_ADDR(0));
            LZDecompressWram(gBattleTextboxTilemap, (buffer = (u16 *)gSharedMem));
            LoadCompressedPalette(gBattleTextboxPalette, 0x70, 0x20);
            FillPalette(0, 0, 2);
            for (i = 0; i < 0x280; i ++)
                buffer[i] |= 0x7000;
            DmaCopy16Defvars(3, gSharedMem, BG_SCREEN_ADDR(5), 0x500);
            Menu_EraseWindowRect(2, 15, 27, 18);
            break;
        case 6:
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_256COLOR | BGCNT_SCREENBASE(18);
            gTradeRuntime->unk_0104 = 0x40;
            gTradeRuntime->unk_0106 = 0x5c;
            gTradeRuntime->unk_0118 = 0x100;
            gTradeRuntime->unk_011a = 0x80;
            gTradeRuntime->unk_010c = 0x78;
            gTradeRuntime->unk_010e = 0x50;
            gTradeRuntime->unk_011c = 0;
            DmaCopyLarge16(3, sTradeGbaAffineTiles, BG_CHAR_ADDR(1), 0x2040, 0x1000);
            DmaCopy16Defvars(3, sTradeGbaAffineTilemap, BG_SCREEN_ADDR(18), 0x100);
            break;
        case 7:
            gTradeRuntime->bg2vofs = 0;
            gTradeRuntime->bg2hofs = 0;
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(18) | BGCNT_TXT512x256;
            LoadPalette(gTradeBackgroundPalette, 0x10, 0xa0);
            DmaCopyLarge16(3, gTradeBackgroundCharacterGfx, BG_CHAR_ADDR(1), 0x1300, 0x1000);
            DmaCopy16Defvars(3, gTradeBackgroundTilemap, BG_SCREEN_ADDR(18), 0x1000);
            break;
    }
}

static void UpdateTradeBGAffine(u8 a0)
{
    if (a0 == 0)
    {
        if (gTradeRuntime->bg1vofs < 0x10a)
        {
            gTradeRuntime->unk_010e ++;
            gTradeRuntime->unk_011c += 64;
        }
    }
    else
    {
        if (gTradeRuntime->unk_010e > -0x40)
        {
            gTradeRuntime->unk_010e --;
            gTradeRuntime->unk_011c += 64;
        }
    }
}

static void LoadTradeSequenceSpriteSheetsAndPalettes(void)
{
    LoadSpriteSheet(&sTradeGlow1SpriteSheet);
    LoadSpriteSheet(&sTradeLinkMonShadowSpriteSheet);
    LoadSpriteSheet(&sTradeCableEndSpriteSheet);
    LoadSpriteSheet(&sTradeGbaScreenSpriteSheet);
    LoadSpritePalette(&sTradeLinkMonSpritePalette);
    LoadSpritePalette(&sTradeCableEndSpritePalette);
}

static void SetTradeSceneStrings(void)
{
    /*Sets the variable strings printed on the
     *actual trading screen. For use in strings
     *like "[Pokemon] will be sent to [Trainer]."
     */
    u8 mpId;
    u8 string[20];
    const struct InGameTrade *ingameTrade;
    if (gTradeRuntime->isLinkTrade)
    {
        mpId = GetMultiplayerId();
        StringCopy(gStringVar1, gLinkPlayers[mpId ^ 1].name);
        GetMonData(&gEnemyParty[sTradeMenuCursorState[1] % 6], MON_DATA_NICKNAME, string);
        StringCopy10(gStringVar3, string);
        GetMonData(&gPlayerParty[sTradeMenuCursorState[0]], MON_DATA_NICKNAME, string);
        StringCopy10(gStringVar2, string);
    }
    else
    {
        ingameTrade = &sIngameTrades[gSpecialVar_0x8004];
        StringCopy(gStringVar1, ingameTrade->otName);
        StringCopy10(gStringVar3, ingameTrade->name);
        GetMonData(&gPlayerParty[gSpecialVar_0x8005], MON_DATA_NICKNAME, string);
        StringCopy10(gStringVar2, string);
    }
}

static bool8 DoTradeAnim(void)
{
    u16 evoTarget;

    switch (gTradeRuntime->unk_00c4)
    {
        case 0:
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].invisible = FALSE;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].x2 = -0xb4;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y2 = gMonFrontPicCoords[gTradeRuntime->tradeSpecies[0]].y_offset;
            gTradeRuntime->unk_00c4 ++;
            gTradeRuntime->unk_0124 = GetCurrentMapMusic();
            PlayBGM(MUS_EVOLUTION);
            break;
        case 1:
            if (gTradeRuntime->bg2hofs > 0)
            {
                gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].x2 += 3;
                gTradeRuntime->bg2hofs -= 3;
            }
            else
            {
                gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].x2 = 0;
                gTradeRuntime->bg2hofs = 0;
                gTradeRuntime->unk_00c4 = 10;
            }
            break;

        case 10:
            StringExpandPlaceholders(gStringVar4, sTradeTextWillBeSent);
            Text_InitWindowAndPrintText(TRADE_WINDOW_B, gStringVar4, gTradeRuntime->textWindowBaseTileNum, 2, 15);
            gTradeRuntime->unk_00c4 = 11;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 11:
            if (++gTradeRuntime->unk_00c0 == 80)
            {
                gTradeRuntime->unk_0102 = CreateTradePokeballSprite(gTradeRuntime->pokePicSpriteIdxs[0], gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].oam.paletteNum, 0x78, 0x20, 0x2, 0x1, 0x14, 0xfffff);
                gTradeRuntime->unk_00c4 ++;
                Text_EraseWindowRect(TRADE_WINDOW_B, 0, 0, 29, 19);
                StringExpandPlaceholders(gStringVar4, sTradeTextByeBye);
                Text_InitWindowAndPrintText(TRADE_WINDOW_B, gStringVar4, gTradeRuntime->textWindowBaseTileNum, 2, 15);
            }
            break;
        case 12:
            if (gSprites[gTradeRuntime->unk_0102].callback == SpriteCallbackDummy && Text_UpdateWindow(TRADE_WINDOW_B) == TRUE)
            {
                gTradeRuntime->unk_0103 = CreateSprite(&sTradePokeballSpriteTemplate, 0x78, 0x20, 0);
                gSprites[gTradeRuntime->unk_0103].callback = SpriteCB_BouncingPokeballDepart;
                DestroySprite(&gSprites[gTradeRuntime->unk_0102]);
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 13:
            // The game waits here for the sprite to finish its animation sequence.
            break;
        case 14:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 = 20;
            break;

        case 20:
            if (!gPaletteFade.active)
            {
                SetTradeSequenceBgGpuRegs(4);
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 21:
            BeginNormalPaletteFade(0xFFFFFFFF, -1, 16, 0, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 ++;
            break;
        case 22:
            if (!gPaletteFade.active)
            {
                gTradeRuntime->unk_00c4 = 23;
            }
            break;
        case 23:
            if (gTradeRuntime->unk_011a > 0x100)
            {
                gTradeRuntime->unk_011a -= 0x34;
            }
            else
            {
                SetTradeSequenceBgGpuRegs(1);
                gTradeRuntime->unk_011a = 0x80;
                gTradeRuntime->unk_00c4 ++;
                gTradeRuntime->unk_00c0 = 0;
            }
            gTradeRuntime->unk_0118 = 0x8000 / gTradeRuntime->unk_011a;
            break;
        case 24:
            if (++ gTradeRuntime->unk_00c0 > 20)
            {
                SetTradeSequenceBgGpuRegs(3);
                SetTradeBGAffine();
                gTradeRuntime->unk_00bb = CreateSprite(&sTradeGbaScreenSpriteTemplate, 0x78, 0x50, 0);
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 25:
            if (gSprites[gTradeRuntime->unk_00bb].animEnded)
            {
                DestroySprite(&gSprites[gTradeRuntime->unk_00bb]);
                REG_BLDCNT = 0x640;
                REG_BLDALPHA = 0x40C;
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 26:
            if (-- gTradeRuntime->bg1vofs == 0x13C)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            if (gTradeRuntime->bg1vofs == 0x148)
            {
                gTradeRuntime->unk_00bc = CreateSprite(&sTradeCableEndSpriteTemplate, 0x80, 0x41, 0);
            }
            break;
        case 27:
            gTradeRuntime->unk_00ba = CreateSprite(&sTradeLinkMonGlowSpriteTemplate, 0x80, 0x50, 3);
                gTradeRuntime->unk_00bb = CreateSprite(&sTradeLinkMonShadowSpriteTemplate, 0x80, 0x50, 0);
            StartSpriteAnim(&gSprites[gTradeRuntime->unk_00bb], 1);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 28:
            if ((gTradeRuntime->bg1vofs -= 2) == 0xA6)
            {
                gTradeRuntime->unk_00c4 = 200;
            }
            UpdateTradeBGAffine(0);
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            break;
        case 200:
            gSprites[gTradeRuntime->unk_00ba].y -= 2;
            gSprites[gTradeRuntime->unk_00bb].y -= 2;
            UpdateTradeBGAffine(0);
            if (gSprites[gTradeRuntime->unk_00ba].y < -8)
            {
                gTradeRuntime->unk_00c4 = 29;
            }
            break;
        case 29:
            BeginNormalPaletteFade(0xFFFFFFFF, -1, 0, 16, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 = 30;
            break;
        case 30:
            if (!gPaletteFade.active)
            {
                DestroySprite(&gSprites[gTradeRuntime->unk_00ba]);
                DestroySprite(&gSprites[gTradeRuntime->unk_00bb]);
                SetTradeSequenceBgGpuRegs(2);
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 31:
            BeginNormalPaletteFade(0xFFFFFFFF, -1, 16, 0, RGB(0, 0, 0));
            gTradeRuntime->unk_00ba = CreateSprite(&sTradeLinkMonShadowSpriteTemplate, 0x6f, 0xaa, 0);
            gTradeRuntime->unk_00bb = CreateSprite(&sTradeLinkMonShadowSpriteTemplate, 0x81, -0xa, 0);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 32:
            if (!gPaletteFade.active)
            {
                PlaySE(SE_WARP_OUT);
                gTradeRuntime->unk_00c4 ++;
            }
            gSprites[gTradeRuntime->unk_00ba].y2 -= 3;
            gSprites[gTradeRuntime->unk_00bb].y2 += 3;
            break;
        case 33:
            gSprites[gTradeRuntime->unk_00ba].y2 -= 3;
            gSprites[gTradeRuntime->unk_00bb].y2 += 3;
            if (gSprites[gTradeRuntime->unk_00ba].y2 <= -0x5a)
            {
                gSprites[gTradeRuntime->unk_00ba].data[1] = 1;
                gSprites[gTradeRuntime->unk_00bb].data[1] = 1;
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 34:
            BlendPalettes(0x1, 16, FADE_COLOR_WHITE);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 35:
            BlendPalettes(0x1,  0, FADE_COLOR_WHITE);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 36:
            BlendPalettes(0x1, 16, FADE_COLOR_WHITE);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 37:
            if (!IsPokeSpriteNotFlipped(gTradeRuntime->tradeSpecies[0]))
            {
                gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].affineAnims = sAffineAnims_TradeCrossingMon;
                gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].oam.affineMode = 3;
                CalcCenterToCornerVec(&gSprites[gTradeRuntime->pokePicSpriteIdxs[0]], 0, 3, 3);
                StartSpriteAffineAnim(&gSprites[gTradeRuntime->pokePicSpriteIdxs[0]], 0);
            }
            else
            {
                StartSpriteAffineAnim(&gSprites[gTradeRuntime->pokePicSpriteIdxs[0]], 0);
            }
            StartSpriteAffineAnim(&gSprites[gTradeRuntime->pokePicSpriteIdxs[1]], 0);
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].x = 0x3c;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].x = 0xb4;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y = 0xc0;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].y = -0x20;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].invisible = FALSE;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].invisible = FALSE;
            gTradeRuntime->unk_00c4 ++;
            break;
        case 38:
            gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y2 -= 3;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].y2 += 3;
            if (-0xa0 > gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y2 && gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y2 >= -0xa3)
            {
                PlaySE(SE_WARP_IN);
            }
            if (gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].y2 < -0xde)
            {
                gSprites[gTradeRuntime->unk_00ba].data[1] = 0;
                gSprites[gTradeRuntime->unk_00bb].data[1] = 0;
                gTradeRuntime->unk_00c4 ++;
                gSprites[gTradeRuntime->pokePicSpriteIdxs[0]].invisible = TRUE;
                gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].invisible = TRUE;
                BlendPalettes(0x1, 0, FADE_COLOR_WHITE);
            }
            break;
        case 39:
            gSprites[gTradeRuntime->unk_00ba].y2 -= 3;
            gSprites[gTradeRuntime->unk_00bb].y2 += 3;
            if (gSprites[gTradeRuntime->unk_00ba].y2 <= -0xde)
            {
                BeginNormalPaletteFade(0xFFFFFFFF, -1, 0, 16, RGB(0, 0, 0));
                gTradeRuntime->unk_00c4 ++;
                DestroySprite(&gSprites[gTradeRuntime->unk_00ba]);
                DestroySprite(&gSprites[gTradeRuntime->unk_00bb]);
            }
            break;
        case 40:
            if (!gPaletteFade.active)
            {
                gTradeRuntime->unk_00c4 ++;
                SetTradeSequenceBgGpuRegs(1);
                gTradeRuntime->bg1vofs = 0xa6;
                gTradeRuntime->unk_00ba = CreateSprite(&sTradeLinkMonGlowSpriteTemplate, 0x80, -0x14, 3);
                gTradeRuntime->unk_00bb = CreateSprite(&sTradeLinkMonShadowSpriteTemplate, 0x80, -0x14, 0);
                StartSpriteAnim(&gSprites[gTradeRuntime->unk_00bb], 1);
            }
            break;
        case 41:
            BeginNormalPaletteFade(0xFFFFFFFF, -1, 16, 0, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 ++;
            break;
        case 42:
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            UpdateTradeBGAffine(1);
            if (!gPaletteFade.active)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 43:
            UpdateTradeBGAffine(1);
            gSprites[gTradeRuntime->unk_00ba].y2 += 3;
            gSprites[gTradeRuntime->unk_00bb].y2 += 3;
            if (gSprites[gTradeRuntime->unk_00ba].y2 + gSprites[gTradeRuntime->unk_00ba].y == 64)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 44:
            UpdateTradeBGAffine(1);
            if ((gTradeRuntime->bg1vofs += 2) > 0x13c)
            {
                gTradeRuntime->bg1vofs = 0x13c;
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 45:
            DestroySprite(&gSprites[gTradeRuntime->unk_00ba]);
            DestroySprite(&gSprites[gTradeRuntime->unk_00bb]);
            gTradeRuntime->unk_00c4 ++;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 46:
            if (++ gTradeRuntime->unk_00c0 == 10)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 47:
            if (++ gTradeRuntime->bg1vofs > 0x15c)
            {
                gTradeRuntime->bg1vofs = 0x15c;
                gTradeRuntime->unk_00c4 ++;
            }
            if (gTradeRuntime->bg1vofs == 0x148)
                gTradeRuntime->unk_00bc = CreateSprite(&sTradeCableEndSpriteTemplate, 0x80, 0x41, 0);
            gSprites[gTradeRuntime->unk_00bc].callback = SpriteCB_CableEndReceiving;
            break;
        case 48:
            gTradeRuntime->unk_00bb = CreateSprite(&sTradeGbaScreenSpriteTemplate, 0x78, 0x50, 0);
            gTradeRuntime->unk_00c4 = 50;
            break;

        case 50:
            if (gSprites[gTradeRuntime->unk_00bb].animEnded)
            {
                DestroySprite(&gSprites[gTradeRuntime->unk_00bb]);
                SetTradeSequenceBgGpuRegs(6);
                gTradeRuntime->unk_00c4 ++;
                PlaySE(SE_M_SAND_ATTACK);
            }
            break;
        case 51:
            if (gTradeRuntime->unk_011a < 0x400)
            {
                gTradeRuntime->unk_011a += 0x34;
            }
            else
            {
                gTradeRuntime->unk_011a = 0x400;
                gTradeRuntime->unk_00c4 ++;
            }
            gTradeRuntime->unk_0118 = 0x8000 / gTradeRuntime->unk_011a;
            break;
        case 52:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 = 60;
            break;

        case 60:
            if (!gPaletteFade.active)
            {
                SetTradeSequenceBgGpuRegs(5);
                SetTradeSequenceBgGpuRegs(7);
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 61:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 ++;
            break;
        case 62:
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            if (!gPaletteFade.active)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 63:
            gTradeRuntime->unk_0103 = CreateSprite(&sTradePokeballSpriteTemplate, 0x78, -0x8, 0);
            gSprites[gTradeRuntime->unk_0103].data[3] = 0x4a;
            gSprites[gTradeRuntime->unk_0103].callback = SpriteCB_BouncingPokeballArrive;
            StartSpriteAnim(&gSprites[gTradeRuntime->unk_0103], 1);
            StartSpriteAffineAnim(&gSprites[gTradeRuntime->unk_0103], 2);
            BlendPalettes(1 << (16 + gSprites[gTradeRuntime->unk_0103].oam.paletteNum), 16, FADE_COLOR_WHITE);
            gTradeRuntime->unk_00c4 ++;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 64:
            BeginNormalPaletteFade(1 << (16 + gSprites[gTradeRuntime->unk_0103].oam.paletteNum), 1, 16, 0, FADE_COLOR_WHITE);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 65:
            if (gSprites[gTradeRuntime->unk_0103].callback == SpriteCallbackDummy)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 66:
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].x = 0x78;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].y = gMonFrontPicCoords[gTradeRuntime->tradeSpecies[1]].y_offset + 60;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].x2 = 0;
            gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].y2 = 0;
            CreatePokeballSprite(gTradeRuntime->pokePicSpriteIdxs[1], gSprites[gTradeRuntime->pokePicSpriteIdxs[1]].oam.paletteNum, 0x78, 0x54, 2, 1, 0x14, 0xfffff);
            FreeSpriteOamMatrix(&gSprites[gTradeRuntime->unk_0103]);
            DestroySprite(&gSprites[gTradeRuntime->unk_0103]);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 67:
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            Text_EraseWindowRect(TRADE_WINDOW_B, 0, 0, 29, 19);
            StringExpandPlaceholders(gStringVar4, sTradeTextSentOverPoke);
            Text_InitWindowAndPrintText(TRADE_WINDOW_B, gStringVar4, gTradeRuntime->textWindowBaseTileNum, 2, 15);
            gTradeRuntime->unk_00c4 ++;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 68:
            if (++ gTradeRuntime->unk_00c0 == 4)
            {
                PlayFanfare(MUS_EVOLVED);
            }
            if (gTradeRuntime->unk_00c0 == 0xf0)
            {
                gTradeRuntime->unk_00c4 ++;
                Text_EraseWindowRect(TRADE_WINDOW_B, 0, 0, 29, 19);
                StringExpandPlaceholders(gStringVar4, sTradeTextTakeGoodCare);
                Text_InitWindowAndPrintText(TRADE_WINDOW_B, gStringVar4, gTradeRuntime->textWindowBaseTileNum, 2, 15);
                gTradeRuntime->unk_00c0 = 0;
            }
            break;
        case 69: // OneHand
            if (++ gTradeRuntime->unk_00c0 == 60)
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 70:
            CheckPartnersMonForRibbons();
            gTradeRuntime->unk_00c4 ++;
            break;
        case 71:
            if (gTradeRuntime->isLinkTrade)
            {
                return TRUE;
            }
            else if (JOY_NEW(A_BUTTON))
            {
                gTradeRuntime->unk_00c4 ++;
            }
            break;
        case 72: // Only if in-game trade
            TradeMons(gSpecialVar_0x8005, 0);
            gCB2_AfterEvolution = CB2_InGameTrade;
            evoTarget = GetEvolutionTargetSpecies(&gPlayerParty[sTradeMenuCursorState[0]], TRUE, ITEM_NONE);
            if (evoTarget != SPECIES_NONE)
                TradeEvolutionScene(&gPlayerParty[sTradeMenuCursorState[0]], evoTarget, gTradeRuntime->pokePicSpriteIdxs[1], sTradeMenuCursorState[0]);
            gTradeRuntime->unk_00c4 ++;
            break;
        case 73:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            gTradeRuntime->unk_00c4 ++;
            break;
        case 74:
            if (!gPaletteFade.active)
            {
                PlayBGM(gTradeRuntime->unk_0124);
                SetMainCallback2(CB2_ReturnToField);
                BufferInGameTradeMonName();
            }
            break;
    }
    return FALSE;
}

static void CB2_TryLinkTradeEvolution(void)
{
    u16 evoTarget;
    switch (gMain.state)
    {
        case 0:
            gMain.state = 4;
            gSoftResetDisabled = TRUE;
            break;
        case 4:
            gCB2_AfterEvolution = CB2_SaveAndEndTrade;
            evoTarget = GetEvolutionTargetSpecies(&gPlayerParty[sTradeMenuCursorState[0]], TRUE, ITEM_NONE);
            if (evoTarget != SPECIES_NONE)
                TradeEvolutionScene(&gPlayerParty[sTradeMenuCursorState[0]], evoTarget, gTradeRuntime->pokePicSpriteIdxs[1], sTradeMenuCursorState[0]);
            else
                SetMainCallback2(CB2_SaveAndEndTrade);
            sTradeMenuCursorState[0] = 255;
            break;
    }
    if (!HasLinkErrorOccurred())
        RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void HandleLinkDataReceive(void)
{
    u8 blockReceivedStatus;
    TradeGetMultiplayerId();
    blockReceivedStatus = GetBlockReceivedStatus();
    if (blockReceivedStatus & 0x01)
    {
        if (gBlockRecvBuffer[0][0] == 0xdcba)
        {
            SetMainCallback2(CB2_TryLinkTradeEvolution);
        }
        if (gBlockRecvBuffer[0][0] == 0xabcd)
        {
            gTradeRuntime->unk_009c = 1;
        }
        ResetBlockReceivedFlag(0);
    }
    if (blockReceivedStatus & 0x02)
    {
        if (gBlockRecvBuffer[1][0] == 0xabcd)
        {
            gTradeRuntime->unk_009d = 1;
        }
        ResetBlockReceivedFlag(1);
    }
}

void SpriteCB_BouncingPokeball(struct Sprite *sprite)
{
    sprite->y += sprite->data[0] / 10;
    sprite->data[5] += sprite->data[1];
    sprite->x = sprite->data[5] / 10;
    if (sprite->y > 0x4c)
    {
        sprite->y = 0x4c;
        sprite->data[0] = -(sprite->data[0] * sprite->data[2]) / 100;
        sprite->data[3] ++;
    }
    if (sprite->x == 0x78)
        sprite->data[1] = 0;
    sprite->data[0] += sprite->data[4];
    if (sprite->data[3] == 4)
    {
        sprite->data[7] = 1;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_BouncingPokeballDepart(struct Sprite *sprite)
{
    sprite->y2 += sTradeBallVerticalVelocityTable[sprite->data[0]];
    if (sprite->data[0] == 22)
        PlaySE(SE_BALL_BOUNCE_1);
    if (++ sprite->data[0] == 44)
    {
        PlaySE(SE_M_MEGA_KICK);
        sprite->callback = SpriteCB_BouncingPokeballDepartEnd;
        sprite->data[0] = 0;
        BeginNormalPaletteFade(1 << (16 + sprite->oam.paletteNum), -1, 0, 16, FADE_COLOR_WHITE);
    }
}

static void SpriteCB_BouncingPokeballDepartEnd(struct Sprite *sprite)
{
    if (sprite->data[1] == 20)
        StartSpriteAffineAnim(sprite, 1);
    if (++ sprite->data[1] > 20)
    {
        sprite->y2 -= sTradeBallVerticalVelocityTable[sprite->data[0]];
        if (++ sprite->data[0] == 23)
        {
            DestroySprite(sprite);
            gTradeRuntime->unk_00c4 = 14; // Resume the master trade animation
        }
    }
}

static void SpriteCB_BouncingPokeballArrive(struct Sprite *sprite)
{
    if (sprite->data[2] == 0)
    {
        if ((sprite->y += 4) > sprite->data[3])
        {
            sprite->data[2] ++;
            sprite->data[0] = 0x16;
            PlaySE(SE_BALL_BOUNCE_1);
        }
    }
    else
    {
        if (sprite->data[0] == 0x42)
            PlaySE(SE_BALL_BOUNCE_2);
        if (sprite->data[0] == 0x5c)
            PlaySE(SE_BALL_BOUNCE_3);
        if (sprite->data[0] == 0x6b)
            PlaySE(SE_BALL_BOUNCE_4);
        sprite->y2 += sTradeBallVerticalVelocityTable[sprite->data[0]];
        if (++sprite->data[0] == 0x6c)
            sprite->callback = SpriteCallbackDummy;
    }
}

u16 GetInGameTradeSpeciesInfo(void)
{
    const struct InGameTrade *inGameTrade = &sIngameTrades[gSpecialVar_0x8004];
    StringCopy(gStringVar1, gSpeciesNamesJapanese[inGameTrade->playerSpecies]);
    StringCopy(gStringVar2, gSpeciesNamesJapanese[inGameTrade->species]);
    return inGameTrade->playerSpecies;
}

static void BufferInGameTradeMonName(void)
{
    u8 nickname[32];
    const struct InGameTrade *inGameTrade = &sIngameTrades[gSpecialVar_0x8004];
    GetMonData(&gPlayerParty[gSpecialVar_0x8005], MON_DATA_NICKNAME, nickname);
    StringCopy10(gStringVar1, nickname);
    StringCopy(gStringVar2, gSpeciesNamesJapanese[inGameTrade->species]);
}

static void _CreateInGameTradePokemon(u8 whichPlayerMon, u8 whichInGameTrade)
{
    const struct InGameTrade *inGameTrade = &sIngameTrades[whichInGameTrade];
    u8 level = GetMonData(&gPlayerParty[whichPlayerMon], MON_DATA_LEVEL);

    struct MailStruct mail;
    u8 metLocation = 0xFE;
    u8 isMail;
    struct Pokemon *pokemon = &gEnemyParty[0];

    CreateMon(pokemon, inGameTrade->species, level, 32, TRUE, inGameTrade->personality, TRUE, inGameTrade->otId);

    SetMonData(pokemon, MON_DATA_HP_IV, &inGameTrade->ivs[0]);
    SetMonData(pokemon, MON_DATA_ATK_IV, &inGameTrade->ivs[1]);
    SetMonData(pokemon, MON_DATA_DEF_IV, &inGameTrade->ivs[2]);
    SetMonData(pokemon, MON_DATA_SPEED_IV, &inGameTrade->ivs[3]);
    SetMonData(pokemon, MON_DATA_SPATK_IV, &inGameTrade->ivs[4]);
    SetMonData(pokemon, MON_DATA_SPDEF_IV, &inGameTrade->ivs[5]);
    SetMonData(pokemon, MON_DATA_NICKNAME, inGameTrade->name);
    SetMonData(pokemon, MON_DATA_OT_NAME, inGameTrade->otName);
    SetMonData(pokemon, MON_DATA_OT_GENDER, &inGameTrade->otGender);
    SetMonData(pokemon, MON_DATA_ALT_ABILITY, &inGameTrade->secondAbility);
    SetMonData(pokemon, MON_DATA_BEAUTY, &inGameTrade->stats[1]);
    SetMonData(pokemon, MON_DATA_CUTE, &inGameTrade->stats[2]);
    SetMonData(pokemon, MON_DATA_COOL, &inGameTrade->stats[0]);
    SetMonData(pokemon, MON_DATA_SMART, &inGameTrade->stats[3]);
    SetMonData(pokemon, MON_DATA_TOUGH, &inGameTrade->stats[4]);
    SetMonData(pokemon, MON_DATA_SHEEN, &inGameTrade->sheen);
    SetMonData(pokemon, MON_DATA_MET_LOCATION, &metLocation);

    isMail = FALSE;
    if (inGameTrade->heldItem != ITEM_NONE)
    {
        if (ItemIsMail(inGameTrade->heldItem))
        {
            GetInGameTradeMail(&mail, inGameTrade);
            sTradeMail[0] = mail;
            SetMonData(pokemon, MON_DATA_MAIL, &isMail);
            SetMonData(pokemon, MON_DATA_HELD_ITEM, &inGameTrade->heldItem);
        }
        else
        {
            SetMonData(pokemon, MON_DATA_HELD_ITEM, &inGameTrade->heldItem);
        }
    }
    CalculateMonStats(&gEnemyParty[0]);
}

static void GetInGameTradeMail(struct MailStruct *mail, const struct InGameTrade *trade) {
    s32 i;

    for (i = 0; i < 9; i++)
    {
        mail->words[i] = sIngameTradeMail[trade->mailNum * 10 + i];
    }

    StringCopy(mail->playerName, trade->otName);

    mail->trainerId[0] = trade->otId >> 24;
    mail->trainerId[1] = trade->otId >> 16;
    mail->trainerId[2] = trade->otId >> 8;
    mail->trainerId[3] = trade->otId;
    mail->species = trade->species;
    mail->itemId = trade->heldItem;
}

u16 GetTradeSpecies(void)
{
    if (GetMonData(&gPlayerParty[gSpecialVar_0x8005], MON_DATA_IS_EGG))
        return SPECIES_NONE;
    return GetMonData(&gPlayerParty[gSpecialVar_0x8005], MON_DATA_SPECIES);
}

void CreateInGameTradePokemon(void)
{
    _CreateInGameTradePokemon(gSpecialVar_0x8005, gSpecialVar_0x8004);
}

void CB2_UpdateLinkTrade(void)
{
    if (DoTradeAnim() == TRUE)
    {
        DestroySprite(&gSprites[gTradeRuntime->pokePicSpriteIdxs[0]]);
        FreeSpriteOamMatrix(&gSprites[gTradeRuntime->pokePicSpriteIdxs[1]]);
        TradeMons(sTradeMenuCursorState[0], sTradeMenuCursorState[1] % 6);
        gTradeRuntime->linkData[0] = 0xabcd;
        gTradeRuntime->unk_00bd = 1;
        SetMainCallback2(CB2_WaitTradeComplete);
    }
    HandleLinkDataSend();
    HandleLinkDataReceive();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_WaitTradeComplete(void)
{
    u8 mpId = TradeGetMultiplayerId();
    HandleLinkDataReceive();
    if (mpId == 0 && gTradeRuntime->unk_009c == 1 && gTradeRuntime->unk_009d == 1)
    {
        gTradeRuntime->linkData[0] = 0xdcba;
        Trade_SendData(gTradeRuntime);
        gTradeRuntime->unk_009c = 2;
        gTradeRuntime->unk_009d = 2;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_SaveAndEndTrade(void)
{
    switch (gMain.state)
    {
        case 0:
            gTradeRuntime = &sTradeData009.unk_0f000;
            gMain.state ++;
            Text_EraseWindowRect(TRADE_WINDOW_B, 0, 0, 29, 19);
            StringExpandPlaceholders(gStringVar4, gOtherText_LinkStandby2);
            Text_InitWindowAndPrintText(TRADE_WINDOW_B, gStringVar4, gTradeRuntime->textWindowBaseTileNum, 2, 15);
            break;
        case 1:
            Link_SetSendBlockCallback();
            gMain.state = 100;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 100:
            if (++ gTradeRuntime->unk_00c0 > 180)
            {
                gMain.state = 101;
                gTradeRuntime->unk_00c0 = 0;
            }
            if (IsLinkTaskFinished())
            {
                gMain.state = 2;
            }
            break;
        case 101:
            if (IsLinkTaskFinished())
            {
                gMain.state = 2;
            }
            break;
        case 2:
            gMain.state = 50;
            Text_EraseWindowRect(TRADE_WINDOW_B, 0, 0, 29, 19);
            Text_InitWindowAndPrintText(TRADE_WINDOW_B, gSystemText_Saving, gTradeRuntime->textWindowBaseTileNum, 2, 15);
            break;
        case 50:
            SetSecretBase2Field_9_AndHideBG();
            IncrementGameStat(GAME_STAT_POKEMON_TRADES);
            TradeSave_Init();
            gMain.state ++;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 51:
            if (++ gTradeRuntime->unk_00c0 == 5)
            {
                gMain.state ++;
            }
            break;
        case 52:
            if (TradeSave_WriteSector())
            {
                ClearSecretBase2Field_9_2();
                gMain.state = 4;
            }
            else
            {
                gTradeRuntime->unk_00c0 = 0;
                gMain.state = 51;
            }
            break;
        case 4:
            TradeSave_ReplaceLastSector();
            gMain.state = 40;
            gTradeRuntime->unk_00c0 = 0;
            break;
        case 40:
            if (++ gTradeRuntime->unk_00c0 > 50)
            {
                gTradeRuntime->unk_00c0 = 0;
                gMain.state = 41;
            }
            break;
        case 41:
            Link_SetSendBlockCallback();
            gMain.state = 42;
            break;
        case 42:
            if (IsLinkTaskFinished())
            {
                TradeSave_SetLastSectorSignature();
                gSoftResetDisabled = FALSE;
                gMain.state = 5;
            }
            break;
        case 5:
            if (++ gTradeRuntime->unk_00c0 > 60)
            {
                gMain.state ++;
                Link_SetSendBlockCallback();
            }
            break;
        case 6:
            if (IsLinkTaskFinished())
            {
                BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                gMain.state ++;
            }
            break;
        case 7:
            if (!gPaletteFade.active)
            {
                FadeOutBGM(3);
                gMain.state ++;
            }
            break;
        case 8:
            if (IsBGMStopped() == TRUE)
            {
                SetCloseLinkCallback();
                gMain.state ++;
            }
            break;
        case 9:
            if (!gReceivedRemoteLinkPlayers)
            {
                SetMainCallback2(CB2_ReturnToTradeMenuAfterLinkTrade);
            }
            break;
    }
    if (!HasLinkErrorOccurred())
    {
        RunTasks();
    }
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_ReturnToTradeMenuAfterLinkTrade(void)
{
    if (!gPaletteFade.active)
        SetMainCallback2((CB2_StartCreateTradeMenu));
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void DoInGameTradeScene(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_InGameTrade, 10);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
}

static void Task_InGameTrade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_InitInGameTrade);
        gFieldCallback = HandleOverworldPlaySpecialMap;
        DestroyTask(taskId);
    }
}

static void CheckPartnersMonForRibbons(void)
{
    u8 i;
    u8 numRibbons = 0;
    for (i = 0; i < 12; i ++)
    {
        numRibbons += GetMonData(&gEnemyParty[sTradeMenuCursorState[1] % 6], MON_DATA_CHAMPION_RIBBON + i);
    }
    if (numRibbons != 0)
        FlagSet(FLAG_SYS_RIBBON_GET);
}

void LoadTradeAnimGfx(void)
{
    LZDecompressVram(gBattleTextboxTiles, (void *)VRAM);
    LZDecompressWram(gBattleTextboxTilemap, gSharedMem);
    DmaCopy16Defvars(3, gSharedMem, BG_SCREEN_ADDR(5), 0x500);
    LoadCompressedPalette(gBattleTextboxPalette, 0, 32);
    REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_SCREENBASE(5);
}

#include "data/trade.h"
