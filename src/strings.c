#include "global.h"
#include "strings.h"
#include "contest.h"
#include "secret_base.h"

const u8 gExpandedPlaceholder_Empty[] = _("");
const u8 gExpandedPlaceholder_Kun[] = _("くん");
const u8 gExpandedPlaceholder_Chan[] = _("ちゃん");
const u8 gExpandedPlaceholder_Sapphire[] = _("サファイア");
const u8 gExpandedPlaceholder_Ruby[] = _("ルビー");
const u8 gExpandedPlaceholder_Aqua[] = _("アクア");
const u8 gExpandedPlaceholder_Magma[] = _("マグマ");
const u8 gExpandedPlaceholder_Archie[] = _("アオギリ");
const u8 gExpandedPlaceholder_Maxie[] = _("マツブサ");
const u8 gExpandedPlaceholder_Kyogre[] = _("カイオーガ");
const u8 gExpandedPlaceholder_Groudon[] = _("グラードン");
const u8 gExpandedPlaceholder_Brendan[] = _("ユウキ");
const u8 gExpandedPlaceholder_May[] = _("ハルカ");
const u8 gText_EggNickname[] = _("タマゴ");
const u8 gText_Pokemon[] = _("ポケモン");
const u8 gMainMenuString_NewGame[] = _("さいしょから　はじめる");
const u8 gMainMenuString_Continue[] = _("つづきから　はじめる");
const u8 gMainMenuString_Option[] = _("せっていを　かえる");
const u8 gMainMenuString_MysteryEvents[] = _("ふしぎな　できごと");
const u8 SystemText_UpdatingSaveExternal[] = _("がいぶデータにより　レポートを　こうしんします\nしばらく　おまちください");
const u8 SystemText_SaveUpdated[] = _("レポートが　こうしんされました！");
const u8 SystemText_SaveUpdatedExchangeBackup[] = _("レポートが　こうしんされました！\pこれいじょうレポートが　かききれないので\pバックアップカートリッジを\nこうかんしてください！\pくわしくは　にんてんどう　サービスセンター　まで\nおといあわせ　ください");
const u8 SystemText_SaveNotUpdated[] = _("レポートの　こうしんは　しっぱいしました！\pバックアップカートリッジを\nこうかんしてください！\pくわしくは　にんてんどう　サービスセンター　まで\nおといあわせ　ください");
const u8 gSaveFileCorruptMessage[] = _("レポートが　せいかくに　かかれていないので\nそのまえのレポートを　よみます！");
const u8 gSaveFileDeletedMessage[] = _("レポートの　ないようが　きえてしまった！");
const u8 gBoardNotInstalledMessage[] = _("1Mサブきばんが　ささっていません！");
const u8 gBatteryDryMessage[] = _("でんちぎれの　ために\nとけいが　うごかなくなりました\pとけいに　かんけいする　できごとは　おきませんが\nゲームを　つづけて　あそぶことは　できます");
const u8 gMainMenuString_Player[] = _("しゅじんこう");
const u8 gMainMenuString_Pokedex[] = _("ポケモンずかん");
const u8 gMainMenuString_Time[] = _("プレイじかん");
const u8 gMainMenuString_Badges[] = _("もっているバッジ");
const u8 gBirchText_Boy[] = _("おとこ");
const u8 gBirchText_Girl[] = _("おんな");
const u8 gBirchText_NewName[] = _("じぶんできめる");
#ifdef SAPPHIRE
const u8 gDefaultBoyName1[] = _("カイト$$");
#else
const u8 gDefaultBoyName1[] = _("リクヤ$$");
#endif
const u8 gDefaultBoyName2[] = _("ヒロアキ$");
const u8 gDefaultBoyName3[] = _("ヒトシ$$");
const u8 gDefaultBoyName4[] = _("ケイ$$$");
#ifdef SAPPHIRE
const u8 gDefaultGirlName1[] = _("ナミ$$$");
#else
const u8 gDefaultGirlName1[] = _("ムツミ$$");
#endif
const u8 gDefaultGirlName2[] = _("アイコ$$");
const u8 gDefaultGirlName3[] = _("マキコ$$");
const u8 gDefaultGirlName4[] = _("キョウコ$");
const u8 gSystemText_IntroWeCall[] = _("ポケットモンスター\n……すなわち　ポケモン");
const u8 gSystemText_NewPara[] = _("\p");

#include "data/pokemon/pokedex_text.h"

const u8 gMenuText_HOFEntryCongratulations[] = _("でんどういり　おめでとう！");

const u8 gMenuText_WelcomeToHOFAndDexRating[] = _("みつけた　ポケモン　{STR_VAR_1}！\nつかまえた　ポケモン　{STR_VAR_2}！\pオダマキはかせの\nポケモンずかん　ひょうか！\pオダマキ『どれどれ\p");

const u8 gMenuText_HOFSaving[] = _("ここまでの　レポートを　かきしるしています！\nでんげんを　きらないでください");

const u8 gMenuText_HOFCorrupt[] = _("でんどういりの　きろくが　こわれています！");

const u8 gMenuText_HOFNumber[] = _("だい　　　かい　でんどういり！$");

const u8 gMenuText_HOFCongratulations[] = _("リーグ　チャンピオン！　おめでとう！$");

const u8 gOtherText_Number2[] = _("No、");

const u8 gOtherText_Level3[] = _("Lv");

const u8 gOtherText_IDNumber[] = _("IDNo、／");

const u8 gOtherText_Name[] = _("なまえ");

const u8 gOtherText_IDNumber2[] = _("IDNo、");

const u8 gOtherText_BirchInTrouble[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GREY}オダマキはかせが　ピンチだ！\nポケモンを　だして　たすけてあげよう！");

const u8 gOtherText_DoYouChoosePoke[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GREY}このポケモンにしますか？");

const u8 gOtherText_Poke[] = _("ポケモン");

const u8 gSystemText_SaveErrorExchangeBackup[] = _("レポートが　かけませんでした\pバックアップカートリッジを\nこうかんしてください！");

const u8 gOtherText_FlyToWhere[] = _("どこへ　とびますか？");

const u8 OtherText_Use[] = _("つかう");

const u8 OtherText_Toss[] = _("すてる");

const u8 OtherText_Register[] = _("とうろく");

const u8 OtherText_Give2[] = _("もたせる");

const u8 OtherText_CheckTag[] = _("タグをみる");

const u8 OtherText_Confirm[] = _("けってい");

const u8 gOtherText_Walk[] = _("おりる");

const u8 gOtherText_Exit[] = _("もどる");

const u8 gOtherText_CancelNoTerminator[] = _("やめる");

const u8 gText_EmptyString[] = _("");

const u8 gOtherText_CancelWithTerminator[] = _("キャンセル");

const u8 OtherText_Item[] = _("もちもの");

const u8 OtherText_Mail[] = _("メール");

const u8 OtherText_Take2[] = _("あずかる");

const u8 OtherText_Store[] = _("あずける");

const u8 gOtherText_Check[] = _("みる");

const u8 gOtherText_None[] = _("なし");

const u8 gOtherText_ThreeQuestions2[] = _("？？？");

const u8 gOtherText_FiveQuestions[] = _("？？？？？");

const u8 gOtherText_Slash[] = _("／");

const u8 gOtherText_OneDash[] = _("ー");

const u8 gOtherText_TwoDashes[] = _("ーー");

const u8 gOtherText_ThreeDashes2[] = _("ーーー");

const u8 gOtherText_MaleSymbol2[] = _("♂");

const u8 gOtherText_FemaleSymbol2[] = _("♀");

const u8 gOtherText_Lv[] = _("Lv");

const u8 gOtherText_TallPlusAndRightArrow[] = _("{ESCAPE}\p");

const u8 gOtherText_RightArrowControl[] = _("{ESCAPE}\l");

const u8 gMenuText_GoBackToPrev[] = _("まえに　もどります！");

const u8 gOtherText_WhatWillYouDo[] = _("なにを　しますか？");

const u8 gOtherText_xString1[] = _("×{STR_VAR_1}");

const u8 gOtherText_Berry2[] = _("のみ");

const u8 gOtherText_Coins2[] = _("{STR_VAR_1}まい");

const u8 gOtherText_CloseBag[] = _("バッグをとじる");

const u8 OtherText_TheField3[] = _("フィールドへ$$");

const u8 OtherText_TheBattle[] = _("せんとうへ$$$");

const u8 OtherText_ThePokeList[] = _("ポケモンリストへ");

const u8 OtherText_TheShop[] = _("ショップへ$$$");

const u8 OtherText_TheField[] = _("フィールドへ$$");

const u8 OtherText_TheField2[] = _("フィールドへ$$");

const u8 OtherText_ThePC[] = _("パソコンへ$$$");

const u8 gOtherText_ReturnTo[] = _("もどります");

const u8 gOtherText_WhatWillYouDo2[] = _("どうしますか？");

const u8 gOtherText_CantWriteMail[] = _("ここで　メールを\nかくことは　できません！");

const u8 gOtherText_NoPokemon[] = _("ポケモンが　いませんよ！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_SwitchWhichItem[] = _("どれと\nいれかえ　ますか？");

const u8 gOtherText_CantBeHeld[] = _("{STR_VAR_1}　を\nもたせることは　できません！");

const u8 gOtherText_CantBeHeldHere[] = _("ここでは　{STR_VAR_1}　を\nもたせることは　できません！");

const u8 gOtherText_HowManyToDeposit[] = _("いくつ　あずけますか？");

const u8 gOtherText_DepositedItems[] = _("{STR_VAR_1}　を\n{STR_VAR_2}コ　あずけました");

const u8 gOtherText_NoRoomForItems[] = _("これいじょう\nあずけられません！");

const u8 gOtherText_CantStoreSomeoneItem[] = _("パソコンに　\nひとから　あずかった\nものは　いれられません！");

const u8 gOtherText_TooImportant[] = _("これは　とても\nたいせつなモノ　なので\nすてられません！");

const u8 gOtherText_HowManyToToss[] = _("いくつ　すてますか？");

const u8 gOtherText_ThrewAwayItem[] = _("{STR_VAR_1}　を\n{STR_VAR_2}コ　すてました");

const u8 gOtherText_OkayToThrowAwayPrompt[] = _("{STR_VAR_1}　を\n{STR_VAR_2}コ　すてても\nよろしいですか？");

const u8 gOtherText_DadsAdvice[] = _("おとうさんの　ことば……\n{PLAYER}！　こういうものには\lつかいどきが　あるんだ！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantGetOffBike[] = _("ここでは　おりられない！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ItemfinderResponding[] = _("おっ！\nマシンが　はんのう　しているぞ！\pちかくに　どうぐが　うまってる！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ItemfinderItemUnderfoot[] = _("マシンが　あしもとで\nすごく　はんのう　しているぞ！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_NoResponse[] = _("……　……　ふう！\n……　なんにも　はんのう　しない{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_Coins3[] = _("あなたの　コイン\n{STR_VAR_1}まい{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_BootedTM[] = _("わざマシンを　きどうした！");

const u8 gOtherText_BootedHM[] = _("ひでんマシンを　きどうした！");

const u8 gOtherText_ContainsMove[] = _("なかには　{STR_VAR_1}が\nきろくされていた！\p{STR_VAR_1}を\nポケモンに　おぼえさせますか？");

const u8 gOtherText_UsedItem[] = _("{PLAYER}は\n{STR_VAR_2}を　つかった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_RepelLingers[] = _("まだ　まえに　つかった　スプレーの\nこうかが　のこってます！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_UsedFlute[] = _("{PLAYER}は\n{STR_VAR_2}を　つかった！\pポケモンと\nそうぐう　しやすくなった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_UsedRepel[] = _("{PLAYER}は\n{STR_VAR_2}を　つかった！\pポケモンと\nそうぐう　しにくくなった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_BoxIsFull[] = _("ボックスが　いっぱい　です！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_Size[] = _("おおきさ");

const u8 gOtherText_Firm[] = _("かたさ");

const u8 gContestStatsText_Unknown1[] = _("{STR_VAR_1}、{STR_VAR_2}cm");

const u8 ContestStatsText_VerySoft[] = _("とても　やわらかい");

const u8 ContestStatsText_Soft[] = _("やわらかい");

const u8 ContestStatsText_Hard[] = _("かたい");

const u8 ContestStatsText_VeryHard[] = _("とても　かたい");

const u8 ContestStatsText_SuperHard[] = _("とてつもなく　かたい");

const u8 ContestStatsText_RedPokeBlock[] = _("あかいポロック");

const u8 ContestStatsText_BluePokeBlock[] = _("あおいポロック");

const u8 ContestStatsText_PinkPokeBlock[] = _("ももいろポロック");

const u8 ContestStatsText_GreenPokeBlock[] = _("みどりのポロック");

const u8 ContestStatsText_YellowPokeBlock[] = _("きいろのポロック");

const u8 ContestStatsText_PurplePokeBlock[] = _("むらさきポロック");

const u8 ContestStatsText_IndigoPokeBlock[] = _("こんいろポロック");

const u8 ContestStatsText_BrownPokeBlock[] = _("ちゃいろポロック");

const u8 ContestStatsText_LiteBluePokeBlock[] = _("そらいろポロック");

const u8 ContestStatsText_OlivePokeBlock[] = _("きみどりポロック");

const u8 ContestStatsText_GrayPokeBlock[] = _("はいいろポロック");

const u8 ContestStatsText_BlackPokeBlock[] = _("くろいポロック");

const u8 ContestStatsText_WhitePokeBlock[] = _("しろいポロック");

const u8 ContestStatsText_GoldPokeBlock[] = _("きんいろポロック");

const u8 gContestStatsText_Spicy[] = _("からい");

const u8 gContestStatsText_Dry[] = _("しぶい");

const u8 gContestStatsText_Sweet[] = _("あまい");

const u8 gContestStatsText_Bitter[] = _("にがい");

const u8 gContestStatsText_Sour[] = _("すっぱい");

const u8 gContestStatsText_Tasty[] = _("うまい");

const u8 gContestStatsText_Feel[] = _("こまかさ");

const u8 gContestStatsText_StowCase[] = _("ケースをしまう");

const u8 gContestStatsText_ThrowAwayPrompt[] = _("{STR_VAR_1}を\nすてても　よろしいですか？");

const u8 gContestStatsText_WasThrownAway[] = _("{STR_VAR_1}を\nすてました");

const u8 gContestStatsText_NormallyAte[] = _("{STR_VAR_1}は　{STR_VAR_2}を\nたべた！{PAUSE_UNTIL_PRESS}");

const u8 gContestStatsText_HappilyAte[] = _("{STR_VAR_1}は　{STR_VAR_2}を\nよろこんで　たべた！{PAUSE_UNTIL_PRESS}");

const u8 gContestStatsText_DisdainfullyAte[] = _("{STR_VAR_1}は　{STR_VAR_2}を\nいやそうに　たべた！{PAUSE_UNTIL_PRESS}");

const u8 MartText_Buy[] = _("かいに　きた");

const u8 MartText_Sell[] = _("うりに　きた");

const u8 MartText_Quit2[] = _("なんでもないです");

const u8 gOtherText_QuitShopping[] = _("かいもの　を　やめます");

const u8 gOtherText_HowManyYouWant[] = _("{STR_VAR_1}　を\nいくつ　おかいあげに　なりますか？");

const u8 gOtherText_ThatWillBe[] = _("{STR_VAR_1}を　{STR_VAR_2}コで\n{STR_VAR_3}¥　おかいあげですか？");

const u8 gOtherText_ThatWillBe2[] = _("{STR_VAR_1}　だね！\n{STR_VAR_2}¥　だけど　かうかい？");

const u8 gOtherText_ThatWillBe3[] = _("{STR_VAR_1}　ですね！\n{STR_VAR_2}¥　だけど　かいますか？");

const u8 gOtherText_HereYouGo[] = _("はい　まいど！\nありがとう　ございます");

const u8 gOtherText_HereYouGo2[] = _("どうも　ありがとう！\nじたくの　パソコンに　おくって　おきますね！");

const u8 gOtherText_HereYouGo3[] = _("どうも　ありがとう！\nじたくの　パソコンに　おくって　おくね！");

const u8 gOtherText_NotEnoughMoney[] = _("おかねが　たりないですよ！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_NoRoomFor[] = _("それ　いじょう\nもちきれない　ですよ！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_SpaceForIsFull[] = _("{STR_VAR_1}　を\nいれる　ばしょが　いっぱいです{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_AnythingElse[] = _("その　ほかに　わたしどもで\nなにか　おちからに　なれることは？");

const u8 gOtherText_CanIHelpYou[] = _("その　ほかに\nなにか　ちからに　なれることは？");

const u8 gOtherText_FreePremierBall[] = _("プレミアボール　1コ\nおまけ　しておきますね！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantBuyThat[] = _("{STR_VAR_2}　を\nかいとるわけには　いきません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_HowManyToSell[] = _("{STR_VAR_2}　を\nいくつ　うりますか？");

const u8 gOtherText_CanPay[] = _("{STR_VAR_1}¥　で　ひきとらせて　いただきます\nよろしいですか？");

const u8 gOtherText_SoldItem[] = _("{STR_VAR_2}　を　わたして\n{STR_VAR_1}¥　うけとった！");

const u8 OtherText_Money[] = _("{STR_VAR_1}¥");

const u8 OtherText_Shift[] = _("いれかえる");

const u8 OtherText_SendOut[] = _("せんとうにだす");

const u8 OtherText_Switch2[] = _("ならびかえ");

const u8 OtherText_Summary[] = _("つよさをみる");

const u8 OtherText_Moves[] = _("つかえるわざ");

const u8 OtherText_Enter2[] = _("さんかする");

const u8 OtherText_NoEntry[] = _("さんかしない");

const u8 OtherText_Take[] = _("メールを　とる");

const u8 OtherText_Read2[] = _("メールを　よむ");

const u8 gOtherText_Hp2[] = _("たいりょく");

const u8 gOtherText_SpAtk2[] = _("とくこう");

const u8 gOtherText_SpDef2[] = _("とくぼう");

const u8 gOtherText_WontHaveAnyEffect[] = _("つかっても　こうかがないよ{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantUseOnPoke[] = _("そのポケモンには\nつかえません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantBeSwitched[] = _("{STR_VAR_1}を　もどすことが\nできない！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_AlreadyBattle[] = _("{STR_VAR_1}は　すでに\nせんとうに　でています{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_AlreadySelected[] = _("{STR_VAR_1}は　すでに\nせんたく　されています{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_NoEnergyLeft[] = _("{STR_VAR_1}は　たたかうための\nげんきが　のこっていません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantSwitchPokeWithYours[] = _("{STR_VAR_1}の　ポケモンは　じぶんの\nポケモンと　いれかえることは　できません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_EGGCantBattle[] = _("タマゴを\nせんとうに　だすことは　できません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CantBeUsedBadge[] = _("あたらしい　バッジを　てにするまで\nまだ　つかえません");

const u8 gOtherText_NoMoreThreePoke[] = _("さんか　できる　ポケモンは\n3びき　まで　です！");

const u8 gOtherText_SendRemovedMailPrompt[] = _("とった　メールを　パソコンに\nてんそうしますか？");

const u8 gOtherText_MailWasSent[] = _("メールを　パソコンに\nてんそうしました{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_MailboxIsFull[] = _("パソコンの　メールボックスが\nいっぱいです！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_MailRemovedMessageLost[] = _("メールを　とると　メッセージが\nきえてしまいますが　よろしいですか？");

const u8 gOtherText_MailMustBeRemoved[] = _("メールを　はずさないと\nどうぐは　もてません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_WasGivenToHold[] = _("{STR_VAR_1}に\n{STR_VAR_2}を　もたせた！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_AlreadyHolding[] = _("{STR_VAR_1}は　すでに\n{STR_VAR_2}を　もっています\pもっている　どうぐを\nとりかえますか？");

const u8 gOtherText_NotHoldingAnything[] = _("{STR_VAR_1}は　なにも\nどうぐを　もって　いません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ReceivedTheThingFrom[] = _("{STR_VAR_1}から\n{STR_VAR_2}を　あずかりました！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_MailTaken[] = _("ポケモンから　メールを\nとりました！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_TakenAndReplaced[] = _("{STR_VAR_2}を　あずかって\nあらたに　{STR_VAR_1}を　もたせました！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_PokeHoldingItemCantMail[] = _("すでに　どうぐを　もっているので\nメールを　もたせることが　できません{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_MailTransferredMailbox[] = _("ボックスから　メールを　うつしました{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_BagFullCannotRemoveItem[] = _("バッグが　いっぱいで\nポケモンの　どうぐを　うけとれません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_LearnedMove[] = _("{STR_VAR_1}は　あたらしく\n{STR_VAR_2}を　おぼえた！");

const u8 gOtherText_NotCompatible[] = _("{STR_VAR_1}と　{STR_VAR_2}は\nあいしょうが　わるかった！\p{STR_VAR_2}は　おぼえられない！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_WantsToLearn[] = _("{STR_VAR_1}は　あたらしく\n{STR_VAR_2}を　おぼえたい……！\pしかし　{STR_VAR_1}は　わざを　4つ\nおぼえるので　せいいっぱいだ！\p{STR_VAR_2}の　かわりに\nほかの　わざを　わすれさせますか？");

const u8 gOtherText_StopTryingTo[] = _("それでは……　{STR_VAR_2}を\nおぼえるのを　あきらめますか？");

const u8 gOtherText_DidNotLearnMove2[] = _("{STR_VAR_1}は　{STR_VAR_2}を\nおぼえずに　おわった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_WhichMoveToForget2[] = _("どの　わざを\nわすれさせたい？{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ForgetMove123_2[] = _("{PAUSE 32}1　{PAUSE 15}2の　{PAUSE 15}…{PAUSE 15}…{PAUSE 15}…　{PAUSE 15}{PLAY_SE SE_BALL_BOUNCE_1}ポカン！\p{STR_VAR_1}は　{STR_VAR_2}の\nつかいかたを　きれいに　わすれた！\pそして……！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_AlreadyKnows[] = _("{STR_VAR_1}は　すでに\n{STR_VAR_2}を　おぼえています{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_HPRestoredBy[] = _("{STR_VAR_1}の　たいりょくが\n{STR_VAR_2}　かいふくした{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CuredPoisoning[] = _("{STR_VAR_1}の　どくは\nきれい　さっぱり　なくなった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_CuredParalysis[] = _("{STR_VAR_1}の　からだの\nしびれが　とれた{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_WokeUp[] = _("{STR_VAR_1}は\nめを　さました{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_BurnHealed[] = _("{STR_VAR_1}の\nやけどが　なおった{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ThawedOut[] = _("{STR_VAR_1}の　からだの\nこおりが　とけた{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_PPRestored[] = _("わざポイントが\nかいふくした！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_RegainedHealth[] = _("{STR_VAR_1}は\nげんきを　とりもどした！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_BecameHealthy[] = _("{STR_VAR_1}は\nけんこうになった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_PPIncreased[] = _("{STR_VAR_1}の\nわざポイントが　ふえた！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_ElevatedTo[] = _("{STR_VAR_1}の\nレベルが　{STR_VAR_2}になった！");

const u8 gOtherText_WasRaised[] = _("{STR_VAR_1}の　{STR_VAR_2}の\nきそ　ポイントが　あがった！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_SnapConfusion[] = _("{STR_VAR_1}の\nこんらんが　とけた{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_GotOverLove[] = _("{STR_VAR_1}の\nメロメロが　とけた{PAUSE_UNTIL_PRESS}");

const u8 OtherText_ChoosePoke[] = _("ポケモンを　えらんで　ください");

const u8 OtherText_MovePokeTo[] = _("どこに　いどうしますか？");

const u8 OtherText_TeachWhat[] = _("どのポケモンに　おしえますか？");

const u8 OtherText_UseWhat[] = _("どのポケモンに　つかいますか？");

const u8 OtherText_GiveWhat[] = _("どのポケモンに　もたせますか？");

const u8 OtherText_DoWhat[] = _("{STR_VAR_1}を　どうする？");

const u8 OtherText_NothingToCut[] = _("めのまえに　きれるものが　ありません！");

const u8 OtherText_CantSurf[] = _("ここでは　のることが　できません");

const u8 OtherText_AlreadySurfing[] = _("すでに　なみのりを　つかっています");

const u8 OtherText_CantUseThatHere[] = _("ここでは　つかえません");

const u8 OtherText_RestoreWhatMove[] = _("どのわざを　かいふくする？");

const u8 OtherText_BoostPP[] = _("どのわざの　ポイントをふやす？");

const u8 OtherText_DoWhatWithItem[] = _("もちものを　どうしますか？");

const u8 OtherText_NoPokeForBattle[] = _("たいせんに　だす　ポケモンが　いませんよ！");

const u8 OtherText_ChoosePoke2[] = _("あずける　ポケモンを　えらんで　ください");

const u8 OtherText_NotEnoughHP[] = _("たいりょくが　たりません……");

const u8 OtherText_ThreePokeNeeded[] = _("ポケモンが　3びき　そろってません！");

const u8 OtherText_PokeCantBeSame[] = _("おなじ　ポケモンが　います！");

const u8 OtherText_NoIdenticalHoldItems[] = _("どうぐが　おなじ　ポケモンが　います！");

const u8 OtherText_TeachWhichPoke[] = _("どのポケモンに　おぼえさせますか？");

const u8 gOtherText_Attack[] = _("こうげき");

const u8 gOtherText_Defense[] = _("ぼうぎょ");

const u8 gOtherText_SpAtk[] = _("とくこう");

const u8 gOtherText_SpDef[] = _("とくぼう");

const u8 gOtherText_Speed[] = _("すばやさ");

const u8 gOtherText_HP[] = _("HP");

const u8 gOtherText_Terminator18[] = _("あと");

const u8 gOtherText_OriginalTrainer[] = _("おや／");

const u8 gOtherText_Type2[] = _("タイプ／");

const u8 gOtherText_Power2[] = _("いりょく");

const u8 gOtherText_Accuracy2[] = _("めいちゅう");

const u8 gOtherText_Appeal2[] = _("アピール");

const u8 gOtherText_Jam2[] = _("ぼうがい");

const u8 gOtherText_Status[] = _("じょうたい");

const u8 gOtherText_ExpPoints[] = _("げんざいのけいけんち");

const u8 gOtherText_NextLv[] = _("レベルアップまで");

const u8 gOtherText_Ribbons00[] = _("げんざい　00こ");

const u8 OtherText_Event[] = _("イベント");

const u8 OtherText_Switch[] = _("いれかえ");

const u8 OtherText_PokeInfo[] = _("ポケモンじょうほう");

const u8 OtherText_PokeSkills[] = _("ポケモンのうりょく");

const u8 OtherText_BattleMoves[] = _("たたかうわざ");

const u8 OtherText_ContestMoves[] = _("コンテストわざ");

const u8 OtherText_Info[] = _("きりかえ");

const u8 gOtherText_EggLongTime[] = _("この　タマゴは\nうまれるまで　かなり　かかりそう");

const u8 gOtherText_EggSomeTime[] = _("なにが　うまれて　くるのかな？\nうまれる　まで　まだまだ　かかりそう");

const u8 gOtherText_EggSoon[] = _("ときどき　うごいて　いるようだ\nうまれる　まで　もうちょっと　かな？");

const u8 gOtherText_EggAbout[] = _("なかから　おとが　きこえてくる\nもうすぐ　うまれそう！");

const u8 gOtherText_CantForgetHMs[] = _("それは　たいせつなわざです\nわすれさせることは　できません！");

const u8 gOtherText_PlayersBase[] = _("　きち");

const u8 gOtherText_OkayToDeleteFromRegistry[] = _("{STR_VAR_1}　の　とうろくを\nかいじょ　しても　よろしい　ですか？");

const u8 gOtherText_RegisteredDataDeleted[] = _("とうろくを　かいじょ　しました{PAUSE_UNTIL_PRESS}");

const u8 gSecretBaseText_NoRegistry[] = _("とうろく　リストは　ありません{PAUSE_UNTIL_PRESS}");

const u8 SecretBaseText_DelRegist[] = _("とうろく　かいじょ");

const u8 SecretBaseText_Decorate[] = _("グッズを　おく");

const u8 SecretBaseText_PutAway[] = _("グッズを　もどす");

const u8 SecretBaseText_Toss[] = _("グッズを　すてる");

const u8 SecretBaseText_PutOutDecor[] = _("えらんだ　グッズを　へやに　おきます！");

const u8 SecretBaseText_StoreChosenDecor[] = _("えらんだ　グッズを　パソコンに　もどします！");

const u8 SecretBaseText_ThrowAwayDecor[] = _("いらなくなった　グッズを　すてます！");

const u8 gSecretBaseText_NoDecors[] = _("グッズは　ありません！{PAUSE_UNTIL_PRESS}");

const u8 SecretBaseText_Desk[] = _("つくえ");

const u8 SecretBaseText_Chair[] = _("いす");

const u8 SecretBaseText_Plant[] = _("はちうえ");

const u8 SecretBaseText_Ornament[] = _("おきもの");

const u8 SecretBaseText_Mat[] = _("マット");

const u8 SecretBaseText_Poster[] = _("ポスター");

const u8 SecretBaseText_Doll[] = _("ぬいぐるみ");

const u8 SecretBaseText_Cushion[] = _("クッション");

const u8 gSecretBaseText_GoldRank[] = _("きん");

const u8 gSecretBaseText_SilverRank[] = _("ぎん");

const u8 gSecretBaseText_PlaceItHere[] = _("ここに　おきますか？");

const u8 gSecretBaseText_CantBePlacedHere[] = _("ここには　おけません！");

const u8 gSecretBaseText_CancelDecorating[] = _("おくのを　やめますか？");

const u8 gSecretBaseText_InUseAlready[] = _("すでに　おかれて　います！");

const u8 gSecretBaseText_NoMoreDecor[] = _("これいじょう　おけません\nひみつきちに　おけるのは　{STR_VAR_1}こ　までです");

const u8 gSecretBaseText_NoMoreDecor2[] = _("これいじょう　おけません\nへやに　おけるのは　{STR_VAR_1}こ　までです");

const u8 gSecretBaseText_CantPlaceOnSurface[] = _("ここには　おけません！\nつくえの　うえなどに　おいてください！");

const u8 gSecretBaseText_DecorCantPlace[] = _("この　グッズは\nじぶんの　へやには　おけません！");

const u8 gSecretBaseText_DecorInUse[] = _("このグッズは　おかれて　いるので\nすてる　ことが　できません！");

const u8 gSecretBaseText_WillBeDiscarded[] = _("{STR_VAR_1}　は　なくなりますが\nよろしい　ですか？");

const u8 gSecretBaseText_DecorThrownAway[] = _("グッズを　すてました！");

const u8 gSecretBaseText_StopPuttingAwayDecor[] = _("もどすのを　やめますか？");

const u8 gSecretBaseText_NoDecor[] = _("ここに　グッズは　ありません！");

const u8 gSecretBaseText_ReturnDecor[] = _("このグッズを　パソコンに　もどしますか？");

const u8 gSecretBaseText_DecorReturned[] = _("グッズを　パソコンに　もどしました！");

const u8 gSecretBaseText_NoDecorInUse[] = _("グッズは　おかれて　いません！{PAUSE_UNTIL_PRESS}");

const u8 SecretBaseText_Tristan[] = _("ヒロミ");

const u8 SecretBaseText_Philip[] = _("ユウリ");

const u8 SecretBaseText_Dennis[] = _("ヨシオ");

const u8 SecretBaseText_Roberto[] = _("サダハル");

const u8 SecretBaseText_TurnOff[] = _("せつぞくを　きる");

const u8 SecretBaseText_Decoration[] = _("もようがえ");

const u8 SecretBaseText_ItemStorage[] = _("どうぐ　あずかり");

const u8 gPCText_Mailbox[] = _("メールボックス");

const u8 PCText_DepositItem[] = _("どうぐを　あずける");

const u8 PCText_WithdrawItem[] = _("どうぐを　ひきだす");

const u8 PCText_TossItem[] = _("どうぐを　すてる");

const u8 PCText_StoreItems[] = _("パソコン　に\nどうぐを　あずけます");

const u8 PCText_TakeOutItems[] = _("パソコン　から\nどうぐを　ひきだします");

const u8 PCText_ThrowAwayItems[] = _("パソコン　に　あずけている\nどうぐを　すてます");

const u8 gOtherText_NoItems[] = _("なにも　ありません！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_NoMoreRoom[] = _("これいじょう\nバッグに　はいりません");

const u8 gOtherText_HowManyToWithdraw[] = _("いくつ　ひきだしますか？");

const u8 gOtherText_WithdrewThing[] = _("{STR_VAR_1}　を\n{STR_VAR_2}コ　ひきだしました");

const u8 OtherText_Read[] = _("ないようを　よむ");

const u8 gOtherText_MoveToBag[] = _("バッグに　もどす");

const u8 OtherText_Give[] = _("ポケモンに　もたせる");

const u8 gOtherText_NoMailHere[] = _("メールは　1つうも　ありません{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_WhatWillYouDoMail[] = _("{STR_VAR_1}　の\nメールを　どうしますか？");

const u8 gOtherText_MessageWillBeLost[] = _("ないようは　きえてしまいますが\nよろしいですか？");

const u8 gOtherText_BagIsFull[] = _("バッグが　いっぱいです！{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_MailWasReturned[] = _("ないようを　けした　メールを\nバッグに　いれました{PAUSE_UNTIL_PRESS}");

const u8 gOtherText_Dad[] = _("パパ");

const u8 gOtherText_Mom[] = _("ママ");

const u8 gOtherText_Wallace[] = _("ミクリ");

const u8 gOtherText_Steven[] = _("ダイゴ");

const u8 gOtherText_Brawly[] = _("トウキ");

const u8 gOtherText_Winona[] = _("ナギ");

const u8 gOtherText_Phoebe[] = _("フヨウ");

const u8 gOtherText_Glacia[] = _("プリム");

const u8 gContestText_ContestWinner[] = _("コンテスト　ゆうしょう\n");

const u8 gOtherText_Unknown1[] = _("　の　");

const u8 OtherText_Cool[] = _("かっこよさ　");

const u8 OtherText_Beauty2[] = _("うつくしさ　");

const u8 OtherText_Cute[] = _("かわいさ　");

const u8 OtherText_Smart[] = _("かしこさ　");

const u8 OtherText_Tough[] = _("たくましさ　");

const u8 OtherText_NonstopSuperCool[] = _("スーパー　クール\nノンストップ　");

const u8 OtherText_Terminator6[] = _("");

const u8 OtherText_GoodLookingPoke[] = _("グッドルッキン　ポケモン　");

const u8 OtherText_Terminator7[] = _("");

const u8 OtherText_MarvelousGreat[] = _("マーベラス　ワンダフル\nグレート　");

const u8 OtherText_Terminator8[] = _("");

const u8 OtherText_CenturyLastVenus[] = _("こんせいき　さいごの　ビーナス\nビューティー　");

const u8 OtherText_Terminator9[] = _("");

const u8 OtherText_Terminator10[] = _("");

const u8 OtherText_DazzlingSmile[] = _("　クンの　マブシイ\nキラキラ　スマイル");

const u8 OtherText_PokeCenterIdol[] = _("ポケモンセンター　の\nスーパー　アイドル　");

const u8 OtherText_Terminator11[] = _("");

const u8 OtherText_LovelyAndSweet[] = _("ラブリー　スウィート　");

const u8 OtherText_Terminator12[] = _("　ちゃん");

const u8 OtherText_ThePretty[] = _("プリティー　");

const u8 OtherText_WinningPortrait[] = _("たんの\nおすまし　ショット");

const u8 OtherText_GiveUsWink[] = _("こっち　むいて！\nキュート　ポケモン　");

const u8 OtherText_Terminator13[] = _("　ちゃん");

const u8 OtherText_SmartnessMaestro[] = _("かしこさ　マエストロ\nワイズ　ポケモン　");

const u8 OtherText_Terminator14[] = _("");

const u8 OtherText_ChosenPokeAmong[] = _("えらばれた　ポケモン…\nポケモンの　なかの　ポケモン　");

const u8 OtherText_Terminator15[] = _("");

const u8 OtherText_TheExcellent[] = _("エクセレント　");

const u8 OtherText_ItsMomentOfElegance[] = _("　の\nゆうがな　ひととき");

const u8 OtherText_PowerfullyMuscular[] = _("パワフル　マッスル\nハッスル　");

const u8 OtherText_Terminator16[] = _("");

const u8 OtherText_StrongErEst[] = _("ストロング　ストロンガー\nストロンゲスト　");

const u8 OtherText_Terminator17[] = _("");

const u8 OtherText_MightyTough[] = _("タフネス　マイティー\nハイパーポケモン　");

const u8 OtherText_Exclamation[] = _("！");

const u8 OtherText_Petalburg[] = _("トウカ");

const u8 OtherText_Slateport[] = _("カイナ");

const u8 OtherText_Littleroot[] = _("ミシロ");

const u8 OtherText_Lilycove[] = _("ミナモ");

const u8 OtherText_Dewford[] = _("ムロ");

const u8 OtherText_Enter[] = _("さんか　する");

const u8 OtherText_Info3[] = _("せつめいをきく");

const u8 OtherText_WhatsAContest[] = _("ポケモンコンテストって？");

const u8 OtherText_TypesOfContest[] = _("コンテストの　しゅるい");

const u8 OtherText_Ranks[] = _("ランクに　ついて");

const u8 OtherText_Judging[] = _("しんさいんに　ついて");

const u8 OtherText_CoolContest[] = _("かっこよさコンテスト");

const u8 OtherText_BeautyContest[] = _("うつくしさコンテスト");

const u8 OtherText_CuteContest[] = _("かわいさコンテスト");

const u8 OtherText_SmartContest[] = _("かしこさコンテスト");

const u8 OtherText_ToughContest[] = _("たくましさコンテスト");

const u8 OtherText_Decoration[] = _("もようがえ");

const u8 OtherText_PackUp[] = _("ひっこし");

const u8 OtherText_Count[] = _("カウント");

const u8 OtherText_Registry[] = _("とうろく　リスト");

const u8 OtherText_Information[] = _("とうろく　せつめい");

const u8 OtherText_Mach[] = _("マッハ");

const u8 OtherText_Acro[] = _("ダート");

const u8 OtherText_Poison[] = _("どく");

const u8 OtherText_Paralysis[] = _("まひ");

const u8 OtherText_Sleep[] = _("ねむり");

const u8 OtherText_Burn[] = _("やけど");

const u8 OtherText_Frozen[] = _("こおり");

const u8 OtherText_Quit[] = _("よむのを　やめる");

const u8 OtherText_SawIt[] = _("みました");

const u8 OtherText_NotYet[] = _("これから");

const u8 OtherText_Yes[] = _("はい");

const u8 OtherText_No[] = _("いいえ");

const u8 OtherText_Info2[] = _("せつめい");

const u8 OtherText_SingleBattle[] = _("シングルバトル");

const u8 OtherText_DoubleBattle[] = _("ダブルバトル");

const u8 OtherText_MultiBattle[] = _("マルチバトル");

const u8 OtherText_MrBriney[] = _("ハギ");

const u8 OtherText_MakeAChallenge[] = _("ちょうせんする");

const u8 OtherText_ObtainInformation[] = _("せつめいをきく");

const u8 OtherText_Lv50_2[] = _("レベル50");

const u8 OtherText_Lv100_2[] = _("レベル100");

const u8 OtherText_Zigzagoon[] = _("ジグザグマ");

const u8 OtherText_Nincada[] = _("ツチニン");

const u8 OtherText_Poochyena[] = _("ポチエナ");

const u8 OtherText_Nincada2[] = _("ツチニン");

const u8 OtherText_Lotad[] = _("ハスボー");

const u8 OtherText_Roselia[] = _("ロゼリア");

const u8 OtherText_Shroomish[] = _("キノココ");

const u8 OtherText_Nincada3[] = _("ツチニン");

const u8 OtherText_Surskit[] = _("アメタマ");

const u8 OtherText_Treecko[] = _("キモリ");

const u8 OtherText_Torchic[] = _("アチャモ");

const u8 OtherText_Mudkip[] = _("ミズゴロウ");

const u8 OtherText_Seedot[] = _("タネボー");

const u8 OtherText_Shroomish2[] = _("キノココ");

const u8 OtherText_Spinda[] = _("パッチール");

const u8 OtherText_Shroomish3[] = _("キノココ");

const u8 OtherText_Zigzagoon2[] = _("ジグザグマ");

const u8 OtherText_Wurmple[] = _("ケムッソ");

const u8 OtherText_PokeBall[] = _("モンスターボール");

const u8 OtherText_SuperPotion[] = _("いいきずぐすり");

const u8 OtherText_SamePrice[] = _("おなじねだん");

const u8 OtherText_Yen135[] = _("135えん");

const u8 OtherText_Yen155[] = _("155えん");

const u8 OtherText_Yen175[] = _("175えん");

const u8 OtherText_CostMore[] = _("たかくなる");

const u8 OtherText_CostLess[] = _("やすくなる");

const u8 OtherText_SamePrice2[] = _("おなじねだん");

const u8 OtherText_MaleSymbol[] = _("オス");

const u8 OtherText_FemaleSymbol[] = _("メス");

const u8 OtherText_Neither[] = _("どっちでもない");

const u8 OtherText_Males[] = _("だんせい");

const u8 OtherText_Females[] = _("じょせい");

const u8 OtherText_SameNumber[] = _("おなじかず");

const u8 OtherText_Male[] = _("だんせい");

const u8 OtherText_Female[] = _("じょせい");

const u8 OtherText_ItDepends[] = _("きまっていない");

const u8 OtherText_Six2[] = _("6だい");

const u8 OtherText_Eight2[] = _("8だい");

const u8 OtherText_Ten[] = _("10だい");

const u8 OtherText_One[] = _("ひとり");

const u8 OtherText_Two[] = _("ふたり");

const u8 OtherText_Three[] = _("さんにん");

const u8 OtherText_Six[] = _("6つ");

const u8 OtherText_Seven[] = _("7つ");

const u8 OtherText_Eight[] = _("8つ");

const u8 OtherText_FreshWater[] = _("おいしいみず　200¥");

const u8 OtherText_SodaPop[] = _("サイコソーダ　300¥");

const u8 OtherText_Lemonade[] = _("ミックスオレ　350¥");

const u8 OtherText_HowToRide[] = _("はしりかた");

const u8 OtherText_HowToTurn[] = _("まがるコツ");

const u8 OtherText_SandySlopes[] = _("すなのさか");

const u8 OtherText_Wheelies[] = _("ウイリー");

const u8 OtherText_BunnyHops[] = _("ダニエル");

const u8 OtherText_Jumping[] = _("ジャンプ");

const u8 OtherText_Satisfied[] = _("まんぞく");

const u8 OtherText_Dissatisfied[] = _("ふまん");

const u8 OtherText_Deepseatooth[] = _("しんかいのキバ");

const u8 OtherText_Deepseascale[] = _("しんかいのウロコ");

const u8 OtherText_BlueFlute2[] = _("あおいビードロ");

const u8 OtherText_YellowFlute2[] = _("きいろビードロ");

const u8 OtherText_RedFlute2[] = _("あかいビードロ");

const u8 OtherText_WhiteFlute2[] = _("しろいビードロ");

const u8 OtherText_BlackFlute2[] = _("くろいビードロ");

const u8 OtherText_GlassChair[] = _("ガラスのいす");

const u8 OtherText_GlassDesk[] = _("ガラスのつくえ");

const u8 OtherText_TreeckoDoll[] = _("キモリドール　　　1000まい");

const u8 OtherText_TorchicDoll[] = _("アチャモドール　　1000まい");

const u8 OtherText_MudkipDoll[] = _("ミズゴロウドール　1000まい");

const u8 OtherText_50Coins[] = _("　50まい　　1000¥");

const u8 OtherText_500Coins[] = _("500まい　10000¥");

const u8 OtherText_Excellent[] = _("ばつぐん");

const u8 OtherText_NotSoHot[] = _("あんまり");

const u8 OtherText_RedShard[] = _("あかいかけら");

const u8 OtherText_YellowShard[] = _("きいろいかけら");

const u8 OtherText_BlueShard[] = _("あおいかけら");

const u8 OtherText_GreenShard[] = _("みどりのかけら");

const u8 OtherText_BattleTower[] = _("バトルタワー");

const u8 OtherText_Right[] = _("みぎ");

const u8 OtherText_Left[] = _("ひだり");

const u8 OtherText_TM32[] = _("わざマシン32　　1500まい");

const u8 OtherText_TM29[] = _("わざマシン29　　3500まい");

const u8 OtherText_TM35[] = _("わざマシン35　　4000まい");

const u8 OtherText_TM24[] = _("わざマシン24　　4000まい");

const u8 OtherText_TM13[] = _("わざマシン13　　4000まい");

const u8 OtherText_1F_2[] = _("1かい");

const u8 OtherText_2F_2[] = _("2かい");

const u8 OtherText_3F_2[] = _("3かい");

const u8 OtherText_4F_2[] = _("4かい");

const u8 sOtherText_FifthFloorMenu[] = _("5かい");

const u8 OtherText_Cool2[] = _("かっこよさ");
