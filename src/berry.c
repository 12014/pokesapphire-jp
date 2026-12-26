#include "global.h"
#include "berry.h"
#include "event_object_movement.h"
#include "field_control_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "item_menu.h"
#include "item_use.h"
#include "main.h"
#include "menu.h"
#include "random.h"
#include "task.h"
#include "text.h"
#include "constants/berry.h"
#include "constants/event_object_movement.h"
#include "constants/items.h"

static const u8 sBerryDescription_CheriBerry[] = _("とても　かわいい　はなが　さく。");
static const u8 sBerryDescription_CheriBerryFlavor[] = _("まっかな　みは　とても　からい。");
static const u8 sBerryDescription_ChestoBerry[] = _("そとの　かわの　ぶぶんも　なかみも　すべてが");
static const u8 sBerryDescription_ChestoBerryFlavor[] = _("かたい。　どこを　たべても　しぶい。");
static const u8 sBerryDescription_PechaBerry[] = _("とても　あまくて　おいしい。");
static const u8 sBerryDescription_PechaBerryFlavor[] = _("やわらかいので　はこぶときは　ちゅうい。");
static const u8 sBerryDescription_RawstBerry[] = _("はっぱの　ぶぶんが　ながく　まるまっていると");
static const u8 sBerryDescription_RawstBerryFlavor[] = _("みが　とても　にがく　なるらしい。");
static const u8 sBerryDescription_AspearBerry[] = _("かたい　みの　なかには　すいぶんが　とても");
static const u8 sBerryDescription_AspearBerryFlavor[] = _("おおく　ふくまれている。　かなり　すっぱい。");
static const u8 sBerryDescription_LeppaBerry[] = _("クラボなどに　くらべて　すこし　そだつのが");
static const u8 sBerryDescription_LeppaBerryFlavor[] = _("おそい。　みが　ちいさいほど　おいしい。");
static const u8 sBerryDescription_OranBerry[] = _("いろいろな　あじが　まざった　ふしぎな　み。");
static const u8 sBerryDescription_OranBerryFlavor[] = _("みを　つけるのに　はんにち　かかる。");
static const u8 sBerryDescription_PersimBerry[] = _("たいようが　だいすき。　ひに　あたると");
static const u8 sBerryDescription_PersimBerryFlavor[] = _("どんどん　いろが　あざやかに　なる。");
static const u8 sBerryDescription_LumBerry[] = _("そだつのに　じかんが　かかるが　たいせつに");
static const u8 sBerryDescription_LumBerryFlavor[] = _("そだてると　みが　2つ　つくことも　ある。");
static const u8 sBerryDescription_SitrusBerry[] = _("オレンとは　きょうだいの　ような　そんざい。");
static const u8 sBerryDescription_SitrusBerryFlavor[] = _("おおきくて　あじも　ととのっている。");
static const u8 sBerryDescription_FigyBerry[] = _("たべられた　あとのような　かたちの　なかには");
static const u8 sBerryDescription_FigyBerryFlavor[] = _("からい　せいぶんが　つまっている。");
static const u8 sBerryDescription_WikiBerry[] = _("まわりに　ついている　イボイボは　ポケモンが");
static const u8 sBerryDescription_WikiBerryFlavor[] = _("もちやすいように　できたと　いわれている。");
static const u8 sBerryDescription_MagoBerry[] = _("おおきく　なれば　なるほど　みが　まがる。");
static const u8 sBerryDescription_MagoBerryFlavor[] = _("まがるほど　あまくて　おいしい。");
static const u8 sBerryDescription_AguavBerry[] = _("ちいさい　サイズの　はなで　しかも　ひかりを");
static const u8 sBerryDescription_AguavBerryFlavor[] = _("ひつようと　しない　めずらしい　きのみ。");
static const u8 sBerryDescription_IapapaBerry[] = _("とても　おおきな　すっぱい　きのみ。");
static const u8 sBerryDescription_IapapaBerryFlavor[] = _("そだてるには　みじかくても　1にち　かかる。");
static const u8 sBerryDescription_RazzBerry[] = _("あかい　みは　たべると　ちょっぴり　からい。");
static const u8 sBerryDescription_RazzBerryFlavor[] = _("そだつのが　はやく　4じかんで　みを　つける");
static const u8 sBerryDescription_BlukBerry[] = _("そとがわは　あおいいろだが　たべると");
static const u8 sBerryDescription_BlukBerryFlavor[] = _("くちの　なかが　まっくろに　なる。");
static const u8 sBerryDescription_NanabBerry[] = _("せかいで　7ばんめに　はっけん　されたので");
static const u8 sBerryDescription_NanabBerryFlavor[] = _("ナナという　せつが　ゆうりょく。　あまい。");
static const u8 sBerryDescription_WepearBerry[] = _("ちいさな　しろい　はなが　さく。　にがさと");
static const u8 sBerryDescription_WepearBerryFlavor[] = _("すっぱさが　まざりあった　びみょうな　あじ。");
static const u8 sBerryDescription_PinapBerry[] = _("かぜに　よわく　さむさにも　よわい。");
static const u8 sBerryDescription_PinapBerryFlavor[] = _("みの　なかが　からく　そとがわが　すっぱい。");
static const u8 sBerryDescription_PomegBerry[] = _("どんなに　みずを　あげても　えいようが");
static const u8 sBerryDescription_PomegBerryFlavor[] = _("あっても　6つの　み　しか　つけない。");
static const u8 sBerryDescription_KelpsyBerry[] = _("ねっこの　ような　かたちの　めずらしい");
static const u8 sBerryDescription_KelpsyBerryFlavor[] = _("しゅるい。　とても　おおきな　はなが　さく。");
static const u8 sBerryDescription_QualotBerry[] = _("みずが　だいすき。　ずっと　あめが　ふる");
static const u8 sBerryDescription_QualotBerryFlavor[] = _("ばしょでも　しっかりと　そだつ。");
static const u8 sBerryDescription_HondewBerry[] = _("とても　こうかで　なかなか　めに　することが");
static const u8 sBerryDescription_HondewBerryFlavor[] = _("できない　きのみ。　とても　おいしい。");
static const u8 sBerryDescription_GrepaBerry[] = _("やわらかさと　まるい　かたちからは");
static const u8 sBerryDescription_GrepaBerryFlavor[] = _("そうぞうが　できないほど　すっぱい。");
static const u8 sBerryDescription_TamatoBerry[] = _("くちびるが　まがって　しまうほど　からい。");
static const u8 sBerryDescription_TamatoBerryFlavor[] = _("そだてるにも　じかんが　かかる。");
static const u8 sBerryDescription_CornnBerry[] = _("おおむかしから　はえていた。　たくさん");
static const u8 sBerryDescription_CornnBerryFlavor[] = _("うえないと　みが　つかないときも　ある。");
static const u8 sBerryDescription_MagostBerry[] = _("とても　あじの　バランスが　よいと");
static const u8 sBerryDescription_MagostBerryFlavor[] = _("ひょうばんの　きのみ。");
static const u8 sBerryDescription_RabutaBerry[] = _("たくさんの　けが　はえている　めずらしい");
static const u8 sBerryDescription_RabutaBerryFlavor[] = _("しゅるい。　かなり　にがい。");
static const u8 sBerryDescription_NomelBerry[] = _("かなり　すっぱい。　1くち　たべると");
static const u8 sBerryDescription_NomelBerryFlavor[] = _("3にちかん　ほかの　あじが　しなくなる。");
static const u8 sBerryDescription_SpelonBerry[] = _("まっかになった　みは　とてつもなく　からい。");
static const u8 sBerryDescription_SpelonBerryFlavor[] = _("イボからも　からい　せいぶんが　でている。");
static const u8 sBerryDescription_PamtreBerry[] = _("どこからともなく　うみを　ただよってくる。");
static const u8 sBerryDescription_PamtreBerryFlavor[] = _("せかいの　どこかで　そだっている　らしい。");
static const u8 sBerryDescription_WatmelBerry[] = _("とても　おおきく　50センチを　こえるものも");
static const u8 sBerryDescription_WatmelBerryFlavor[] = _("はっけん　された。　ものすごく　あまい。");
static const u8 sBerryDescription_DurinBerry[] = _("みただけで　にがい。　あまりにも　にがいので");
static const u8 sBerryDescription_DurinBerryFlavor[] = _("そのままで　たべたひとは　だれもいない。");
static const u8 sBerryDescription_BelueBerry[] = _("つるつるとして　おいしそうだが　とてつもなく");
static const u8 sBerryDescription_BelueBerryFlavor[] = _("すっぱい。　そだてるにも　じかんが　かかる。");
static const u8 sBerryDescription_LiechiBerry[] = _("なぞのタネ。　チイラのみには　うみの");
static const u8 sBerryDescription_LiechiBerryFlavor[] = _("ちからが　やどるという　うわさが　ある。");
static const u8 sBerryDescription_GanlonBerry[] = _("なぞのタネ。　リュガのみには　りくの");
static const u8 sBerryDescription_GanlonBerryFlavor[] = _("ちからが　やどるという　うわさが　ある。");
static const u8 sBerryDescription_SalacBerry[] = _("なぞのタネ。　カムラのみには　そらの");
static const u8 sBerryDescription_SalacBerryFlavor[] = _("ちからが　やどるという　うわさが　ある。");
static const u8 sBerryDescription_PetayaBerry[] = _("なぞのタネ。　ヤタピのみには　すべての");
static const u8 sBerryDescription_PetayaBerryFlavor[] = _("いきものの　ちからが　やどると　いわれている");
static const u8 sBerryDescription_ApicotBerry[] = _("ふしぎな　ふしぎな　きのみ。　なにが");
static const u8 sBerryDescription_ApicotBerryFlavor[] = _("おこるのか　なにが　できるのか　わからない。");
static const u8 sBerryDescription_LansatBerry[] = _("でんせつのみ　と　いわれている。　この　みを");
static const u8 sBerryDescription_LansatBerryFlavor[] = _("もつと　とても　しあわせに　なるらしい。");
static const u8 sBerryDescription_StarfBerry[] = _("あまりにも　ちからが　つよすぎるため");
static const u8 sBerryDescription_StarfBerryFlavor[] = _("せかいの　はてに　すてた　まぼろしのみ。");
static const u8 sBerryDescription_EnigmaBerry[] = _("しょうたい　ふめいの　きのみ。");
static const u8 sBerryDescription_EnigmaBerryFlavor[] = _("ほしの　ちからを　もっている　らしい。");

const struct Berry gBerries[] =
{
    {
        .name = __("クラボ$$$$"),
        .firmness = 2,
        .size = 20,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_CheriBerry,
        .description2 = sBerryDescription_CheriBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("カゴ$$$$$"),
        .firmness = 5,
        .size = 80,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_ChestoBerry,
        .description2 = sBerryDescription_ChestoBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 10,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("モモン$$$$"),
        .firmness = 1,
        .size = 40,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_PechaBerry,
        .description2 = sBerryDescription_PechaBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 0,
        .sweet = 10,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("チーゴ$$$$"),
        .firmness = 3,
        .size = 32,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_RawstBerry,
        .description2 = sBerryDescription_RawstBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 10,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("ナナシ$$$$"),
        .firmness = 5,
        .size = 50,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_AspearBerry,
        .description2 = sBerryDescription_AspearBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 10,
        .smoothness = 25,
    },
    {
        .name = __("ヒメリ$$$$"),
        .firmness = 4,
        .size = 28,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_LeppaBerry,
        .description2 = sBerryDescription_LeppaBerryFlavor,
        .stageDuration = 4,
        .spicy = 10,
        .dry = 0,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("オレン$$$$"),
        .firmness = 5,
        .size = 35,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_OranBerry,
        .description2 = sBerryDescription_OranBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("キー$$$$$"),
        .firmness = 3,
        .size = 47,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_PersimBerry,
        .description2 = sBerryDescription_PersimBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("ラム$$$$$"),
        .firmness = 5,
        .size = 34,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_LumBerry,
        .description2 = sBerryDescription_LumBerryFlavor,
        .stageDuration = 12,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("オボン$$$$"),
        .firmness = 4,
        .size = 95,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_SitrusBerry,
        .description2 = sBerryDescription_SitrusBerryFlavor,
        .stageDuration = 6,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("フィラ$$$$"),
        .firmness = 2,
        .size = 100,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_FigyBerry,
        .description2 = sBerryDescription_FigyBerryFlavor,
        .stageDuration = 6,
        .spicy = 10,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("ウイ$$$$$"),
        .firmness = 3,
        .size = 115,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_WikiBerry,
        .description2 = sBerryDescription_WikiBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 10,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("マゴ$$$$$"),
        .firmness = 3,
        .size = 126,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_MagoBerry,
        .description2 = sBerryDescription_MagoBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 0,
        .sweet = 10,
        .bitter = 0,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("バンジ$$$$"),
        .firmness = 5,
        .size = 64,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_AguavBerry,
        .description2 = sBerryDescription_AguavBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 10,
        .sour = 0,
        .smoothness = 25,
    },
    {
        .name = __("イア$$$$$"),
        .firmness = 2,
        .size = 223,
        .maxYield = 3,
        .minYield = 2,
        .description1 = sBerryDescription_IapapaBerry,
        .description2 = sBerryDescription_IapapaBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 10,
        .smoothness = 25,
    },
    {
        .name = __("ズリ$$$$$"),
        .firmness = 4,
        .size = 120,
        .maxYield = 6,
        .minYield = 3,
        .description1 = sBerryDescription_RazzBerry,
        .description2 = sBerryDescription_RazzBerryFlavor,
        .stageDuration = 1,
        .spicy = 10,
        .dry = 10,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 20,
    },
    {
        .name = __("ブリー$$$$"),
        .firmness = 2,
        .size = 108,
        .maxYield = 6,
        .minYield = 3,
        .description1 = sBerryDescription_BlukBerry,
        .description2 = sBerryDescription_BlukBerryFlavor,
        .stageDuration = 1,
        .spicy = 0,
        .dry = 10,
        .sweet = 10,
        .bitter = 0,
        .sour = 0,
        .smoothness = 20,
    },
    {
        .name = __("ナナ$$$$$"),
        .firmness = 4,
        .size = 77,
        .maxYield = 6,
        .minYield = 3,
        .description1 = sBerryDescription_NanabBerry,
        .description2 = sBerryDescription_NanabBerryFlavor,
        .stageDuration = 1,
        .spicy = 0,
        .dry = 0,
        .sweet = 10,
        .bitter = 10,
        .sour = 0,
        .smoothness = 20,
    },
    {
        .name = __("セシナ$$$$"),
        .firmness = 5,
        .size = 74,
        .maxYield = 6,
        .minYield = 3,
        .description1 = sBerryDescription_WepearBerry,
        .description2 = sBerryDescription_WepearBerryFlavor,
        .stageDuration = 1,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("パイル$$$$"),
        .firmness = 3,
        .size = 80,
        .maxYield = 6,
        .minYield = 3,
        .description1 = sBerryDescription_PinapBerry,
        .description2 = sBerryDescription_PinapBerryFlavor,
        .stageDuration = 1,
        .spicy = 10,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("ザロク$$$$"),
        .firmness = 4,
        .size = 135,
        .maxYield = 6,
        .minYield = 2,
        .description1 = sBerryDescription_PomegBerry,
        .description2 = sBerryDescription_PomegBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 0,
        .sweet = 10,
        .bitter = 10,
        .sour = 0,
        .smoothness = 20,
    },
    {
        .name = __("ネコブ$$$$"),
        .firmness = 3,
        .size = 150,
        .maxYield = 6,
        .minYield = 2,
        .description1 = sBerryDescription_KelpsyBerry,
        .description2 = sBerryDescription_KelpsyBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 10,
        .sweet = 0,
        .bitter = 10,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("タポル$$$$"),
        .firmness = 3,
        .size = 110,
        .maxYield = 6,
        .minYield = 2,
        .description1 = sBerryDescription_QualotBerry,
        .description2 = sBerryDescription_QualotBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 0,
        .sweet = 10,
        .bitter = 0,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("ロメ$$$$$"),
        .firmness = 3,
        .size = 162,
        .maxYield = 6,
        .minYield = 2,
        .description1 = sBerryDescription_HondewBerry,
        .description2 = sBerryDescription_HondewBerryFlavor,
        .stageDuration = 3,
        .spicy = 10,
        .dry = 10,
        .sweet = 0,
        .bitter = 10,
        .sour = 0,
        .smoothness = 20,
    },
    {
        .name = __("ウブ$$$$$"),
        .firmness = 2,
        .size = 149,
        .maxYield = 6,
        .minYield = 2,
        .description1 = sBerryDescription_GrepaBerry,
        .description2 = sBerryDescription_GrepaBerryFlavor,
        .stageDuration = 3,
        .spicy = 0,
        .dry = 10,
        .sweet = 10,
        .bitter = 0,
        .sour = 10,
        .smoothness = 20,
    },
    {
        .name = __("マトマ$$$$"),
        .firmness = 2,
        .size = 200,
        .maxYield = 4,
        .minYield = 2,
        .description1 = sBerryDescription_TamatoBerry,
        .description2 = sBerryDescription_TamatoBerryFlavor,
        .stageDuration = 6,
        .spicy = 20,
        .dry = 10,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 30,
    },
    {
        .name = __("モコシ$$$$"),
        .firmness = 3,
        .size = 75,
        .maxYield = 4,
        .minYield = 2,
        .description1 = sBerryDescription_CornnBerry,
        .description2 = sBerryDescription_CornnBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 20,
        .sweet = 10,
        .bitter = 0,
        .sour = 0,
        .smoothness = 30,
    },
    {
        .name = __("ゴス$$$$$"),
        .firmness = 3,
        .size = 140,
        .maxYield = 4,
        .minYield = 2,
        .description1 = sBerryDescription_MagostBerry,
        .description2 = sBerryDescription_MagostBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 0,
        .sweet = 20,
        .bitter = 10,
        .sour = 0,
        .smoothness = 30,
    },
    {
        .name = __("ラブタ$$$$"),
        .firmness = 2,
        .size = 226,
        .maxYield = 4,
        .minYield = 2,
        .description1 = sBerryDescription_RabutaBerry,
        .description2 = sBerryDescription_RabutaBerryFlavor,
        .stageDuration = 6,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 20,
        .sour = 10,
        .smoothness = 30,
    },
    {
        .name = __("ノメル$$$$"),
        .firmness = 5,
        .size = 285,
        .maxYield = 4,
        .minYield = 2,
        .description1 = sBerryDescription_NomelBerry,
        .description2 = sBerryDescription_NomelBerryFlavor,
        .stageDuration = 6,
        .spicy = 10,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 20,
        .smoothness = 30,
    },
    {
        .name = __("ノワキ$$$$"),
        .firmness = 2,
        .size = 133,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_SpelonBerry,
        .description2 = sBerryDescription_SpelonBerryFlavor,
        .stageDuration = 18,
        .spicy = 40,
        .dry = 10,
        .sweet = 0,
        .bitter = 0,
        .sour = 0,
        .smoothness = 70,
    },
    {
        .name = __("シーヤ$$$$"),
        .firmness = 1,
        .size = 244,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_PamtreBerry,
        .description2 = sBerryDescription_PamtreBerryFlavor,
        .stageDuration = 18,
        .spicy = 0,
        .dry = 40,
        .sweet = 10,
        .bitter = 0,
        .sour = 0,
        .smoothness = 70,
    },
    {
        .name = __("カイス$$$$"),
        .firmness = 2,
        .size = 250,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_WatmelBerry,
        .description2 = sBerryDescription_WatmelBerryFlavor,
        .stageDuration = 18,
        .spicy = 0,
        .dry = 0,
        .sweet = 40,
        .bitter = 10,
        .sour = 0,
        .smoothness = 70,
    },
    {
        .name = __("ドリ$$$$$"),
        .firmness = 3,
        .size = 280,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_DurinBerry,
        .description2 = sBerryDescription_DurinBerryFlavor,
        .stageDuration = 18,
        .spicy = 0,
        .dry = 0,
        .sweet = 0,
        .bitter = 40,
        .sour = 10,
        .smoothness = 70,
    },
    {
        .name = __("ベリブ$$$$"),
        .firmness = 1,
        .size = 300,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_BelueBerry,
        .description2 = sBerryDescription_BelueBerryFlavor,
        .stageDuration = 18,
        .spicy = 10,
        .dry = 0,
        .sweet = 0,
        .bitter = 0,
        .sour = 40,
        .smoothness = 70,
    },
    {
        .name = __("チイラ$$$$"),
        .firmness = 4,
        .size = 111,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_LiechiBerry,
        .description2 = sBerryDescription_LiechiBerryFlavor,
        .stageDuration = 24,
        .spicy = 40,
        .dry = 0,
        .sweet = 40,
        .bitter = 0,
        .sour = 10,
        .smoothness = 80,
    },
    {
        .name = __("リュガ$$$$"),
        .firmness = 4,
        .size = 33,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_GanlonBerry,
        .description2 = sBerryDescription_GanlonBerryFlavor,
        .stageDuration = 24,
        .spicy = 0,
        .dry = 40,
        .sweet = 0,
        .bitter = 40,
        .sour = 0,
        .smoothness = 80,
    },
    {
        .name = __("カムラ$$$$"),
        .firmness = 4,
        .size = 95,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_SalacBerry,
        .description2 = sBerryDescription_SalacBerryFlavor,
        .stageDuration = 24,
        .spicy = 0,
        .dry = 0,
        .sweet = 40,
        .bitter = 0,
        .sour = 40,
        .smoothness = 80,
    },
    {
        .name = __("ヤタピ$$$$"),
        .firmness = 4,
        .size = 237,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_PetayaBerry,
        .description2 = sBerryDescription_PetayaBerryFlavor,
        .stageDuration = 24,
        .spicy = 40,
        .dry = 0,
        .sweet = 0,
        .bitter = 40,
        .sour = 0,
        .smoothness = 80,
    },
    {
        .name = __("ズア$$$$$"),
        .firmness = 3,
        .size = 75,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_ApicotBerry,
        .description2 = sBerryDescription_ApicotBerryFlavor,
        .stageDuration = 24,
        .spicy = 0,
        .dry = 40,
        .sweet = 0,
        .bitter = 0,
        .sour = 40,
        .smoothness = 80,
    },
    {
        .name = __("サン$$$$$"),
        .firmness = 2,
        .size = 97,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_LansatBerry,
        .description2 = sBerryDescription_LansatBerryFlavor,
        .stageDuration = 24,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 30,
    },
    {
        .name = __("スター$$$$"),
        .firmness = 5,
        .size = 153,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_StarfBerry,
        .description2 = sBerryDescription_StarfBerryFlavor,
        .stageDuration = 24,
        .spicy = 10,
        .dry = 10,
        .sweet = 10,
        .bitter = 10,
        .sour = 10,
        .smoothness = 30,
    },
    {
        .name = __("ナゾ$$$$$"),
        .firmness = 0,
        .size = 0,
        .maxYield = 2,
        .minYield = 1,
        .description1 = sBerryDescription_EnigmaBerry,
        .description2 = sBerryDescription_EnigmaBerryFlavor,
        .stageDuration = 24,
        .spicy = 40,
        .dry = 40,
        .sweet = 40,
        .bitter = 40,
        .sour = 40,
        .smoothness = 40,
    },
};

extern const struct Berry gBerries[];

static const struct BerryTree gBlankBerryTree = {0};

extern u8 S_BerryTree[];
extern u16 gSpecialVar_LastTalked;
extern u16 gSpecialVar_0x8004;
extern u16 gSpecialVar_0x8005;
extern u16 gSpecialVar_0x8006;

/*
    An enigma berry is a type of berry which functions
    as though it is a custom berry. Because it behaves
    like its a custom berry, it doesn't hold an identity
    represented in its icons or descriptions, leaving its
    information to be decided by the e-reader cards
    which were intended to deliver these custom
    berries.
*/

static u8 CalcBerryYield(struct BerryTree *tree);
static u16 GetStageDurationByBerryType(u8 berry);


// unused
// this could be static, but making it so causes a compile-time warning.
void ClearEnigmaBerries(void)
{
    CpuFill16(0, &gSaveBlock1.enigmaBerry, sizeof(gSaveBlock1.enigmaBerry));
}

void SetEnigmaBerry(u8 *src)
{
    // initialize the enigma berry by copying the data from the script.
    u32 i;
    u8 *dest = (u8*)&gSaveBlock1.enigmaBerry;

    for (i = 0; i < sizeof(gSaveBlock1.enigmaBerry); i++)
        dest[i] = src[i];

    // at this point, the description pointer is not yet initialized. we need to initialize it since
    // we dont know where in memory this is going to be. set the berry desc pointers to the
    // EnigmaBerry struct's description arrays since these are where the descriptions are stored.
    gSaveBlock1.enigmaBerry.berry.description1 = gSaveBlock1.enigmaBerry.description1;
    gSaveBlock1.enigmaBerry.berry.description2 = gSaveBlock1.enigmaBerry.description2;
}

static u32 GetEnigmaBerryChecksum(struct EnigmaBerry *enigmaBerry)
{
    const u8 *description1;
    const u8 *description2;
    u32 i;
    u32 checksum;
    u8 *dest;

    // the description pointers could be pointing to anywhere in memory. we do not want these
    // pointers to factor into the checksum as it will produce a different result every time: so
    // back the pointers up and set them to null so the checksum is safe to calculate.
    description1 = gSaveBlock1.enigmaBerry.berry.description1;
    description2 = gSaveBlock1.enigmaBerry.berry.description2;
    gSaveBlock1.enigmaBerry.berry.description1 = NULL;
    gSaveBlock1.enigmaBerry.berry.description2 = NULL;

    dest = (u8*)enigmaBerry;
    checksum = 0;
    for (i = 0; i < ((u32)&gSaveBlock1.enigmaBerry.checksum - (u32)&gSaveBlock1.enigmaBerry); i++)
        checksum += dest[i];

    // the checksum is calculated: the descriptions are safe to restore now.
    gSaveBlock1.enigmaBerry.berry.description1 = description1;
    gSaveBlock1.enigmaBerry.berry.description2 = description2;

    return checksum;
}


// due to e-reader scans being particularly volatile to failure, it is a requirement to check for
// their integrity here due to scans possibly failing to produce the correct result.
bool32 IsEnigmaBerryValid(void)
{
    if (gSaveBlock1.enigmaBerry.berry.stageDuration == 0)
        return FALSE;
    if (gSaveBlock1.enigmaBerry.berry.maxYield == 0)
        return FALSE;
    if (GetEnigmaBerryChecksum(&gSaveBlock1.enigmaBerry) != gSaveBlock1.enigmaBerry.checksum)
        return FALSE;
    return TRUE;
}

const struct Berry *GetBerryInfo(u8 berry)
{
    // when getting the pointer to the berry info, enigma berries are handled differently. if your
    // berry is an Enigma Berry and its checksum is valid, fetch the pointer to its information in
    // the save block.
    if (berry == ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) && IsEnigmaBerryValid())
        return &gSaveBlock1.enigmaBerry.berry;
    else
    {
        // invalid berries will be flattened into a cheri berry. Interestingly, if your berry was
        // an enigma berry whos checksum failed, the game will use the Enigma Berry information
        // for this: meaning if you see the Enigma Berry information, its actually because the
        // checksum failed.
        if (berry == BERRY_NONE || berry > ITEM_TO_BERRY(LAST_BERRY_INDEX))
            berry = ITEM_TO_BERRY(FIRST_BERRY_INDEX);
        return &gBerries[berry - 1];
    }
}

// the save file can handle up to a number of 128 berry trees as indicated by its definition
// in global.h. Interestingly, this function does not check that limit of 128.
static struct BerryTree *GetBerryTreeInfo(u8 id)
{
    return &gSaveBlock1.berryTrees[id];
}

// this was called because the berry script was successful: meaning the player chose to
// water the tree. We need to check for the current tree stage and set the appropriate
// water flag to true.
bool32 ObjectEventInteractionWaterBerryTree(void)
{
    // GetBerryTreeInfo does not sanitize the tree retrieved, but there are no known
    // instances where this can cause problems.
    struct BerryTree *tree = GetBerryTreeInfo(ObjectEventGetBerryTreeId(gSelectedObjectEvent));

    switch (tree->stage)
    {
    case BERRY_STAGE_PLANTED:
        tree->watered1 = TRUE;
        break;
    case BERRY_STAGE_SPROUTED:
        tree->watered2 = TRUE;
        break;
    case BERRY_STAGE_TALLER:
        tree->watered3 = TRUE;
        break;
    case BERRY_STAGE_FLOWERING:
        tree->watered4 = TRUE;
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

bool8 IsPlayerFacingUnplantedSoil(void)
{
    if (GetObjectEventScriptPointerPlayerFacing() == S_BerryTree
     && GetStageByBerryTreeId(ObjectEventGetBerryTreeId(gSelectedObjectEvent)) == BERRY_STAGE_NO_BERRY)
        return TRUE;
    else
        return FALSE;
}

bool8 TryToWaterBerryTree(void)
{
    if (GetObjectEventScriptPointerPlayerFacing() != S_BerryTree)
        return FALSE;
    else
        return ObjectEventInteractionWaterBerryTree();
}

void ClearBerryTrees(void)
{
    int i;
    struct SaveBlock1 *saveBlock1 = &gSaveBlock1;
    struct BerryTree berryTree = gBlankBerryTree;

    for (i = 0; i < MAX_BERRY_TREES; i++)
        saveBlock1->berryTrees[i] = berryTree;
}

// when the player does not interact with the tree for a period of time, this is called
// to advance the grow state.
static bool32 BerryTreeGrow(struct BerryTree *tree)
{
    if (tree->growthSparkle)
        return FALSE;
    switch (tree->stage)
    {
    case BERRY_STAGE_NO_BERRY:
        return FALSE;
    case BERRY_STAGE_FLOWERING:
        tree->berryYield = CalcBerryYield(tree);
    case BERRY_STAGE_PLANTED:
    case BERRY_STAGE_SPROUTED:
    case BERRY_STAGE_TALLER:
        tree->stage++;
        break;
    case BERRY_STAGE_BERRIES:
        tree->watered1 = 0;
        tree->watered2 = 0;
        tree->watered3 = 0;
        tree->watered4 = 0;
        tree->berryYield = 0;
        tree->stage = BERRY_STAGE_SPROUTED;
        if (++tree->regrowthCount == BERRY_REGROW_LIMIT)
            *tree = gBlankBerryTree;
        break;
    }
    return TRUE;
}

void BerryTreeTimeUpdate(s32 minutesPassed)
{
    int i;
    struct BerryTree *tree;

    for (i = 0; i < MAX_BERRY_TREES; i++)
    {
        tree = &gSaveBlock1.berryTrees[i];

        if (tree->berry != BERRY_NONE && tree->stage != BERRY_STAGE_NO_BERRY && tree->growthSparkle == FALSE)
        {
            // the player has waited too long to water the berry. Reset the tree. This is because
            // if the berry state is not in the unwatered state, the tree will grow anyway despite this
            // check, which means BerryTreeGrow will handle the regrow process for this, removing the
            // need for this check. This only handles the unwatered soil state.
            if (minutesPassed >= GetStageDurationByBerryType(tree->berry) * 71)
            {
                *tree = gBlankBerryTree;
            }
            else
            {
                // because time is altered below, perhaps they thought it was unsafe to change it, even
                // though that is not how passed arguments behave.
                s32 time = minutesPassed;

                while (time != 0)
                {
                    if (tree->minutesUntilNextStage > time)
                    {
                        // its been X minutes since the last berry update, so update
                        // minutesUntilNextStage appropriately to match the time offset
                        // that has passed since the update.
                        tree->minutesUntilNextStage -= time;
                        break;
                    }
                    // perform the subtraction the other way around to get the number of minutes since
                    // the inferred stage update that occured, since minutesUntilNextStage is <= time.
                    // we may need this variable to simulate multiple berry cycles in the while loop.
                    time -= tree->minutesUntilNextStage;
                    tree->minutesUntilNextStage = GetStageDurationByBerryType(tree->berry); // since the tree was inferred to update, set the new minutesUntilNextStage.
                    if (BerryTreeGrow(tree) == FALSE)
                        break;
                    if (tree->stage == BERRY_STAGE_BERRIES)
                        tree->minutesUntilNextStage *= 4;
                }
            }
        }
    }
}

void PlantBerryTree(u8 id, u8 berry, u8 stage, bool8 sparkle)
{
    struct BerryTree *tree = GetBerryTreeInfo(id);

    *tree = gBlankBerryTree;
    tree->berry = berry;
    tree->minutesUntilNextStage = GetStageDurationByBerryType(berry);
    tree->stage = stage;
    if (stage == BERRY_STAGE_BERRIES)
    {
        tree->berryYield = CalcBerryYield(tree);
        tree->minutesUntilNextStage *= 4;
    }
    if (!sparkle)
    {
        tree->growthSparkle = TRUE;
    }
}

void RemoveBerryTree(u8 id)
{
    gSaveBlock1.berryTrees[id] = gBlankBerryTree;
}

u8 GetBerryTypeByBerryTreeId(u8 id)
{
    return gSaveBlock1.berryTrees[id].berry;
}

u8 GetStageByBerryTreeId(u8 id)
{
    return gSaveBlock1.berryTrees[id].stage;
}

u8 ItemIdToBerryType(u16 item)
{
    u16 berry = item - FIRST_BERRY_INDEX;

    if (berry > LAST_BERRY_INDEX - FIRST_BERRY_INDEX)
        return ITEM_TO_BERRY(FIRST_BERRY_INDEX);
    else
        return ITEM_TO_BERRY(item);
}

static u16 BerryTypeToItemId(u16 berry)
{
    u16 item = berry - 1;

    if (item > LAST_BERRY_INDEX - FIRST_BERRY_INDEX)
        return FIRST_BERRY_INDEX;
    else
        return berry + FIRST_BERRY_INDEX - 1;
}

void GetBerryNameByBerryType(u8 berry, u8 *string)
{
    memcpy(string, GetBerryInfo(berry)->name, BERRY_NAME_LENGTH);
    string[BERRY_NAME_LENGTH] = EOS;
}

void ResetBerryTreeSparkleFlag(u8 id)
{
    GetBerryTreeInfo(id)->growthSparkle = FALSE;
}

static u8 BerryTreeGetNumStagesWatered(struct BerryTree *tree)
{
    u8 count = 0;

    if (tree->watered1)
        count++;
    if (tree->watered2)
        count++;
    if (tree->watered3)
        count++;
    if (tree->watered4)
        count++;
    return count;
}

static u8 GetNumStagesWateredByBerryTreeId(u8 id)
{
    return BerryTreeGetNumStagesWatered(GetBerryTreeInfo(id));
}

static u8 CalcBerryYieldInternal(u16 max, u16 min, u8 water)
{
    u32 randMin;
    u32 randMax;
    u32 rand;
    u32 extraYield;

    // depending on if the player gave the tree plenty of water, berry yield will be affected proportionally.

    if (water == 0)
        return min;
    else
    {
        randMin = (max - min) * (water - 1);
        randMax = (max - min) * (water);
        rand = randMin + Random() % (randMax - randMin + 1);

        if ((rand % 4) > 1)
            extraYield = rand / 4 + 1;
        else
            extraYield = rand / 4;
        return extraYield + min;
    }
}

static u8 CalcBerryYield(struct BerryTree *tree)
{
    const struct Berry *berry = GetBerryInfo(tree->berry);
    u8 min = berry->minYield;
    u8 max = berry->maxYield;

    return CalcBerryYieldInternal(max, min, BerryTreeGetNumStagesWatered(tree));
}

static u8 GetBerryCountByBerryTreeId(u8 id)
{
    return gSaveBlock1.berryTrees[id].berryYield;
}

static u16 GetStageDurationByBerryType(u8 berry)
{
    return GetBerryInfo(berry)->stageDuration * 60;
}

void ObjectEventInteractionGetBerryTreeData(void)
{
    u8 id;
    u8 berry;
    u8 localId;
    u8 group;
    u8 num;

    id = ObjectEventGetBerryTreeId(gSelectedObjectEvent);
    berry = GetBerryTypeByBerryTreeId(id);
    ResetBerryTreeSparkleFlag(id);
    localId = gSpecialVar_LastTalked;
    num = gSaveBlock1.location.mapNum;
    group = gSaveBlock1.location.mapGroup;
    if (IsBerryTreeSparkling(localId, num, group))
    {
        // we cannot allow the player to grow/interact with the tree while the tree
        // is undergoing the sparkling effect, so set the special var to the sparkling
        // state and let the event script process the flag.
        gSpecialVar_0x8004 = BERRY_STAGE_SPARKLING;
    }
    else
        gSpecialVar_0x8004 = GetStageByBerryTreeId(id);
    gSpecialVar_0x8005 = GetNumStagesWateredByBerryTreeId(id);
    gSpecialVar_0x8006 = GetBerryCountByBerryTreeId(id);
    GetBerryNameByBerryType(berry, gStringVar1);
}

void Berry_FadeAndGoToBerryBagMenu(void)
{
    SetMainCallback2(CB2_ChooseBerry);
}

void ObjectEventInteractionPlantBerryTree(void)
{
    u8 berry = ItemIdToBerryType(gSpecialVar_ItemId);

    PlantBerryTree(ObjectEventGetBerryTreeId(gSelectedObjectEvent), berry, 1, TRUE);
    ObjectEventInteractionGetBerryTreeData();
}

void ObjectEventInteractionPickBerryTree(void)
{
    u8 id = ObjectEventGetBerryTreeId(gSelectedObjectEvent);
    u8 berry = GetBerryTypeByBerryTreeId(id);

    gSpecialVar_0x8004 = AddBagItem(BerryTypeToItemId(berry), GetBerryCountByBerryTreeId(id));
}

void ObjectEventInteractionRemoveBerryTree(void)
{
    RemoveBerryTree(ObjectEventGetBerryTreeId(gSelectedObjectEvent));
    SetBerryTreeJustPicked(gSpecialVar_LastTalked, gSaveBlock1.location.mapNum, gSaveBlock1.location.mapGroup);
}

bool8 PlayerHasBerries(void)
{
    return IsBagPocketNonEmpty(BAG_BERRIES);
}


// whenever the player is not within view of the berry tree during its sparkle state, the
// sparkle state will be reset.
void ResetBerryTreeSparkleFlags(void)
{
    s16 cam_left;
    s16 cam_top;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    int i;

    GetCameraCoords(&cam_left, &cam_top);
    left = cam_left;
    top = cam_top + 3;
    right = cam_left + 14;
    bottom = top + 8;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].movementType == MOVEMENT_TYPE_BERRY_TREE_GROWTH)
        {
            cam_left = gObjectEvents[i].currentCoords.x;
            cam_top = gObjectEvents[i].currentCoords.y;
            if (left <= cam_left && cam_left <= right && top <= cam_top && cam_top <= bottom)
                ResetBerryTreeSparkleFlag(gObjectEvents[i].trainerRange_berryTreeId);
        }
    }
}
