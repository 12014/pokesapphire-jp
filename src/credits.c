#include "global.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "hall_of_fame.h"
#include "intro_credits_graphics.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "random.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/species.h"
#include "starter_choose.h"
#include "task.h"
#include "trig.h"
#include "ewram.h"

enum
{
    PAGE_TITLE = 0,
    PAGE_DIRECTOR = 1,
    PAGE_BATTLE_SYSTEM_PROGRAMMER = 5,
    PAGE_MAIN_GRAHPICS_DESIGNER = 9,
    PAGE_MUSIC_COMPOSITION = 15,
    PAGE_GAME_DESIGNERS_3 = 19,
    PAGE_SCRIPT_DESIGNERS = 22,
    PAGE_MAP_DATA_DESIGNERS = 24,
    PAGE_SPECIAL_THANKS_1 = 30,
    PAGE_SPECIAL_THANKS_3 = 32,
    PAGE_COORDINATORS = 34,
    PAGE_EXECUTIVE_PRODUCERS_2 = 39,
    PAGE_COUNT = 42
};

#define POKEMON_TILE_COUNT 60
#define CREDITS_MON_SLIDE_COUNT 56
#define LAST_PAGE (PAGE_EXECUTIVE_PRODUCERS_2)
#define UNK_DEFINE_45 (0x45)
#define UNK_DEFINE_82 (0xAC)
#define UNK_DEF_1F3 (499)

#define COLOR_DARK_GREEN 0x1967
#define COLOR_LIGHT_GREEN 0x328D

enum
{
    TDA_0 = 0,
    TDA_TASK_C_ID = 1,
    TDA_TASK_E_ID = 2,
    TDA_TASK_D_ID = 3,
    TDA_4 = 4,
    TDA_PLAYER_CYCLIST = 5,
    TDA_RIVAL_CYCLIST = 6,
    TDA_7 = 7, // Has something to do with the bike scene
    TDA_11 = 11, // Gets set depending on whether the bike or the grass scene should be shown
    TDA_12 = 12,
    TDA_13 = 13,
    TDA_14 = 14,
    TDA_TASK_B_ID = 15,

    // Appears to be responsible for text
    TDB_0 = 0,
    TDB_TASK_A_ID = 1,
    TDB_CURRENT_PAGE = 2,
    TDB_3 = 3,

    TDC_0 = 0,
    TDC_1 = 1,
    TDC_2 = 2,
    TDC_3 = 3,
    TDC_4 = 4,
    TDC_5 = 5,

    TDD_STATE = 0,
    TDD_TASK_A_ID = 1,
    TDD_2 = 2,
    TDD_3 = 3,

    TDE_0 = 0,
    TDE_1 = 1,
    TDE_TASK_A_ID = 2,
};


struct CreditsData
{
    u16 monToShow[POKEMON_TILE_COUNT]; // List of Pokemon species ids that will show during the credits
    u16 imgCounter; //how many mon images have been shown
    u16 nextImgPos; //if the next image spawns left/center/right
    u16 numMonToShow; //number of pokemon to show, always CREDITS_MON_SLIDE_COUNT after determine function
    u16 caughtMonIds[NATIONAL_DEX_COUNT]; //temporary location to hold a condensed array of all caught pokemon
    u16 numCaughtMon; //count of filled spaces in caughtMonIds
    u16 currShownMon; //index into monToShow
    u16 unused[7];
};



#define LINES_PER_PAGE 5

struct CreditsEntry
{
    u8 var_0;
    const u8 *text;
};

extern struct SpriteTemplate gCreatingSpriteTemplate;
extern u16 gCreditsScrollingBgYOffset;
extern s16 gCreditsSceneryYOffset;
extern s16 gIntroCredits_MovingSceneryState;

static EWRAM_DATA s16 sCreditsUnusedWork = 0;
static EWRAM_DATA u16 sSavedTaskId = 0;
EWRAM_DATA u8 gHasHallOfFameRecords = 0;
static EWRAM_DATA u8 sUsedSpeedUp = 0;

extern u8 gReservedSpritePaletteCount;
extern void *gSpecialMonPicBuffers[];

// Credits pages retained as typed data tables.
const u16 gCreditsPalette1[] = INCBIN_U16("graphics/credits/palette_1.gbapal");
const u8 gCreditsAmpersandGfx[] = INCBIN_U8("graphics/credits/ampersand.4bpp");
const u8 gCreditsCopyrightEnd_Gfx[] = INCBIN_U8("graphics/credits/copyright_end.4bpp.lz");

const u8 sTheEnd_LetterMap_T[] =
{
    0,    1, 0,
    0xFF, 1, 0xFF,
    0xFF, 1, 0xFF,
    0xFF, 1, 0xFF,
    0xFF, 1, 0xFF,
};

const u8 sTheEnd_LetterMap_H[] =
{
    1, 0xFF, 1,
    1, 0xFF, 1,
    1, 2,    1,
    1, 0xFF, 1,
    1, 0xFF, 1,
};

const u8 sTheEnd_LetterMap_E[] =
{
    1, 0, 0,
    1, 0xFF, 0xFF,
    1, 2,    2,
    1, 0xFF, 0xFF,
    1, 0x80, 0x80,
};

const u8 sTheEnd_LetterMap_N[] =
{
    1, 3, 1,
    1, 4, 1,
    1, 5, 1,
    1, 0xC4, 1,
    1, 0xC3, 1,
};

const u8 sTheEnd_LetterMap_D[] =
{
    1, 6, 7,
    1, 8, 9,
    1, 0xFF, 1,
    1, 0x88, 0x89,
    1, 0x86, 0x87,
};

const u8 sCreditsText000[] = _("");
#ifdef SAPPHIRE
const u8 sCreditsText001[] = _("{PALETTE 0x09}ポケットモンスター　サファイア");
#else
const u8 sCreditsText001[] = _("{PALETTE 0x09}ポケットモンスター　ルビー");
#endif
const u8 sCreditsText002[] = _("{PALETTE 0x09}スタッフリスト");
const u8 sCreditsText003[] = _("{PALETTE 0x09}エグゼクティブ　ディレクター");
const u8 sCreditsText004[] = _("{PALETTE 0x09}ディレクター");
const u8 sCreditsText005[] = _("{PALETTE 0x09}アート　ディレクター");
const u8 sCreditsText006[] = _("{PALETTE 0x09}バトル　ディレクター");
const u8 sCreditsText007[] = _("{PALETTE 0x09}メイン　プログラム");
const u8 sCreditsText008[] = _("{PALETTE 0x09}バトル　システム　プログラム");
const u8 sCreditsText009[] = _("{PALETTE 0x09}フィールド　システム　プログラム");
const u8 sCreditsText010[] = _("{PALETTE 0x09}プログラム");
const u8 sCreditsText011[] = _("{PALETTE 0x09}メイン　グラフィック　デザイン");
const u8 sCreditsText012[] = _("{PALETTE 0x09}ポケモン　&　グラフィック　デザイン");
const u8 sCreditsText013[] = _("{PALETTE 0x09}ポケモン　デザイン");
const u8 sCreditsText014[] = _("{PALETTE 0x09}おんがく");
const u8 sCreditsText015[] = _("{PALETTE 0x09}サウンド　エフェクト　&　ポケモン　ボイス");
const u8 sCreditsText016[] = _("{PALETTE 0x09}ゲーム　デザイン");
const u8 sCreditsText017[] = _("{PALETTE 0x09}シナリオプロット");
const u8 sCreditsText018[] = _("{PALETTE 0x09}シナリオ");
const u8 sCreditsText019[] = _("{PALETTE 0x09}スクリプト　せってい");
const u8 sCreditsText020[] = _("{PALETTE 0x09}マップ　デザイン");
const u8 sCreditsText021[] = _("{PALETTE 0x09}マップデータ　せってい");
const u8 sCreditsText022[] = _("{PALETTE 0x09}パラメーター　せってい");
const u8 sCreditsText023[] = _("{PALETTE 0x09}ずかん　テキスト");
const u8 sCreditsText024[] = _("{PALETTE 0x09}かんきょう　&　ツール　プログラム");
const u8 sCreditsText025[] = _("{PALETTE 0x09}デバッグプレイ");
const u8 sCreditsText026[] = _("{PALETTE 0x09}スペシャルサンクス");
const u8 sCreditsText027[] = _("{PALETTE 0x09}コーディネーター");
const u8 sCreditsText028[] = _("{PALETTE 0x09}プロデューサー");
const u8 sCreditsText029[] = _("{PALETTE 0x09}エグゼクティブ　プロデューサー");
const u8 sCreditsText030[] = _("{PALETTE 0x09}じょうほう　かんり");
const u8 sCreditsText031[] = _("{PALETTE 0x09}ファンクション　マネージャー");
const u8 sCreditsText032[] = _("{PALETTE 0x09}てんじ　かんしゅう");
const u8 sCreditsText033[] = _("たじり　さとし");
const u8 sCreditsText034[] = _("ますだ　じゅんいち");
const u8 sCreditsText035[] = _("すぎもり　けん");
const u8 sCreditsText036[] = _("もりもと　しげき");
const u8 sCreditsText037[] = _("わたなべ　てつや");
const u8 sCreditsText038[] = _("そがべ　ひさし");
const u8 sCreditsText039[] = _("たまだ　そうすけ");
const u8 sCreditsText040[] = _("もり　あきと");
const u8 sCreditsText041[] = _("かがや　けいた");
const u8 sCreditsText042[] = _("まつだ　よしのり");
const u8 sCreditsText043[] = _("なかむら　ひろゆき");
const u8 sCreditsText044[] = _("たや　まさお");
const u8 sCreditsText045[] = _("のはら　さとし");
const u8 sCreditsText046[] = _("おおた　ともみち");
const u8 sCreditsText047[] = _("いわさわ　みゆき");
const u8 sCreditsText048[] = _("おおた　たけのり");
const u8 sCreditsText049[] = _("よしだ　ひろのぶ");
const u8 sCreditsText050[] = _("ふじわら　もとふみ");
const u8 sCreditsText051[] = _("おおた　さとし");
const u8 sCreditsText052[] = _("いわした　あすか");
const u8 sCreditsText053[] = _("とみた　あいみ");
const u8 sCreditsText054[] = _("うんの　たかお");
const u8 sCreditsText055[] = _("えお　かなこ");
const u8 sCreditsText056[] = _("おくたに　じゅん");
const u8 sCreditsText057[] = _("にしだ　あつこ");
const u8 sCreditsText058[] = _("さいとう　むねお");
const u8 sCreditsText059[] = _("よしかわ　れな");
const u8 sCreditsText060[] = _("いちのせ　ごう");
const u8 sCreditsText061[] = _("あおき　もりかず");
const u8 sCreditsText062[] = _("にしの　こうじ");
const u8 sCreditsText063[] = _("まつしま　けんじ");
const u8 sCreditsText064[] = _("おおた　てつじ");
const u8 sCreditsText065[] = _("さとう　ひとみ");
const u8 sCreditsText066[] = _("かわちまる　たけし");
const u8 sCreditsText067[] = _("しもやまだ　てるゆき");
const u8 sCreditsText068[] = _("おおもり　しげる");
const u8 sCreditsText069[] = _("たかはし　ただし");
const u8 sCreditsText070[] = _("まつみや　としのぶ");
const u8 sCreditsText071[] = _("とみさわ　あきひと");
const u8 sCreditsText072[] = _("えのもと　ひろき");
const u8 sCreditsText073[] = _("てらだ　かずゆき");
const u8 sCreditsText074[] = _("さくらい　ゆうり");
const u8 sCreditsText075[] = _("さがわ　ひろみ");
const u8 sCreditsText076[] = _("とみなが　けんじ");
const u8 sCreditsText077[] = _("たじり　よしお");
const u8 sCreditsText078[] = _("ささき　ていこ");
const u8 sCreditsText079[] = _("はまの　さちこ");
const u8 sCreditsText080[] = _("まつみや　ちえ");
const u8 sCreditsText081[] = _("しのざき　あきこ");
const u8 sCreditsText082[] = _("ふじい　あつこ");
const u8 sCreditsText083[] = _("スーパーマリオクラブ");
const u8 sCreditsText084[] = _("ただ　あつし");
const u8 sCreditsText085[] = _("おおにし　たかひろ");
const u8 sCreditsText086[] = _("おかむら　のりひで");
const u8 sCreditsText087[] = _("なかむら　ひろき");
const u8 sCreditsText088[] = _("うえすぎ　ひろゆき");
const u8 sCreditsText089[] = _("むらかわ　てるき");
const u8 sCreditsText090[] = _("きなし　あきら");
const u8 sCreditsText091[] = _("たきざわ　みちこ");
const u8 sCreditsText092[] = _("たかだ　まきこ");
const u8 sCreditsText093[] = _("こんどう　たかなお");
const u8 sCreditsText094[] = _("ましま　あい");
const u8 sCreditsText095[] = _("のもと　がくじ");
const u8 sCreditsText096[] = _("いずし　たけひろ");
const u8 sCreditsText097[] = _("やまがみ　ひとし");
const u8 sCreditsText098[] = _("わたなべ　きょうこ");
const u8 sCreditsText099[] = _("なかの　たかお");
const u8 sCreditsText100[] = _("じんない　ひろゆき");
const u8 sCreditsText101[] = _("つる　ひろあき");
const u8 sCreditsText102[] = _("いしはら　つねかず");
const u8 sCreditsText103[] = _("いわた　さとる");
const u8 sCreditsText104[] = _("すやま　かずや");
const u8 sCreditsText105[] = _("みつはら　さとし");
const u8 sCreditsText106[] = _("にっぽんてんじとしょかん");
const u8 sCreditsText107[] = _("こむら　ともたか");
const u8 sCreditsText108[] = _("おおはし　みきこ");

const struct CreditsEntry sCreditsEntry000 =
    { .var_0 = 0, .text = sCreditsText000 };

#ifdef SAPPHIRE
const struct CreditsEntry sCreditsEntry001 =
    { .var_0 = 7, .text = sCreditsText001 };
#else
const struct CreditsEntry sCreditsEntry001 =
    { .var_0 = 8, .text = sCreditsText001 };
#endif

const struct CreditsEntry sCreditsEntry002 =
    { .var_0 = 11, .text = sCreditsText002 };

const struct CreditsEntry sCreditsEntry003 =
    { .var_0 = 8, .text = sCreditsText003 };

const struct CreditsEntry sCreditsEntry004 =
    { .var_0 = 12, .text = sCreditsText004 };

const struct CreditsEntry sCreditsEntry005 =
    { .var_0 = 10, .text = sCreditsText005 };

const struct CreditsEntry sCreditsEntry006 =
    { .var_0 = 10, .text = sCreditsText006 };

const struct CreditsEntry sCreditsEntry007 =
    { .var_0 = 10, .text = sCreditsText007 };

const struct CreditsEntry sCreditsEntry008 =
    { .var_0 = 8, .text = sCreditsText008 };

const struct CreditsEntry sCreditsEntry009 =
    { .var_0 = 7, .text = sCreditsText009 };

const struct CreditsEntry sCreditsEntry010 =
    { .var_0 = 12, .text = sCreditsText010 };

const struct CreditsEntry sCreditsEntry011 =
    { .var_0 = 7, .text = sCreditsText011 };

const struct CreditsEntry sCreditsEntry012 =
    { .var_0 = 6, .text = sCreditsText012 };

const struct CreditsEntry sCreditsEntry013 =
    { .var_0 = 10, .text = sCreditsText013 };

const struct CreditsEntry sCreditsEntry014 =
    { .var_0 = 13, .text = sCreditsText014 };

const struct CreditsEntry sCreditsEntry015 =
    { .var_0 = 4, .text = sCreditsText015 };

const struct CreditsEntry sCreditsEntry016 =
    { .var_0 = 11, .text = sCreditsText016 };

const struct CreditsEntry sCreditsEntry017 =
    { .var_0 = 11, .text = sCreditsText017 };

const struct CreditsEntry sCreditsEntry018 =
    { .var_0 = 13, .text = sCreditsText018 };

const struct CreditsEntry sCreditsEntry019 =
    { .var_0 = 10, .text = sCreditsText019 };

const struct CreditsEntry sCreditsEntry020 =
    { .var_0 = 11, .text = sCreditsText020 };

const struct CreditsEntry sCreditsEntry021 =
    { .var_0 = 9, .text = sCreditsText021 };

const struct CreditsEntry sCreditsEntry022 =
    { .var_0 = 9, .text = sCreditsText022 };

const struct CreditsEntry sCreditsEntry023 =
    { .var_0 = 11, .text = sCreditsText023 };

const struct CreditsEntry sCreditsEntry024 =
    { .var_0 = 6, .text = sCreditsText024 };

const struct CreditsEntry sCreditsEntry025 =
    { .var_0 = 11, .text = sCreditsText025 };

const struct CreditsEntry sCreditsEntry026 =
    { .var_0 = 10, .text = sCreditsText026 };

const struct CreditsEntry sCreditsEntry027 =
    { .var_0 = 11, .text = sCreditsText027 };

const struct CreditsEntry sCreditsEntry028 =
    { .var_0 = 11, .text = sCreditsText028 };

const struct CreditsEntry sCreditsEntry029 =
    { .var_0 = 7, .text = sCreditsText029 };

const struct CreditsEntry sCreditsEntry030 =
    { .var_0 = 10, .text = sCreditsText030 };

const struct CreditsEntry sCreditsEntry031 =
    { .var_0 = 8, .text = sCreditsText031 };

const struct CreditsEntry sCreditsEntry032 =
    { .var_0 = 10, .text = sCreditsText032 };

const struct CreditsEntry sCreditsEntry033 =
    { .var_0 = 11, .text = sCreditsText033 };

const struct CreditsEntry sCreditsEntry034 =
    { .var_0 = 11, .text = sCreditsText034 };

const struct CreditsEntry sCreditsEntry035 =
    { .var_0 = 11, .text = sCreditsText035 };

const struct CreditsEntry sCreditsEntry036 =
    { .var_0 = 11, .text = sCreditsText036 };

const struct CreditsEntry sCreditsEntry037 =
    { .var_0 = 11, .text = sCreditsText037 };

const struct CreditsEntry sCreditsEntry038 =
    { .var_0 = 11, .text = sCreditsText038 };

const struct CreditsEntry sCreditsEntry039 =
    { .var_0 = 11, .text = sCreditsText039 };

const struct CreditsEntry sCreditsEntry040 =
    { .var_0 = 11, .text = sCreditsText040 };

const struct CreditsEntry sCreditsEntry041 =
    { .var_0 = 11, .text = sCreditsText041 };

const struct CreditsEntry sCreditsEntry042 =
    { .var_0 = 11, .text = sCreditsText042 };

const struct CreditsEntry sCreditsEntry043 =
    { .var_0 = 11, .text = sCreditsText043 };

const struct CreditsEntry sCreditsEntry044 =
    { .var_0 = 11, .text = sCreditsText044 };

const struct CreditsEntry sCreditsEntry045 =
    { .var_0 = 11, .text = sCreditsText045 };

const struct CreditsEntry sCreditsEntry046 =
    { .var_0 = 11, .text = sCreditsText046 };

const struct CreditsEntry sCreditsEntry047 =
    { .var_0 = 11, .text = sCreditsText047 };

const struct CreditsEntry sCreditsEntry048 =
    { .var_0 = 11, .text = sCreditsText048 };

const struct CreditsEntry sCreditsEntry049 =
    { .var_0 = 11, .text = sCreditsText049 };

const struct CreditsEntry sCreditsEntry050 =
    { .var_0 = 11, .text = sCreditsText050 };

const struct CreditsEntry sCreditsEntry051 =
    { .var_0 = 11, .text = sCreditsText051 };

const struct CreditsEntry sCreditsEntry052 =
    { .var_0 = 11, .text = sCreditsText052 };

const struct CreditsEntry sCreditsEntry053 =
    { .var_0 = 11, .text = sCreditsText053 };

const struct CreditsEntry sCreditsEntry054 =
    { .var_0 = 11, .text = sCreditsText054 };

const struct CreditsEntry sCreditsEntry055 =
    { .var_0 = 11, .text = sCreditsText055 };

const struct CreditsEntry sCreditsEntry056 =
    { .var_0 = 11, .text = sCreditsText056 };

const struct CreditsEntry sCreditsEntry057 =
    { .var_0 = 11, .text = sCreditsText057 };

const struct CreditsEntry sCreditsEntry058 =
    { .var_0 = 11, .text = sCreditsText058 };

const struct CreditsEntry sCreditsEntry059 =
    { .var_0 = 11, .text = sCreditsText059 };

const struct CreditsEntry sCreditsEntry060 =
    { .var_0 = 11, .text = sCreditsText060 };

const struct CreditsEntry sCreditsEntry061 =
    { .var_0 = 11, .text = sCreditsText061 };

const struct CreditsEntry sCreditsEntry062 =
    { .var_0 = 11, .text = sCreditsText062 };

const struct CreditsEntry sCreditsEntry063 =
    { .var_0 = 11, .text = sCreditsText063 };

const struct CreditsEntry sCreditsEntry064 =
    { .var_0 = 11, .text = sCreditsText064 };

const struct CreditsEntry sCreditsEntry065 =
    { .var_0 = 11, .text = sCreditsText065 };

const struct CreditsEntry sCreditsEntry066 =
    { .var_0 = 11, .text = sCreditsText066 };

const struct CreditsEntry sCreditsEntry067 =
    { .var_0 = 11, .text = sCreditsText067 };

const struct CreditsEntry sCreditsEntry068 =
    { .var_0 = 11, .text = sCreditsText068 };

const struct CreditsEntry sCreditsEntry069 =
    { .var_0 = 11, .text = sCreditsText069 };

const struct CreditsEntry sCreditsEntry070 =
    { .var_0 = 11, .text = sCreditsText070 };

const struct CreditsEntry sCreditsEntry071 =
    { .var_0 = 11, .text = sCreditsText071 };

const struct CreditsEntry sCreditsEntry072 =
    { .var_0 = 11, .text = sCreditsText072 };

const struct CreditsEntry sCreditsEntry073 =
    { .var_0 = 11, .text = sCreditsText073 };

const struct CreditsEntry sCreditsEntry074 =
    { .var_0 = 11, .text = sCreditsText074 };

const struct CreditsEntry sCreditsEntry075 =
    { .var_0 = 11, .text = sCreditsText075 };

const struct CreditsEntry sCreditsEntry076 =
    { .var_0 = 11, .text = sCreditsText076 };

const struct CreditsEntry sCreditsEntry077 =
    { .var_0 = 11, .text = sCreditsText077 };

const struct CreditsEntry sCreditsEntry078 =
    { .var_0 = 11, .text = sCreditsText078 };

const struct CreditsEntry sCreditsEntry079 =
    { .var_0 = 11, .text = sCreditsText079 };

const struct CreditsEntry sCreditsEntry080 =
    { .var_0 = 11, .text = sCreditsText080 };

const struct CreditsEntry sCreditsEntry081 =
    { .var_0 = 11, .text = sCreditsText081 };

const struct CreditsEntry sCreditsEntry082 =
    { .var_0 = 11, .text = sCreditsText082 };

const struct CreditsEntry sCreditsEntry083 =
    { .var_0 = 11, .text = sCreditsText083 };

const struct CreditsEntry sCreditsEntry084 =
    { .var_0 = 11, .text = sCreditsText084 };

const struct CreditsEntry sCreditsEntry085 =
    { .var_0 = 11, .text = sCreditsText085 };

const struct CreditsEntry sCreditsEntry086 =
    { .var_0 = 11, .text = sCreditsText086 };

const struct CreditsEntry sCreditsEntry087 =
    { .var_0 = 11, .text = sCreditsText087 };

const struct CreditsEntry sCreditsEntry088 =
    { .var_0 = 11, .text = sCreditsText088 };

const struct CreditsEntry sCreditsEntry089 =
    { .var_0 = 11, .text = sCreditsText089 };

const struct CreditsEntry sCreditsEntry090 =
    { .var_0 = 11, .text = sCreditsText090 };

const struct CreditsEntry sCreditsEntry091 =
    { .var_0 = 11, .text = sCreditsText091 };

const struct CreditsEntry sCreditsEntry092 =
    { .var_0 = 11, .text = sCreditsText092 };

const struct CreditsEntry sCreditsEntry093 =
    { .var_0 = 11, .text = sCreditsText093 };

const struct CreditsEntry sCreditsEntry094 =
    { .var_0 = 11, .text = sCreditsText094 };

const struct CreditsEntry sCreditsEntry095 =
    { .var_0 = 11, .text = sCreditsText095 };

const struct CreditsEntry sCreditsEntry096 =
    { .var_0 = 11, .text = sCreditsText096 };

const struct CreditsEntry sCreditsEntry097 =
    { .var_0 = 11, .text = sCreditsText097 };

const struct CreditsEntry sCreditsEntry098 =
    { .var_0 = 11, .text = sCreditsText098 };

const struct CreditsEntry sCreditsEntry099 =
    { .var_0 = 11, .text = sCreditsText099 };

const struct CreditsEntry sCreditsEntry100 =
    { .var_0 = 11, .text = sCreditsText100 };

const struct CreditsEntry sCreditsEntry101 =
    { .var_0 = 11, .text = sCreditsText101 };

const struct CreditsEntry sCreditsEntry102 =
    { .var_0 = 11, .text = sCreditsText102 };

const struct CreditsEntry sCreditsEntry103 =
    { .var_0 = 11, .text = sCreditsText103 };

const struct CreditsEntry sCreditsEntry104 =
    { .var_0 = 11, .text = sCreditsText104 };

const struct CreditsEntry sCreditsEntry105 =
    { .var_0 = 11, .text = sCreditsText105 };

const struct CreditsEntry sCreditsEntry106 =
    { .var_0 = 9, .text = sCreditsText106 };

const struct CreditsEntry sCreditsEntry107 =
    { .var_0 = 11, .text = sCreditsText107 };

const struct CreditsEntry sCreditsEntry108 =
    { .var_0 = 11, .text = sCreditsText108 };

const struct CreditsEntry *const sCreditsEntryPointerTable[][LINES_PER_PAGE] =
{
    // Page 0.
    { &sCreditsEntry000, &sCreditsEntry001, &sCreditsEntry002, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 1.
    { &sCreditsEntry000, &sCreditsEntry004, &sCreditsEntry034, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 2.
    { &sCreditsEntry000, &sCreditsEntry005, &sCreditsEntry035, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 3.
    { &sCreditsEntry000, &sCreditsEntry006, &sCreditsEntry036, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 4.
    { &sCreditsEntry000, &sCreditsEntry007, &sCreditsEntry037, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 5.
    { &sCreditsEntry008, &sCreditsEntry038, &sCreditsEntry009, &sCreditsEntry039, &sCreditsEntry000 },
    // Page 6.
    { &sCreditsEntry010, &sCreditsEntry040, &sCreditsEntry041, &sCreditsEntry042, &sCreditsEntry000 },
    // Page 7.
    { &sCreditsEntry010, &sCreditsEntry043, &sCreditsEntry044, &sCreditsEntry045, &sCreditsEntry000 },
    // Page 8.
    { &sCreditsEntry010, &sCreditsEntry046, &sCreditsEntry047, &sCreditsEntry048, &sCreditsEntry000 },
    // Page 9.
    { &sCreditsEntry000, &sCreditsEntry011, &sCreditsEntry049, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 10.
    { &sCreditsEntry012, &sCreditsEntry035, &sCreditsEntry049, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 11.
    { &sCreditsEntry012, &sCreditsEntry050, &sCreditsEntry051, &sCreditsEntry052, &sCreditsEntry000 },
    // Page 12.
    { &sCreditsEntry012, &sCreditsEntry053, &sCreditsEntry054, &sCreditsEntry055, &sCreditsEntry000 },
    // Page 13.
    { &sCreditsEntry013, &sCreditsEntry036, &sCreditsEntry056, &sCreditsEntry057, &sCreditsEntry000 },
    // Page 14.
    { &sCreditsEntry013, &sCreditsEntry058, &sCreditsEntry059, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 15.
    { &sCreditsEntry014, &sCreditsEntry060, &sCreditsEntry061, &sCreditsEntry034, &sCreditsEntry000 },
    // Page 16.
    { &sCreditsEntry000, &sCreditsEntry015, &sCreditsEntry061, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 17.
    { &sCreditsEntry016, &sCreditsEntry034, &sCreditsEntry036, &sCreditsEntry062, &sCreditsEntry000 },
    // Page 18.
    { &sCreditsEntry016, &sCreditsEntry063, &sCreditsEntry064, &sCreditsEntry065, &sCreditsEntry066 },
    // Page 19.
    { &sCreditsEntry016, &sCreditsEntry067, &sCreditsEntry068, &sCreditsEntry069, &sCreditsEntry000 },
    // Page 20.
    { &sCreditsEntry017, &sCreditsEntry034, &sCreditsEntry071, &sCreditsEntry062, &sCreditsEntry000 },
    // Page 21.
    { &sCreditsEntry018, &sCreditsEntry070, &sCreditsEntry071, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 22.
    { &sCreditsEntry019, &sCreditsEntry045, &sCreditsEntry064, &sCreditsEntry046, &sCreditsEntry000 },
    // Page 23.
    { &sCreditsEntry020, &sCreditsEntry068, &sCreditsEntry064, &sCreditsEntry062, &sCreditsEntry000 },
    // Page 24.
    { &sCreditsEntry021, &sCreditsEntry064, &sCreditsEntry069, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 25.
    { &sCreditsEntry022, &sCreditsEntry062, &sCreditsEntry036, &sCreditsEntry064, &sCreditsEntry067 },
    // Page 26.
    { &sCreditsEntry000, &sCreditsEntry023, &sCreditsEntry063, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 27.
    { &sCreditsEntry024, &sCreditsEntry038, &sCreditsEntry039, &sCreditsEntry043, &sCreditsEntry040 },
    // Page 28.
    { &sCreditsEntry025, &sCreditsEntry083, &sCreditsEntry084, &sCreditsEntry085, &sCreditsEntry086 },
    // Page 29.
    { &sCreditsEntry026, &sCreditsEntry076, &sCreditsEntry077, &sCreditsEntry078, &sCreditsEntry000 },
    // Page 30.
    { &sCreditsEntry026, &sCreditsEntry079, &sCreditsEntry080, &sCreditsEntry081, &sCreditsEntry082 },
    // Page 31.
    { &sCreditsEntry026, &sCreditsEntry087, &sCreditsEntry088, &sCreditsEntry089, &sCreditsEntry090 },
    // Page 32.
    { &sCreditsEntry026, &sCreditsEntry104, &sCreditsEntry105, &sCreditsEntry107, &sCreditsEntry108 },
    // Page 33.
    { &sCreditsEntry026, &sCreditsEntry091, &sCreditsEntry092, &sCreditsEntry093, &sCreditsEntry094 },
    // Page 34.
    { &sCreditsEntry000, &sCreditsEntry032, &sCreditsEntry106, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 35.
    { &sCreditsEntry030, &sCreditsEntry072, &sCreditsEntry073, &sCreditsEntry074, &sCreditsEntry075 },
    // Page 36.
    { &sCreditsEntry027, &sCreditsEntry098, &sCreditsEntry099, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 37.
    { &sCreditsEntry031, &sCreditsEntry097, &sCreditsEntry095, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 38.
    { &sCreditsEntry028, &sCreditsEntry100, &sCreditsEntry096, &sCreditsEntry101, &sCreditsEntry000 },
    // Page 39.
    { &sCreditsEntry000, &sCreditsEntry003, &sCreditsEntry033, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 40.
    { &sCreditsEntry000, &sCreditsEntry029, &sCreditsEntry103, &sCreditsEntry000, &sCreditsEntry000 },
    // Page 41.
    { &sCreditsEntry000, &sCreditsEntry029, &sCreditsEntry102, &sCreditsEntry000, &sCreditsEntry000 },
};

void SpriteCB_CreditsMonBg(struct Sprite *sprite);

extern const struct CreditsEntry *const sCreditsEntryPointerTable[][LINES_PER_PAGE];

const u8 sMonSpritePos[][2] =
{
    {104, 36},
    {120, 36},
    {136, 36},
};

static const union AnimCmd sCreditsAnimFrame000[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_FRAME(192, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sCreditsAnimFrame001[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sCreditsAnimFrame002[] =
{
    ANIMCMD_FRAME(256, 4),
    ANIMCMD_FRAME(320, 4),
    ANIMCMD_FRAME(384, 4),
    ANIMCMD_END,
};

static const union AnimCmd sCreditsAnimFrame003[] =
{
    ANIMCMD_FRAME(384, 30),
    ANIMCMD_FRAME(320, 30),
    ANIMCMD_FRAME(256, 30),
    ANIMCMD_FRAME(256, 30),
    ANIMCMD_END,
};

static const union AnimCmd *const sCreditsAnimTable000[] =
{
    sCreditsAnimFrame000,
    sCreditsAnimFrame001,
    sCreditsAnimFrame002,
    sCreditsAnimFrame003,
};

static const union AnimCmd sCreditsAnimFrame004[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_FRAME(192, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sCreditsAnimFrame005[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sCreditsAnimFrame006[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sCreditsAnimTable001[] =
{
    sCreditsAnimFrame004,
    sCreditsAnimFrame005,
    sCreditsAnimFrame006,
};

static const struct SpriteSheet sCreditsPokemonSpriteSheet[] = {{gDecompressionBuffer, 0x1800, 1001}, {0}};
static const struct SpritePalette sCreditsPokemonSpritePalette[] = {{(u16 *)(gDecompressionBuffer + 0x1800), 1001}, {0}};

static const struct OamData sCreditsOam000 =
{
    .y = 160,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sCreditsAnimFrame007[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};

static const union AnimCmd sCreditsAnimFrame008[] =
{
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_END,
};

static const union AnimCmd sCreditsAnimFrame009[] =
{
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_END,
};

static const union AnimCmd *const sCreditsAnimTable002[] =
{
    sCreditsAnimFrame007,
    sCreditsAnimFrame008,
    sCreditsAnimFrame009,
};

static const struct SpriteTemplate sCreditsSpriteTemplate000 =
{
    .tileTag = 1001,
    .paletteTag = 1001,
    .oam = &sCreditsOam000,
    .anims = sCreditsAnimTable002,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CreditsMonBg,
};

extern u16 gIntroCopyright_Pal[16];

static void Task_WaitPaletteFade(u8 taskIdA);
static void Task_CreditsMain(u8 taskIdA);
static void Task_ReadyBikeScene(u8 taskIdA);
static void Task_SetBikeScene(u8 taskIdA);
static void Task_ReadyShowMons(u8 taskIdA);
static void Task_LoadShowMons(u8 taskIdA);
static void Task_CreditsTheEnd1(u8 taskIdA);
static void Task_CreditsTheEnd2(u8 taskIdA);
static void Task_CreditsTheEnd3(u8 taskIdA);
static void Task_CreditsTheEnd4(u8 taskIdA);
static void Task_CreditsTheEnd5(u8 taskIdA);
static void Task_CreditsTheEnd6(u8 taskIdA);
static void Task_CreditsSoftReset(u8 taskIdA);
static void ResetGpuAndVram(void);
static void Task_UpdatePage(u8 taskIdB);
static u8 CheckChangeScene(u8 page, u8 taskIdA);
static void Task_ShowMons(u8 taskIdD);
static bool8 LoadBikeScene(u8 data, u8 taskIdA);
static void ResetCreditsTasks(u8 taskIdA);
static void LoadTheEndScreen(u16, u16, u16);
static void DrawTheEnd(u16 arg0, u16 palette);
static void SpriteCB_Player(struct Sprite *sprite);
static void SpriteCB_Rival(struct Sprite *sprite);
u8 CreateCreditsMonSprite(u16 species, u16 x, u16 y, u16 position);
static void DeterminePokemonToShow(void);

static void VBlankCB_Credits(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Credits(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();

    if (JOY_HELD(B_BUTTON)
     && gHasHallOfFameRecords != 0
     && gTasks[sSavedTaskId].func == Task_CreditsMain)
    {
        VBlankCB_Credits();
        RunTasks();
        AnimateSprites();
        BuildOamBuffer();
        UpdatePaletteFade();
        sUsedSpeedUp = 1;
    }
}

void CB2_StartCreditsSequence(void)
{
    u8 taskIdA;
    u8 taskIdB;
    u16 savedIme;

    ResetGpuAndVram();
    SetVBlankCallback(NULL);
    ResetPaletteFade();
    ResetTasks();

    taskIdA = CreateTask(Task_WaitPaletteFade, 0);

    gTasks[taskIdA].data[TDA_4] = 0;
    gTasks[taskIdA].data[TDA_7] = 0;
    gTasks[taskIdA].data[TDA_11] = 0;
    gTasks[taskIdA].data[TDA_13] = 1;

    while (TRUE)
    {
        if (LoadBikeScene(0, taskIdA))
            break;
    }

    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_0] = 40;

    Text_LoadWindowTemplate(52);
    InitMenuWindow(52);
    LoadPalette(&gCreditsPalette1, 0x80, sizeof(gCreditsPalette1));

    CpuCopy16(&gCreditsAmpersandGfx, (void *)(VRAM + 0xBEE0), sizeof(gCreditsAmpersandGfx));

    REG_BG0VOFS = 0xFFFC;

    taskIdB = CreateTask(Task_UpdatePage, 0);

    gTasks[taskIdB].data[TDB_TASK_A_ID] = taskIdA;

    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;


    SetVBlankCallback(VBlankCB_Credits);
    m4aSongNumStart(MUS_CREDITS);
    SetMainCallback2(CB2_Credits);
    sUsedSpeedUp = 0;

    {
        struct CreditsData *creditsData = &sCreditsData;

        DeterminePokemonToShow();
        creditsData->imgCounter = 0;
        creditsData->nextImgPos = 0;
    }

    sSavedTaskId = taskIdA;
}

static void Task_WaitPaletteFade(u8 taskIdA)
{
    if (!gPaletteFade.active)
        gTasks[taskIdA].func = Task_CreditsMain;
}

static void Task_CreditsMain(u8 taskIdA)
{
    u16 data1;

    if (gTasks[taskIdA].data[TDA_4])
    {
        s16 taskIdC;

        taskIdC = gTasks[taskIdA].data[TDA_TASK_C_ID];
        gTasks[taskIdC].data[TDC_0] = 30;

        gTasks[taskIdA].data[TDA_12] = 0x100;
        gTasks[taskIdA].func = Task_CreditsTheEnd1;
        return;
    }

    sCreditsUnusedWork = 0;
    data1 = gTasks[taskIdA].data[TDA_11];

    if (gTasks[taskIdA].data[TDA_11] == 1)
    {
        gTasks[taskIdA].data[TDA_13] = data1;
        gTasks[taskIdA].data[TDA_11] = 0;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskIdA].func = Task_ReadyBikeScene;
    }
    else if (gTasks[taskIdA].data[TDA_11] == 2)
    {
        gTasks[taskIdA].data[TDA_13] = data1;
        gTasks[taskIdA].data[TDA_11] = 0;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskIdA].func = Task_ReadyShowMons;
    }
}

static void Task_ReadyBikeScene(u8 taskIdA)
{
    if (!gPaletteFade.active)
    {
        REG_DISPCNT = 0;
        ResetCreditsTasks(taskIdA);
        gTasks[taskIdA].func = Task_SetBikeScene;
    }
}

static void Task_SetBikeScene(u8 taskIdA)
{
    u16 backup;

    SetVBlankCallback(NULL);

    if (LoadBikeScene(gTasks[taskIdA].data[TDA_7], taskIdA))
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));

        backup = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = backup;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

        SetVBlankCallback(VBlankCB_Credits);
        gTasks[taskIdA].func = Task_WaitPaletteFade;
    }
}

static void Task_ReadyShowMons(u8 taskIdA)
{
    if (!gPaletteFade.active)
    {
        REG_DISPCNT = 0;
        ResetCreditsTasks(taskIdA);
        gTasks[taskIdA].func = Task_LoadShowMons;
    }
}

void Task_LoadShowMons(u8 taskIdA)
{
    switch (gMain.state)
    {
    default:
    case 0:
    {
        u16 i;

        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 8;
        LZ77UnCompVram(&gBirchHelpGfx, (void *)VRAM);
        LZ77UnCompVram(&gBirchGrassTilemap, (void *)(VRAM + 0x3800));
        LoadPalette(gBirchBagGrassPal[0] + 1, 1, 31 * 2);

        for (i = 0; i < 0x800; i++)
            gDecompressionBuffer[i] = 0x11;
        for (i = 0; i < 0x800; i++)
            (gDecompressionBuffer + 0x800)[i] = 0x22;
        for (i = 0; i < 0x800; i++)
            (gDecompressionBuffer + 0x1000)[i] = 0x33;

        ((u16 *)(gDecompressionBuffer + 0x1800))[0] = RGB( 0,  0,  0); // black
        ((u16 *)(gDecompressionBuffer + 0x1800))[1] = RGB(31, 31, 20); // light yellow
        ((u16 *)(gDecompressionBuffer + 0x1800))[2] = RGB(31, 20, 20); // light red
        ((u16 *)(gDecompressionBuffer + 0x1800))[3] = RGB(20, 20, 31); // light blue

        LoadSpriteSheet(sCreditsPokemonSpriteSheet);
        LoadSpritePalette(sCreditsPokemonSpritePalette);

        gMain.state += 1;
        break;
    }
    case 1:
        gTasks[taskIdA].data[TDA_TASK_D_ID] = CreateTask(Task_ShowMons, 0);
        gTasks[gTasks[taskIdA].data[TDA_TASK_D_ID]].data[TDD_STATE] = 1;
        gTasks[gTasks[taskIdA].data[TDA_TASK_D_ID]].data[TDD_TASK_A_ID] = taskIdA;
        gTasks[gTasks[taskIdA].data[TDA_TASK_D_ID]].data[TDD_2] = gTasks[taskIdA].data[TDA_7];

        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 32;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;

        gMain.state = 0;
        gIntroCredits_MovingSceneryState = 0;
        gTasks[taskIdA].func = Task_WaitPaletteFade;
        break;
    }
}

static void Task_CreditsTheEnd1(u8 taskIdA)
{
    if (gTasks[taskIdA].data[TDA_12])
    {
        gTasks[taskIdA].data[TDA_12] -= 1;
        return;
    }

    BeginNormalPaletteFade(0xFFFFFFFF, 12, 0, 16, RGB(0, 0, 0));
    gTasks[taskIdA].func = Task_CreditsTheEnd2;
}

static void Task_CreditsTheEnd2(u8 taskIdA)
{
    if (!gPaletteFade.active)
    {
        ResetCreditsTasks(taskIdA);
        gTasks[taskIdA].func = Task_CreditsTheEnd3;
    }
}

static void Task_CreditsTheEnd3(u8 taskIdA)
{
    u16 backup;

    ResetGpuAndVram();
    ResetPaletteFade();
    LoadTheEndScreen(0, 0x3800, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    BeginNormalPaletteFade(0xFFFFFFFF, 8, 16, 0, RGB(0, 0, 0));

    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    backup = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = backup;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON;

    gTasks[taskIdA].data[TDA_0] = 0x130;
    gTasks[taskIdA].func = Task_CreditsTheEnd4;
}

static void Task_CreditsTheEnd4(u8 taskIdA)
{
    if (gTasks[taskIdA].data[TDA_0])
    {
        gTasks[taskIdA].data[TDA_0] -= 1;
        return;
    }

    BeginNormalPaletteFade(0xFFFFFFFF, 6, 0, 16, RGB(0, 0, 0));
    gTasks[taskIdA].func = Task_CreditsTheEnd5;
}

static void Task_CreditsTheEnd5(u8 taskIdA)
{
    if (!gPaletteFade.active)
    {
        DrawTheEnd(0x3800, 0);

        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 0, RGB(0, 0, 0));
        gTasks[taskIdA].data[TDA_0] = 7200;
        gTasks[taskIdA].func = Task_CreditsTheEnd6;
    }
}

static void Task_CreditsTheEnd6(u8 taskIdA)
{
    if (!gPaletteFade.active)
    {
        if (gTasks[taskIdA].data[TDA_0] == 0)
        {
            FadeOutBGM(4);
            BeginNormalPaletteFade(0xFFFFFFFF, 8, 0, 16, FADE_COLOR_WHITE);
            gTasks[taskIdA].func = Task_CreditsSoftReset;
            return;
        }

        if (gMain.newKeys)
        {
            FadeOutBGM(4);
            BeginNormalPaletteFade(0xFFFFFFFF, 8, 0, 16, FADE_COLOR_WHITE);
            gTasks[taskIdA].func = Task_CreditsSoftReset;
            return;
        }

        if (gTasks[taskIdA].data[TDA_0] == 7144)
        {
            FadeOutBGM(8);
        }

        if (gTasks[taskIdA].data[TDA_0] == 6840)
            m4aSongNumStart(MUS_END);

        gTasks[taskIdA].data[TDA_0] -= 1;
    }
}

static void Task_CreditsSoftReset(u8 taskIdA)
{
    if (!gPaletteFade.active)
        SoftReset(0xFF);
}

static void ResetGpuAndVram(void)
{
    REG_DISPCNT = 0;

    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;

    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)(PLTT + 2), PLTT_SIZE - 2);
}

static void Task_UpdatePage(u8 taskIdB)
{
    u16 i;

    switch (gTasks[taskIdB].data[TDB_0])
    {
    case 0:
    case 6:
    case 7:
    case 8:
    case 9:
    default:
        if (!gPaletteFade.active)
        {
            gTasks[taskIdB].data[TDB_0] = 1;
            gTasks[taskIdB].data[TDB_3] = 0x58;
            sCreditsUnusedWork = 0;
        }
        return;
    case 1:
        if (gTasks[taskIdB].data[TDB_3] != 0)
        {
            gTasks[taskIdB].data[TDB_3] -= 1;
            return;
        }
        gTasks[taskIdB].data[TDB_0] += 1;
        return;
    case 2:
        if (gTasks[gTasks[taskIdB].data[TDB_TASK_A_ID]].func == Task_CreditsMain)
        {
            if (gTasks[taskIdB].data[TDB_CURRENT_PAGE] < PAGE_COUNT)
            {
                for (i = 0; i < 5; i++)
                    Menu_PrintText(sCreditsEntryPointerTable[gTasks[taskIdB].data[TDB_CURRENT_PAGE]][i]->text,
                                   sCreditsEntryPointerTable[gTasks[taskIdB].data[TDB_CURRENT_PAGE]][i]->var_0,
                                   9 + i * 2);

                gTasks[taskIdB].data[TDB_CURRENT_PAGE] += 1;
                gTasks[taskIdB].data[TDB_0] += 1;

                if (gTasks[gTasks[taskIdB].data[TDB_TASK_A_ID]].data[TDA_13] == 1)
                    BeginNormalPaletteFade(0x300, 0, 16, 0, COLOR_LIGHT_GREEN);
                else
                    BeginNormalPaletteFade(0x300, 0, 16, 0, COLOR_DARK_GREEN);
                return;
            }
            gTasks[taskIdB].data[TDB_0] = 10;
            return;
        }
        return;
    case 3:
        if (!gPaletteFade.active)
        {
            gTasks[taskIdB].data[TDB_3] = UNK_DEFINE_82;
            gTasks[taskIdB].data[TDB_0] += 1;
        }
        return;
    case 4:
        if (gTasks[taskIdB].data[TDB_3] != 0)
        {
            gTasks[taskIdB].data[TDB_3] -= 1;
            return;
        }

        if (CheckChangeScene((u8)gTasks[taskIdB].data[TDB_CURRENT_PAGE], (u8)gTasks[taskIdB].data[TDB_TASK_A_ID]))
        {
            gTasks[taskIdB].data[TDB_0] += 1;
            return;
        }
        gTasks[taskIdB].data[TDB_0] += 1;
        if (gTasks[gTasks[taskIdB].data[TDB_TASK_A_ID]].data[TDA_13] == 1)
            BeginNormalPaletteFade(0x300, 0, 0, 16, COLOR_LIGHT_GREEN);
        else
            BeginNormalPaletteFade(0x300, 0, 0, 16, COLOR_DARK_GREEN);
        return;
    case 5:
        if (!gPaletteFade.active)
        {
            Menu_EraseWindowRect(0, 9, 29, 19);
            gTasks[taskIdB].data[TDB_0] = 2;
        }
        return;

    case 10:
        gTasks[gTasks[taskIdB].data[TDB_TASK_A_ID]].data[TDA_4] = 1;
        DestroyTask(taskIdB);
        return;
    }
}

static u8 CheckChangeScene(u8 page, u8 taskIdA)
{
    if (page == PAGE_DIRECTOR)
        gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_0] = 20;

    if (page == PAGE_BATTLE_SYSTEM_PROGRAMMER)
    {
        gTasks[taskIdA].data[TDA_7] = 5;
        gTasks[taskIdA].data[TDA_11] = 2;
    }

    if (page == PAGE_MAIN_GRAHPICS_DESIGNER)
    {
        gTasks[taskIdA].data[TDA_7] = 1;
        gTasks[taskIdA].data[TDA_11] = 1;
    }

    if (page == PAGE_MUSIC_COMPOSITION)
    {
        gTasks[taskIdA].data[TDA_7] = 4;
        gTasks[taskIdA].data[TDA_11] = 2;
    }

    if (page == PAGE_GAME_DESIGNERS_3)
    {
        gTasks[taskIdA].data[TDA_7] = 2;
        gTasks[taskIdA].data[TDA_11] = 1;
    }

    if (page == PAGE_SCRIPT_DESIGNERS)
        gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_0] = 1;

    if (page == PAGE_MAP_DATA_DESIGNERS)
    {
        gTasks[taskIdA].data[TDA_7] = 5;
        gTasks[taskIdA].data[TDA_11] = 2;
    }

    if (page == PAGE_SPECIAL_THANKS_1)
    {
        gTasks[taskIdA].data[TDA_7] = 3;
        gTasks[taskIdA].data[TDA_11] = 1;
    }

    if (page == PAGE_SPECIAL_THANKS_3)
        gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_0] = 10;

    if (page == PAGE_COORDINATORS)
    {
        gTasks[taskIdA].data[TDA_7] = 3;
        gTasks[taskIdA].data[TDA_11] = 2;
    }

    if (page == PAGE_EXECUTIVE_PRODUCERS_2)
    {
        gTasks[taskIdA].data[TDA_7] = 4;
        gTasks[taskIdA].data[TDA_11] = 1;
    }

    if (gTasks[taskIdA].data[TDA_11] != 0)
        return TRUE;
    else
        return FALSE;
}

__attribute__((naked))
static void Task_ShowMons(u8 taskIdD)
{
    asm(".syntax unified\n\
        push {r4-r7,lr}\n\
        mov r7, r9\n\
        mov r6, r8\n\
        push {r6,r7}\n\
        lsls r0, r0, 24\n\
        lsrs r7, r0, 24\n\
        ldr r0, _TShowData @ =sCreditsData\n\
        mov r8, r0\n\
        ldr r3, _TShowTasks @ =gTasks\n\
        lsls r0, r7, 2\n\
        adds r0, r0, r7\n\
        lsls r0, r0, 3\n\
        adds r2, r0, r3\n\
        movs r1, 8\n\
        ldrsh r0, [r2, r1]\n\
        cmp r0, 1\n\
        beq _TShowState1\n\
        cmp r0, 1\n\
        bgt _TShowAbove1\n\
        b _TShowDone\n\
_TShowAbove1:\n\
        cmp r0, 2\n\
        beq _TShowState2\n\
        cmp r0, 3\n\
        beq _TShowState3\n\
        b _TShowDone\n\
        .align 2, 0\n\
_TShowData: .4byte gSharedMem + 0x1C000\n\
_TShowTasks: .4byte gTasks\n\
_TShowState1:\n\
        ldr r0, _TShowFade @ =gPaletteFade\n\
        ldrb r1, [r0, 7]\n\
        movs r0, 128\n\
        ands r0, r1\n\
        cmp r0, 0\n\
        bne _TShowDone\n\
        ldrh r0, [r2, 8]\n\
        adds r0, 1\n\
        b _TShowStoreState\n\
        .align 2, 0\n\
_TShowFade: .4byte gPaletteFade\n\
_TShowState2:\n\
        mov r0, r8\n\
        adds r0, 120\n\
        ldrh r1, [r0]\n\
        mov r9, r0\n\
        cmp r1, 56\n\
        beq _TShowDone\n\
        movs r0, 10\n\
        ldrsh r1, [r2, r0]\n\
        lsls r0, r1, 2\n\
        adds r0, r0, r1\n\
        lsls r0, r0, 3\n\
        adds r0, r0, r3\n\
        ldr r1, [r0]\n\
        ldr r0, _TShowMain @ =Task_CreditsMain\n\
        cmp r1, r0\n\
        bne _TShowDone\n\
        mov r6, r8\n\
        adds r6, 122\n\
        ldrh r0, [r6]\n\
        lsls r0, r0, 1\n\
        add r0, r8\n\
        ldrh r5, [r0]\n\
        ldr r4, _TShowPositions @ =sMonSpritePos\n\
        mov r1, r9\n\
        ldrh r0, [r1]\n\
        movs r1, 3\n\
        bl __umodsi3\n\
        adds r3, r0, 0\n\
        lsls r3, r3, 16\n\
        lsrs r3, r3, 16\n\
        lsls r0, r3, 1\n\
        adds r1, r0, r4\n\
        ldrb r1, [r1]\n\
        adds r4, 1\n\
        adds r0, r0, r4\n\
        ldrb r2, [r0]\n\
        adds r0, r5, 0\n\
        bl CreateCreditsMonSprite\n\
        lsls r0, r0, 24\n\
        lsrs r2, r0, 24\n\
        ldrh r1, [r6]\n\
        mov r0, r8\n\
        adds r0, 124\n\
        ldrh r0, [r0]\n\
        subs r0, 1\n\
        cmp r1, r0\n\
        bge _TShowResetPos\n\
        adds r0, r1, 1\n\
        strh r0, [r6]\n\
        ldr r1, _TShowSprites @ =gSprites\n\
        lsls r0, r2, 4\n\
        adds r0, r0, r2\n\
        lsls r0, r0, 2\n\
        adds r0, r0, r1\n\
        movs r1, 64\n\
        b _TShowSetDelay\n\
        .align 2, 0\n\
_TShowMain: .4byte Task_CreditsMain\n\
_TShowPositions: .4byte sMonSpritePos\n\
_TShowSprites: .4byte gSprites\n\
_TShowResetPos:\n\
        movs r0, 0\n\
        strh r0, [r6]\n\
        ldr r1, _TShowSprites2 @ =gSprites\n\
        lsls r0, r2, 4\n\
        adds r0, r0, r2\n\
        lsls r0, r0, 2\n\
        adds r0, r0, r1\n\
        movs r1, 128\n\
_TShowSetDelay:\n\
        strh r1, [r0, 52]\n\
        mov r3, r9\n\
        ldrh r0, [r3]\n\
        adds r0, 1\n\
        strh r0, [r3]\n\
        ldr r0, _TShowTasks2 @ =gTasks\n\
        lsls r1, r7, 2\n\
        adds r1, r1, r7\n\
        lsls r1, r1, 3\n\
        adds r1, r1, r0\n\
        movs r0, 64\n\
        strh r0, [r1, 14]\n\
        ldrh r0, [r1, 8]\n\
        adds r0, 1\n\
        strh r0, [r1, 8]\n\
        b _TShowDone\n\
        .align 2, 0\n\
_TShowSprites2: .4byte gSprites\n\
_TShowTasks2: .4byte gTasks\n\
_TShowState3:\n\
        ldrh r1, [r2, 14]\n\
        movs r3, 14\n\
        ldrsh r0, [r2, r3]\n\
        cmp r0, 0\n\
        beq _TShowNextState\n\
        subs r0, r1, 1\n\
        strh r0, [r2, 14]\n\
        b _TShowDone\n\
_TShowNextState:\n\
        movs r0, 1\n\
_TShowStoreState:\n\
        strh r0, [r2, 8]\n\
_TShowDone:\n\
        pop {r3,r4}\n\
        mov r8, r3\n\
        mov r9, r4\n\
        pop {r4-r7}\n\
        pop {r0}\n\
        bx r0\n\
        .syntax divided\n");
}

void Task_BikeScene(u8 taskIdC)
{
    switch (gTasks[taskIdC].data[TDC_0])
    {
    case 0:
        gCreditsSceneryYOffset = Sin((gTasks[taskIdC].data[TDC_5] >> 1) & 0x7F, 12);
        gTasks[taskIdC].data[TDC_5]++;
        break;
    case 1:
        if (gCreditsSceneryYOffset != 0)
        {
            gCreditsSceneryYOffset = Sin((gTasks[taskIdC].data[TDC_5] >> 1) & 0x7F, 12);
            gTasks[taskIdC].data[TDC_5]++;
        }
        else
        {
            gSprites[gTasks[taskIdC].data[TDC_2]].data[0] = 2;
            gTasks[taskIdC].data[TDC_5] = 0;
            gTasks[taskIdC].data[TDC_0]++;
        }
        break;
    case 2:
        if (gTasks[taskIdC].data[TDC_5] < 64)
        {
            gTasks[taskIdC].data[TDC_5]++;
            gCreditsSceneryYOffset = Sin(gTasks[taskIdC].data[TDC_5] & 0x7F, 20);
        }
        else
        {
            gTasks[taskIdC].data[TDC_0]++;
        }
        break;
    case 3:
        gSprites[gTasks[taskIdC].data[TDC_2]].data[0] = 3;
        gSprites[gTasks[taskIdC].data[TDC_3]].data[0] = 1;
        gTasks[taskIdC].data[TDC_4] = 120;
        gTasks[taskIdC].data[TDC_0]++;
        break;
    case 4:
        if (gTasks[taskIdC].data[TDC_4] != 0)
        {
            gTasks[taskIdC].data[TDC_4]--;
        }
        else
        {
            gTasks[taskIdC].data[TDC_5] = 64;
            gTasks[taskIdC].data[TDC_0]++;
        }
        break;
    case 5:
        if (gTasks[taskIdC].data[TDC_5] > 0)
        {
            gTasks[taskIdC].data[TDC_5]--;
            gCreditsSceneryYOffset = Sin(gTasks[taskIdC].data[TDC_5] & 0x7F, 20);
        }
        else
        {
            gSprites[gTasks[taskIdC].data[TDC_2]].data[0] = 1;
            gTasks[taskIdC].data[TDC_0]++;
        }
        break;
    case 6:
        gTasks[taskIdC].data[TDC_0] = 50;
        break;
    case 10:
        gSprites[gTasks[taskIdC].data[TDC_3]].data[0] = 2;
        gTasks[taskIdC].data[TDC_0] = 50;
        break;
    case 20:
        gSprites[gTasks[taskIdC].data[TDC_2]].data[0] = 4;
        gTasks[taskIdC].data[TDC_0] = 50;
        break;
    case 30:
        gSprites[gTasks[taskIdC].data[TDC_2]].data[0] = 5;
        gSprites[gTasks[taskIdC].data[TDC_3]].data[0] = 3;
        gTasks[taskIdC].data[TDC_0] = 50;
        break;
    case 50:
        gTasks[taskIdC].data[TDC_0] = 0;
        break;
    }
}

void Task_CycleSceneryPalette(u8 taskIdE)
{
    switch (gTasks[taskIdE].data[TDE_0])
    {
    default:
    case 0:
    case 1:
        CycleSceneryPalette(0);
        break;
    case 2:
    case 3:
        CycleSceneryPalette(1);
        break;
    case 4:
        CycleSceneryPalette(2);
        break;
    }
}

static void SetBikeScene(u8 data, u8 taskIdA)
{
    switch (data)
    {
    case 0:
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].x = 272;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].x = 272;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].data[0] = 0;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].data[0] = 0;
        gTasks[taskIdA].data[TDA_0] = Intro_StateFunc027(0, 0x2000, 0x20, 8);
        break;
    case 1:
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].x = 120;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].x = 272;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].data[0] = 0;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].data[0] = 0;
        gTasks[taskIdA].data[TDA_0] = Intro_StateFunc027(0, 0x2000, 0x20, 8);
        break;
    case 2:
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].x = 120;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].x = 272;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].data[0] = 0;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].data[0] = 0;
        gTasks[taskIdA].data[TDA_0] = Intro_StateFunc027(1, 0x2000, 0x200, 8);
        break;
    case 3:
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].x = 120;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].x = -32;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].data[0] = 0;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].data[0] = 0;
        gTasks[taskIdA].data[TDA_0] = Intro_StateFunc027(1, 0x2000, 0x200, 8);
        break;
    case 4:
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].invisible = FALSE;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].x = 88;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].x = 152;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].y = 46;
        gSprites[gTasks[taskIdA].data[TDA_PLAYER_CYCLIST]].data[0] = 0;
        gSprites[gTasks[taskIdA].data[TDA_RIVAL_CYCLIST]].data[0] = 0;
        gTasks[taskIdA].data[TDA_0] = Intro_StateFunc027(2, 0x2000, 0x200, 8);
        break;
    }

    gTasks[taskIdA].data[TDA_TASK_E_ID] = CreateTask(Task_CycleSceneryPalette, 0);
    gTasks[gTasks[taskIdA].data[TDA_TASK_E_ID]].data[TDE_0] = data;

    gTasks[taskIdA].data[TDA_TASK_C_ID] = CreateTask(Task_BikeScene, 0);
    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_0] = 0;
    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_1] = taskIdA;
    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_2] = gTasks[taskIdA].data[TDA_PLAYER_CYCLIST];
    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_3] = gTasks[taskIdA].data[TDA_RIVAL_CYCLIST];
    gTasks[gTasks[taskIdA].data[TDA_TASK_C_ID]].data[TDC_4] = 0;

}

static bool8 LoadBikeScene(u8 data, u8 taskIdA)
{
    u8 spriteId;

    switch (gMain.state)
    {
    default:
    case 0:
        REG_DISPCNT = 0;
        REG_BG3HOFS = 8;
        REG_BG3VOFS = 0;
        REG_BG2HOFS = 0;
        REG_BG2VOFS = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        ResetSpriteData();
        FreeAllSpritePalettes();
        gMain.state = 1;
        break;
    case 1:
        gCreditsScrollingBgYOffset = 34;
        gCreditsSceneryYOffset = 0;
        IntroCredits_StateFunc004(data);
        gMain.state += 1;
        break;
    case 2:
        if (gSaveBlock2.playerGender == MALE)
        {
            LoadCompressedObjectPic(sIntroCreditsBrendanSpriteSheet);
            LoadCompressedObjectPic(sIntroCreditsMayBikeSpriteSheet);
            LoadCompressedObjectPic(sIntroCreditsBicycleSpriteSheet);
            LoadSpritePalettes(sIntroCreditsSpritePalettes);

            spriteId = intro_create_brendan_sprite(120, 46);
            gTasks[taskIdA].data[TDA_PLAYER_CYCLIST] = spriteId;
            gSprites[spriteId].callback = SpriteCB_Player;
            gSprites[spriteId].anims = sCreditsAnimTable000;

            spriteId = intro_create_may_sprite(272, 46);
            gTasks[taskIdA].data[TDA_RIVAL_CYCLIST] = spriteId;
            gSprites[spriteId].callback = SpriteCB_Rival;
            gSprites[spriteId].anims = sCreditsAnimTable001;
        }
        else
        {
            LoadCompressedObjectPic(sIntroCreditsMaySpriteSheet);
            LoadCompressedObjectPic(sIntroCreditsBrendanBikeSpriteSheet);
            LoadCompressedObjectPic(sIntroCreditsBicycleSpriteSheet);
            LoadSpritePalettes(sIntroCreditsSpritePalettes);

            spriteId = intro_create_may_sprite(120, 46);
            gTasks[taskIdA].data[TDA_PLAYER_CYCLIST] = spriteId;
            gSprites[spriteId].callback = SpriteCB_Player;
            gSprites[spriteId].anims = sCreditsAnimTable000;

            spriteId = intro_create_brendan_sprite(272, 46);
            gTasks[taskIdA].data[TDA_RIVAL_CYCLIST] = spriteId;
            gSprites[spriteId].callback = SpriteCB_Rival;
            gSprites[spriteId].anims = sCreditsAnimTable001;
        };
        gMain.state += 1;
        break;
    case 3:
        SetBikeScene(data, taskIdA);
        IntroCredits_StateFunc005(data);
        gMain.state = 0;
        return TRUE;
    }
    return FALSE;
}

static void ResetCreditsTasks(u8 taskIdA)
{
    if (gTasks[taskIdA].data[TDA_0] != 0)
    {
        DestroyTask(gTasks[taskIdA].data[TDA_0]);
        gTasks[taskIdA].data[TDA_0] = 0;
    }

    if (gTasks[taskIdA].data[TDA_TASK_C_ID] != 0)
    {
        DestroyTask(gTasks[taskIdA].data[TDA_TASK_C_ID]);
        gTasks[taskIdA].data[TDA_TASK_C_ID] = 0;
    }

    if (gTasks[taskIdA].data[TDA_TASK_E_ID] != 0)
    {
        DestroyTask(gTasks[taskIdA].data[TDA_TASK_E_ID]);
        gTasks[taskIdA].data[TDA_TASK_E_ID] = 0;
    }

    if (gTasks[taskIdA].data[TDA_TASK_D_ID] != 0)
    {
        DestroyTask(gTasks[taskIdA].data[TDA_TASK_D_ID]);
        gTasks[taskIdA].data[TDA_TASK_D_ID] = 0;
    }

    gIntroCredits_MovingSceneryState = 1;
}

static void LoadTheEndScreen(u16 arg0, u16 arg1, u16 arg2)
{
    u16 baseTile;
    u16 i;

    LZ77UnCompVram(gCreditsCopyrightEnd_Gfx, (void *) (VRAM + arg0));
    LoadPalette(gIntroCopyright_Pal, arg2, sizeof(gIntroCopyright_Pal));

    baseTile = (arg2 / 16) << 12;

    for (i = 0; i < 32 * 32; i++)
        ((u16 *) (VRAM + arg1))[i] = baseTile + 1;

    for (i = 0; i < 21; i++)
        ((u16 *) (VRAM + arg1))[7 * 32 + 4 + i] = i + 2 + baseTile;

    for (i = 0; i < 20; i++)
        ((u16 *) (VRAM + arg1))[9 * 32 + 4 + i] = i + 23 + baseTile;

    for (i = 0; i < 22; i++)
        ((u16 *) (VRAM + arg1))[11 * 32 + 4 + i] = i + 43 + baseTile;

    for (i = 0; i < 12; i++)
        ((u16 *) (VRAM + arg1))[13 * 32 + 4 + i] = i + 65 + baseTile;
}

u16 GetLetterMapTile(u8 arg0)
{
    u16 out = (arg0 & 0x3F) + 80;

    if (arg0 == 0xFF)
        return 1;

    if (arg0 & (1 << 7))
        out |= 1 << 11;
    if (arg0 & (1 << 6))
        out |= 1 << 10;

    return out;
}

void DrawLetterMapTiles(const u8 arg0[], u8 baseX, u8 baseY, u16 arg3, u16 palette)
{
    u8 y, x;
    const u16 tileOffset = (palette / 16) << 12;

    for (y = 0; y < 5; y++)
    {
        for (x = 0; x < 3; x++)
            ((u16 *) (VRAM + arg3 + (baseY + y) * 64))[baseX + x] = tileOffset + GetLetterMapTile(arg0[y * 3 + x]);
    }
}

static void DrawTheEnd(u16 arg0, u16 palette)
{
    u16 pos;
    u16 baseTile = (palette / 16) << 12;

    for (pos = 0; pos < 32 * 32; pos++)
        ((u16 *) (VRAM + arg0))[pos] = baseTile + 1;

    DrawLetterMapTiles(sTheEnd_LetterMap_T, 3, 7, arg0, palette);
    DrawLetterMapTiles(sTheEnd_LetterMap_H, 7, 7, arg0, palette);
    DrawLetterMapTiles(sTheEnd_LetterMap_E, 11, 7, arg0, palette);
    DrawLetterMapTiles(sTheEnd_LetterMap_E, 16, 7, arg0, palette);
    DrawLetterMapTiles(sTheEnd_LetterMap_N, 20, 7, arg0, palette);
    DrawLetterMapTiles(sTheEnd_LetterMap_D, 24, 7, arg0, palette);
}

static void SpriteCB_Player(struct Sprite *sprite)
{
    if (gIntroCredits_MovingSceneryState != 0)
    {
        DestroySprite(sprite);
        return;
    }

    switch (sprite->data[0])
    {
    case 0:
        StartSpriteAnimIfDifferent(sprite, 0);
        break;
    case 1:
        StartSpriteAnimIfDifferent(sprite, 1);
        if (sprite->x > -32)
            sprite->x -= 1;
        break;
    case 2:
        StartSpriteAnimIfDifferent(sprite, 2);
        break;
    case 3:
        StartSpriteAnimIfDifferent(sprite, 3);
        break;
    case 4:
        StartSpriteAnimIfDifferent(sprite, 0);
        if (sprite->x > 120)
            sprite->x -= 1;
        break;
    case 5:
        StartSpriteAnimIfDifferent(sprite, 0);
        if (sprite->x > -32)
            sprite->x -= 1;
        break;
    }
}

static void SpriteCB_Rival(struct Sprite *sprite)
{
    if (gIntroCredits_MovingSceneryState != 0)
    {
        DestroySprite(sprite);
        return;
    }

    switch (sprite->data[0])
    {
    case 0:
        sprite->y2 = 0;
        StartSpriteAnimIfDifferent(sprite, 0);
        break;
    case 1:
        if (sprite->x > 200)
            StartSpriteAnimIfDifferent(sprite, 1);
        else
            StartSpriteAnimIfDifferent(sprite, 2);
        if (sprite->x > -32)
            sprite->x -= 2;
        sprite->y2 = -gCreditsSceneryYOffset;
        break;
    case 2:
        sprite->data[7] += 1;
        StartSpriteAnimIfDifferent(sprite, 0);
        if ((sprite->data[7] & 3) == 0)
            sprite->x += 1;
        break;
    case 3:
        StartSpriteAnimIfDifferent(sprite, 0);
        if (sprite->x > -32)
            sprite->x -= 1;
        break;
    }
}

void SpriteCB_CreditsMon(struct Sprite *sprite)
{
    if (gIntroCredits_MovingSceneryState)
    {
        DestroySprite(sprite);
        return;
    }

    sprite->data[7] += 1;
    switch (sprite->data[0])
    {
    case 0:
    default:
        sprite->oam.affineMode = 1;
        sprite->oam.matrixNum = sprite->data[1];
        sprite->data[2] = 16;
        SetOamMatrix(sprite->data[1], 0x10000 / sprite->data[2], 0, 0, 0x10000 / sprite->data[2]);
        sprite->invisible = FALSE;
        sprite->data[0] = 1;
        break;
    case 1:
        if (sprite->data[2] < 256)
        {
            sprite->data[2] += 8;
            SetOamMatrix(sprite->data[1], 0x10000 / sprite->data[2], 0, 0, 0x10000 / sprite->data[2]);
        }
        else
        {
            sprite->data[0] += 1;
        }
        switch (sprite->data[1])
        {
        case 1:
            if ((sprite->data[7] & 3) == 0)
                sprite->y += 1;
            sprite->x -= 2;
            break;
        case 2:
            break;
        case 3:
            if ((sprite->data[7] & 3) == 0)
                sprite->y += 1;
            sprite->x += 2;
            break;
        }
        break;
    case 2:
        if (sprite->data[3] != 0)
        {
            sprite->data[3] -= 1;
        }
        else
        {
            REG_BLDCNT = 0xF40;
            REG_BLDALPHA = 0x10;
            sprite->oam.objMode = 1;
            sprite->data[3] = 16;
            sprite->data[0] += 1;
        }
        break;
    case 3:
        if (sprite->data[3] != 0)
        {
            int data3;
            vu16 *reg;

            sprite->data[3] -= 1;

            reg = &REG_BLDALPHA;
            data3 = 16 - sprite->data[3];
            *reg = (data3 << 8) + sprite->data[3];
        }
        else
        {
            sprite->invisible = TRUE;
            sprite->data[0] = 10;
        }
        break;
    case 10:
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        DestroySprite(sprite);
        break;
    }
}

u8 CreateCreditsMonSprite(u16 species, u16 x, u16 y, u16 position)
{
    u32 personality;
    const u8 *lzPaletteData;
    u8 spriteId;
    u8 spriteId2;

    species = NationalPokedexNumToSpecies(species);
    switch (species)
    {
    default:
        personality = 0;
        break;
    case SPECIES_SPINDA:
        personality = gSaveBlock2.pokedex.spindaPersonality;
        break;
    case SPECIES_UNOWN:
        personality = gSaveBlock2.pokedex.unownPersonality;
        break;
    }

    LoadSpecialPokePic(
        &gMonFrontPicTable[species],
        gMonFrontPicCoords[species].coords,
        gMonFrontPicCoords[species].y_offset,
        (void *)EWRAM,
        gSpecialMonPicBuffers[position],
        species,
        personality,
        1
    );

    lzPaletteData = GetMonSpritePalFromOtIdPersonality(species, 0, 0xFFFF);
    LoadCompressedPalette(lzPaletteData, 0x100 + (position * 16), 0x20);
    SetHallOfFameAnim(position, position);

    spriteId = CreateSprite(&gCreatingSpriteTemplate, x, y, 0);
    gSprites[spriteId].oam.paletteNum = position;
    gSprites[spriteId].oam.priority = 1;
    gSprites[spriteId].data[1] = position + 1;
    gSprites[spriteId].invisible = TRUE;
    gSprites[spriteId].callback = SpriteCB_CreditsMon;

    spriteId2 = CreateSprite(&sCreditsSpriteTemplate000, gSprites[spriteId].x, gSprites[spriteId].y, 1);
    gSprites[spriteId2].data[0] = spriteId;

    StartSpriteAnimIfDifferent(&gSprites[spriteId2], position);

    return spriteId;
}

void SpriteCB_CreditsMonBg(struct Sprite *sprite)
{
    if (gSprites[sprite->data[0]].data[0] == 10
     || gIntroCredits_MovingSceneryState != 0)
    {
        DestroySprite(sprite);
        return;
    }

    sprite->invisible = gSprites[sprite->data[0]].invisible;
    sprite->oam.objMode = gSprites[sprite->data[0]].oam.objMode;
    sprite->oam.affineMode = gSprites[sprite->data[0]].oam.affineMode;
    sprite->oam.matrixNum = gSprites[sprite->data[0]].oam.matrixNum;
    sprite->x = gSprites[sprite->data[0]].x;
    sprite->y = gSprites[sprite->data[0]].y;
}

static void DeterminePokemonToShow(void)
{
    struct CreditsData *creditsData = &sCreditsData;
    u16 starter = SpeciesToNationalPokedexNum(GetStarterPokemon(VarGet(VAR_STARTER_MON)));
    u16 seenTypesCount;
    u16 page;
    u16 dexNum;
    u16 j;

    for (dexNum = 1, seenTypesCount = 0; dexNum < 386; dexNum++)
    {
        if (GetSetPokedexFlag(dexNum, 1))
        {
            creditsData->caughtMonIds[seenTypesCount] = dexNum;
            seenTypesCount++;
        }
    }

    for (dexNum = seenTypesCount; dexNum < 386; dexNum++)
        creditsData->caughtMonIds[dexNum] = 0;

    creditsData->numCaughtMon = seenTypesCount;
    if (creditsData->numCaughtMon < CREDITS_MON_SLIDE_COUNT)
        creditsData->numMonToShow = seenTypesCount;
    else
        creditsData->numMonToShow = CREDITS_MON_SLIDE_COUNT;

    j = 0;
    do
    {
        page = Random() % creditsData->numCaughtMon;
        creditsData->monToShow[j] = creditsData->caughtMonIds[page];

        j++;
        creditsData->caughtMonIds[page] = 0;
        creditsData->numCaughtMon--;
        if (page != creditsData->numCaughtMon)
        {
            creditsData->caughtMonIds[page] = creditsData->caughtMonIds[creditsData->numCaughtMon];
            creditsData->caughtMonIds[creditsData->numCaughtMon] = 0;
        }
    }
    while (creditsData->numCaughtMon != 0 && j < CREDITS_MON_SLIDE_COUNT);

    if (creditsData->numMonToShow < CREDITS_MON_SLIDE_COUNT)
    {
        for (j = creditsData->numMonToShow, page = 0; j < CREDITS_MON_SLIDE_COUNT; j++)
        {
            creditsData->monToShow[j] = creditsData->monToShow[page];

            page++;
            if (page == creditsData->numMonToShow)
                page = 0;
        }
        creditsData->monToShow[CREDITS_MON_SLIDE_COUNT - 1] = starter;
    }
    else
    {
        for (dexNum = 0; creditsData->monToShow[dexNum] != starter && dexNum < CREDITS_MON_SLIDE_COUNT; dexNum++);

        if (dexNum < creditsData->numMonToShow - 1)
        {
            creditsData->monToShow[dexNum] = creditsData->monToShow[CREDITS_MON_SLIDE_COUNT - 1];
            creditsData->monToShow[CREDITS_MON_SLIDE_COUNT - 1] = starter;
        }
        else
        {
            creditsData->monToShow[CREDITS_MON_SLIDE_COUNT - 1] = starter;
        }
    }
    creditsData->numMonToShow = CREDITS_MON_SLIDE_COUNT;
}
