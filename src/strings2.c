#include "global.h"
#include "strings.h"
#include "contest.h"
#include "secret_base.h"

const u8 OtherText_Normal[] = _("ノーマル");

const u8 OtherText_Super[] = _("スーパー");

const u8 OtherText_Hyper[] = _("ハイパー");

const u8 OtherText_Master[] = _("マスター");

const u8 OtherText_Cool3[] = _("かっこいい");

const u8 OtherText_Beauty4[] = _("うつくしい");

const u8 OtherText_Cute3[] = _("かわいい");

const u8 OtherText_Smart3[] = _("かしこそうな");

const u8 OtherText_Tough3[] = _("たくましい");

const u8 OtherText_Items[] = _("どうぐ");

const u8 OtherText_KeyItems[] = _("たいせつなもの");

const u8 OtherText_Balls[] = _("ボール");

const u8 OtherText_TMsHMs[] = _("わざマシン");

const u8 OtherText_Berries[] = _("きのみ");

const u8 gPCText_SomeonesPC[] = _("だれかのパソコン");

const u8 gPCText_LanettesPC[] = _("マユミのパソコン");

const u8 gPCText_PlayersPC[] = _("{PLAYER}のパソコン");

const u8 gPCText_HallOfFame[] = _("でんどういり");

const u8 gPCText_LogOff[] = _("スイッチをきる");

const u8 gOtherText_99Times[] = _("99かい　いじょう");

const u8 gOtherText_1Minute[] = _("1ぷん　いじょう");

const u8 gOtherText_Seconds[] = _("びょう");

const u8 gOtherText_Times[] = _("かい");

const u8 gText_Comma[] = _("、");

const u8 gOtherText_BigGuy[] = _("おにいちゃん");

const u8 gOtherText_BigGirl[] = _("おねえちゃん");

const u8 gOtherText_Son[] = _("むすこ");

const u8 gOtherText_Daughter[] = _("むすめ");

const u8 OtherText_BlueFlute[] = _("あおいビードロ");

const u8 OtherText_YellowFlute[] = _("きいろビードロ");

const u8 OtherText_RedFlute[] = _("あかいビードロ");

const u8 OtherText_WhiteFlute[] = _("しろいビードロ");

const u8 OtherText_BlackFlute[] = _("くろいビードロ");

const u8 OtherText_PrettyChair[] = _("きれいなイス");

const u8 OtherText_PrettyDesk[] = _("きれいなつくえ");

const u8 OtherText_1F[] = _("1かい");

const u8 OtherText_2F[] = _("2かい");

const u8 OtherText_3F[] = _("3かい");

const u8 OtherText_4F[] = _("4かい");

const u8 OtherText_5F[] = _("5かい");

const u8 OtherText_6F[] = _("6かい");

const u8 OtherText_7F[] = _("7かい");

const u8 OtherText_8F[] = _("8かい");

const u8 OtherText_9F[] = _("9かい");

const u8 OtherText_10F[] = _("10かい");

const u8 OtherText_11F[] = _("11かい");

const u8 OtherText_B1F[] = _("ビ1かい");

const u8 OtherText_B2F[] = _("ビ2かい");

const u8 OtherText_B3F[] = _("ビ3かい");

const u8 OtherText_B4F[] = _("ビ4かい");

const u8 OtherText_Rooftop[] = _("おくじょう");

const u8 gOtherText_NowOn[] = _("げんざいのフロア");

const u8 gPCText_Cancel[] = _("やめる");

const u8 PCText_ExitBox[] = _("ボックスを　しゅうりょうしますか？　");

const u8 PCText_WhatYouDo[] = _("このボックスを　どうしますか？");

const u8 PCText_PickATheme[] = _("どの　テーマにしますか？");

const u8 PCText_PickAWallpaper[] = _("どの　かべがみにしますか？");

const u8 PCText_IsSelected[] = _("を　どうしますか？");

const u8 PCText_JumpToWhichBox[] = _("どの　ボックスに　ジャンプしますか？");

const u8 PCText_DepositInWhichBox[] = _("どの　ボックスに　あずけますか？");

const u8 PCText_WasDeposited[] = _("を　あずけました");

const u8 PCText_BoxIsFull[] = _("このボックスは　いっぱいだ！");

const u8 PCText_ReleasePoke[] = _("ほんとうに　にがしますか？");

const u8 PCText_WasReleased[] = _("を　そとに　にがしてあげた");

const u8 PCText_ByeBye[] = _("バイバイ　$！");

const u8 PCText_MarkPoke[] = _("マーキングしてください");

const u8 PCText_LastPoke[] = _("たたかうポケモンが　いなくなります！");

const u8 PCText_PartyFull[] = _("てもちが　いっぱいです！");

const u8 PCText_HoldingPoke[] = _("ポケモンを　つかんだままですよ！");

const u8 PCText_WhichOneWillTake[] = _("つれていく　ポケモンを　えらんで！");

const u8 PCText_CantReleaseEgg[] = _("タマゴを　にがすことは　できません！");

const u8 PCText_ContinueBox[] = _("ボックスそうさを　つづけますか？");

const u8 PCText_CameBack[] = _("は　かえってきた！");

const u8 PCText_Worried[] = _("しんぱい　だったのかな……");

const u8 PCText_Surprise[] = _("……………！");

const u8 PCText_PleaseRemoveMail[] = _("メールを　はずして　ください！");

const u8 PCText_Cancel2[] = _("やめる　　　");

const u8 PCText_Deposit[] = _("あずける　　");

const u8 PCText_Withdraw[] = _("つれていく　");

const u8 PCText_Switch[] = _("いれかえる　");

const u8 PCText_Move[] = _("つかむ　　　");

const u8 PCText_Place[] = _("ここにおく　");

const u8 PCText_Summary[] = _("ようすをみる");

const u8 PCText_Release[] = _("にがす　　　");

const u8 PCText_Mark[] = _("マーキング　");

const u8 PCText_Name[] = _("なまえ　　　");

const u8 PCText_Jump[] = _("ジャンプ");

const u8 PCText_Wallpaper[] = _("かべがみ　　");

const u8 PCText_Scenery1[] = _("ふうけい1");

const u8 PCText_Scenery2[] = _("ふうけい2");

const u8 PCText_Scenery3[] = _("ふうけい3");

const u8 PCText_Etc[] = _("エトセトラ");

const u8 PCText_Forest[] = _("もり");

const u8 PCText_City[] = _("シティ");

const u8 PCText_Desert[] = _("さばく");

const u8 PCText_Savanna[] = _("サバンナ");

const u8 PCText_Crag[] = _("いわやま");

const u8 PCText_Volcano[] = _("かざん");

const u8 PCText_Snow[] = _("ゆきやま");

const u8 PCText_Cave[] = _("どうくつ");

const u8 PCText_Beach[] = _("うみべ");

const u8 PCText_Seafloor[] = _("かいてい");

const u8 PCText_River[] = _("かわ");

const u8 PCText_Sky[] = _("そら");

const u8 PCText_Polka[] = _("みずたま");

const u8 PCText_PokeCenter[] = _("ポケセン");

const u8 PCText_Machine[] = _("きかい");

const u8 PCText_Plain[] = _("むじ");

const u8 PCText_WhatDoYouWant[] = _("なにを　しますか？");

const u8 PCText_WithdrawPoke[] = _("ポケモンを　つれていく");

const u8 PCText_DepositPoke[] = _("ポケモンを　あずける　");

const u8 PCText_MovePoke[] = _("ボックスを　せいりする");

const u8 PCText_SeeYa[] = _("さようなら");

const u8 PCText_MovePokeToParty[] = _("ボックスに　あずけている　ポケモンを　\nてもちに　くわえる　ことが　できます　");

const u8 PCText_StorePokeInBox[] = _("てもちの　ポケモンを　　　　　　　　　\nボックスに　あずける　ことが　できます");

const u8 PCText_OrganizeBoxesParty[] = _("ボックスに　あずけている　ポケモンや　\nてもちの　ポケモンを　せいり　できます");

const u8 PCText_ReturnToPrevMenu[] = _("ひとつ　まえの　メニューに　もどります\n　　　　　　　　　　　　　　　　　　　");

const u8 gPCText_OnlyOne[] = _("てもちポケモンが　1ひきしかいません！\n　　　　　　　　　　　　　　　　　　　");

const u8 gPCText_PartyFull2[] = _("てもちポケモンが　いっぱいです！　　　\n　　　　　　　　　　　　　　　　　　　");

const u8 gPCText_BOX[] = _("ボックス");

const u8 PCText_CheckMap[] = _("　　ホウエンちほうの　マップを　みます　　　");

const u8 PCText_CheckPoke[] = _("　　　ポケモンを　くわしく　しらべます　　　");

const u8 PCText_CheckTrainer[] = _("　　トレーナーの　じょうほうを　みます　　　");

const u8 PCText_CheckRibbons[] = _("　　てにいれた　きねんリボンを　みます　　　");

const u8 PCText_PutAwayNav[] = _("　　　　　ポケナビを　しまいます　　　　　　");

const u8 PCText_NoRibbonWin[] = _("リボンを　もっている　ポケモンが　いません　");

const u8 PCText_NoTrainers[] = _("　トレーナーが　とうろく　されていません　");

const u8 PCText_CheckParty[] = _("　てもちポケモンを　くわしく　しらべます　　");

const u8 PCText_CheckPokeAll[] = _("　すべてのポケモンを　くわしく　しらべます　");

const u8 PCText_ReturnToNav[] = _("　　ポケナビの　メニューに　もどります　　　");

const u8 PCText_FindCool[] = _("　　かっこいい　ポケモンを　みつけます　　　");

const u8 PCText_FindBeauty[] = _("　　うつくしい　ポケモンを　みつけます　　　");

const u8 PCText_FindCute[] = _("　　　かわいい　ポケモンを　みつけます　　　");

const u8 PCText_FindSmart[] = _("　　　かしこい　ポケモンを　みつけます　　　");

const u8 PCText_FindTough[] = _("　　たくましい　ポケモンを　みつけます　　　");

const u8 PCText_ReturnToCondition[] = _("　コンディションの　メニューに　もどります　");

const u8 gOtherText_NumberRegistered[] = _("とうろく　にんずう");

const u8 gOtherText_NumberBattles[] = _("たいせん　かいすう");

const u8 gOtherText_Strategy[] = _("{PALETTE 5}さくせん");

const u8 gOtherText_TrainersPokemon[] = _("{PALETTE 5}もってる　ポケモン");

const u8 gOtherText_SelfIntroduction[] = _("{PALETTE 5}じこしょうかい");

const u8 gOtherText_Nature2[] = _("せいかく／");

const u8 gOtherText_InParty[] = _("てもちポケモン");

const u8 gOtherText_Number[] = _("ばんめ");

const u8 gOtherText_Ribbons[] = _("リボン");

const u8 OtherText_MakeProfilePage1[] = _("4つの　ことばを　くみあわせて");

const u8 OtherText_MakeProfilePage2[] = _("プロフィールを　つくろう！");

const u8 OtherText_MakeMessagePage1[] = _("6つの　ことばで　メッセージを　つくろう！");

const u8 OtherText_MakeMessagePage2[] = _("7もじの　ことばは　1ぎょうに　2つまで！");

const u8 OtherText_DescribeFeelingsPage1[] = _("いまの　きもちに　ぴったりあう");

const u8 OtherText_DescribeFeelingsPage2[] = _("ことばを　みつけよう！");

const u8 OtherText_WithFourPhrases[] = _("4つの　ことばで");

const u8 OtherText_CombineNinePhrasesPage1[] = _("9つの　ことばを　くみあわせて");

const u8 OtherText_CombineNinePhrasesPage2[] = _("メッセージを　つくろう！");

const u8 OtherText_ImproveBardSongPage1[] = _("ことばを　1つだけ　いれかえて");

const u8 OtherText_ImproveBardSongPage2[] = _("オヤジのうたを　よくして　あげよう！");

const u8 OtherText_YourProfile[] = _("プロフィールは");

const u8 OtherText_YourFeelingBattle[] = _("たいせんが　はじまるときの　きもちは");

const u8 OtherText_SetWinMessage[] = _("たいせんに　かったときの　あいさつは");

const u8 OtherText_SetLossMessage[] = _("たいせんに　まけたときの　あいさつは");

const u8 OtherText_TheAnswer[] = _("こたえは");

const u8 OtherText_MailMessage[] = _("メールに　のせる　メッセージは");

const u8 OtherText_MailSalutation[] = _("はがきに　のせる　あいさつは");

const u8 OtherText_NewSong[] = _("あたらしい　うたは");

const u8 OtherText_CombineTwoPhrasesPage1[] = _("2つの　ことばを　くみあわせて");

const u8 OtherText_CombineTwoPhrasesPage2[] = _("はやらせたい　ことばを　つくろう！");

const u8 OtherText_ConfirmTrendyPage1[] = _("はやらせたい　ことばは");

const u8 OtherText_ConfirmTrendyPage2[] = _("これで　いいですか？");

const u8 OtherText_HipsterPage1[] = _("2つの　ことばを　くみあわせて");

const u8 OtherText_HipsterPage2[] = _("いい　ことばを　おしえてあげよう！");

const u8 gOtherText_TextDeletedConfirmPage1[] = _("へんしゅうちゅうの　ことばを");

const u8 gOtherText_TextDeletedConfirmPage2[] = _("ぜんぶ　けしても　いいですか？");

const u8 gOtherText_QuitEditing[] = _("へんしゅうを　やめますか？");

const u8 gOtherText_EditedTextNoSavePage1[] = _("へんしゅうした　ことばは　ほぞん");

const u8 gOtherText_EditedTextNoSavePage2[] = _("されませんが　いいですか？");

const u8 gOtherText_EnterAPhraseOrWord[] = _("なにか　ことばを　いれてください！");

const u8 gOtherText_TextNoDelete[] = _("ことばを　ぜんぶ　けすことは　できません！");

const u8 gOtherText_OnlyOnePhrase[] = _("かえられる　ことばは　1つ　までです！");

const u8 gOtherText_OriginalSongRestored[] = _("うたを　もとに　もどします！");

const u8 gOtherText_TrendyAlready[] = _("それは　もう　はやっています！");

const u8 gOtherText_CombineTwoPhrases[] = _("2つの　ことばを　くみあわせてください！");

const u8 gOtherText_QuitGivingInfo[] = _("ことばを　おしえるのを　やめますか？");

const u8 gOtherText_StopGivingMail[] = _("メールを　もたせるのを　やめますか？");

const u8 gOtherText_Profile[] = _("プロフィール");

const u8 gOtherText_AtBattleStart[] = _("たいせんが　はじまるとき");

const u8 gOtherText_UponWinningBattle[] = _("たいせんに　かったとき");

const u8 gOtherText_UponLosingBattle[] = _("たいせんに　まけたとき");

const u8 gOtherText_TheBardsSong[] = _("オヤジのうた");

const u8 gOtherText_WhatsHipHappening[] = _("はやっている　ものは？");

const u8 gOtherText_Interview[] = _("インタビュー");

const u8 gOtherText_GoodSaying[] = _("いい　ことば");

const u8 OtherText_SoPretty[] = _("　きれい　だよねー");

const u8 OtherText_SoDarling[] = _("　かわいい　よねー");

const u8 OtherText_SoRelaxed[] = _("　のんびり　だよねー");

const u8 OtherText_SoSunny[] = _("　ぽっかぽか　だよねー");

const u8 OtherText_SoDesirable[] = _("　あこがれる　よねー");

const u8 OtherText_SoExciting[] = _("　ドキドキ　するよねー");

const u8 OtherText_SoAmusing[] = _("　おもしろい　よねー");

const u8 OtherText_SoMagical[] = _("　ふしぎ　だよねー");

const u8 gOtherText_Is[] = _("って");

const u8 gOtherText_DontYouAgree[] = _("\nそう　おもわない？");

const u8 OtherText_WantVacationNicePlace[] = _("たびに　でたいなー\nどこか　いい　ところ　しらない？");

const u8 OtherText_BoughtCrayonsIsNice[] = _("120しょくの　クレヨン　かったんだー\nいいでしょう？");

const u8 OtherText_IfWeCouldFloat[] = _("しゃぼんだまに　のって　とべるように\nならないかなー");

const u8 OtherText_SandWashesAwayMakeSad[] = _("すなはまに　かいた　もじは\nすぐに　きえちゃうのが　かなしいよねー");

const u8 OtherText_WhatsBottomSeaLike[] = _("うみの　そこって　どうなってるのかなー\nいちどで　いいから　みて　みたいなー");

const u8 OtherText_SeeSettingSun[] = _("ゆうやけを　みると\nウチに　かえりたく　ならない？");

const u8 OtherText_LyingInGreenGrass[] = _("みどりの　しばで　ねころがると\nきもちいいよねー");

const u8 OtherText_SecretBasesWonderful[] = _("ひみつきち　って　いいよね！\nなんか　わくわく　してこない？");

const u8 OtherText_PokeLeague[] = _("ポケモン　リーグ");

const u8 OtherText_PokeCenter[] = _("ポケモンセンター");

const u8 gOtherText_GetsAPokeBlock[] = _("に　ポロックを　あげますか？");

const u8 OtherText_Coolness[] = _("かっこよさ");

const u8 OtherText_Beauty[] = _("うつくしさ");

const u8 OtherText_Cuteness[] = _("かわいさ");

const u8 OtherText_Smartness[] = _("かしこさ");

const u8 OtherText_Toughness[] = _("たくましさ");

const u8 gOtherText_WasEnhanced[] = _("に　みがきが　かかった！");

const u8 gOtherText_NothingChanged[] = _("なにも　かわらなかった！");

const u8 gOtherText_WontEat[] = _("もう　これいじょう　たべない　みたい…");

const u8 gSystemText_SaveFailedBackupCheck[] = _("レポートの　かきこみに　しっぱいしました\nバックアップカートリッジの　けんさをします\nしばらくおまちください{COLOR RED}『1ふんほど　かかります』");

const u8 gSystemText_BackupDamagedGameContinue[] = _("バックアップきのうの　こしょう　または　じゅみょうが\nきました。セーブすることは　できませんが　このまま\nゲームを　あそぶことはできます");

const u8 gSystemText_GameplayEnded[] = _("{COLOR RED}『このまま　ぼうけんをつづけることは　できません\nタイトルに　もどります』");

const u8 gSystemText_CheckCompleteSaveAttempt[] = _("けんさが　しゅうりょうしました！\nもういちど　レポートを　かきこみます\nしばらくおまちください");

const u8 gSystemText_SaveCompletedGameEnd[] = _("レポートの　かきこみは　しゅうりょうしました\n{COLOR RED}『このまま　ぼうけんをつづけることは　できません\nタイトルに　もどります』");

const u8 gSystemText_SaveCompletedPressA[] = _("レポートの　かきこみは　しゅうりょうしました\n{COLOR RED}『Aボタンを　おしてください』");

const u8 gOtherText_Ferry[] = _("れんらくせん");

const u8 gOtherText_SecretBase[] = _("ひみつきち");

const u8 gOtherText_Hideout[] = _("アジト");

const u8 gSystemText_ResetRTCPrompt[] = _("RTCを　リセットします\nAで　けってい　Bで　キャンセル");

const u8 gSystemText_PresentTime[] = _("げんざいの　ゲームない　じかん");

const u8 gSystemText_PreviousTime[] = _("ぜんかいの　ゲームない　じかん");

const u8 gSystemText_PleaseResetTime[] = _("じかんを　さいせってい　してください");

const u8 gSystemText_ClockResetDataSave[] = _("じかんを　さいせってい　しました！\nレポートを　かいています　おまちください");

const u8 gSystemText_SaveCompleted[] = _("レポートを　かきこみました！");

const u8 gSystemText_SaveFailed[] = _("レポートの　かきこみに\nしっぱい　しました…");

const u8 gSystemText_NoSaveFileNoTime[] = _("レポートが　ないので\nじかんの　せっていは　できません！");

const u8 gText_InGameClockUsable[] = _("ゲームない　じかんの　しゅうせい　システムが\nつかえる　ように　なりました！");

const u8 gSystemText_Saving[] = _("ポケモンレポートに　かきこんでいます\nでんげんを　きらないで　ください");

const u8 gSystemText_LinkStandby[] __attribute__((section(".strings_late"))) = _("つうしん　たいき　ちゅう　です\n……Bボタンで　キャンセル　します");

const u8 gSystemText_LoadEventPressA[] __attribute__((section(".strings_late"))) = _("Aボタンで　できごとを　よみこみます\n……Bボタンで　キャンセル　します");

const u8 gSystemText_LoadingEvent[] __attribute__((section(".strings_late"))) = _("できごとを　よみこみちゅう！！");

const u8 gSystemText_DontCutLink[] __attribute__((section(".strings_late"))) = _("つうしんケーブルを　ぬかないで　ください\nでんげんを　きらないで　ください");

const u8 gSystemText_EventLoadSuccess[] __attribute__((section(".strings_late"))) = _("できごとの　よみこみが\nせいじょうに　しゅうりょう　しました");

static const u8 sSystemText_ConnectionFailed[] __attribute__((section(".strings_late"))) = _("せつぞく　できない　ききの　ようです\nただしい　ききと　やりなおしてください");

const u8 gSystemText_LoadingError[] __attribute__((section(".strings_late"))) = _("エラーがはっせいしました\nしゅうりょうします");

static const u8 sSystemText_PressAToContinue[] __attribute__((section(".strings_late"))) = _("Aボタンを　おしてください");

static const u8 sSystemText_ConnectionEstablished[] __attribute__((section(".strings_late"))) = _("つながりました");

static const u8 sSystemText_DataReceived[] __attribute__((section(".strings_late"))) = _("データを　じゅしんしました");

static const u8 sSystemText_SaveFailed[] __attribute__((section(".strings_late"))) = _("セーブできませんでした");

static const u8 sSystemText_SaveSucceeded[] __attribute__((section(".strings_late"))) = _("セーブできました");

static const u8 sSystemText_LoadFailed[] __attribute__((section(".strings_late"))) = _("ロードできませんでした");

static const u8 sSystemText_LoadSucceeded[] __attribute__((section(".strings_late"))) = _("ロードできました");

const u8 gSystemText_ClearAllSaveDataPrompt[] __attribute__((section(".rodata.savePrompts"))) = _("すべての　セーブデータエリアを\nクリア　しますか？");

const u8 gSystemText_ClearingData[] __attribute__((section(".rodata.savePrompts"))) = _("クリア　しています\nおまち　ください");

const u8 gOtherText_YesNoAndPlayer[]
    __attribute__((section(".rodata.gOtherText_YesNoAndPlayer"), aligned(1))) =
    _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}");
