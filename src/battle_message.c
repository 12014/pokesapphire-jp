#include "global.h"
#include "constants/moves.h"
#include "battle.h"
#include "battle_message.h"
#include "battle_tower.h"
#include "item.h"
#include "event_data.h"
#include "constants/items.h"
#include "pokemon.h"
#include "data.h"
#include "text.h"
#include "string_util.h"
#include "link.h"
#include "battle_setup.h"
#include "battle_tower.h"
#include "constants/flags.h"
#include "ewram.h"

#define BATTLESTRING_TO_SUB 12
#define BATTLESTRINGS_NO    351
#define BATTLESTRINGS_MAX   BATTLESTRINGS_NO + BATTLESTRING_TO_SUB

extern const u8 gBattleText_UnknownString[];
extern const u8 gBattleText_GainExpPoints[];
extern const u8 gBattleText_Terminator[];
extern const u8 gBattleText_BoostedExp[];
extern const u8 gBattleText_GrewLevel[];
extern const u8 gBattleText_LearnedMove[];
extern const u8 gBattleText_TryingToLearnMove[];
extern const u8 gBattleText_CantLearnMore[];
extern const u8 gBattleText_DeleteMove[];
extern const u8 gBattleText_DeletedMove[];
extern const u8 gBattleText_StopLearning[];
extern const u8 gBattleText_DidNotLearn[];
extern const u8 gBattleText_UseNext[];
extern const u8 gBattleText_AttackMissed[];
extern const u8 gBattleText_ProtectedItself[];
extern const u8 gBattleText_AvoidedDamage[];
extern const u8 gBattleText_GroundMoveNegate[];
extern const u8 gBattleText_AvoidedAttack[];
extern const u8 gBattleText_DoesntAffect[];
extern const u8 gBattleText_AttackingFainted[];
extern const u8 gBattleText_DefendingFainted[];
extern const u8 gBattleText_WinningPrize[];
extern const u8 gBattleText_OutOfUsablePoke[];
extern const u8 gBattleText_WhitedOut[];
extern const u8 gBattleText_PreventEscape[];
extern const u8 gBattleText_CantEscape[];
extern const u8 gBattleText_AttackingCantEscape[];
extern const u8 gBattleText_HitMulti[];
extern const u8 gBattleText_FellAsleep[];
extern const u8 gBattleText_MadeAsleep[];
extern const u8 gBattleText_DefendingAsleep[];
extern const u8 gBattleText_AttackingAsleep[];
extern const u8 gBattleText_WasntAffected[];
extern const u8 gBattleText_Poisoned[];
extern const u8 gBattleText_Poisoned2[];
extern const u8 gBattleText_PoisonHurt[];
extern const u8 gBattleText_AlreadyPoisoned[];
extern const u8 gBattleText_BadlyPoisoned[];
extern const u8 gBattleText_EnergyDrained[];
extern const u8 gBattleText_Burned[];
extern const u8 gBattleText_Burned2[];
extern const u8 gBattleText_BurnHurt[];
extern const u8 gBattleText_AlreadyBurned[];
extern const u8 gBattleText_Frozen[];
extern const u8 gBattleText_Frozen2[];
extern const u8 gBattleText_FrozenSolid[];
extern const u8 gBattleText_DefendingDefrosted[];
extern const u8 gBattleText_AttackingDefrosted[];
extern const u8 gBattleText_Defrosted[];
extern const u8 gBattleText_Paralyzed[];
extern const u8 gBattleText_Paralyzed2[];
extern const u8 gBattleText_Paralyzed3[];
extern const u8 gBattleText_AlreadyParalyzed[];
extern const u8 gBattleText_ParalysisHealed[];
extern const u8 gBattleText_DreamEaten[];
extern const u8 gBattleText_AttackingStatNoHigher[];
extern const u8 gBattleText_DefendingStatNoHigher[];
extern const u8 gBattleText_StoppedWorking[];
extern const u8 gBattleText_StoppedWorking2[];
extern const u8 gBattleText_Confused[];
extern const u8 gBattleText_ConfusionSnapOut[];
extern const u8 gBattleText_BecameConfused[];
extern const u8 gBattleText_AlreadyConfused[];
extern const u8 gBattleText_FellLove[];
extern const u8 gBattleText_InLoveWith[];
extern const u8 gBattleText_ImmobilizedBy[];
extern const u8 gBattleText_BlownAway[];
extern const u8 gBattleText_TypeTransform[];
extern const u8 gBattleText_Flinched[];
extern const u8 gBattleText_RegainedHealth[];
extern const u8 gBattleText_HPFull[];
extern const u8 gBattleText_RaisedSpDef[];
extern const u8 gBattleText_RaisedSpDefLittle[];
extern const u8 gBattleText_RaisedDefense[];
extern const u8 gBattleText_RaisedDefenseLittle[];
extern const u8 gBattleText_CoveredVeil[];
extern const u8 gBattleText_SafeguardActive[];
extern const u8 gBattleText_SafeguardFaded[];
extern const u8 gBattleText_WentToSleep[];
extern const u8 gBattleText_SpeltHealthy[];
extern const u8 gBattleText_WhipWhirlwind[];
extern const u8 gBattleText_TookSunlight[];
extern const u8 gBattleText_LoweredHead[];
extern const u8 gBattleText_IsGlowing[];
extern const u8 gBattleText_FlewHigh[];
extern const u8 gBattleText_DugHole[];
extern const u8 gBattleText_HidUnderwater[];
extern const u8 gBattleText_SprangUp[];
extern const u8 gBattleText_SqueezedBind[];
extern const u8 gBattleText_TrappedVortex[];
extern const u8 gBattleText_SandTombTrapped[];
extern const u8 gBattleText_Wrapped[];
extern const u8 gBattleText_Clamped[];
extern const u8 gBattleText_HurtBy[];
extern const u8 gBattleText_FreedFrom[];
extern const u8 gBattleText_KeptGoingCrash[];
extern const u8 gBattleText_MistShroud[];
extern const u8 gBattleText_MistProtect[];
extern const u8 gBattleText_GetPumped[];
extern const u8 gBattleText_HitRecoil[];
extern const u8 gBattleText_ProtectedItself2[];
extern const u8 gBattleText_SandBuffeted[];
extern const u8 gBattleText_HailStricken[];
extern const u8 gBattleText_WoreOff[];
extern const u8 gBattleText_WasSeeded[];
extern const u8 gBattleText_EvadedAttack[];
extern const u8 gBattleText_HealthSapped[];
extern const u8 gBattleText_FastAsleep[];
extern const u8 gBattleText_WokeUp[];
extern const u8 gBattleText_UproarAwake[];
extern const u8 gBattleText_UproarWoke[];
extern const u8 gBattleText_UproarCaused[];
extern const u8 gBattleText_UproarMaking[];
extern const u8 gBattleText_CalmedDown[];
extern const u8 gBattleText_UproarCantSleep[];
extern const u8 gBattleText_Stockpiled[];
extern const u8 gBattleText_StockpiledCant[];
extern const u8 gBattleText_UproarCantSleep2[];
extern const u8 gBattleText_UproarKeptAwake[];
extern const u8 gBattleText_StayedAwake[];
extern const u8 gBattleText_StoringEnergy[];
extern const u8 gBattleText_UnleashedEnergy[];
extern const u8 gBattleText_FatigueConfuse[];
extern const u8 gBattleText_PickedUpYen[];
extern const u8 gBattleText_Unaffected[];
extern const u8 gBattleText_Transformed[];
extern const u8 gBattleText_SubMade[];
extern const u8 gBattleText_SubAlready[];
extern const u8 gBattleText_SubTookDamage[];
extern const u8 gBattleText_SubFaded[];
extern const u8 gBattleText_MustRecharge[];
extern const u8 gBattleText_RageBuilding[];
extern const u8 gBattleText_MoveWasDisabled[];
extern const u8 gBattleText_DisabledNoMore[];
extern const u8 gBattleText_EncoreGot[];
extern const u8 gBattleText_EncoreEnded[];
extern const u8 gBattleText_TookAim[];
extern const u8 gBattleText_SketchedMove[];
extern const u8 gBattleText_DestinyBondTake[];
extern const u8 gBattleText_DestinyBondTaken[];
extern const u8 gBattleText_ReducedBy[];
extern const u8 gBattleText_StoleSomething[];
extern const u8 gBattleText_CantEscapeNow[];
extern const u8 gBattleText_NightmareStart[];
extern const u8 gBattleText_NightmareLock[];
extern const u8 gBattleText_CurseLay[];
extern const u8 gBattleText_CurseAfflict[];
extern const u8 gBattleText_SpikesScattered[];
extern const u8 gBattleText_SpikesHurt[];
extern const u8 gBattleText_IdentifiedPoke[];
extern const u8 gBattleText_PerishSongFell[];
extern const u8 gBattleText_BracedItself[];
extern const u8 gBattleText_EnduredHit[];
extern const u8 gBattleText_MagnitudeCount[];
extern const u8 gBattleText_CutHPMaxATK[];
extern const u8 gBattleText_CopyStatChanges[];
extern const u8 gBattleText_GotFreeFrom[];
extern const u8 gBattleText_LeechShed[];
extern const u8 gBattleText_SpikesBlownAway[];
extern const u8 gBattleText_FledBattle[];
extern const u8 gBattleText_ForesawAttack[];
extern const u8 gBattleText_TookAttack[];
extern const u8 gBattleText_ChoseDestiny[];
extern const u8 gBattleText_PokeAttack[];
extern const u8 gBattleText_CenterAttention[];
extern const u8 gBattleText_ChargingPower[];
extern const u8 gBattleText_NaturePower[];
extern const u8 gBattleText_StatusNormal[];
extern const u8 gBattleText_TormentSubject[];
extern const u8 gBattleText_TightenFocus[];
extern const u8 gBattleText_TauntFell[];
extern const u8 gBattleText_ReadyToHelp[];
extern const u8 gBattleText_SwitchedItems[];
extern const u8 gBattleText_Obtained1[];
extern const u8 gBattleText_Obtained2[];
extern const u8 gBattleText_Obtained3[];
extern const u8 gBattleText_CopiedObject[];
extern const u8 gBattleText_WishMade[];
extern const u8 gBattleText_WishTrue[];
extern const u8 gBattleText_PlantedRoots[];
extern const u8 gBattleText_AbsorbNutrients[];
extern const u8 gBattleText_AnchoredItself[];
extern const u8 gBattleText_DrowsyMade[];
extern const u8 gBattleText_KnockedOffItem[];
extern const u8 gBattleText_AbilitySwap[];
extern const u8 gBattleText_SealedMove[];
extern const u8 gBattleText_GrudgeBear[];
extern const u8 gBattleText_GrudgeLosePP[];
extern const u8 gBattleText_ShroudedItself[];
extern const u8 gBattleText_MagicCoatBounce[];
extern const u8 gBattleText_AwaitMove[];
extern const u8 gBattleText_SnatchedMove[];
extern const u8 gBattleText_ElecWeakened[];
extern const u8 gBattleText_FireWeakened[];
extern const u8 gBattleText_FoundOne[];
extern const u8 gBattleText_SoothingAroma[];
extern const u8 gBattleText_CantUseItems[];
extern const u8 gBattleText_UnknownString2[];
extern const u8 gBattleText_HustleUse[];
extern const u8 gBattleText_LostFocus[];
extern const u8 gBattleText_DraggedOut[];
extern const u8 gBattleText_BrokeWall[];
extern const u8 gBattleText_NoEffect[];
extern const u8 gBattleText_NoMovesLeft[];
extern const u8 gBattleText_MoveIsDisabled[];
extern const u8 gBattleText_TormentNoUse[];
extern const u8 gBattleText_TauntNoUse[];
extern const u8 gBattleText_SealedNoUse[];
extern const u8 gBattleText_RainMade[];
extern const u8 gBattleText_SpeedRisen[];
extern const u8 gBattleText_ProtectedBy[];
extern const u8 gBattleText_PreventedBy[];
extern const u8 gBattleText_HPRestoredUsing[];
extern const u8 gBattleText_MadeUseless[];
extern const u8 gBattleText_MadeType[];
extern const u8 gBattleText_PreventedPara[];
extern const u8 gBattleText_PreventedRomance[];
extern const u8 gBattleText_PreventedPoison[];
extern const u8 gBattleText_PreventedConfusion[];
extern const u8 gBattleText_RaisedFirePower[];
extern const u8 gBattleText_AnchorsItself[];
extern const u8 gBattleText_CutsAttack[];
extern const u8 gBattleText_PreventedStatLoss[];
extern const u8 gBattleText_HurtOther[];
extern const u8 gBattleText_Traced[];
extern const u8 gBattleText_PreventedBurn[];
extern const u8 gBattleText_BlocksOther[];
extern const u8 gBattleText_BlocksOther2[];
extern const u8 gBattleText_RestoredHPByItem[];
extern const u8 gBattleText_WhipSandstorm[];
extern const u8 gBattleText_SunIntensified[];
extern const u8 gBattleText_PreventedLoss[];
extern const u8 gBattleText_InfatuatedPoke[];
extern const u8 gBattleText_MadeIneffective[];
extern const u8 gBattleText_CuredProblem[];
extern const u8 gBattleText_OozeSuckup[];
extern const u8 gBattleText_Transformed2[];
extern const u8 gBattleText_TookAttack2[];
extern const u8 gBattleText_PreventedSwitch[];
extern const u8 gBattleText_PreventedOther[];
extern const u8 gBattleText_MadeIneffective2[];
extern const u8 gBattleText_PreventedFlinching[];
extern const u8 gBattleText_PreventedOther2[];
extern const u8 gBattleText_CuredOfProblem[];
extern const u8 gBattleText_NoEffectOn[];
extern const u8 gBattleText_Sharply[];
extern const u8 gBattleText_Rose[];
extern const u8 gBattleText_Harshly[];
extern const u8 gBattleText_Fell[];
extern const u8 gBattleText_UnknownString7[];
extern const u8 gBattleText_UnknownString3[];
extern const u8 gBattleText_UnknownString4[];
extern const u8 gBattleText_UnknownString5[];
extern const u8 gBattleText_UnknownString6[];
extern const u8 gBattleText_StatNoHigher[];
extern const u8 gBattleText_StatNoLower[];
extern const u8 gBattleText_Critical[];
extern const u8 gBattleText_GrandSlam[];
extern const u8 gBattleText_MoveForget123[];
extern const u8 gBattleText_MoveForgetAnd[];
extern const u8 gBattleText_CantForgetHM[];
extern const u8 gBattleText_NotEffective[];
extern const u8 gBattleText_SuperEffective[];
extern const u8 gBattleText_GotAwaySafely[];
extern const u8 gBattleText_FledUsingItem[];
extern const u8 gBattleText_FledUsingOther[];
extern const u8 gBattleText_FledWild[];
extern const u8 gBattleText_PlayerDefeatedTrainer[];
extern const u8 gBattleText_PlayerDefeatedTrainers[];
extern const u8 gBattleText_PlayerLostTrainer[];
extern const u8 gBattleText_PlayerLostTrainers[];
extern const u8 gBattleText_PlayerTiedTrainer[];
extern const u8 gBattleText_PlayerTiedTrainers[];
extern const u8 gBattleText_FledSingle[];
extern const u8 gBattleText_FledDouble[];
extern const u8 gBattleText_NoRunning[];
extern const u8 gBattleText_CantEscape2[];
extern const u8 gBattleText_BirchDontLeaveMe[];
extern const u8 gBattleText_Nothing[];
extern const u8 gBattleText_Failed[];
extern const u8 gBattleText_HurtItself[];
extern const u8 gBattleText_MirrorFail[];
extern const u8 gBattleText_RainStart[];
extern const u8 gBattleText_PourStart[];
extern const u8 gBattleText_RainCont1[];
extern const u8 gBattleText_PourCont[];
extern const u8 gBattleText_RainStop[];
extern const u8 gBattleText_SandBrewed[];
extern const u8 gBattleText_SandRages[];
extern const u8 gBattleText_SandSubsided[];
extern const u8 gBattleText_SunBright[];
extern const u8 gBattleText_SunStrong[];
extern const u8 gBattleText_SunFaded[];
extern const u8 gBattleText_HailStart[];
extern const u8 gBattleText_HailCont[];
extern const u8 gBattleText_HailStop[];
extern const u8 gBattleText_SpitUpFail[];
extern const u8 gBattleText_SwallowFail[];
extern const u8 gBattleText_WindHeatWave[];
extern const u8 gBattleText_StatElim[];
extern const u8 gBattleText_CoinScatter[];
extern const u8 gBattleText_SubWeak[];
extern const u8 gBattleText_PainSplit[];
extern const u8 gBattleText_BellChime[];
extern const u8 gBattleText_PerishSong[];
extern const u8 gBattleText_NoPP1[];
extern const u8 gBattleText_NoPP2[];
extern const u8 gBattleText_IgnoredOrdersSLP[];
extern const u8 gBattleText_IgnoredOrders[];
extern const u8 gBattleText_BeganNap[];
extern const u8 gBattleText_LoafingAround[];
extern const u8 gBattleText_WontObey[];
extern const u8 gBattleText_TurnedAway[];
extern const u8 gBattleText_NotNotice[];
extern const u8 gBattleText_WillSwitch[];
extern const u8 gBattleText_LearnedMove2[];
extern const u8 gBattleText_PlayerDefeatedTrainer2[];
extern const u8 gBattleText_CreptCloser[];
extern const u8 gBattleText_CantGetCloser[];
extern const u8 gBattleText_WatchingCarefully[];
extern const u8 gBattleText_CuriousAbout[];
extern const u8 gBattleText_EnthralledBy[];
extern const u8 gBattleText_IgnoredThing[];
extern const u8 gBattleText_ThrewBlock[];
extern const u8 gBattleText_SafariOver[];
extern const u8 gBattleText_WildAppeared1[];
extern const u8 gBattleText_WildAppeared2[];
extern const u8 gBattleText_WildAppeared3[];
extern const u8 gBattleText_WildDoubleAppeared[];
extern const u8 gBattleText_SingleWantToBattle1[];
extern const u8 gBattleText_SingleWantToBattle2[];
extern const u8 gBattleText_DoubleWantToBattle[];
extern const u8 gBattleText_SentOutSingle1[];
extern const u8 gBattleText_SentOutDouble1[];
extern const u8 gBattleText_SentOutSingle2[];
extern const u8 gBattleText_SentOutSingle3[];
extern const u8 gBattleText_SentOutDouble2[];
extern const u8 gBattleText_SentOutDouble3[];
extern const u8 gBattleText_SentOutSingle4[];
extern const u8 gBattleText_SentOutSingle5[];
extern const u8 gBattleText_SentOutSingle6[];
extern const u8 gBattleText_SentOutDouble4[];
extern const u8 gBattleText_SentOutSingle7[];
extern const u8 gBattleText_SentOutSingle8[];
extern const u8 gBattleText_SentOutSingle9[];
extern const u8 gBattleText_SentOutSingle10[];
extern const u8 gBattleText_SentOutSingle11[];
extern const u8 gBattleText_ComeBackSingle1[];
extern const u8 gBattleText_ComeBackSingle2[];
extern const u8 gBattleText_ComeBackSingle3[];
extern const u8 gBattleText_ComeBackSingle4[];
extern const u8 gBattleText_WithdrewPoke1[];
extern const u8 gBattleText_WithdrewPoke2[];
extern const u8 gBattleText_WithdrewPoke3[];
extern const u8 gBattleText_Wild[];
extern const u8 gBattleText_Foe[];
extern const u8 gBattleText_Foe2[];
extern const u8 gBattleText_Ally[];
extern const u8 gBattleText_Foe3[];
extern const u8 gBattleText_Ally2[];
extern const u8 gBattleText_Foe4[];
extern const u8 gBattleText_Ally3[];
extern const u8 gBattleText_OpponentUsedMove[];
extern const u8 gBattleText_Unlabeled_1A02[];
extern const u8 gBattleText_Unlabeled_1A0A[];
extern const u8 gBattleText_Unlabeled_1A0E[];
extern const u8 gBattleText_Unlabeled_1A14[];
extern const u8 gBattleText_Unlabeled_1A1B[];
extern const u8 gBattleText_StatHP[];
extern const u8 gBattleText_StatAttack[];
extern const u8 gBattleText_StatDefense[];
extern const u8 gBattleText_StatSpeed[];
extern const u8 gBattleText_StatSpAtk[];
extern const u8 gBattleText_StatSpDef[];
extern const u8 gBattleText_StatAccuracy[];
extern const u8 gBattleText_StatEvasion[];
extern const u8 gBattleText_ContestTooSpicy[];
extern const u8 gBattleText_ContestTooDry[];
extern const u8 gBattleText_ContestTooSweet[];
extern const u8 gBattleText_ContestTooBitter[];
extern const u8 gBattleText_ContestTooSour[];
extern const u8 gBattleText_Used1[];
extern const u8 gBattleText_TutorialUsed[];
extern const u8 gBattleText_Used2[];
extern const u8 gBattleText_BlockBall[];
extern const u8 gBattleText_DontBeAThief[];
extern const u8 gBattleText_DodgeBall[];
extern const u8 gBattleText_MissPoke[];
extern const u8 gBattleText_BallBrokeOhNo[];
extern const u8 gBattleText_BallBrokeAppeared[];
extern const u8 gBattleText_BallBrokeAlmost[];
extern const u8 gBattleText_BallBrokeSoClose[];
extern const u8 gBattleText_BallCaught1[];
extern const u8 gBattleText_BallCaught2[];
extern const u8 gBattleText_GiveNickname[];
extern const u8 gBattleText_SentToPC[];
extern const u8 gBattleText_Someone[];
extern const u8 gBattleText_Lanette[];
extern const u8 gBattleText_AddedToDex[];
extern const u8 gBattleText_Raining[];
extern const u8 gBattleText_Sandstorm[];
extern const u8 gBattleText_BoxFull[];
extern const u8 gBattleText_Unlabeled_1C4C[];
extern const u8 gBattleText_Unlabeled_1C51[];
extern const u8 gBattleText_CuredParalysis[];
extern const u8 gBattleText_CuredPoison[];
extern const u8 gBattleText_CuredBurn[];
extern const u8 gBattleText_CuredFreeze[];
extern const u8 gBattleText_CuredSleep[];
extern const u8 gBattleText_CuredConfusion[];
extern const u8 gBattleText_CuredStatus[];
extern const u8 gBattleText_NormalizedStatus[];
extern const u8 gBattleText_RestoredHealth[];
extern const u8 gBattleText_RestoredPP[];
extern const u8 gBattleText_RestoredStatus[];
extern const u8 gBattleText_RestoredHPLittle[];
extern const u8 gBattleText_ChoiceBand[];
extern const u8 gBattleText_FocusSash[];
extern const u8 gBattleText_Terminator2[];
extern const u8 gBattleText_WallyBall[];
extern const u8 gBattleText_StartEvo[];
extern const u8 gBattleText_FinishEvo[];
extern const u8 gBattleText_StopEvo[];
extern const u8 gBattleText_OtherMenu[];
extern const u8 gBattleText_PlayerMenu[];
extern const u8 gBattleText_WallyMenu[];
extern const u8 gBattleText_LinkStandby[];
extern const u8 gBattleText_MenuOptions[];
extern const u8 gBattleText_MenuOptionsSafari[];
extern const u8 gBattleText_PP[];
extern const u8 gBattleText_FormatLocalized[];
extern const u8 gBattleText_ForgetMove[];
extern const u8 gBattleText_YesNo[];
extern const u8 gBattleText_SwitchWhich[];
extern const u8 gBattleText_Format2Localized[];
extern const u8 gBattleText_Unlabeled_257F[];
extern const u8 gBattleText_PlusLocalized[];
extern const u8 gBattleText_DashLocalized[];
extern const u8 gBattleText_HP[];
extern const u8 gBattleText_Attack[];
extern const u8 gBattleText_Defense[];
extern const u8 gBattleText_SpAtk[];
extern const u8 gBattleText_SpDef[];
extern const u8 gBattleText_SafariBalls[];
extern const u8 gBattleText_SafariBallsLeft[];
extern const u8 gBattleText_Unlabeled_25CF[];
extern const u8 gBattleText_Sleep[];
extern const u8 gBattleText_PoisonStatus[];
extern const u8 gBattleText_Burn[];
extern const u8 gBattleText_Paralysis[];
extern const u8 gBattleText_IceStatus[];
extern const u8 gBattleText_Confusion[];
extern const u8 gBattleText_Love[];
extern const u8 gBattleText_Unlabeled_25F0[];
extern const u8 gBattleText_Unlabeled_25F2[];
extern const u8 gBattleText_Unlabeled_25F4[];
extern const u8 gBattleText_Unlabeled_25F6[];
extern const u8 gBattleText_Unlabeled_25F9[];
extern const u8 gBattleText_BadEggNickname[];
extern const u8 gBattleText_Wally[];
extern const u8 gBattleText_Win[];
extern const u8 gBattleText_Loss[];
extern const u8 gBattleText_Tie[];
extern const u8 gBattleText_Format10[];
extern const u8 gBattleText_Format11[];
extern const u8 gBattleText_Unlabeled_261E[];
extern const u8 gBattleText_Unlabeled_2625[];
extern const u8 gBattleText_Unlabeled_262C[];
extern const u8 gBattleText_Unlabeled_2632[];
extern const u8 gBattleText_Unlabeled_2633[];
extern const u8 gBattleText_Unlabeled_2638[];
extern const u8 gBattleText_Unlabeled_2639[];
extern const u8 gBattleText_Unlabeled_263A[];
extern const u8 gBattleText_Unlabeled_2640[];
extern const u8 gBattleText_Unlabeled_2641[];
extern const u8 gBattleText_Unlabeled_2646[];
extern const u8 gBattleText_Unlabeled_2647[];
extern const u8 gBattleText_Unlabeled_2648[];
extern const u8 gBattleText_Unlabeled_264D[];
extern const u8 gBattleText_Unlabeled_264E[];
extern const u8 gBattleText_Unlabeled_264F[];
extern const u8 gBattleText_Unlabeled_2656[];
extern const u8 gBattleText_Unlabeled_265C[];
extern const u8 gBattleText_Unlabeled_265D[];
extern const u8 gBattleText_Unlabeled_2663[];
extern const u8 gBattleText_Unlabeled_2664[];
extern const u8 gBattleText_Unlabeled_266A[];
extern const u8 gBattleText_Unlabeled_266B[];
extern const u8 gBattleText_Unlabeled_2670[];
extern const u8 gBattleText_Unlabeled_2671[];
extern const u8 gBattleText_Unlabeled_2672[];
extern const u8 gBattleText_Unlabeled_2677[];
extern const u8 gBattleText_Unlabeled_2678[];
extern const u8 gBattleText_Unlabeled_2679[];
extern const u8 gBattleText_Unlabeled_267F[];
extern const u8 gBattleText_Unlabeled_2680[];
extern const u8 gBattleText_Unlabeled_2687[];
extern const u8 gBattleText_Unlabeled_268D[];
extern const u8 gBattleText_Unlabeled_268E[];
extern const u8 gBattleText_Unlabeled_2695[];
extern const u8 gBattleText_Unlabeled_269A[];
extern const u8 gBattleText_Unlabeled_269B[];
extern const u8 gBattleText_Exclamation2[];
extern const u8 gBattleText_Exclamation3[];
extern const u8 gBattleText_Exclamation4[];
extern const u8 gBattleText_Exclamation5[];
extern const u8 gBattleText_Exclamation[];
extern const u8 gBattleText_EnigmaBerry[];
extern const u8 gBattleText_Berry[];
extern const u8 gBattleText_Format[];
extern const u8 gBattleText_Format2[];
extern const u8 gBattleText_RightArrow[];
extern const u8 gBattleText_Plus[];
extern const u8 gBattleText_Dash[];
extern const u8 gBattleText_HighlightRed[];
extern const u8 gBattleText_Format3[];
extern const u8 gBattleText_Format4[];
extern const u8 gBattleText_Format5[];
extern const u8 gBattleText_Format6[];
extern const u8 gBattleText_Format7[];
extern const u8 gBattleText_Format8[];
extern const u8 gBattleText_Format9[];
extern const u8 gBattleText_Normal[];
extern const u8 gBattleText_Fighting[];
extern const u8 gBattleText_Flying[];
extern const u8 gBattleText_Poison[];
extern const u8 gBattleText_Ground[];
extern const u8 gBattleText_Rock[];
extern const u8 gBattleText_Bug[];
extern const u8 gBattleText_Ghost[];
extern const u8 gBattleText_Steel[];
extern const u8 gBattleText_Typeless[];
extern const u8 gBattleText_Fire[];
extern const u8 gBattleText_Water[];
extern const u8 gBattleText_Grass[];
extern const u8 gBattleText_Electric[];
extern const u8 gBattleText_Psychic[];
extern const u8 gBattleText_Ice[];
extern const u8 gBattleText_Dragon[];
extern const u8 gBattleText_Dark[];
extern const u8 *const gBattleTypeNames[];
extern const u8 *const gBattleStringsTable[];
extern const u8 *const gBattleStatTextTable[];
extern const u8 *const gBattleFlavorTextTable[];
extern const u8 *const gBattleStatusTextTable[];
extern const u16 gBattleMoveStringIds[];


extern u16 gLastUsedItem;
extern u8 gLastUsedAbility;
extern u8 gActiveBattler;
extern u8 gBattlerAttacker;
extern u8 gBattlerTarget;
extern u8 gPotentialItemEffectBattler;
extern u8 gEffectBattler;
extern u8 gBattleTextBuff1[];
extern u8 gBattleTextBuff2[];
extern u8 gBattleTextBuff3[];
extern u8 gStringVar1[];
extern u8 gStringVar2[];
extern u8 gStringVar3[];
extern u16 gBattleTypeFlags;
extern u16 gTrainerBattleOpponent;
extern u8 gDisplayedStringBattle[];
extern u8 gStringVar1[];
extern u8 gStringVar2[];
extern u8 gStringVar3[];
extern u16 gBattlerPartyIndexes[4];
extern struct BattleEnigmaBerry gEnigmaBerries[4];
extern u8 gBattleBufferA[4][0x200];

EWRAM_DATA u8 gAbilitiesPerBank[4] = {0};

extern const u8* const gBattleFlavorTextTable[]; // table of pointers to flavour strings

struct StatusFlagString
{
    u8* flag;
    u8* ptr;
};

extern const struct StatusFlagString gBattleStatusFlagTextTable[7];

extern struct StringInfoBattle* gSelectedOrderFromParty;
#define gStringInfo gSelectedOrderFromParty

void ChooseMoveUsedParticle(u8* textBuff);
void ChooseTypeOfMoveUsedString(u8* textBuff);
void ExpandBattleTextBuffPlaceholders(u8* src, u8* dst);

u8 GetBattlerSide(u8 bank);
s32 SetLinkPlayers(u16);
void get_trainer_name(u8* dst);
u8 get_trainer_class_name_index(void);
u8 GetMultiplayerId(void);
u8 GetBattlerAtPosition(u8 ID);
u8 GetBattlerSide(u8 bank);
u8 GetBattlerPosition(u8 bank);

void BufferStringBattle(u16 stringID)
{
    int i;
    const u8* stringPtr = NULL;

    gStringInfo = (struct StringInfoBattle*)(&gBattleBufferA[gActiveBattler][4]);
    gLastUsedItem = gStringInfo->lastItem;
    gLastUsedAbility = gStringInfo->lastAbility;
    gBattleStruct->scriptingActive = gStringInfo->scrActive;
    gBattleStruct->unk1605E = gStringInfo->unk1605E;
    gBattleStruct->hpScale = gStringInfo->hpScale;
    gPotentialItemEffectBattler = gStringInfo->StringBank;
    gBattleStruct->stringMoveType = gStringInfo->moveType;
    for (i = 0; i < 4; i++)
    {
        gAbilitiesPerBank[i] = gStringInfo->abilities[i];
    }
    for (i = 0; i < 0x10; i++)
    {
        gBattleTextBuff1[i] = gStringInfo->textBuffs[0][i];
        gBattleTextBuff2[i] = gStringInfo->textBuffs[1][i];
    }
    switch (stringID)
    {
    case 0: // first battle msg
        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        {
            if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_DoubleWantToBattle;
                else
                    stringPtr = gBattleText_SingleWantToBattle2;
            }
            else
            {
                stringPtr = gBattleText_SingleWantToBattle1;
            }
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_LEGENDARY)
                stringPtr = gBattleText_WildAppeared2;
            else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE) // interesting, looks like they had something planned for wild double battles
                stringPtr = gBattleText_WildDoubleAppeared;
            else if (gBattleTypeFlags & BATTLE_TYPE_WALLY_TUTORIAL)
                stringPtr = gBattleText_WildAppeared3;
            else
                stringPtr = gBattleText_WildAppeared1;
        }
        break;
    case 1: // poke first send-out
        if (GetBattlerSide(gActiveBattler) == 0)
        {
            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_SentOutSingle11;
                else
                    stringPtr = gBattleText_SentOutDouble4;
            }
            else
                stringPtr = gBattleText_SentOutSingle6;
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_SentOutDouble3;
                else if (gBattleTypeFlags & BATTLE_TYPE_LINK)
                    stringPtr = gBattleText_SentOutDouble2;
                else
                {
                    stringPtr = gBattleText_SentOutDouble1;
                }
            }
            else if (gBattleTypeFlags & BATTLE_TYPE_LINK)
                stringPtr = gBattleText_SentOutSingle3;
            else
            {
                stringPtr = gBattleText_SentOutSingle1;
            }
        }
        break;
    case 2: // sending poke to ball msg
        if (GetBattlerSide(gActiveBattler) == 0)
        {
            if (gBattleStruct->hpScale == 0)
                stringPtr = gBattleText_ComeBackSingle1;
            else if (gBattleStruct->hpScale == 1 || gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                stringPtr = gBattleText_ComeBackSingle2;
            else if (gBattleStruct->hpScale == 2)
                stringPtr = gBattleText_ComeBackSingle3;
            else
                stringPtr = gBattleText_ComeBackSingle4;
        }
        else
        {
            if (gTrainerBattleOpponent == LINK_BATTLE_OPPONENT)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_WithdrewPoke3;
                else
                    stringPtr = gBattleText_WithdrewPoke2;
            }
            else
            {
                stringPtr = gBattleText_WithdrewPoke1;
            }
        }
        break;
    case 3: // switch-in msg
        if (GetBattlerSide(gBattleStruct->scriptingActive) == 0)
        {
            if (gBattleStruct->hpScale == 0 || gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                stringPtr = gBattleText_SentOutSingle7;
            else if (gBattleStruct->hpScale == 1)
                stringPtr = gBattleText_SentOutSingle8;
            else if (gBattleStruct->hpScale == 2)
                stringPtr = gBattleText_SentOutSingle9;
            else
                stringPtr = gBattleText_SentOutSingle10;
        }
        else
        {
            if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_SentOutSingle5;
                else
                    stringPtr = gBattleText_SentOutSingle4;
            }
            else
            {
                stringPtr = gBattleText_SentOutSingle2;
            }
        }
        break;
    case 4: // pokemon used a move msg
        ChooseMoveUsedParticle(gBattleTextBuff1);
        if (gStringInfo->currentMove > 0x162)
            StringCopy(gBattleTextBuff2, gBattleTypeMoveNames[gBattleStruct->stringMoveType]);
        else
            StringCopy(gBattleTextBuff2, gMoveNames[gStringInfo->currentMove]);
        ChooseTypeOfMoveUsedString(gBattleTextBuff2);
        stringPtr = gBattleText_OpponentUsedMove;
        break;
    case 5: // battle end
        if (gBattleTextBuff1[0] & 0x80)
        {
            gBattleTextBuff1[0] &= ~(0x80);
            if (GetBattlerSide(gActiveBattler) == 1 && gBattleTextBuff1[0] != 3)
                gBattleTextBuff1[0] ^= 3;
            if (gBattleTextBuff1[0] == B_OUTCOME_LOST || gBattleTextBuff1[0] == B_OUTCOME_DREW)
                stringPtr = gBattleText_GotAwaySafely;
            else
            {
                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    stringPtr = gBattleText_FledDouble;
                else
                    stringPtr = gBattleText_FledSingle;
            }
        }
        else
        {
            if (GetBattlerSide(gActiveBattler) == 1 && gBattleTextBuff1[0] != 3)
                gBattleTextBuff1[0] ^= 3;
            if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            {
                switch (gBattleTextBuff1[0])
                {
                case B_OUTCOME_WON:
                    stringPtr = gBattleText_PlayerDefeatedTrainers;
                    break;
                case B_OUTCOME_LOST:
                    stringPtr = gBattleText_PlayerLostTrainers;
                    break;
                case B_OUTCOME_DREW:
                    stringPtr = gBattleText_PlayerTiedTrainers;
                    break;
                }
            }
            else
            {
                switch (gBattleTextBuff1[0])
                {
                case B_OUTCOME_WON:
                    stringPtr = gBattleText_PlayerDefeatedTrainer;
                    break;
                case B_OUTCOME_LOST:
                    stringPtr = gBattleText_PlayerLostTrainer;
                    break;
                case B_OUTCOME_DREW:
                    stringPtr = gBattleText_PlayerTiedTrainer;
                    break;
                }
            }
        }
        break;
    default: // load a string from the table
        if (stringID >= BATTLESTRINGS_MAX)
        {
            gDisplayedStringBattle[0] = EOS;
            return;
        }
        else
        {
            stringPtr = gBattleStringsTable[stringID - BATTLESTRING_TO_SUB];
        }
        break;
    }
    BattleStringExpandPlaceholdersToDisplayedString(stringPtr);
}

u32 BattleStringExpandPlaceholdersToDisplayedString(const u8* src)
{
    BattleStringExpandPlaceholders(src, gDisplayedStringBattle);
}



#define HANDLE_NICKNAME_STRING_CASE(bank, monIndex)                     \
    if (GetBattlerSide(bank) != 0)                                         \
    {                                                                   \
        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)                     \
            toCpy = gBattleText_Foe;                                  \
        else                                                            \
            toCpy = gBattleText_Wild;                                  \
        while (*toCpy != EOS)                                           \
        {                                                               \
            dst[dstID] = *toCpy;                                        \
            dstID++;                                                    \
            toCpy++;                                                    \
        }                                                               \
        GetMonData(&gEnemyParty[monIndex], MON_DATA_NICKNAME, text);    \
    }                                                                   \
    else                                                                \
    {                                                                   \
        GetMonData(&gPlayerParty[monIndex], MON_DATA_NICKNAME, text);   \
    }                                                                   \
    StringGetEnd10(text);                                               \
    toCpy = text;

u32 BattleStringExpandPlaceholders(const u8* src, u8* dst)
{
    u32 dstID = 0; // if they used dstID, why not use srcID as well?
    const u8* toCpy = NULL;
    u8 text[12];
    u8 multiplayerID = GetMultiplayerId();
    s32 i;

    while (*src != EOS)
    {
        if (*src == B_BUFF_PLACEHOLDER_BEGIN)
        {
            src++;
            switch (*src)
            {
            case B_TXT_BUFF1:
                if (gBattleTextBuff1[0] == B_BUFF_PLACEHOLDER_BEGIN)
                {
                    ExpandBattleTextBuffPlaceholders(gBattleTextBuff1, gStringVar1);
                    toCpy = gStringVar1;
                }
                else
                {
                    toCpy = gBattleTextBuff1;
                }
                break;
            case B_TXT_BUFF2:
                if (gBattleTextBuff2[0] == B_BUFF_PLACEHOLDER_BEGIN)
                {
                    ExpandBattleTextBuffPlaceholders(gBattleTextBuff2, gStringVar2);
                    toCpy = gStringVar2;
                }
                else
                    toCpy = gBattleTextBuff2;
                break;
            case B_TXT_PLAYER_MON1_NAME: // first player poke name
                GetMonData(&gPlayerParty[gBattlerPartyIndexes[GetBattlerAtPosition(0)]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_OPPONENT_MON1_NAME: // first enemy poke name
                GetMonData(&gEnemyParty[gBattlerPartyIndexes[GetBattlerAtPosition(1)]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_PLAYER_MON2_NAME: // second player poke name
                GetMonData(&gPlayerParty[gBattlerPartyIndexes[GetBattlerAtPosition(2)]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_OPPONENT_MON2_NAME: // second enemy poke name
                GetMonData(&gEnemyParty[gBattlerPartyIndexes[GetBattlerAtPosition(3)]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_LINK_PLAYER_MON1_NAME: // link first player poke name
                GetMonData(&gPlayerParty[gBattlerPartyIndexes[gLinkPlayers[multiplayerID].id]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_LINK_OPPONENT_MON1_NAME: // link first opponent poke name
                GetMonData(&gEnemyParty[gBattlerPartyIndexes[gLinkPlayers[multiplayerID].id ^ 1]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_LINK_PLAYER_MON2_NAME: // link second player poke name
                GetMonData(&gPlayerParty[gBattlerPartyIndexes[gLinkPlayers[multiplayerID].id ^ 2]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_LINK_OPPONENT_MON2_NAME: // link second opponent poke name
                GetMonData(&gEnemyParty[gBattlerPartyIndexes[gLinkPlayers[multiplayerID].id ^ 3]], MON_DATA_NICKNAME, text);
                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_ATK_NAME_WITH_PREFIX_MON1: // attacker name with prefix, only bank 0/1
                HANDLE_NICKNAME_STRING_CASE(gBattlerAttacker, gBattlerPartyIndexes[GetBattlerAtPosition(GetBattlerPosition(gBattlerAttacker) & 1)])
                break;
            case B_TXT_ATK_PARTNER_NAME: // attacker partner name, only bank 0/1
                if (GetBattlerSide(gBattlerAttacker) == 0)
                    GetMonData(&gPlayerParty[gBattlerPartyIndexes[GetBattlerAtPosition(GetBattlerPosition(gBattlerAttacker) & 1) + 2]], MON_DATA_NICKNAME, text);
                else
                    GetMonData(&gEnemyParty[gBattlerPartyIndexes[GetBattlerAtPosition(GetBattlerPosition(gBattlerAttacker) & 1) + 2]], MON_DATA_NICKNAME, text);

                StringGetEnd10(text);
                toCpy = text;
                break;
            case B_TXT_ATK_NAME_WITH_PREFIX: // attacker name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattlerAttacker, gBattlerPartyIndexes[gBattlerAttacker])
                break;
            case B_TXT_DEF_NAME_WITH_PREFIX: // target name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattlerTarget, gBattlerPartyIndexes[gBattlerTarget])
                break;
            case B_TXT_EFF_NAME_WITH_PREFIX: // effect bank name with prefix
                HANDLE_NICKNAME_STRING_CASE(gEffectBattler, gBattlerPartyIndexes[gEffectBattler])
                break;
            case B_TXT_ACTIVE_NAME_WITH_PREFIX: // active bank name with prefix
                HANDLE_NICKNAME_STRING_CASE(gActiveBattler, gBattlerPartyIndexes[gActiveBattler])
                break;
            case B_TXT_SCR_ACTIVE_NAME_WITH_PREFIX: // scripting active bank name with prefix
                HANDLE_NICKNAME_STRING_CASE(gBattleStruct->scriptingActive, gBattlerPartyIndexes[gBattleStruct->scriptingActive])
                break;
            case B_TXT_CURRENT_MOVE: // current move name
                if (gStringInfo->currentMove >= NUM_MOVES)
                    toCpy = gBattleTypeMoveNames[gBattleStruct->stringMoveType];
                else
                    toCpy = gMoveNames[gStringInfo->currentMove];
                break;
            case B_TXT_LAST_MOVE: // last used move name
                if (gStringInfo->lastMove >= NUM_MOVES)
                    toCpy = gBattleTypeMoveNames[gBattleStruct->stringMoveType];
                else
                    toCpy = gMoveNames[gStringInfo->lastMove];
                break;
            case B_TXT_LAST_ITEM: // last used item
                if (gBattleTypeFlags & BATTLE_TYPE_LINK)
                {
                    if (gLastUsedItem == ITEM_ENIGMA_BERRY)
                    {
                        if (gLinkPlayers[gBattleStruct->multiplayerId].id == gPotentialItemEffectBattler)
                        {
                            StringCopy(text, gEnigmaBerries[gPotentialItemEffectBattler].name);
                            StringAppend(text, gBattleText_Berry);
                            toCpy = text;
                        }
                        else
                            toCpy = gBattleText_EnigmaBerry;
                    }
                    else
                    {
                        CopyItemName(gLastUsedItem, text);
                        toCpy = text;
                    }
                }
                else
                {
                    CopyItemName(gLastUsedItem, text);
                    toCpy = text;
                }
                break;
            case B_TXT_LAST_ABILITY: // last used ability
                toCpy = gAbilityNames[gLastUsedAbility];
                break;
            case B_TXT_ATK_ABILITY: // attacker ability
                toCpy = gAbilityNames[gAbilitiesPerBank[gBattlerAttacker]];
                break;
            case B_TXT_DEF_ABILITY: // target ability
                toCpy = gAbilityNames[gAbilitiesPerBank[gBattlerTarget]];
                break;
            case B_TXT_SCR_ACTIVE_ABILITY: // scripting active ability
                toCpy = gAbilityNames[gAbilitiesPerBank[gBattleStruct->scriptingActive]];
                break;
            case B_TXT_EFF_ABILITY: // effect bank ability
                toCpy = gAbilityNames[gAbilitiesPerBank[gEffectBattler]];
                break;
            case B_TXT_TRAINER1_CLASS: // trainer class name
                if (gTrainerBattleOpponent == SECRET_BASE_OPPONENT)
                    toCpy = gTrainerClassNames[GetSecretBaseTrainerNameIndex()];
                else if (gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER)
                    toCpy = gTrainerClassNames[get_trainer_class_name_index()];
                else if (gBattleTypeFlags & BATTLE_TYPE_EREADER_TRAINER)
                    toCpy = gTrainerClassNames[GetEReaderTrainerClassNameIndex()];
                else
                    toCpy = gTrainerClassNames[gTrainers[gTrainerBattleOpponent].trainerClass];
                break;
            case B_TXT_TRAINER1_NAME: // trainer name
                if (gTrainerBattleOpponent == SECRET_BASE_OPPONENT)
                {
                    for (i = 0; i < 7; i++)
                        text[i] = eSecretBaseRecord->playerName[i];
                    text[i] = EOS;
                    toCpy = text;
                }
                else if (gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER)
                {
                    get_trainer_name(text);
                    toCpy = text;
                }
                else if (gBattleTypeFlags & BATTLE_TYPE_EREADER_TRAINER)
                {
                    SetEReaderTrainerName(text);
                    toCpy = text;
                }
                else
                    toCpy = gTrainers[gTrainerBattleOpponent].trainerName;
                break;
            case B_TXT_LINK_PLAYER_NAME: // link player name?
                toCpy = gLinkPlayers[multiplayerID].name;
                break;
            case B_TXT_LINK_PARTNER_NAME: // link partner name?
                toCpy = gLinkPlayers[SetLinkPlayers(2 ^ gLinkPlayers[multiplayerID].id)].name;
                break;
            case B_TXT_LINK_OPPONENT1_NAME: // link opponent 1 name?
                toCpy = gLinkPlayers[SetLinkPlayers(1 ^ gLinkPlayers[multiplayerID].id)].name;
                break;
            case B_TXT_LINK_OPPONENT2_NAME: // link opponent 2 name?
                toCpy = gLinkPlayers[SetLinkPlayers(3 ^ gLinkPlayers[multiplayerID].id)].name;
                break;
            case B_TXT_LINK_SCR_TRAINER_NAME: // link scripting active name
                toCpy = gLinkPlayers[SetLinkPlayers(gBattleStruct->scriptingActive)].name;
                break;
            case B_TXT_PLAYER_NAME: // player name
                toCpy = gSaveBlock2.playerName;
                break;
            case B_TXT_TRAINER1_LOSE_TEXT: // ?
                toCpy = GetTrainerLoseText();
                break;
            case B_TXT_22: // ?
                HANDLE_NICKNAME_STRING_CASE(gBattleStruct->scriptingActive, gBattleStruct->unk1605E)
                break;
            case B_TXT_PC_CREATOR_NAME: // lanette pc
                if (FlagGet(FLAG_SYS_PC_LANETTE))
                    toCpy = gBattleText_Lanette;
                else
                    toCpy = gBattleText_Someone;
                break;
            case B_TXT_ATK_PREFIX2:
                if (GetBattlerSide(gBattlerAttacker) == 0)
                    toCpy = gBattleText_Ally2;
                else
                    toCpy = gBattleText_Foe3;
                break;
            case B_TXT_DEF_PREFIX2:
                if (GetBattlerSide(gBattlerTarget) == 0)
                    toCpy = gBattleText_Ally2;
                else
                    toCpy = gBattleText_Foe3;
                break;
            case B_TXT_ATK_PREFIX1:
                if (GetBattlerSide(gBattlerAttacker) == 0)
                    toCpy = gBattleText_Ally;
                else
                    toCpy = gBattleText_Foe2;
                break;
            case B_TXT_DEF_PREFIX1:
                if (GetBattlerSide(gBattlerTarget) == 0)
                    toCpy = gBattleText_Ally;
                else
                    toCpy = gBattleText_Foe2;
                break;
            case B_TXT_ATK_PREFIX3:
                if (GetBattlerSide(gBattlerAttacker) == 0)
                    toCpy = gBattleText_Ally3;
                else
                    toCpy = gBattleText_Foe4;
                break;
            case B_TXT_DEF_PREFIX3:
                if (GetBattlerSide(gBattlerTarget) == 0)
                    toCpy = gBattleText_Ally3;
                else
                    toCpy = gBattleText_Foe4;
                break;
            }
            //if (toCpy != NULL) really GF, why did you forget about this?
            while (*toCpy != EOS)
            {
                dst[dstID] = *toCpy;
                dstID++;
                toCpy++;
            }
            if (*src == B_TXT_TRAINER1_LOSE_TEXT)
            {
                dst[dstID] = EXT_CTRL_CODE_BEGIN;
                dstID++;
                dst[dstID] = EXT_CTRL_CODE_PAUSE_UNTIL_PRESS;
                dstID++;
            }
        }
        else
        {
            dst[dstID] = *src;
            dstID++;
        }
        src++;
    }
    dst[dstID] = *src;
    dstID++;
    return dstID;
}

void ExpandBattleTextBuffPlaceholders(u8* src, u8* dst)
{
    u32 srcID = 1;
    u32 value = 0;
    u8 text[12];
    u16 hword;

    *dst = EOS;
    while (src[srcID] != EOS)
    {
        switch (src[srcID])
        {
        case B_BUFF_STRING: // battle string
            hword = T1_READ_16(&src[srcID + 1]);
            StringAppend(dst, gBattleStringsTable[hword - BATTLESTRING_TO_SUB]);
            srcID += 3;
            break;
        case B_BUFF_NUMBER: // int to string
            switch (src[srcID + 1])
            {
            case 1:
                value = T1_READ_8(&src[srcID + 3]);
                break;
            case 2:
                value = T1_READ_16(&src[srcID + 3]);
                break;
            case 4:
                value = T1_READ_32(&src[srcID + 3]);
                break;
            }
            ConvertIntToDecimalStringN(dst, value, 0, src[srcID + 2]);
            srcID += src[srcID + 1] + 3;
            break;
        case B_BUFF_MOVE: // move name
            StringAppend(dst, gMoveNames[T1_READ_16(&src[srcID + 1])]);
            srcID += 3;
            break;
        case B_BUFF_TYPE: // type name
            StringAppend(dst, gTypeNames[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_MON_NICK_WITH_PREFIX: // poke nick with prefix
            if (GetBattlerSide(src[srcID + 1]) == 0)
            {
                GetMonData(&gPlayerParty[src[srcID + 2]], MON_DATA_NICKNAME, text);
            }
            else
            {
                if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
                    StringAppend(dst, gBattleText_Foe);
                else
                    StringAppend(dst, gBattleText_Wild);
                GetMonData(&gEnemyParty[src[srcID + 2]], MON_DATA_NICKNAME, text);
            }
            StringGetEnd10(text);
            StringAppend(dst, text);
            srcID += 3;
            break;
        case B_BUFF_STAT: // stats
            StringAppend(dst, gBattleStatTextTable[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_SPECIES: // species name
            GetSpeciesName(dst, T1_READ_16(&src[srcID + 1]));
            srcID += 3;
            break;
        case B_BUFF_MON_NICK: // poke nick without prefix
            if (GetBattlerSide(src[srcID + 1]) == 0)
                GetMonData(&gPlayerParty[src[srcID + 2]], MON_DATA_NICKNAME, dst);
            else
                GetMonData(&gEnemyParty[src[srcID + 2]], MON_DATA_NICKNAME, dst);
            StringGetEnd10(dst);
            srcID += 3;
            break;
        case B_BUFF_NEGATIVE_FLAVOR: // flavour table
            StringAppend(dst, gBattleFlavorTextTable[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_ABILITY: // ability names
            StringAppend(dst, gAbilityNames[src[srcID + 1]]);
            srcID += 2;
            break;
        case B_BUFF_ITEM: // item name
            {
                hword = T1_READ_16(&src[srcID + 1]);
                if (gBattleTypeFlags & BATTLE_TYPE_LINK)
                {
                    if (hword == ITEM_ENIGMA_BERRY)
                    {
                        if (gLinkPlayers[gBattleStruct->multiplayerId].id == gPotentialItemEffectBattler)
                        {
                            StringCopy(dst, gEnigmaBerries[gPotentialItemEffectBattler].name);
                            StringAppend(dst, gBattleText_Berry);
                        }
                        else
                            StringAppend(dst, gBattleText_EnigmaBerry);
                    }
                    else
                        CopyItemName(hword, dst);
                }
                else
                    CopyItemName(hword, dst);
                srcID += 3;
            }
            break;
        }
    }
}

// Loads one of two text strings into the provided buffer. This is functionally
// unused, since the value loaded into the buffer is not read; it loaded one of
// two possessive particles which work in tandem with ChooseTypeOfMoveUsedString
// below to effect changes in the meaning of the line.
void ChooseMoveUsedParticle(u8* textBuff)
{
    s32 counter = 0;
    u32 i = 0;

    while (counter != 4)
    {
        if (gBattleMoveStringIds[i] == 0)
            counter++;
        if (gBattleMoveStringIds[i++] == gStringInfo->currentMove)
            break;
    }

    if (counter >= 0)
    {
        if (counter <= 2)
            StringCopy(textBuff, gBattleText_Format10); // is
        else if (counter <= 4)
            StringCopy(textBuff, gBattleText_Format11); // 's
    }
}

// Appends "!" to the text buffer `dst`. In the original Japanese this looked
// into the table of moves at gBattleMoveStringIds and varied the line accordingly.
// 
// gBattleText_Exclamation was a plain "!", used for any attack not on the list.
// It resulted in the translation "<NAME>'s <ATTACK>!".
// 
// gBattleText_Exclamation2 expressed the use of an attack. This resulted in the translation
// "<NAME> used <ATTACK>!", which was used for all attacks in English.
// 
// gBattleText_Exclamation3 was used for those moves whose
// names were verbs, such as Recover, and resulted in translations like "<NAME>
// recovered itself!".
// 
// gBattleText_Exclamation4 described performing an attack and resulted in a translation of
// "<NAME> did an <ATTACK>!".
// 
// gBattleText_Exclamation5 described an attack and resulted in a translation of
// "<NAME>'s <ATTACK> attack!".
void ChooseTypeOfMoveUsedString(u8* dst)
{
    s32 counter = 0;
    s32 i = 0;

    while (*dst != EOS)
        dst++;

    while (counter != 4)
    {
        if (gBattleMoveStringIds[i] == 0)
            counter++;
        if (gBattleMoveStringIds[i++] == gStringInfo->currentMove)
            break;
    }

    switch (counter)
    {
    case 0:
        StringCopy(dst, gBattleText_Exclamation2);
        break;
    case 1:
        StringCopy(dst, gBattleText_Exclamation3);
        break;
    case 2:
        StringCopy(dst, gBattleText_Exclamation4);
        break;
    case 3:
        StringCopy(dst, gBattleText_Exclamation5);
        break;
    case 4:
        StringCopy(dst, gBattleText_Exclamation);
        break;
    }
}

/* BEGIN BATTLE MESSAGE DATA */
/* Battle text decoded through charmap.txt. Do not edit by hand. */


extern const u8 gBattleText_UnknownString[];
extern const u8 gBattleText_GainExpPoints[];
extern const u8 gBattleText_Terminator[];
extern const u8 gBattleText_BoostedExp[];
extern const u8 gBattleText_GrewLevel[];
extern const u8 gBattleText_LearnedMove[];
extern const u8 gBattleText_TryingToLearnMove[];
extern const u8 gBattleText_CantLearnMore[];
extern const u8 gBattleText_DeleteMove[];
extern const u8 gBattleText_DeletedMove[];
extern const u8 gBattleText_StopLearning[];
extern const u8 gBattleText_DidNotLearn[];
extern const u8 gBattleText_UseNext[];
extern const u8 gBattleText_AttackMissed[];
extern const u8 gBattleText_ProtectedItself[];
extern const u8 gBattleText_AvoidedDamage[];
extern const u8 gBattleText_GroundMoveNegate[];
extern const u8 gBattleText_AvoidedAttack[];
extern const u8 gBattleText_DoesntAffect[];
extern const u8 gBattleText_AttackingFainted[];
extern const u8 gBattleText_DefendingFainted[];
extern const u8 gBattleText_WinningPrize[];
extern const u8 gBattleText_OutOfUsablePoke[];
extern const u8 gBattleText_WhitedOut[];
extern const u8 gBattleText_PreventEscape[];
extern const u8 gBattleText_CantEscape[];
extern const u8 gBattleText_AttackingCantEscape[];
extern const u8 gBattleText_HitMulti[];
extern const u8 gBattleText_FellAsleep[];
extern const u8 gBattleText_MadeAsleep[];
extern const u8 gBattleText_DefendingAsleep[];
extern const u8 gBattleText_AttackingAsleep[];
extern const u8 gBattleText_WasntAffected[];
extern const u8 gBattleText_Poisoned[];
extern const u8 gBattleText_Poisoned2[];
extern const u8 gBattleText_PoisonHurt[];
extern const u8 gBattleText_AlreadyPoisoned[];
extern const u8 gBattleText_BadlyPoisoned[];
extern const u8 gBattleText_EnergyDrained[];
extern const u8 gBattleText_Burned[];
extern const u8 gBattleText_Burned2[];
extern const u8 gBattleText_BurnHurt[];
extern const u8 gBattleText_AlreadyBurned[];
extern const u8 gBattleText_Frozen[];
extern const u8 gBattleText_Frozen2[];
extern const u8 gBattleText_FrozenSolid[];
extern const u8 gBattleText_DefendingDefrosted[];
extern const u8 gBattleText_AttackingDefrosted[];
extern const u8 gBattleText_Defrosted[];
extern const u8 gBattleText_Paralyzed[];
extern const u8 gBattleText_Paralyzed2[];
extern const u8 gBattleText_Paralyzed3[];
extern const u8 gBattleText_AlreadyParalyzed[];
extern const u8 gBattleText_ParalysisHealed[];
extern const u8 gBattleText_DreamEaten[];
extern const u8 gBattleText_AttackingStatNoHigher[];
extern const u8 gBattleText_DefendingStatNoHigher[];
extern const u8 gBattleText_StoppedWorking[];
extern const u8 gBattleText_StoppedWorking2[];
extern const u8 gBattleText_Confused[];
extern const u8 gBattleText_ConfusionSnapOut[];
extern const u8 gBattleText_BecameConfused[];
extern const u8 gBattleText_AlreadyConfused[];
extern const u8 gBattleText_FellLove[];
extern const u8 gBattleText_InLoveWith[];
extern const u8 gBattleText_ImmobilizedBy[];
extern const u8 gBattleText_BlownAway[];
extern const u8 gBattleText_TypeTransform[];
extern const u8 gBattleText_Flinched[];
extern const u8 gBattleText_RegainedHealth[];
extern const u8 gBattleText_HPFull[];
extern const u8 gBattleText_RaisedSpDef[];
extern const u8 gBattleText_RaisedSpDefLittle[];
extern const u8 gBattleText_RaisedDefense[];
extern const u8 gBattleText_RaisedDefenseLittle[];
extern const u8 gBattleText_CoveredVeil[];
extern const u8 gBattleText_SafeguardActive[];
extern const u8 gBattleText_SafeguardFaded[];
extern const u8 gBattleText_WentToSleep[];
extern const u8 gBattleText_SpeltHealthy[];
extern const u8 gBattleText_WhipWhirlwind[];
extern const u8 gBattleText_TookSunlight[];
extern const u8 gBattleText_LoweredHead[];
extern const u8 gBattleText_IsGlowing[];
extern const u8 gBattleText_FlewHigh[];
extern const u8 gBattleText_DugHole[];
extern const u8 gBattleText_HidUnderwater[];
extern const u8 gBattleText_SprangUp[];
extern const u8 gBattleText_SqueezedBind[];
extern const u8 gBattleText_TrappedVortex[];
extern const u8 gBattleText_SandTombTrapped[];
extern const u8 gBattleText_Wrapped[];
extern const u8 gBattleText_Clamped[];
extern const u8 gBattleText_HurtBy[];
extern const u8 gBattleText_FreedFrom[];
extern const u8 gBattleText_KeptGoingCrash[];
extern const u8 gBattleText_MistShroud[];
extern const u8 gBattleText_MistProtect[];
extern const u8 gBattleText_GetPumped[];
extern const u8 gBattleText_HitRecoil[];
extern const u8 gBattleText_ProtectedItself2[];
extern const u8 gBattleText_SandBuffeted[];
extern const u8 gBattleText_HailStricken[];
extern const u8 gBattleText_WoreOff[];
extern const u8 gBattleText_WasSeeded[];
extern const u8 gBattleText_EvadedAttack[];
extern const u8 gBattleText_HealthSapped[];
extern const u8 gBattleText_FastAsleep[];
extern const u8 gBattleText_WokeUp[];
extern const u8 gBattleText_UproarAwake[];
extern const u8 gBattleText_UproarWoke[];
extern const u8 gBattleText_UproarCaused[];
extern const u8 gBattleText_UproarMaking[];
extern const u8 gBattleText_CalmedDown[];
extern const u8 gBattleText_UproarCantSleep[];
extern const u8 gBattleText_Stockpiled[];
extern const u8 gBattleText_StockpiledCant[];
extern const u8 gBattleText_UproarCantSleep2[];
extern const u8 gBattleText_UproarKeptAwake[];
extern const u8 gBattleText_StayedAwake[];
extern const u8 gBattleText_StoringEnergy[];
extern const u8 gBattleText_UnleashedEnergy[];
extern const u8 gBattleText_FatigueConfuse[];
extern const u8 gBattleText_PickedUpYen[];
extern const u8 gBattleText_Unaffected[];
extern const u8 gBattleText_Transformed[];
extern const u8 gBattleText_SubMade[];
extern const u8 gBattleText_SubAlready[];
extern const u8 gBattleText_SubTookDamage[];
extern const u8 gBattleText_SubFaded[];
extern const u8 gBattleText_MustRecharge[];
extern const u8 gBattleText_RageBuilding[];
extern const u8 gBattleText_MoveWasDisabled[];
extern const u8 gBattleText_DisabledNoMore[];
extern const u8 gBattleText_EncoreGot[];
extern const u8 gBattleText_EncoreEnded[];
extern const u8 gBattleText_TookAim[];
extern const u8 gBattleText_SketchedMove[];
extern const u8 gBattleText_DestinyBondTake[];
extern const u8 gBattleText_DestinyBondTaken[];
extern const u8 gBattleText_ReducedBy[];
extern const u8 gBattleText_StoleSomething[];
extern const u8 gBattleText_CantEscapeNow[];
extern const u8 gBattleText_NightmareStart[];
extern const u8 gBattleText_NightmareLock[];
extern const u8 gBattleText_CurseLay[];
extern const u8 gBattleText_CurseAfflict[];
extern const u8 gBattleText_SpikesScattered[];
extern const u8 gBattleText_SpikesHurt[];
extern const u8 gBattleText_IdentifiedPoke[];
extern const u8 gBattleText_PerishSongFell[];
extern const u8 gBattleText_BracedItself[];
extern const u8 gBattleText_EnduredHit[];
extern const u8 gBattleText_MagnitudeCount[];
extern const u8 gBattleText_CutHPMaxATK[];
extern const u8 gBattleText_CopyStatChanges[];
extern const u8 gBattleText_GotFreeFrom[];
extern const u8 gBattleText_LeechShed[];
extern const u8 gBattleText_SpikesBlownAway[];
extern const u8 gBattleText_FledBattle[];
extern const u8 gBattleText_ForesawAttack[];
extern const u8 gBattleText_TookAttack[];
extern const u8 gBattleText_ChoseDestiny[];
extern const u8 gBattleText_PokeAttack[];
extern const u8 gBattleText_CenterAttention[];
extern const u8 gBattleText_ChargingPower[];
extern const u8 gBattleText_NaturePower[];
extern const u8 gBattleText_StatusNormal[];
extern const u8 gBattleText_TormentSubject[];
extern const u8 gBattleText_TightenFocus[];
extern const u8 gBattleText_TauntFell[];
extern const u8 gBattleText_ReadyToHelp[];
extern const u8 gBattleText_SwitchedItems[];
extern const u8 gBattleText_Obtained1[];
extern const u8 gBattleText_Obtained2[];
extern const u8 gBattleText_Obtained3[];
extern const u8 gBattleText_CopiedObject[];
extern const u8 gBattleText_WishMade[];
extern const u8 gBattleText_WishTrue[];
extern const u8 gBattleText_PlantedRoots[];
extern const u8 gBattleText_AbsorbNutrients[];
extern const u8 gBattleText_AnchoredItself[];
extern const u8 gBattleText_DrowsyMade[];
extern const u8 gBattleText_KnockedOffItem[];
extern const u8 gBattleText_AbilitySwap[];
extern const u8 gBattleText_SealedMove[];
extern const u8 gBattleText_GrudgeBear[];
extern const u8 gBattleText_GrudgeLosePP[];
extern const u8 gBattleText_ShroudedItself[];
extern const u8 gBattleText_MagicCoatBounce[];
extern const u8 gBattleText_AwaitMove[];
extern const u8 gBattleText_SnatchedMove[];
extern const u8 gBattleText_ElecWeakened[];
extern const u8 gBattleText_FireWeakened[];
extern const u8 gBattleText_FoundOne[];
extern const u8 gBattleText_SoothingAroma[];
extern const u8 gBattleText_CantUseItems[];
extern const u8 gBattleText_UnknownString2[];
extern const u8 gBattleText_HustleUse[];
extern const u8 gBattleText_LostFocus[];
extern const u8 gBattleText_DraggedOut[];
extern const u8 gBattleText_BrokeWall[];
extern const u8 gBattleText_NoEffect[];
extern const u8 gBattleText_NoMovesLeft[];
extern const u8 gBattleText_MoveIsDisabled[];
extern const u8 gBattleText_TormentNoUse[];
extern const u8 gBattleText_TauntNoUse[];
extern const u8 gBattleText_SealedNoUse[];
extern const u8 gBattleText_RainMade[];
extern const u8 gBattleText_SpeedRisen[];
extern const u8 gBattleText_ProtectedBy[];
extern const u8 gBattleText_PreventedBy[];
extern const u8 gBattleText_HPRestoredUsing[];
extern const u8 gBattleText_MadeUseless[];
extern const u8 gBattleText_MadeType[];
extern const u8 gBattleText_PreventedPara[];
extern const u8 gBattleText_PreventedRomance[];
extern const u8 gBattleText_PreventedPoison[];
extern const u8 gBattleText_PreventedConfusion[];
extern const u8 gBattleText_RaisedFirePower[];
extern const u8 gBattleText_AnchorsItself[];
extern const u8 gBattleText_CutsAttack[];
extern const u8 gBattleText_PreventedStatLoss[];
extern const u8 gBattleText_HurtOther[];
extern const u8 gBattleText_Traced[];
extern const u8 gBattleText_PreventedBurn[];
extern const u8 gBattleText_BlocksOther[];
extern const u8 gBattleText_BlocksOther2[];
extern const u8 gBattleText_RestoredHPByItem[];
extern const u8 gBattleText_WhipSandstorm[];
extern const u8 gBattleText_SunIntensified[];
extern const u8 gBattleText_PreventedLoss[];
extern const u8 gBattleText_InfatuatedPoke[];
extern const u8 gBattleText_MadeIneffective[];
extern const u8 gBattleText_CuredProblem[];
extern const u8 gBattleText_OozeSuckup[];
extern const u8 gBattleText_Transformed2[];
extern const u8 gBattleText_TookAttack2[];
extern const u8 gBattleText_PreventedSwitch[];
extern const u8 gBattleText_PreventedOther[];
extern const u8 gBattleText_MadeIneffective2[];
extern const u8 gBattleText_PreventedFlinching[];
extern const u8 gBattleText_PreventedOther2[];
extern const u8 gBattleText_CuredOfProblem[];
extern const u8 gBattleText_NoEffectOn[];
extern const u8 gBattleText_Sharply[];
extern const u8 gBattleText_Rose[];
extern const u8 gBattleText_Harshly[];
extern const u8 gBattleText_Fell[];
extern const u8 gBattleText_UnknownString7[];
extern const u8 gBattleText_UnknownString3[];
extern const u8 gBattleText_UnknownString4[];
extern const u8 gBattleText_UnknownString5[];
extern const u8 gBattleText_UnknownString6[];
extern const u8 gBattleText_StatNoHigher[];
extern const u8 gBattleText_StatNoLower[];
extern const u8 gBattleText_Critical[];
extern const u8 gBattleText_GrandSlam[];
extern const u8 gBattleText_MoveForget123[];
extern const u8 gBattleText_MoveForgetAnd[];
extern const u8 gBattleText_CantForgetHM[];
extern const u8 gBattleText_NotEffective[];
extern const u8 gBattleText_SuperEffective[];
extern const u8 gBattleText_GotAwaySafely[];
extern const u8 gBattleText_FledUsingItem[];
extern const u8 gBattleText_FledUsingOther[];
extern const u8 gBattleText_FledWild[];
extern const u8 gBattleText_PlayerDefeatedTrainer[];
extern const u8 gBattleText_PlayerDefeatedTrainers[];
extern const u8 gBattleText_PlayerLostTrainer[];
extern const u8 gBattleText_PlayerLostTrainers[];
extern const u8 gBattleText_PlayerTiedTrainer[];
extern const u8 gBattleText_PlayerTiedTrainers[];
extern const u8 gBattleText_FledSingle[];
extern const u8 gBattleText_FledDouble[];
extern const u8 gBattleText_NoRunning[];
extern const u8 gBattleText_CantEscape2[];
extern const u8 gBattleText_BirchDontLeaveMe[];
extern const u8 gBattleText_Nothing[];
extern const u8 gBattleText_Failed[];
extern const u8 gBattleText_HurtItself[];
extern const u8 gBattleText_MirrorFail[];
extern const u8 gBattleText_RainStart[];
extern const u8 gBattleText_PourStart[];
extern const u8 gBattleText_RainCont1[];
extern const u8 gBattleText_PourCont[];
extern const u8 gBattleText_RainStop[];
extern const u8 gBattleText_SandBrewed[];
extern const u8 gBattleText_SandRages[];
extern const u8 gBattleText_SandSubsided[];
extern const u8 gBattleText_SunBright[];
extern const u8 gBattleText_SunStrong[];
extern const u8 gBattleText_SunFaded[];
extern const u8 gBattleText_HailStart[];
extern const u8 gBattleText_HailCont[];
extern const u8 gBattleText_HailStop[];
extern const u8 gBattleText_SpitUpFail[];
extern const u8 gBattleText_SwallowFail[];
extern const u8 gBattleText_WindHeatWave[];
extern const u8 gBattleText_StatElim[];
extern const u8 gBattleText_CoinScatter[];
extern const u8 gBattleText_SubWeak[];
extern const u8 gBattleText_PainSplit[];
extern const u8 gBattleText_BellChime[];
extern const u8 gBattleText_PerishSong[];
extern const u8 gBattleText_NoPP1[];
extern const u8 gBattleText_NoPP2[];
extern const u8 gBattleText_IgnoredOrdersSLP[];
extern const u8 gBattleText_IgnoredOrders[];
extern const u8 gBattleText_BeganNap[];
extern const u8 gBattleText_LoafingAround[];
extern const u8 gBattleText_WontObey[];
extern const u8 gBattleText_TurnedAway[];
extern const u8 gBattleText_NotNotice[];
extern const u8 gBattleText_WillSwitch[];
extern const u8 gBattleText_LearnedMove2[];
extern const u8 gBattleText_PlayerDefeatedTrainer2[];
extern const u8 gBattleText_CreptCloser[];
extern const u8 gBattleText_CantGetCloser[];
extern const u8 gBattleText_WatchingCarefully[];
extern const u8 gBattleText_CuriousAbout[];
extern const u8 gBattleText_EnthralledBy[];
extern const u8 gBattleText_IgnoredThing[];
extern const u8 gBattleText_ThrewBlock[];
extern const u8 gBattleText_SafariOver[];
extern const u8 gBattleText_WildAppeared1[];
extern const u8 gBattleText_WildAppeared2[];
extern const u8 gBattleText_WildAppeared3[];
extern const u8 gBattleText_WildDoubleAppeared[];
extern const u8 gBattleText_SingleWantToBattle1[];
extern const u8 gBattleText_SingleWantToBattle2[];
extern const u8 gBattleText_DoubleWantToBattle[];
extern const u8 gBattleText_SentOutSingle1[];
extern const u8 gBattleText_SentOutDouble1[];
extern const u8 gBattleText_SentOutSingle2[];
extern const u8 gBattleText_SentOutSingle3[];
extern const u8 gBattleText_SentOutDouble2[];
extern const u8 gBattleText_SentOutDouble3[];
extern const u8 gBattleText_SentOutSingle4[];
extern const u8 gBattleText_SentOutSingle5[];
extern const u8 gBattleText_SentOutSingle6[];
extern const u8 gBattleText_SentOutDouble4[];
extern const u8 gBattleText_SentOutSingle7[];
extern const u8 gBattleText_SentOutSingle8[];
extern const u8 gBattleText_SentOutSingle9[];
extern const u8 gBattleText_SentOutSingle10[];
extern const u8 gBattleText_SentOutSingle11[];
extern const u8 gBattleText_ComeBackSingle1[];
extern const u8 gBattleText_ComeBackSingle2[];
extern const u8 gBattleText_ComeBackSingle3[];
extern const u8 gBattleText_ComeBackSingle4[];
extern const u8 gBattleText_WithdrewPoke1[];
extern const u8 gBattleText_WithdrewPoke2[];
extern const u8 gBattleText_WithdrewPoke3[];
extern const u8 gBattleText_Wild[];
extern const u8 gBattleText_Foe[];
extern const u8 gBattleText_Foe2[];
extern const u8 gBattleText_Ally[];
extern const u8 gBattleText_Foe3[];
extern const u8 gBattleText_Ally2[];
extern const u8 gBattleText_Foe4[];
extern const u8 gBattleText_Ally3[];
extern const u8 gBattleText_OpponentUsedMove[];
extern const u8 gBattleText_Unlabeled_1A02[];
extern const u8 gBattleText_Unlabeled_1A0A[];
extern const u8 gBattleText_Unlabeled_1A0E[];
extern const u8 gBattleText_Unlabeled_1A14[];
extern const u8 gBattleText_Unlabeled_1A1B[];
extern const u8 gBattleText_StatHP[];
extern const u8 gBattleText_StatAttack[];
extern const u8 gBattleText_StatDefense[];
extern const u8 gBattleText_StatSpeed[];
extern const u8 gBattleText_StatSpAtk[];
extern const u8 gBattleText_StatSpDef[];
extern const u8 gBattleText_StatAccuracy[];
extern const u8 gBattleText_StatEvasion[];
extern const u8 gBattleText_ContestTooSpicy[];
extern const u8 gBattleText_ContestTooDry[];
extern const u8 gBattleText_ContestTooSweet[];
extern const u8 gBattleText_ContestTooBitter[];
extern const u8 gBattleText_ContestTooSour[];
extern const u8 gBattleText_Used1[];
extern const u8 gBattleText_TutorialUsed[];
extern const u8 gBattleText_Used2[];
extern const u8 gBattleText_BlockBall[];
extern const u8 gBattleText_DontBeAThief[];
extern const u8 gBattleText_DodgeBall[];
extern const u8 gBattleText_MissPoke[];
extern const u8 gBattleText_BallBrokeOhNo[];
extern const u8 gBattleText_BallBrokeAppeared[];
extern const u8 gBattleText_BallBrokeAlmost[];
extern const u8 gBattleText_BallBrokeSoClose[];
extern const u8 gBattleText_BallCaught1[];
extern const u8 gBattleText_BallCaught2[];
extern const u8 gBattleText_GiveNickname[];
extern const u8 gBattleText_SentToPC[];
extern const u8 gBattleText_Someone[];
extern const u8 gBattleText_Lanette[];
extern const u8 gBattleText_AddedToDex[];
extern const u8 gBattleText_Raining[];
extern const u8 gBattleText_Sandstorm[];
extern const u8 gBattleText_BoxFull[];
extern const u8 gBattleText_Unlabeled_1C4C[];
extern const u8 gBattleText_Unlabeled_1C51[];
extern const u8 gBattleText_CuredParalysis[];
extern const u8 gBattleText_CuredPoison[];
extern const u8 gBattleText_CuredBurn[];
extern const u8 gBattleText_CuredFreeze[];
extern const u8 gBattleText_CuredSleep[];
extern const u8 gBattleText_CuredConfusion[];
extern const u8 gBattleText_CuredStatus[];
extern const u8 gBattleText_NormalizedStatus[];
extern const u8 gBattleText_RestoredHealth[];
extern const u8 gBattleText_RestoredPP[];
extern const u8 gBattleText_RestoredStatus[];
extern const u8 gBattleText_RestoredHPLittle[];
extern const u8 gBattleText_ChoiceBand[];
extern const u8 gBattleText_FocusSash[];
extern const u8 gBattleText_Terminator2[];
extern const u8 gBattleText_WallyBall[];
extern const u8 gBattleText_StartEvo[];
extern const u8 gBattleText_FinishEvo[];
extern const u8 gBattleText_StopEvo[];
extern const u8 gBattleText_OtherMenu[];
extern const u8 gBattleText_PlayerMenu[];
extern const u8 gBattleText_WallyMenu[];
extern const u8 gBattleText_LinkStandby[];
extern const u8 gBattleText_MenuOptions[];
extern const u8 gBattleText_MenuOptionsSafari[];
extern const u8 gBattleText_PP[];
extern const u8 gBattleText_FormatLocalized[];
extern const u8 gBattleText_ForgetMove[];
extern const u8 gBattleText_YesNo[];
extern const u8 gBattleText_SwitchWhich[];
extern const u8 gBattleText_Format2Localized[];
extern const u8 gBattleText_Unlabeled_257F[];
extern const u8 gBattleText_PlusLocalized[];
extern const u8 gBattleText_DashLocalized[];
extern const u8 gBattleText_HP[];
extern const u8 gBattleText_Attack[];
extern const u8 gBattleText_Defense[];
extern const u8 gBattleText_SpAtk[];
extern const u8 gBattleText_SpDef[];
extern const u8 gBattleText_SafariBalls[];
extern const u8 gBattleText_SafariBallsLeft[];
extern const u8 gBattleText_Unlabeled_25CF[];
extern const u8 gBattleText_Sleep[];
extern const u8 gBattleText_PoisonStatus[];
extern const u8 gBattleText_Burn[];
extern const u8 gBattleText_Paralysis[];
extern const u8 gBattleText_IceStatus[];
extern const u8 gBattleText_Confusion[];
extern const u8 gBattleText_Love[];
extern const u8 gBattleText_Unlabeled_25F0[];
extern const u8 gBattleText_Unlabeled_25F2[];
extern const u8 gBattleText_Unlabeled_25F4[];
extern const u8 gBattleText_Unlabeled_25F6[];
extern const u8 gBattleText_Unlabeled_25F9[];
extern const u8 gBattleText_BadEggNickname[];
extern const u8 gBattleText_Wally[];
extern const u8 gBattleText_Win[];
extern const u8 gBattleText_Loss[];
extern const u8 gBattleText_Tie[];
extern const u8 gBattleText_Format10[];
extern const u8 gBattleText_Format11[];
extern const u8 gBattleText_Unlabeled_261E[];
extern const u8 gBattleText_Unlabeled_2625[];
extern const u8 gBattleText_Unlabeled_262C[];
extern const u8 gBattleText_Unlabeled_2632[];
extern const u8 gBattleText_Unlabeled_2633[];
extern const u8 gBattleText_Unlabeled_2638[];
extern const u8 gBattleText_Unlabeled_2639[];
extern const u8 gBattleText_Unlabeled_263A[];
extern const u8 gBattleText_Unlabeled_2640[];
extern const u8 gBattleText_Unlabeled_2641[];
extern const u8 gBattleText_Unlabeled_2646[];
extern const u8 gBattleText_Unlabeled_2647[];
extern const u8 gBattleText_Unlabeled_2648[];
extern const u8 gBattleText_Unlabeled_264D[];
extern const u8 gBattleText_Unlabeled_264E[];
extern const u8 gBattleText_Unlabeled_264F[];
extern const u8 gBattleText_Unlabeled_2656[];
extern const u8 gBattleText_Unlabeled_265C[];
extern const u8 gBattleText_Unlabeled_265D[];
extern const u8 gBattleText_Unlabeled_2663[];
extern const u8 gBattleText_Unlabeled_2664[];
extern const u8 gBattleText_Unlabeled_266A[];
extern const u8 gBattleText_Unlabeled_266B[];
extern const u8 gBattleText_Unlabeled_2670[];
extern const u8 gBattleText_Unlabeled_2671[];
extern const u8 gBattleText_Unlabeled_2672[];
extern const u8 gBattleText_Unlabeled_2677[];
extern const u8 gBattleText_Unlabeled_2678[];
extern const u8 gBattleText_Unlabeled_2679[];
extern const u8 gBattleText_Unlabeled_267F[];
extern const u8 gBattleText_Unlabeled_2680[];
extern const u8 gBattleText_Unlabeled_2687[];
extern const u8 gBattleText_Unlabeled_268D[];
extern const u8 gBattleText_Unlabeled_268E[];
extern const u8 gBattleText_Unlabeled_2695[];
extern const u8 gBattleText_Unlabeled_269A[];
extern const u8 gBattleText_Unlabeled_269B[];
extern const u8 gBattleText_Exclamation2[];
extern const u8 gBattleText_Exclamation3[];
extern const u8 gBattleText_Exclamation4[];
extern const u8 gBattleText_Exclamation5[];
extern const u8 gBattleText_Exclamation[];
extern const u8 gBattleText_EnigmaBerry[];
extern const u8 gBattleText_Berry[];
extern const u8 gBattleText_Format[];
extern const u8 gBattleText_Format2[];
extern const u8 gBattleText_RightArrow[];
extern const u8 gBattleText_Plus[];
extern const u8 gBattleText_Dash[];
extern const u8 gBattleText_HighlightRed[];
extern const u8 gBattleText_Format3[];
extern const u8 gBattleText_Format4[];
extern const u8 gBattleText_Format5[];
extern const u8 gBattleText_Format6[];
extern const u8 gBattleText_Format7[];
extern const u8 gBattleText_Format8[];
extern const u8 gBattleText_Format9[];
extern const u8 gBattleText_Normal[];
extern const u8 gBattleText_Fighting[];
extern const u8 gBattleText_Flying[];
extern const u8 gBattleText_Poison[];
extern const u8 gBattleText_Ground[];
extern const u8 gBattleText_Rock[];
extern const u8 gBattleText_Bug[];
extern const u8 gBattleText_Ghost[];
extern const u8 gBattleText_Steel[];
extern const u8 gBattleText_Typeless[];
extern const u8 gBattleText_Fire[];
extern const u8 gBattleText_Water[];
extern const u8 gBattleText_Grass[];
extern const u8 gBattleText_Electric[];
extern const u8 gBattleText_Psychic[];
extern const u8 gBattleText_Ice[];
extern const u8 gBattleText_Dragon[];
extern const u8 gBattleText_Dark[];
extern const u8 *const gBattleTypeNames[];

const u8 gBattleText_UnknownString[] = _("{B_LINK_OPPONENT2_NAME}");

const u8 gBattleText_GainExpPoints[] = _("{B_BUFF1}" "{B_BUFF2}" " けいけんちを もらった！\p");

const u8 gBattleText_Terminator[] = _("は\n");

const u8 gBattleText_BoostedExp[] = _("は　おおめに\n");

const u8 gBattleText_GrewLevel[] = _("{B_BUFF1}" "は\nレベル" "{B_BUFF2}" "　に　あがった！{ESCAPE 0x0A}\p");

const u8 gBattleText_LearnedMove[] = _("{B_BUFF1}" "は\n" "{B_BUFF2}" "を　おぼえた！{ESCAPE 0x0A}\p");

const u8 gBattleText_TryingToLearnMove[] = _("{B_BUFF1}" "は　あたらしく\n" "{B_BUFF2}" "を　おぼえたい………！\p");

const u8 gBattleText_CantLearnMore[] = _("しかし　" "{B_BUFF1}" "は　わざを　4つ\nおぼえるので　せいいっぱいだ！\p");

const u8 gBattleText_DeleteMove[] = _("{B_BUFF2}" "の　かわりに\nほかの　わざを　わすれさせますか？");

const u8 gBattleText_DeletedMove[] = _("{B_BUFF1}" "は　" "{B_BUFF2}" "の\nつかいかたを　きれいに　わすれた！\p");

const u8 gBattleText_StopLearning[] = _("{PAUSE 0x20}それでは……　" "{B_BUFF2}" "を\nおぼえるのを　あきらめますか？");

const u8 gBattleText_DidNotLearn[] = _("{B_BUFF1}" "は　" "{B_BUFF2}" "を\nおぼえずに　おわった！\p");

const u8 gBattleText_UseNext[] = _("つぎの　ポケモンを　つかいますか？");

const u8 gBattleText_AttackMissed[] = _("しかし　{ATTACKING_MON}の\nこうげきは　はずれた！");

const u8 gBattleText_ProtectedItself[] = _("{DEFENDING_MON}は　こうげきから\nみを　まもった！");

const u8 gBattleText_AvoidedDamage[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nダメージを　うけない！");

const u8 gBattleText_GroundMoveNegate[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nじめんタイプの　わざが　あたらない！");

const u8 gBattleText_AvoidedAttack[] = _("{DEFENDING_MON}には\nあたらなかった！");

const u8 gBattleText_DoesntAffect[] = _("{DEFENDING_MON}には\nこうかが　ない　みたいだ……");

const u8 gBattleText_AttackingFainted[] = _("{ATTACKING_MON}は　たおれた！\p");

const u8 gBattleText_DefendingFainted[] = _("{DEFENDING_MON}は　たおれた！\p");

const u8 gBattleText_WinningPrize[] = _("{B_LINK_OPPONENT1_NAME}は　しょうきんとして\n" "{B_BUFF1}" "¥　てにいれた！\p");

const u8 gBattleText_OutOfUsablePoke[] = _("{B_LINK_OPPONENT1_NAME}の　てもとには\nたたかえる　ポケモンが　いない！\p");

const u8 gBattleText_WhitedOut[] = _("{B_LINK_OPPONENT1_NAME}は\nめのまえが　まっくらに　なった！{PAUSE_UNTIL_PRESS}");

const u8 gBattleText_PreventEscape[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\nにげられない！\p");

const u8 gBattleText_CantEscape[] = _("にげられない！\p");

const u8 gBattleText_AttackingCantEscape[] = _("{ATTACKING_MON}は　にげられない！");

const u8 gBattleText_HitMulti[] = _("{B_BUFF1}" "かい　あたった！");

const u8 gBattleText_FellAsleep[] = _("{B_ATK_PARTNER_NAME}は\nねむってしまった！");

const u8 gBattleText_MadeAsleep[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\n{B_ATK_PARTNER_NAME}は　ねむってしまった！");

const u8 gBattleText_DefendingAsleep[] = _("{DEFENDING_MON}は　すでに\nねむっている");

const u8 gBattleText_AttackingAsleep[] = _("{ATTACKING_MON}は　すでに\nねむっている");

const u8 gBattleText_WasntAffected[] = _("しかし　{DEFENDING_MON}には\nきかなかった！");

const u8 gBattleText_Poisoned[] = _("{B_ATK_PARTNER_NAME}は　どくをあびた！");

const u8 gBattleText_Poisoned2[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\n{B_ATK_PARTNER_NAME}は　どくをあびた！");

const u8 gBattleText_PoisonHurt[] = _("{ATTACKING_MON}は\nどくの　ダメージを　うけている！");

const u8 gBattleText_AlreadyPoisoned[] = _("{DEFENDING_MON}は　すでに\nどくを　あびている");

const u8 gBattleText_BadlyPoisoned[] = _("{B_ATK_PARTNER_NAME}は\nもうどくをあびた！");

const u8 gBattleText_EnergyDrained[] = _("{DEFENDING_MON}から\nたいりょくを　すいとった！");

const u8 gBattleText_Burned[] = _("{B_ATK_PARTNER_NAME}は\nやけどをおった！");

const u8 gBattleText_Burned2[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\n{B_ATK_PARTNER_NAME}は　やけどをおった！");

const u8 gBattleText_BurnHurt[] = _("{ATTACKING_MON}は\nやけどの　ダメージを　うけている！");

const u8 gBattleText_AlreadyBurned[] = _("{DEFENDING_MON}は　すでに\nやけどを　おっている");

const u8 gBattleText_Frozen[] = _("{B_ATK_PARTNER_NAME}は\nこおりづけになった！");

const u8 gBattleText_Frozen2[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\n{B_ATK_PARTNER_NAME}は　こおりづけになった！");

const u8 gBattleText_FrozenSolid[] = _("{ATTACKING_MON}は\nこおって　しまって　うごかない！");

const u8 gBattleText_DefendingDefrosted[] = _("{DEFENDING_MON}の\nこおりが　とけた！");

const u8 gBattleText_AttackingDefrosted[] = _("{ATTACKING_MON}の\nこおりが　とけた！");

const u8 gBattleText_Defrosted[] = _("{ATTACKING_MON}の　こおりが\n{B_EFF_NAME_WITH_PREFIX}で　とけた！");

const u8 gBattleText_Paralyzed[] = _("{B_ATK_PARTNER_NAME}は　まひして\nわざが　でにくくなった！");

const u8 gBattleText_Paralyzed2[] = _("{B_ATK_PARTNER_NAME}は\n{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\lまひして　わざが　でにくくなった！");

const u8 gBattleText_Paralyzed3[] = _("{ATTACKING_MON}は\nからだが　しびれて　うごけない");

const u8 gBattleText_AlreadyParalyzed[] = _("{DEFENDING_MON}は　すでに\nまひしている");

const u8 gBattleText_ParalysisHealed[] = _("{DEFENDING_MON}の\nまひが　なおった！");

const u8 gBattleText_DreamEaten[] = _("{DEFENDING_MON}の\nゆめを　くった！");

const u8 gBattleText_AttackingStatNoHigher[] = _("{ATTACKING_MON}の\n" "{B_BUFF1}" "は　もうあがらない！");

const u8 gBattleText_DefendingStatNoHigher[] = _("{DEFENDING_MON}の\n" "{B_BUFF1}" "は　もうさがらない！");

const u8 gBattleText_StoppedWorking[] = _("みかたの　" "{B_BUFF1}" "の\nこうかが　きれた！");

const u8 gBattleText_StoppedWorking2[] = _("あいての　" "{B_BUFF1}" "の\nこうかが　きれた！");

const u8 gBattleText_Confused[] = _("{ATTACKING_MON}は\nこんらんしている！");

const u8 gBattleText_ConfusionSnapOut[] = _("{ATTACKING_MON}の\nこんらんが　とけた！");

const u8 gBattleText_BecameConfused[] = _("{B_ATK_PARTNER_NAME}は\nこんらんした！");

const u8 gBattleText_AlreadyConfused[] = _("{DEFENDING_MON}は\nすでに　こんらん　している");

const u8 gBattleText_FellLove[] = _("{DEFENDING_MON}は\nメロメロに　なった！");

const u8 gBattleText_InLoveWith[] = _("{ATTACKING_MON}は\n{B_DEF_NAME_WITH_PREFIX}に　メロメロだ！");

const u8 gBattleText_ImmobilizedBy[] = _("{ATTACKING_MON}は　メロメロで\nわざが　だせなかった！");

const u8 gBattleText_BlownAway[] = _("{DEFENDING_MON}は\nふきとばされた！");

const u8 gBattleText_TypeTransform[] = _("{ATTACKING_MON}は\n" "{B_BUFF1}" "タイプに　なった！");

const u8 gBattleText_Flinched[] = _("{ATTACKING_MON}は　ひるんで\nうごけなかった！");

const u8 gBattleText_RegainedHealth[] = _("{DEFENDING_MON}は　たいりょくを\nかいふくした！");

const u8 gBattleText_HPFull[] = _("しかし　{DEFENDING_MON}の\nたいりょくは　まんたんだ！");

const u8 gBattleText_RaisedSpDef[] = _("{B_26}　{B_EFF_NAME_WITH_PREFIX}で\nとくこうに　つよくなった！");

const u8 gBattleText_RaisedSpDefLittle[] = _("{B_26}　{B_EFF_NAME_WITH_PREFIX}で\nとくこうに　すこし　つよくなった！");

const u8 gBattleText_RaisedDefense[] = _("{B_26}　{B_EFF_NAME_WITH_PREFIX}で\nだげきこうげきに　つよくなった！");

const u8 gBattleText_RaisedDefenseLittle[] = _("{B_26}　{B_EFF_NAME_WITH_PREFIX}で\nだげきこうげきに　すこし　つよくなった！");

const u8 gBattleText_CoveredVeil[] = _("{B_26}\nしんぴのベールに　つつまれた！");

const u8 gBattleText_SafeguardActive[] = _("{DEFENDING_MON}は\nしんぴのベールに　まもられている！");

const u8 gBattleText_SafeguardFaded[] = _("{B_ATK_PREFIX1}　つつんでいた\nしんぴの　ベールが　なくなった！");

const u8 gBattleText_WentToSleep[] = _("{ATTACKING_MON}は\nねむりはじめた！");

const u8 gBattleText_SpeltHealthy[] = _("{ATTACKING_MON}は\nけんこうになって　ねむりはじめた！");

const u8 gBattleText_WhipWhirlwind[] = _("{ATTACKING_MON}の　まわりで\nくうきが　うずを　まく！");

const u8 gBattleText_TookSunlight[] = _("{ATTACKING_MON}は\nひかりを　きゅうしゅうした！");

const u8 gBattleText_LoweredHead[] = _("{ATTACKING_MON}は\nくびを　ひっこめた！");

const u8 gBattleText_IsGlowing[] = _("{ATTACKING_MON}を\nはげしい　ひかりが　つつむ！");

const u8 gBattleText_FlewHigh[] = _("{ATTACKING_MON}は\nそらたかく　とびあがった！");

const u8 gBattleText_DugHole[] = _("{ATTACKING_MON}は\nあなをほって　ちちゅうに　もぐった！");

const u8 gBattleText_HidUnderwater[] = _("{ATTACKING_MON}は\nすいちゅうに　みをひそめた！");

const u8 gBattleText_SprangUp[] = _("{ATTACKING_MON}は\nとびはねた！");

const u8 gBattleText_SqueezedBind[] = _("{DEFENDING_MON}は　{ATTACKING_MON}に\nしめつけられた！");

const u8 gBattleText_TrappedVortex[] = _("{DEFENDING_MON}は　うずの　なかに\nとじこめられた！");

const u8 gBattleText_SandTombTrapped[] = _("{DEFENDING_MON}は　すなじごくに\nとらわれた！");

const u8 gBattleText_Wrapped[] = _("{DEFENDING_MON}は　{ATTACKING_MON}に\nまきつかれた！");

const u8 gBattleText_Clamped[] = _("{DEFENDING_MON}は　{ATTACKING_MON}の\nからに　はさまれた！");

const u8 gBattleText_HurtBy[] = _("{ATTACKING_MON}は　" "{B_BUFF1}" "の\nダメージを　うけている");

const u8 gBattleText_FreedFrom[] = _("{ATTACKING_MON}は\n" "{B_BUFF1}" "から　かいほうされた！");

const u8 gBattleText_KeptGoingCrash[] = _("いきおい　あまって\n{ATTACKING_MON}は　じめんに　ぶつかった！");

const u8 gBattleText_MistShroud[] = _("{B_26}\nしろいきりに　つつまれた！");

const u8 gBattleText_MistProtect[] = _("{B_DEF_NAME_WITH_PREFIX}は　しろいきりに\nまもられている");

const u8 gBattleText_GetPumped[] = _("{ATTACKING_MON}は\nはりきっている！");

const u8 gBattleText_HitRecoil[] = _("{ATTACKING_MON}は　こうげきの\nはんどうを　うけた！");

const u8 gBattleText_ProtectedItself2[] = _("{ATTACKING_MON}は\nまもりの　たいせいに　はいった！");

const u8 gBattleText_SandBuffeted[] = _("すなあらしが　{ATTACKING_MON}を\nおそう！");

const u8 gBattleText_HailStricken[] = _("あられが　{ATTACKING_MON}を\nおそう！");

const u8 gBattleText_WoreOff[] = _("{B_TRAINER1_LOSE_TEXT}　" "{B_BUFF1}" "の\nこうかが　きれた！");

const u8 gBattleText_WasSeeded[] = _("{DEFENDING_MON}に\nたねを　うえつけた！");

const u8 gBattleText_EvadedAttack[] = _("{DEFENDING_MON}は\nこうげきを　かわした！");

const u8 gBattleText_HealthSapped[] = _("やどりぎが　{ATTACKING_MON}の\nたいりょくを　うばう！");

const u8 gBattleText_FastAsleep[] = _("{ATTACKING_MON}は\nぐうぐう　ねむっている");

const u8 gBattleText_WokeUp[] = _("{ATTACKING_MON}は　めを　さました！");

const u8 gBattleText_UproarAwake[] = _("しかし　{B_DEF_NAME_WITH_PREFIX}が\nさわいでいて　ねむれなかった！");

const u8 gBattleText_UproarWoke[] = _("{ATTACKING_MON}は　さわがしくて\nめが　さめた！");

const u8 gBattleText_UproarCaused[] = _("{ATTACKING_MON}は　さわぎだした！");

const u8 gBattleText_UproarMaking[] = _("{ATTACKING_MON}は　さわいでいる！");

const u8 gBattleText_CalmedDown[] = _("{ATTACKING_MON}は\nおとなしくなった");

const u8 gBattleText_UproarCantSleep[] = _("しかし{DEFENDING_MON}は\nさわいでいて　ねむらない！");

const u8 gBattleText_Stockpiled[] = _("{ATTACKING_MON}は　" "{B_BUFF1}" "つたくわえた！");

const u8 gBattleText_StockpiledCant[] = _("{ATTACKING_MON}は　もう　これいじょう\nたくわえられない！");

const u8 gBattleText_UproarCantSleep2[] = _("しかし　{DEFENDING_MON}は\nさわいでいて　ねむらない！");

const u8 gBattleText_UproarKeptAwake[] = _("しかし　{DEFENDING_MON}は\nさわがしくて　ねむれない！");

const u8 gBattleText_StayedAwake[] = _("{DEFENDING_MON}は\n{B_LAST_ITEM}で　ねむらない！");

const u8 gBattleText_StoringEnergy[] = _("{ATTACKING_MON}は　がまんしている");

const u8 gBattleText_UnleashedEnergy[] = _("{ATTACKING_MON}の\nがまんが　とかれた！");

const u8 gBattleText_FatigueConfuse[] = _("{ATTACKING_MON}は\nつかれはてて　こんらんした！");

const u8 gBattleText_PickedUpYen[] = _("{B_LINK_OPPONENT1_NAME}は　" "{B_BUFF1}" "¥\nひろった！\p");

const u8 gBattleText_Unaffected[] = _("{DEFENDING_MON}には\nぜんぜんきいてない！");

const u8 gBattleText_Transformed[] = _("{ATTACKING_MON}は\n" "{B_BUFF1}" "に　へんしんした！");

const u8 gBattleText_SubMade[] = _("{ATTACKING_MON}の\nぶんしんが　あらわれた");

const u8 gBattleText_SubAlready[] = _("しかし　{ATTACKING_MON}の\nみがわりは　すでに　でていた！");

const u8 gBattleText_SubTookDamage[] = _("{DEFENDING_MON}に　かわって\nぶんしんが　こうげきを　うけた！\p");

const u8 gBattleText_SubFaded[] = _("{DEFENDING_MON}の　ぶんしんは\nきえてしまった……\p");

const u8 gBattleText_MustRecharge[] = _("こうげきの　はんどうで\n{ATTACKING_MON}は　うごけない！");

const u8 gBattleText_RageBuilding[] = _("{DEFENDING_MON}の　いかりの\nボルテージが　あがっていく！");

const u8 gBattleText_MoveWasDisabled[] = _("{DEFENDING_MON}の\n" "{B_BUFF1}" "を　ふうじこめた！");

const u8 gBattleText_DisabledNoMore[] = _("{ATTACKING_MON}の\nかなしばりが　とけた！");

const u8 gBattleText_EncoreGot[] = _("{DEFENDING_MON}は\nアンコールを　うけた！");

const u8 gBattleText_EncoreEnded[] = _("{ATTACKING_MON}の\nアンコールじょうたいが　とけた！");

const u8 gBattleText_TookAim[] = _("{ATTACKING_MON}は　{DEFENDING_MON}に\nねらいを　さだめた！");

const u8 gBattleText_SketchedMove[] = _("{ATTACKING_MON}は\n" "{B_BUFF1}" "を　スケッチした！");

const u8 gBattleText_DestinyBondTake[] = _("{ATTACKING_MON}は　あいてを\nみちづれに　しようとしている");

const u8 gBattleText_DestinyBondTaken[] = _("{DEFENDING_MON}は　{ATTACKING_MON}を\nみちづれに　した！");

const u8 gBattleText_ReducedBy[] = _("{DEFENDING_MON}の\n" "{B_BUFF1}" "を　" "{B_BUFF2}" "けずった！");

const u8 gBattleText_StoleSomething[] = _("{ATTACKING_MON}は　{DEFENDING_MON}から\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　うばいとった！");

const u8 gBattleText_CantEscapeNow[] = _("{DEFENDING_MON}は\nもう　にげられない！");

const u8 gBattleText_NightmareStart[] = _("{DEFENDING_MON}は\nあくむを　みはじめた！");

const u8 gBattleText_NightmareLock[] = _("{ATTACKING_MON}は\nあくむに　うなされている！");

const u8 gBattleText_CurseLay[] = _("{ATTACKING_MON}は　じぶんの　たいりょくを\nけずって　{DEFENDING_MON}に　のろいを　かけた！");

const u8 gBattleText_CurseAfflict[] = _("{ATTACKING_MON}は\nのろわれている！");

const u8 gBattleText_SpikesScattered[] = _("{B_TRAINER1_WIN_TEXT}　あしもとに\nまきびしが　ちらばった！");

const u8 gBattleText_SpikesHurt[] = _("{B_DEF_NAME_WITH_PREFIX}は　まきびしの\nダメージを　うけた！");

const u8 gBattleText_IdentifiedPoke[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\nしょうたいを　みやぶった！");

const u8 gBattleText_PerishSongFell[] = _("{ATTACKING_MON}の　ほろびの\nカウントが　" "{B_BUFF1}" "になった！");

const u8 gBattleText_BracedItself[] = _("{ATTACKING_MON}は　こらえる\nたいせいに　はいった！");

const u8 gBattleText_EnduredHit[] = _("{DEFENDING_MON}は　こうげきを\nこらえた！");

const u8 gBattleText_MagnitudeCount[] = _("マグニチュード" "{B_BUFF1}" "！！");

const u8 gBattleText_CutHPMaxATK[] = _("{ATTACKING_MON}は　たいりょくを　けずって\nパワーぜんかいに　なった！");

const u8 gBattleText_CopyStatChanges[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\nほじょこうかを　コピーした！");

const u8 gBattleText_GotFreeFrom[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\n" "{B_BUFF1}" "から　かいほうされた！");

const u8 gBattleText_LeechShed[] = _("{ATTACKING_MON}は\nやどりぎのタネを　ふきとばした！");

const u8 gBattleText_SpikesBlownAway[] = _("{ATTACKING_MON}は　まきびしを\nふきとばした！");

const u8 gBattleText_FledBattle[] = _("{ATTACKING_MON}は　せんとうから\nりだつした！");

const u8 gBattleText_ForesawAttack[] = _("{ATTACKING_MON}は　みらいに\nこうげきを　よちした！");

const u8 gBattleText_TookAttack[] = _("{DEFENDING_MON}は　" "{B_BUFF1}" "の\nこうげきを　うけた！");

const u8 gBattleText_ChoseDestiny[] = _("{ATTACKING_MON}は　{B_EFF_NAME_WITH_PREFIX}を\nみらいに　たくした！");

const u8 gBattleText_PokeAttack[] = _("{B_BUFF1}" "の　こうげき！");

const u8 gBattleText_CenterAttention[] = _("{ATTACKING_MON}は\nちゅうもくの　まとに　なった！");

const u8 gBattleText_ChargingPower[] = _("{ATTACKING_MON}は\nじゅうでんを　はじめた！");

const u8 gBattleText_NaturePower[] = _("しぜんのちからは\n{B_EFF_NAME_WITH_PREFIX}に　なった！");

const u8 gBattleText_StatusNormal[] = _("{ATTACKING_MON}の　じょうたいいじょうが\nなおった！");

const u8 gBattleText_TormentSubject[] = _("{DEFENDING_MON}は\nいちゃもんを　つけられた！");

const u8 gBattleText_TightenFocus[] = _("{ATTACKING_MON}は\nしゅうちゅうりょくを　たかめている！");

const u8 gBattleText_TauntFell[] = _("{DEFENDING_MON}は　\nちょうはつに　のってしまった！");

const u8 gBattleText_ReadyToHelp[] = _("{ATTACKING_MON}は　{DEFENDING_MON}を\nてだすけ　する　たいせいに　はいった！");

const u8 gBattleText_SwitchedItems[] = _("{ATTACKING_MON}は　おたがいの\nどうぐを　いれかえた！");

const u8 gBattleText_Obtained1[] = _("{ATTACKING_MON}は　" "{B_BUFF1}" "を\nてに　いれた！");

const u8 gBattleText_Obtained2[] = _("{DEFENDING_MON}は　" "{B_BUFF2}" "を\nてに　いれた！");

const u8 gBattleText_Obtained3[] = _("{ATTACKING_MON}は　" "{B_BUFF1}" "を\nてに　いれた！\p{DEFENDING_MON}は　" "{B_BUFF2}" "を\nてに　いれた！");

const u8 gBattleText_CopiedObject[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\n{B_LAST_ITEM}を　コピーした！");

const u8 gBattleText_WishMade[] = _("{ATTACKING_MON}は\nねがいごとを　した！");

const u8 gBattleText_WishTrue[] = _("{B_BUFF1}" "の\nねがいごとが　かなった！");

const u8 gBattleText_PlantedRoots[] = _("{ATTACKING_MON}は　ねを　はった！");

const u8 gBattleText_AbsorbNutrients[] = _("{ATTACKING_MON}は　ねから\nようぶんを　すいとった！");

const u8 gBattleText_AnchoredItself[] = _("{DEFENDING_MON}は　ねを　はって\nうごかない！");

const u8 gBattleText_DrowsyMade[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\nねむけを　さそった！");

const u8 gBattleText_KnockedOffItem[] = _("{ATTACKING_MON}は　{DEFENDING_MON}の\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　はたきおとした！");

const u8 gBattleText_AbilitySwap[] = _("{ATTACKING_MON}は　おたがいの\nとくせいを　いれかえた！");

const u8 gBattleText_SealedMove[] = _("{ATTACKING_MON}は　あいての\nわざを　ふういんした！");

const u8 gBattleText_GrudgeBear[] = _("{ATTACKING_MON}は　あいてに\nおんねんを　かけようと　している！");

const u8 gBattleText_GrudgeLosePP[] = _("{ATTACKING_MON}の　" "{B_BUFF1}" "は\nおんねんで　わざポイントが　0に　なった！");

const u8 gBattleText_ShroudedItself[] = _("{ATTACKING_MON}は\n{B_EFF_NAME_WITH_PREFIX}に　つつまれた！");

const u8 gBattleText_MagicCoatBounce[] = _("{ATTACKING_MON}の　{B_EFF_NAME_WITH_PREFIX}は\nマジックコートに　はねかえされた！");

const u8 gBattleText_AwaitMove[] = _("{ATTACKING_MON}は\nあいての　でかたを　うかがっている！");

const u8 gBattleText_SnatchedMove[] = _("{DEFENDING_MON}は　{B_DEF_NAME_WITH_PREFIX}の\nわざを　よこどりした！");

const u8 gBattleText_ElecWeakened[] = _("でんきの　いりょくが　よわまった！");

const u8 gBattleText_FireWeakened[] = _("ほのおの　いりょくが　よわまった！");

const u8 gBattleText_FoundOne[] = _("{ATTACKING_MON}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}を\nひろってきた！");

const u8 gBattleText_SoothingAroma[] = _("ここちよい　かおりが　ひろがった！");

const u8 gBattleText_CantUseItems[] = _("ここでは　どうぐを　つかうことは\nできません！{PAUSE 0x40}");

const u8 gBattleText_UnknownString2[] = _("{B_SCR_ACTIVE_NAME_WITH_PREFIX}は　{B_DEF_NAME_WITH_PREFIX}には\n" "{B_BUFF1}");

const u8 gBattleText_HustleUse[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　つかって\nはりきり　だした！");

const u8 gBattleText_LostFocus[] = _("{ATTACKING_MON}は　しゅうちゅうりょくが\nとぎれて　わざが　だせなかった！");

const u8 gBattleText_DraggedOut[] = _("{DEFENDING_MON}は　せんとうに\nひきずりだされた！\p");

const u8 gBattleText_BrokeWall[] = _("かべが　こわれた！");

const u8 gBattleText_NoEffect[] = _("しかし　こうかが　なかった！");

const u8 gBattleText_NoMovesLeft[] = _("{B_ATK_NAME_WITH_PREFIX}は　だすことの　できる\nわざが　ない！\p");

const u8 gBattleText_MoveIsDisabled[] = _("{B_ATK_NAME_WITH_PREFIX}は　かなしばりで\n{B_EFF_NAME_WITH_PREFIX}が　だせない！\p");

const u8 gBattleText_TormentNoUse[] = _("{B_ATK_NAME_WITH_PREFIX}は　いちゃもんを　つけられたので\nつづけて　おなじ　わざが　だせない！\p");

const u8 gBattleText_TauntNoUse[] = _("{B_ATK_NAME_WITH_PREFIX}は　ちょうはつ　されて\n{B_EFF_NAME_WITH_PREFIX}が　だせない！\p");

const u8 gBattleText_SealedNoUse[] = _("{B_ATK_NAME_WITH_PREFIX}は　ふういんで\n{B_EFF_NAME_WITH_PREFIX}が　だせない！\p");

const u8 gBattleText_RainMade[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\nあめが　ふりはじめた！");

const u8 gBattleText_SpeedRisen[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\nすばやさが　あがった！");

const u8 gBattleText_ProtectedBy[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nきかなかった！");

const u8 gBattleText_PreventedBy[] = _("{DEFENDING_MON}の　{B_LAST_ITEM}で\n{ATTACKING_MON}は　{B_EFF_NAME_WITH_PREFIX}が　できない！");

const u8 gBattleText_HPRestoredUsing[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nかいふくした！");

const u8 gBattleText_MadeUseless[] = _("{DEFENDING_MON}の　{B_LAST_ITEM}で\n{B_EFF_NAME_WITH_PREFIX}は　こうかが　なかった！");

const u8 gBattleText_MadeType[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\n" "{B_BUFF1}" "タイプに　なった！");

const u8 gBattleText_PreventedPara[] = _("{B_ATK_PARTNER_NAME}は　{B_LAST_ITEM}で\nまひしない！");

const u8 gBattleText_PreventedRomance[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nメロメロに　ならない！");

const u8 gBattleText_PreventedPoison[] = _("{B_ATK_PARTNER_NAME}は　{B_LAST_ITEM}で\nどくを　うけない！");

const u8 gBattleText_PreventedConfusion[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nこんらんしない！");

const u8 gBattleText_RaisedFirePower[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nほのおの　いりょくが　あがった！");

const u8 gBattleText_AnchorsItself[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nはりついている！");

const u8 gBattleText_CutsAttack[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\n{DEFENDING_MON}の　こうげきりょくが　さがった！");

const u8 gBattleText_PreventedStatLoss[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\nのうりょくが　さがらない！");

const u8 gBattleText_HurtOther[] = _("{DEFENDING_MON}の　{B_LAST_ITEM}で\n{ATTACKING_MON}は　きずついた！");

const u8 gBattleText_Traced[] = _("{B_DEF_NAME_WITH_PREFIX}は　" "{B_BUFF1}" "の\n" "{B_BUFF2}" "を　トレースした！");

const u8 gBattleText_PreventedBurn[] = _("{B_ATK_PARTNER_NAME}は　{B_ATK_ABILITY}で\nやけどしない！");

const u8 gBattleText_BlocksOther[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\n{B_EFF_NAME_WITH_PREFIX}を　うけない！");

const u8 gBattleText_BlocksOther2[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\n{B_EFF_NAME_WITH_PREFIX}を　うけない！");

const u8 gBattleText_RestoredHPByItem[] = _("{ATTACKING_MON}は　{B_LAST_MOVE}で\nすこし　かいふく");

const u8 gBattleText_WhipSandstorm[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\nすなあらしに　なった！");

const u8 gBattleText_SunIntensified[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\nひざしが　つよくなった！");

const u8 gBattleText_PreventedLoss[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\n" "{B_BUFF1}" "が　さがらない！");

const u8 gBattleText_InfatuatedPoke[] = _("{DEFENDING_MON}の　{B_LAST_ITEM}で\n{ATTACKING_MON}は　メロメロに　なった！");

const u8 gBattleText_MadeIneffective[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\n{B_EFF_NAME_WITH_PREFIX}が　きかない！");

const u8 gBattleText_CuredProblem[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\n" "{B_BUFF1}" "じょうたいが　なおった！");

const u8 gBattleText_OozeSuckup[] = _("ヘドロえきを　すいとった！");

const u8 gBattleText_Transformed2[] = _("{B_DEF_NAME_WITH_PREFIX}の　すがたが\nへんかした！");

const u8 gBattleText_TookAttack2[] = _("{DEFENDING_MON}は　{B_LAST_ITEM}で\nこうげきを　うけた！");

const u8 gBattleText_PreventedSwitch[] = _("{B_BUFF1}" "の　{B_CURRENT_MOVE}で\n" "{B_BUFF2}" "を　もどすことが　できない！\p");

const u8 gBattleText_PreventedOther[] = _("{DEFENDING_MON}の　{B_LAST_ITEM}で\n{B_DEF_NAME_WITH_PREFIX}の　" "{B_BUFF1}" "は　きかなかった！");

const u8 gBattleText_MadeIneffective2[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}で\nうまく　きまらなかった！");

const u8 gBattleText_PreventedFlinching[] = _("{B_ATK_PARTNER_NAME}は　{B_ATK_ABILITY}で\nひるまない！");

const u8 gBattleText_PreventedOther2[] = _("{ATTACKING_MON}の　{B_LAST_MOVE}で\n{DEFENDING_MON}の　{B_LAST_ITEM}は　きかない！");

const u8 gBattleText_CuredOfProblem[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_LAST_ABILITY}で\n" "{B_BUFF1}" "が　なおった！");

const u8 gBattleText_NoEffectOn[] = _("{B_DEF_NAME_WITH_PREFIX}の　{B_LAST_ABILITY}は\n{B_ATK_PARTNER_NAME}に　きかなかった！");

const u8 gBattleText_Sharply[] = _("ぐーんと　");

const u8 gBattleText_Rose[] = _("あがった！");

const u8 gBattleText_Harshly[] = _("がくっと　");

const u8 gBattleText_Fell[] = _("さがった！");

const u8 gBattleText_UnknownString7[] = _("{ATTACKING_MON}の\n" "{B_BUFF1}" "が　" "{B_BUFF2}");

const u8 gBattleText_UnknownString3[] = _("{DEFENDING_MON}の\n" "{B_BUFF1}" "が　" "{B_BUFF2}");

const u8 gBattleText_UnknownString4[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\n" "{B_BUFF1}" "が　" "{B_BUFF2}");

const u8 gBattleText_UnknownString5[] = _("{ATTACKING_MON}の\n" "{B_BUFF1}" "が　" "{B_BUFF2}");

const u8 gBattleText_UnknownString6[] = _("{DEFENDING_MON}の\n" "{B_BUFF1}" "が　" "{B_BUFF2}");

const u8 gBattleText_StatNoHigher[] = _("{ATTACKING_MON}の　のうりょくは\nもう　あがらない！");

const u8 gBattleText_StatNoLower[] = _("{DEFENDING_MON}の　のうりょくは\nもう　さがらない！");

const u8 gBattleText_Critical[] = _("きゅうしょに　あたった！");

const u8 gBattleText_GrandSlam[] = _("いちげき　ひっさつ！");

const u8 gBattleText_MoveForget123[] = _("{PAUSE 0x20}1　{PAUSE 0x0F}2の　{PAUSE 0x0F}…{PAUSE 0x0F}…{PAUSE 0x0F}…　{PAUSE 0x0F}{PLAY_SE SE_BALL_BOUNCE_1}ポカン！\p");

const u8 gBattleText_MoveForgetAnd[] = _("そして……！\p");

const u8 gBattleText_CantForgetHM[] = _("それは　たいせつな　わざです\nわすれさせることは　できません！\p");

const u8 gBattleText_NotEffective[] = _("こうかは　いまひとつの　ようだ");

const u8 gBattleText_SuperEffective[] = _("こうかは　ばつぐんだ！");

const u8 gBattleText_GotAwaySafely[] = _("{PLAY_SE SE_FLEE}うまく　にげきれた！\p");

const u8 gBattleText_FledUsingItem[] = _("{PLAY_SE SE_FLEE}{ATTACKING_MON}は　もっていた\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　つかって　にげた\p");

const u8 gBattleText_FledUsingOther[] = _("{PLAY_SE SE_FLEE}{ATTACKING_MON}は\n{B_LAST_MOVE}を　つかって　にげた\p");

const u8 gBattleText_FledWild[] = _("{PLAY_SE SE_FLEE}やせいの　" "{B_BUFF1}" "は　にげだした！");

const u8 gBattleText_PlayerDefeatedTrainer[] = _("{B_TRAINER1_NAME}との\nしょうぶに　かった！");

const u8 gBattleText_PlayerDefeatedTrainers[] = _("{B_TRAINER1_NAME}と　{B_LINK_PLAYER_NAME}との\nしょうぶに　かった！");

const u8 gBattleText_PlayerLostTrainer[] = _("{B_TRAINER1_NAME}との\nしょうぶに　まけた！");

const u8 gBattleText_PlayerLostTrainers[] = _("{B_TRAINER1_NAME}と　{B_LINK_PLAYER_NAME}との\nしょうぶに　まけた！");

const u8 gBattleText_PlayerTiedTrainer[] = _("{B_TRAINER1_NAME}との\nしょうぶに　ひきわけた！");

const u8 gBattleText_PlayerTiedTrainers[] = _("{B_TRAINER1_NAME}と　{B_LINK_PLAYER_NAME}との\nしょうぶに　ひきわけた！");

const u8 gBattleText_FledSingle[] = _("{PLAY_SE SE_FLEE}{B_TRAINER1_NAME}は　にげだした！");

const u8 gBattleText_FledDouble[] = _("{PLAY_SE SE_FLEE}{B_TRAINER1_NAME}と　{B_LINK_PLAYER_NAME}は\nにげだした！");

const u8 gBattleText_NoRunning[] = _("ダメだ！　しょうぶの　さいちゅうに\nあいてに　せなかは　みせられない！\p");

const u8 gBattleText_CantEscape2[] = _("にげることが　できない！\p");

const u8 gBattleText_BirchDontLeaveMe[] = _("オダマキ『み　みすてないでくれー！』\p");

const u8 gBattleText_Nothing[] = _("しかし　なにもおこらない");

const u8 gBattleText_Failed[] = _("しかし　うまく　きまらなかった！");

const u8 gBattleText_HurtItself[] = _("わけも　わからず\nじぶんを　こうげきした！");

const u8 gBattleText_MirrorFail[] = _("しかし　オウムがえしは\nしっぱいにおわった！");

const u8 gBattleText_RainStart[] = _("あめが　ふりはじめた！");

const u8 gBattleText_PourStart[] = _("おおあめに　なった！");

const u8 gBattleText_RainCont1[] = _("あめが　ふりつづいている");

const u8 gBattleText_PourCont[] = _("おおあめが　ふりつづいている");

const u8 gBattleText_RainStop[] = _("あめが　ふりやんだ！");

const u8 gBattleText_SandBrewed[] = _("すなあらしが　ふきはじめた！");

const u8 gBattleText_SandRages[] = _("すなあらしが　ふきあれる");

const u8 gBattleText_SandSubsided[] = _("すなあらしが　おさまった！");

const u8 gBattleText_SunBright[] = _("ひざしが　つよくなった！");

const u8 gBattleText_SunStrong[] = _("ひざしが　つよい");

const u8 gBattleText_SunFaded[] = _("ひざしが　よわくなった！");

const u8 gBattleText_HailStart[] = _("あられが　ふりはじめた！");

const u8 gBattleText_HailCont[] = _("あられが　ふりつづいている");

const u8 gBattleText_HailStop[] = _("あられが　ふりやんだ！");

const u8 gBattleText_SpitUpFail[] = _("しかし　なにも　はきだせなかった！");

const u8 gBattleText_SwallowFail[] = _("しかし　なにも　のみこめなかった！");

const u8 gBattleText_WindHeatWave[] = _("かぜは　ねっぷうに　なった！");

const u8 gBattleText_StatElim[] = _("すべての　ステータスが\nもとに　もどった！");

const u8 gBattleText_CoinScatter[] = _("こばんが　あたりに　ちらばった！");

const u8 gBattleText_SubWeak[] = _("しかし　ぶんしんを　だすには\nたいりょくが　たりなかった！");

const u8 gBattleText_PainSplit[] = _("おたがいの　たいりょくを\nわかちあった！");

const u8 gBattleText_BellChime[] = _("すずのねが　ひびきわたった！");

const u8 gBattleText_PerishSong[] = _("おたがいのポケモンは\n3ターンごに　ほろびてしまう！");

const u8 gBattleText_NoPP1[] = _("わざの　のこりポイントが　ない！\p");

const u8 gBattleText_NoPP2[] = _("しかし\nわざの　のこりポイントが　なかった！");

const u8 gBattleText_IgnoredOrdersSLP[] = _("{ATTACKING_MON}は　ねむったまま\nめいれいを　むしした！");

const u8 gBattleText_IgnoredOrders[] = _("{ATTACKING_MON}は　めいれいを　むしした！");

const u8 gBattleText_BeganNap[] = _("{ATTACKING_MON}は　ひるねを　はじめた！");

const u8 gBattleText_LoafingAround[] = _("{ATTACKING_MON}は　なまけている！");

const u8 gBattleText_WontObey[] = _("{ATTACKING_MON}は　いうことを　きかない！");

const u8 gBattleText_TurnedAway[] = _("{ATTACKING_MON}は　そっぽを　むいた！");

const u8 gBattleText_NotNotice[] = _("{ATTACKING_MON}は　しらんぷりした！");

const u8 gBattleText_WillSwitch[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n" "{B_BUFF2}" "を　くりだそうと　している\p{B_LINK_OPPONENT1_NAME}も　ポケモンを\nいれかえますか？");

const u8 gBattleText_LearnedMove2[] = _("{ATTACKING_MON}は\n" "{B_BUFF1}" "を　おぼえた！");

const u8 gBattleText_PlayerDefeatedTrainer2[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}\nとの　しょうぶに　かった！\p");

const u8 gBattleText_CreptCloser[] = _("{B_LINK_OPPONENT1_NAME}は\n{B_COPY_VAR_2}に　ちかづいた！");

const u8 gBattleText_CantGetCloser[] = _("{B_LINK_OPPONENT1_NAME}は\nこれいじょう　ちかづけない！");

const u8 gBattleText_WatchingCarefully[] = _("{B_COPY_VAR_2}は\nこちらの　ようすを　うかがっている！");

const u8 gBattleText_CuriousAbout[] = _("{B_COPY_VAR_2}は　" "{B_BUFF1}" "に\nきょうみを　しめしている　ようだ！");

const u8 gBattleText_EnthralledBy[] = _("{B_COPY_VAR_2}は　" "{B_BUFF1}" "に\nむちゅうに　なっている　ようだ！");

const u8 gBattleText_IgnoredThing[] = _("{B_COPY_VAR_2}は　" "{B_BUFF1}" "に\nみむきも　しない　ようだ！");

const u8 gBattleText_ThrewBlock[] = _("{B_LINK_OPPONENT1_NAME}は\n{B_COPY_VAR_2}に　ポロックを　なげた！");

const u8 gBattleText_SafariOver[] = _("{PLAY_SE SE_DING_DONG}アナウンス『ピンポーン！　サファリボールが\nなくなったので　しゅうりょうでーす！\p");

const u8 gBattleText_WildAppeared1[] = _("あ！　やせいの\n{B_COPY_VAR_2}が　とびだしてきた！\p");

const u8 gBattleText_WildAppeared2[] = _("あ！　やせいの\n{B_COPY_VAR_2}が　あらわれた！\p");

const u8 gBattleText_WildAppeared3[] = _("あ！　やせいの\n{B_COPY_VAR_2}が　とびだしてきた！{PAUSE 0x7F}");

const u8 gBattleText_WildDoubleAppeared[] = _("あ！　やせいの\n{B_COPY_VAR_2}と　{B_PLAYER_MON1_NAME}が　とびだしてきた！\p");

const u8 gBattleText_SingleWantToBattle1[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}が\nしょうぶを　しかけてきた！\p");

const u8 gBattleText_SingleWantToBattle2[] = _("{B_TRAINER1_NAME}が\nしょうぶを　しかけてきた！");

const u8 gBattleText_DoubleWantToBattle[] = _("{B_TRAINER1_NAME}と　{B_LINK_PLAYER_NAME}が\nしょうぶを　しかけてきた！");

const u8 gBattleText_SentOutSingle1[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n{B_COPY_VAR_2}を　くりだした！");

const u8 gBattleText_SentOutDouble1[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n{B_COPY_VAR_2}と　{B_PLAYER_MON1_NAME}を　くりだした！");

const u8 gBattleText_SentOutSingle2[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n" "{B_BUFF1}" "を　くりだした！");

const u8 gBattleText_SentOutSingle3[] = _("{B_TRAINER1_NAME}は\n{B_COPY_VAR_2}を　くりだした！");

const u8 gBattleText_SentOutDouble2[] = _("{B_TRAINER1_NAME}は\n{B_COPY_VAR_2}と　{B_PLAYER_MON1_NAME}を　くりだした！");

const u8 gBattleText_SentOutDouble3[] = _("{B_TRAINER1_NAME}は　{B_PLAYER_MON2_NAME}を　くりだした！\n{B_LINK_PLAYER_NAME}は　{DEFENDING_TRAINER}を　くりだした！");

const u8 gBattleText_SentOutSingle4[] = _("{B_TRAINER1_NAME}は\n" "{B_BUFF1}" "を　くりだした！");

const u8 gBattleText_SentOutSingle5[] = _("{B_LINK_PARTNER_NAME}は\n" "{B_BUFF1}" "を　くりだした！");

const u8 gBattleText_SentOutSingle6[] = _("ゆけっ！　{B_COPY_VAR_1}！");

const u8 gBattleText_SentOutDouble4[] = _("ゆけっ！　{B_COPY_VAR_1}と　{B_COPY_VAR_3}！");

const u8 gBattleText_SentOutSingle7[] = _("ゆけっ！　" "{B_BUFF1}" "！");

const u8 gBattleText_SentOutSingle8[] = _("いってこい！　" "{B_BUFF1}" "！");

const u8 gBattleText_SentOutSingle9[] = _("がんばれ！　" "{B_BUFF1}" "！");

const u8 gBattleText_SentOutSingle10[] = _("あいてが　よわっている！\nチャンスだ！　" "{B_BUFF1}" "！");

const u8 gBattleText_SentOutSingle11[] = _("{B_TRAINER1_CLASS}は　{ATTACKING_TRAINER}を　くりだした！\nゆけっ！　{B_OPPONENT_MON1_NAME}！");

const u8 gBattleText_ComeBackSingle1[] = _("{B_BUFF1}" "　もういい！\nもどれ！");

const u8 gBattleText_ComeBackSingle2[] = _("{B_BUFF1}" "\nもどれ！");

const u8 gBattleText_ComeBackSingle3[] = _("{B_BUFF1}" "　いいぞ！\nもどれ！");

const u8 gBattleText_ComeBackSingle4[] = _("{B_BUFF1}" "　よくやった！\nもどれ！");

const u8 gBattleText_WithdrewPoke1[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n" "{B_BUFF1}" "を　ひっこめた！");

const u8 gBattleText_WithdrewPoke2[] = _("{B_TRAINER1_NAME}は\n" "{B_BUFF1}" "を　ひっこめた！");

const u8 gBattleText_WithdrewPoke3[] = _("{B_LINK_PARTNER_NAME}は\n" "{B_BUFF1}" "を　ひっこめた！");

const u8 gBattleText_Wild[] = _("やせいの　");

const u8 gBattleText_Foe[] = _("あいての　");

const u8 gBattleText_Foe2[] = _("あいての");

const u8 gBattleText_Ally[] = _("みかたの");

const u8 gBattleText_Foe3[] = _("あいては");

const u8 gBattleText_Ally2[] = _("みかたは");

const u8 gBattleText_Foe4[] = _("あいてを");

const u8 gBattleText_Ally3[] = _("みかたを");

const u8 gBattleText_OpponentUsedMove[] = _("{ATTACKING_MON}" "{B_BUFF1}" "\n" "{B_BUFF2}");

const u8 gBattleText_Unlabeled_1A02[] = _("を　つかった！");

const u8 gBattleText_Unlabeled_1A0A[] = _("した！");

const u8 gBattleText_Unlabeled_1A0E[] = _("を　した！");

const u8 gBattleText_Unlabeled_1A14[] = _("　こうげき！");

const u8 gBattleText_Unlabeled_1A1B[] = _("！");

const u8 gBattleText_StatHP[] = _("たいりょく");

const u8 gBattleText_StatAttack[] = _("こうげきりょく");

const u8 gBattleText_StatDefense[] = _("ぼうぎょりょく");

const u8 gBattleText_StatSpeed[] = _("すばやさ");

const u8 gBattleText_StatSpAtk[] = _("とくこう");

const u8 gBattleText_StatSpDef[] = _("とくぼう");

const u8 gBattleText_StatAccuracy[] = _("めいちゅうりつ");

const u8 gBattleText_StatEvasion[] = _("かいひりつ");

const u8 *const gBattleStatTextTable[] =
{
    gBattleText_StatHP,
    gBattleText_StatAttack,
    gBattleText_StatDefense,
    gBattleText_StatSpeed,
    gBattleText_StatSpAtk,
    gBattleText_StatSpDef,
    gBattleText_StatAccuracy,
    gBattleText_StatEvasion,
};


const u8 gBattleText_ContestTooSpicy[] = _("からすぎた！");

const u8 gBattleText_ContestTooDry[] = _("しぶすぎた！");

const u8 gBattleText_ContestTooSweet[] = _("あますぎた！");

const u8 gBattleText_ContestTooBitter[] = _("にがすぎた！");

const u8 gBattleText_ContestTooSour[] = _("すっぱすぎた！");

const u8 *const gBattleFlavorTextTable[] =
{
    gBattleText_ContestTooSpicy,
    gBattleText_ContestTooDry,
    gBattleText_ContestTooSweet,
    gBattleText_ContestTooBitter,
    gBattleText_ContestTooSour,
};


const u8 gBattleText_Used1[] = _("{B_LINK_OPPONENT1_NAME}は　\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　つかった！");

const u8 gBattleText_TutorialUsed[] = _("ミツルは　\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　つかった！");

const u8 gBattleText_Used2[] = _("{B_DEF_ABILITY}の　{B_SCR_ACTIVE_ABILITY}は\n{B_SCR_ACTIVE_NAME_WITH_PREFIX}を　つかった！");

const u8 gBattleText_BlockBall[] = _("トレーナーに　ボールを　はじかれた！");

const u8 gBattleText_DontBeAThief[] = _("ひとの　ものを　とったら　どろぼう！");

const u8 gBattleText_DodgeBall[] = _("よけられた！\nこいつは　つかまりそうにないぞ！");

const u8 gBattleText_MissPoke[] = _("ポケモンに\nうまく　あたらなかった！");

const u8 gBattleText_BallBrokeOhNo[] = _("だめだ！　ポケモンが\nボールから　でてしまった！");

const u8 gBattleText_BallBrokeAppeared[] = _("ああ！\nつかまえたと　おもったのに！");

const u8 gBattleText_BallBrokeAlmost[] = _("ざんねん！\nもうすこしで　つかまえられたのに！");

const u8 gBattleText_BallBrokeSoClose[] = _("おしい！\nあと　ちょっとの　ところだったのに！");

const u8 gBattleText_BallCaught1[] = _("やったー！\n{B_COPY_VAR_2}を　つかまえたぞ！{ESCAPE 0x0A}{PLAY_BGM MUS_CAUGHT}\p");

const u8 gBattleText_BallCaught2[] = _("やったー！\n{B_COPY_VAR_2}を　つかまえたぞ！{ESCAPE 0x0A}{PLAY_BGM MUS_CAUGHT}{PAUSE 0x7F}");

const u8 gBattleText_GiveNickname[] = _("つかまえた　{B_COPY_VAR_2}に\nニックネームを　つけますか？");

const u8 gBattleText_SentToPC[] = _("{B_COPY_VAR_2}は　{B_PLAYER_NAME}　パソコンに\nてんそうされた！");

const u8 gBattleText_Someone[] = _("だれかの");

const u8 gBattleText_Lanette[] = _("マユミの");

const u8 gBattleText_AddedToDex[] = _("{B_COPY_VAR_2}の　データが　あたらしく\nポケモンずかんに　セーブされます！\p");

const u8 gBattleText_Raining[] = _("あめが　ふっている");

const u8 gBattleText_Sandstorm[] = _("すなあらしが　ふきあれている");

const u8 gBattleText_BoxFull[] = _("ボックスが　いっぱいで\nこれいじょう　つかまえられない！\p");

const u8 gBattleText_Unlabeled_1C4C[] = _("ナゾのみ");

const u8 gBattleText_Unlabeled_1C51[] = _("のみ");

const u8 gBattleText_CuredParalysis[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nまひが　なおった！");

const u8 gBattleText_CuredPoison[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nどくが　なおった！");

const u8 gBattleText_CuredBurn[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nやけどが　なおった！");

const u8 gBattleText_CuredFreeze[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nこおりじょうたいが　なおった！");

const u8 gBattleText_CuredSleep[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nねむりから　さめた！");

const u8 gBattleText_CuredConfusion[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nこんらんが　なおった！");

const u8 gBattleText_CuredStatus[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\n" "{B_BUFF1}" "じょうたいが　なおった！");

const u8 gBattleText_NormalizedStatus[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nじょうたいいじょうが　なおった！");

const u8 gBattleText_RestoredHealth[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nたいりょくを　かいふくした！");

const u8 gBattleText_RestoredPP[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\n" "{B_BUFF1}" "の　わざポイントを　かいふくした！");

const u8 gBattleText_RestoredStatus[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nステータスを　もとに　もどした！");

const u8 gBattleText_RestoredHPLittle[] = _("{B_DEF_NAME_WITH_PREFIX}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nすこし　かいふく");

const u8 gBattleText_ChoiceBand[] = _("{B_SCR_ACTIVE_NAME_WITH_PREFIX}の　こうかで\n{B_EFF_NAME_WITH_PREFIX}しか　だすことができない！\p");

const u8 gBattleText_FocusSash[] = _("{DEFENDING_MON}は　{B_SCR_ACTIVE_NAME_WITH_PREFIX}で\nもちこたえた！");

const u8 gBattleText_Terminator2[] = _("");

const u8 gBattleText_WallyBall[] = _("ここで　ボールを　なげるんだね\nぼく……　やってみるよ！");

const u8 *const gBattleStringsTable[] =
{
    gBattleText_UnknownString,
    gBattleText_GainExpPoints,
    gBattleText_GrewLevel,
    gBattleText_LearnedMove,
    gBattleText_TryingToLearnMove,
    gBattleText_CantLearnMore,
    gBattleText_DeleteMove,
    gBattleText_DeletedMove,
    gBattleText_StopLearning,
    gBattleText_DidNotLearn,
    gBattleText_LearnedMove2,
    gBattleText_AttackMissed,
    gBattleText_ProtectedItself,
    gBattleText_StatNoHigher,
    gBattleText_AvoidedDamage,
    gBattleText_DoesntAffect,
    gBattleText_AttackingFainted,
    gBattleText_DefendingFainted,
    gBattleText_WinningPrize,
    gBattleText_OutOfUsablePoke,
    gBattleText_WhitedOut,
    gBattleText_PreventEscape,
    gBattleText_HitMulti,
    gBattleText_FellAsleep,
    gBattleText_MadeAsleep,
    gBattleText_DefendingAsleep,
    gBattleText_AttackingAsleep,
    gBattleText_WasntAffected,
    gBattleText_Poisoned,
    gBattleText_Poisoned2,
    gBattleText_PoisonHurt,
    gBattleText_AlreadyPoisoned,
    gBattleText_BadlyPoisoned,
    gBattleText_EnergyDrained,
    gBattleText_Burned,
    gBattleText_Burned2,
    gBattleText_BurnHurt,
    gBattleText_Frozen,
    gBattleText_Frozen2,
    gBattleText_FrozenSolid,
    gBattleText_DefendingDefrosted,
    gBattleText_AttackingDefrosted,
    gBattleText_Defrosted,
    gBattleText_Paralyzed,
    gBattleText_Paralyzed2,
    gBattleText_Paralyzed3,
    gBattleText_AlreadyParalyzed,
    gBattleText_ParalysisHealed,
    gBattleText_DreamEaten,
    gBattleText_AttackingStatNoHigher,
    gBattleText_DefendingStatNoHigher,
    gBattleText_StoppedWorking,
    gBattleText_StoppedWorking2,
    gBattleText_Confused,
    gBattleText_ConfusionSnapOut,
    gBattleText_BecameConfused,
    gBattleText_AlreadyConfused,
    gBattleText_FellLove,
    gBattleText_InLoveWith,
    gBattleText_ImmobilizedBy,
    gBattleText_BlownAway,
    gBattleText_TypeTransform,
    gBattleText_Flinched,
    gBattleText_RegainedHealth,
    gBattleText_HPFull,
    gBattleText_RaisedSpDef,
    gBattleText_RaisedDefense,
    gBattleText_CoveredVeil,
    gBattleText_SafeguardActive,
    gBattleText_SafeguardFaded,
    gBattleText_WentToSleep,
    gBattleText_SpeltHealthy,
    gBattleText_WhipWhirlwind,
    gBattleText_TookSunlight,
    gBattleText_LoweredHead,
    gBattleText_IsGlowing,
    gBattleText_FlewHigh,
    gBattleText_DugHole,
    gBattleText_SqueezedBind,
    gBattleText_TrappedVortex,
    gBattleText_Wrapped,
    gBattleText_Clamped,
    gBattleText_HurtBy,
    gBattleText_FreedFrom,
    gBattleText_KeptGoingCrash,
    gBattleText_MistShroud,
    gBattleText_MistProtect,
    gBattleText_GetPumped,
    gBattleText_HitRecoil,
    gBattleText_ProtectedItself2,
    gBattleText_SandBuffeted,
    gBattleText_HailStricken,
    gBattleText_WasSeeded,
    gBattleText_EvadedAttack,
    gBattleText_HealthSapped,
    gBattleText_FastAsleep,
    gBattleText_WokeUp,
    gBattleText_UproarAwake,
    gBattleText_UproarWoke,
    gBattleText_UproarCaused,
    gBattleText_UproarMaking,
    gBattleText_CalmedDown,
    gBattleText_UproarCantSleep,
    gBattleText_Stockpiled,
    gBattleText_StockpiledCant,
    gBattleText_UproarCantSleep2,
    gBattleText_UproarKeptAwake,
    gBattleText_StayedAwake,
    gBattleText_StoringEnergy,
    gBattleText_UnleashedEnergy,
    gBattleText_FatigueConfuse,
    gBattleText_PickedUpYen,
    gBattleText_Unaffected,
    gBattleText_Transformed,
    gBattleText_SubMade,
    gBattleText_SubAlready,
    gBattleText_SubTookDamage,
    gBattleText_SubFaded,
    gBattleText_MustRecharge,
    gBattleText_RageBuilding,
    gBattleText_MoveWasDisabled,
    gBattleText_MoveIsDisabled,
    gBattleText_DisabledNoMore,
    gBattleText_EncoreGot,
    gBattleText_EncoreEnded,
    gBattleText_TookAim,
    gBattleText_SketchedMove,
    gBattleText_DestinyBondTake,
    gBattleText_DestinyBondTaken,
    gBattleText_ReducedBy,
    gBattleText_StoleSomething,
    gBattleText_CantEscapeNow,
    gBattleText_NightmareStart,
    gBattleText_NightmareLock,
    gBattleText_CurseLay,
    gBattleText_CurseAfflict,
    gBattleText_SpikesScattered,
    gBattleText_SpikesHurt,
    gBattleText_IdentifiedPoke,
    gBattleText_PerishSongFell,
    gBattleText_BracedItself,
    gBattleText_EnduredHit,
    gBattleText_MagnitudeCount,
    gBattleText_CutHPMaxATK,
    gBattleText_CopyStatChanges,
    gBattleText_GotFreeFrom,
    gBattleText_LeechShed,
    gBattleText_SpikesBlownAway,
    gBattleText_FledBattle,
    gBattleText_ForesawAttack,
    gBattleText_TookAttack,
    gBattleText_PokeAttack,
    gBattleText_CenterAttention,
    gBattleText_ChargingPower,
    gBattleText_NaturePower,
    gBattleText_StatusNormal,
    gBattleText_NoMovesLeft,
    gBattleText_TormentSubject,
    gBattleText_TormentNoUse,
    gBattleText_TightenFocus,
    gBattleText_TauntFell,
    gBattleText_TauntNoUse,
    gBattleText_ReadyToHelp,
    gBattleText_SwitchedItems,
    gBattleText_CopiedObject,
    gBattleText_WishMade,
    gBattleText_WishTrue,
    gBattleText_PlantedRoots,
    gBattleText_AbsorbNutrients,
    gBattleText_AnchoredItself,
    gBattleText_DrowsyMade,
    gBattleText_KnockedOffItem,
    gBattleText_AbilitySwap,
    gBattleText_SealedMove,
    gBattleText_SealedNoUse,
    gBattleText_GrudgeBear,
    gBattleText_GrudgeLosePP,
    gBattleText_ShroudedItself,
    gBattleText_MagicCoatBounce,
    gBattleText_AwaitMove,
    gBattleText_SnatchedMove,
    gBattleText_RainMade,
    gBattleText_SpeedRisen,
    gBattleText_ProtectedBy,
    gBattleText_PreventedBy,
    gBattleText_HPRestoredUsing,
    gBattleText_MadeType,
    gBattleText_PreventedPara,
    gBattleText_PreventedRomance,
    gBattleText_PreventedPoison,
    gBattleText_PreventedConfusion,
    gBattleText_RaisedFirePower,
    gBattleText_AnchorsItself,
    gBattleText_CutsAttack,
    gBattleText_PreventedStatLoss,
    gBattleText_HurtOther,
    gBattleText_Traced,
    gBattleText_Sharply,
    gBattleText_Rose,
    gBattleText_Harshly,
    gBattleText_Fell,
    gBattleText_UnknownString7,
    gBattleText_UnknownString3,
    gBattleText_UnknownString5,
    gBattleText_UnknownString6,
    gBattleText_Critical,
    gBattleText_GrandSlam,
    gBattleText_MoveForget123,
    gBattleText_MoveForgetAnd,
    gBattleText_NotEffective,
    gBattleText_SuperEffective,
    gBattleText_GotAwaySafely,
    gBattleText_FledWild,
    gBattleText_NoRunning,
    gBattleText_CantEscape2,
    gBattleText_BirchDontLeaveMe,
    gBattleText_Nothing,
    gBattleText_Failed,
    gBattleText_HurtItself,
    gBattleText_MirrorFail,
    gBattleText_RainStart,
    gBattleText_PourStart,
    gBattleText_RainCont1,
    gBattleText_PourCont,
    gBattleText_RainStop,
    gBattleText_SandBrewed,
    gBattleText_SandRages,
    gBattleText_SandSubsided,
    gBattleText_SunBright,
    gBattleText_SunStrong,
    gBattleText_SunFaded,
    gBattleText_HailStart,
    gBattleText_HailCont,
    gBattleText_HailStop,
    gBattleText_SpitUpFail,
    gBattleText_SwallowFail,
    gBattleText_WindHeatWave,
    gBattleText_StatElim,
    gBattleText_CoinScatter,
    gBattleText_SubWeak,
    gBattleText_PainSplit,
    gBattleText_BellChime,
    gBattleText_PerishSong,
    gBattleText_NoPP1,
    gBattleText_NoPP2,
    gBattleText_Used1,
    gBattleText_TutorialUsed,
    gBattleText_BlockBall,
    gBattleText_DontBeAThief,
    gBattleText_DodgeBall,
    gBattleText_MissPoke,
    gBattleText_BallBrokeOhNo,
    gBattleText_BallBrokeAppeared,
    gBattleText_BallBrokeAlmost,
    gBattleText_BallBrokeSoClose,
    gBattleText_BallCaught1,
    gBattleText_BallCaught2,
    gBattleText_GiveNickname,
    gBattleText_SentToPC,
    gBattleText_AddedToDex,
    gBattleText_Raining,
    gBattleText_Sandstorm,
    gBattleText_CantEscape,
    gBattleText_IgnoredOrdersSLP,
    gBattleText_IgnoredOrders,
    gBattleText_BeganNap,
    gBattleText_LoafingAround,
    gBattleText_WontObey,
    gBattleText_TurnedAway,
    gBattleText_NotNotice,
    gBattleText_WillSwitch,
    gBattleText_CreptCloser,
    gBattleText_CantGetCloser,
    gBattleText_WatchingCarefully,
    gBattleText_CuriousAbout,
    gBattleText_EnthralledBy,
    gBattleText_IgnoredThing,
    gBattleText_ThrewBlock,
    gBattleText_SafariOver,
    gBattleText_CuredParalysis,
    gBattleText_CuredPoison,
    gBattleText_CuredBurn,
    gBattleText_CuredFreeze,
    gBattleText_CuredSleep,
    gBattleText_CuredConfusion,
    gBattleText_CuredStatus,
    gBattleText_RestoredHealth,
    gBattleText_RestoredPP,
    gBattleText_RestoredStatus,
    gBattleText_RestoredHPLittle,
    gBattleText_ChoiceBand,
    gBattleText_FocusSash,
    gBattleText_Terminator2,
    gBattleText_PreventedBurn,
    gBattleText_BlocksOther,
    gBattleText_RestoredHPByItem,
    gBattleText_WhipSandstorm,
    gBattleText_PreventedLoss,
    gBattleText_InfatuatedPoke,
    gBattleText_MadeIneffective,
    gBattleText_CuredProblem,
    gBattleText_OozeSuckup,
    gBattleText_Transformed2,
    gBattleText_ElecWeakened,
    gBattleText_FireWeakened,
    gBattleText_HidUnderwater,
    gBattleText_SprangUp,
    gBattleText_CantForgetHM,
    gBattleText_FoundOne,
    gBattleText_PlayerDefeatedTrainer2,
    gBattleText_SoothingAroma,
    gBattleText_CantUseItems,
    gBattleText_UnknownString2,
    gBattleText_UnknownString4,
    gBattleText_HustleUse,
    gBattleText_MadeUseless,
    gBattleText_SandTombTrapped,
    gBattleText_Terminator,
    gBattleText_BoostedExp,
    gBattleText_SunIntensified,
    gBattleText_GroundMoveNegate,
    gBattleText_WallyBall,
    gBattleText_TookAttack2,
    gBattleText_ChoseDestiny,
    gBattleText_LostFocus,
    gBattleText_UseNext,
    gBattleText_FledUsingItem,
    gBattleText_FledUsingOther,
    gBattleText_DraggedOut,
    gBattleText_PreventedOther,
    gBattleText_NormalizedStatus,
    gBattleText_Used2,
    gBattleText_BoxFull,
    gBattleText_AvoidedAttack,
    gBattleText_MadeIneffective2,
    gBattleText_PreventedFlinching,
    gBattleText_AlreadyBurned,
    gBattleText_StatNoLower,
    gBattleText_BlocksOther2,
    gBattleText_WoreOff,
    gBattleText_RaisedDefenseLittle,
    gBattleText_RaisedSpDefLittle,
    gBattleText_BrokeWall,
    gBattleText_PreventedOther2,
    gBattleText_CuredOfProblem,
    gBattleText_AttackingCantEscape,
    gBattleText_Obtained1,
    gBattleText_Obtained2,
    gBattleText_Obtained3,
    gBattleText_NoEffect,
    gBattleText_NoEffectOn,
};


const u16 gMissStringIds[] =
{
    0x0017, 0x0018, 0x0159, 0x001A, 0x014C,
};


const u16 gNoEscapeStringIds[] =
{
    0x00E2, 0x00E3, 0x0021, 0x0112, 0x0165,
};


const u16 gMoveWeatherChangeStringIds[] =
{
    0x00E8, 0x00E9, 0x00E5, 0x00ED, 0x00F0, 0x00F3,
};


const u16 gSandStormHailContinuesStringIds[] =
{
    0x00EE, 0x00F4,
};


const u16 gSandStormHailDmgStringIds[] =
{
    0x0066, 0x0067,
};


const u16 gSandStormHailEndStringIds[] =
{
    0x00EF, 0x00F5,
};


const u16 gRainContinuesStringIds[] =
{
    0x00EA, 0x00EB, 0x00EC,
};


const u16 gProtectLikeUsedStringIds[] =
{
    0x0065, 0x0098, 0x00E5,
};


const u16 gReflectLightScreenSafeguardStringIds[] =
{
    0x00E5, 0x004E, 0x0160, 0x004D, 0x0161, 0x004F,
};


const u16 gLeechSeedStringIds[] =
{
    0x0068, 0x0069, 0x001B, 0x006A, 0x0139,
};


const u16 gRestUsedStringIds[] =
{
    0x0052, 0x0053,
};


const u16 gUproarOverTurnStringIds[] =
{
    0x0070, 0x0071,
};


const u16 gStockpileUsedStringIds[] =
{
    0x0073, 0x0074,
};


const u16 gWokeUpStringIds[] =
{
    0x006C, 0x006E,
};


const u16 gSwallowFailStringIds[] =
{
    0x00F7, 0x004C,
};


const u16 gUproarAwakeStringIds[] =
{
    0x0075, 0x0076, 0x0077,
};


const u16 gStatUpStringIds[] =
{
    0x00D5, 0x00D6, 0x003D, 0x0130, 0x0145, 0x0146,
};


const u16 gStatDownStringIds[] =
{
    0x00D7, 0x00D8, 0x003E, 0x0130,
};


const u16 gFirstTurnOfTwoStringIds[] =
{
    0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x013D, 0x013E,
};


const u16 gWrappedStringIds[] =
{
    0x005A, 0x005C, 0x005B, 0x005D, 0x005B, 0x0148,
};


const u16 gMistUsedStringIds[] =
{
    0x0061, 0x00E5,
};


const u16 gFocusEnergyUsedStringIds[] =
{
    0x0063, 0x00E5,
};


const u16 gTransformUsedStringIds[] =
{
    0x007D, 0x00E5,
};


const u16 gSubsituteUsedStringIds[] =
{
    0x007E, 0x00FB,
};


const u16 gGotPoisonedStringIds[] =
{
    0x0028, 0x0029,
};


const u16 gGotParalyzedStringIds[] =
{
    0x0037, 0x0038,
};


const u16 gFellAsleepStringIds[] =
{
    0x0023, 0x0024,
};


const u16 gGotBurnedStringIds[] =
{
    0x002E, 0x002F,
};


const u16 gGotFrozenStringIds[] =
{
    0x0031, 0x0032,
};


const u16 gGotDefrostedStringIds[] =
{
    0x0035, 0x0036,
};


const u16 gKOFailedStringIds[] =
{
    0x0017, 0x007C, 0x0045, 0x0136,
};


const u16 gLeechSeedDrainStringIds[] =
{
    0x002D, 0x0139,
};


const u16 gSportsUsedStringIds[] =
{
    0x013B, 0x013C,
};


const u16 gPartyStatusHealStringIds[] =
{
    0x00FD, 0x00FD, 0x00FD, 0x00FD, 0x0142,
};


const u16 gFutureMoveUsedStringIds[] =
{
    0x00A1, 0x014F,
};


const u16 gBallEscapeStringIds[] =
{
    0x0107, 0x0108, 0x0109, 0x010A,
};


const u16 gWeatherContinuesStringIds[] =
{
    0x0110, 0x0110, 0x0110, 0x0110, 0x0110, 0x0110, 0x0110, 0x0110,
    0x0111, 0x0110, 0x0110, 0x0110, 0x00F1, 0x0110, 0x0110, 0x0110,
};


const u16 gInobedientStringIds[] =
{
    0x0116, 0x0117, 0x0118, 0x0119,
};


const u16 gSafariGetNearStringIds[] =
{
    0x011B, 0x011C,
};


const u16 gSafariPokeblockResultStringIds[] =
{
    0x011E, 0x011F, 0x0120,
};


const u16 gTrainerItemCuredStatusStringIds[] =
{
    0x0128, 0x0123, 0x0126, 0x0125, 0x0124, 0x0127,
};


const u16 gBerryEffectStringIds[] =
{
    0x0129, 0x0156,
};


const u16 gBRNPreventionStringIds[] =
{
    0x0131, 0x0163, 0x016A,
};


const u16 gPRLZPreventionStringIds[] =
{
    0x00C7, 0x0163, 0x016A,
};


const u16 gPSNPreventionStringIds[] =
{
    0x00C9, 0x0163, 0x016A,
};


const u16 gItemSwapStringIds[] =
{
    0x0166, 0x0167, 0x0168,
};


const u16 gFlashFireStringIds[] =
{
    0x00CB, 0x0137,
};


const u16 gTrappingMoves[] =
{
    0x0014, 0x0023, 0x0053, 0x0080, 0x00FA, 0x0148, 0xFFFF,
};


const u8 gBattleText_StartEvo[] = _("……おや！？\n{B_COPY_VAR_1}の　ようすが……！");

const u8 gBattleText_FinishEvo[] = _("おめでとう！　{B_COPY_VAR_1}は\n{B_COPY_VAR_2}に　しんかした！{ESCAPE 0x0A}\p");

const u8 gBattleText_StopEvo[] = _("あれ……？\n{B_COPY_VAR_1}の　へんかが　とまった！\p");

const u8 gBattleText_OtherMenu[] = _("{B_ATK_NAME_WITH_PREFIX}は　どうする？");

const u8 gBattleText_PlayerMenu[] = _("{B_LINK_OPPONENT1_NAME}は　どうする？");

const u8 gBattleText_WallyMenu[] = _("ミツルは　どうする？");

const u8 gBattleText_LinkStandby[] = _("{PAUSE 0x10}つうしんたいきちゅう……");

const u8 gBattleText_MenuOptions[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}たたかう　　バッグ\nポケモン　　にげる");

const u8 gBattleText_MenuOptionsSafari[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}ボール　　　ポロック\nちかづく　　にげる");

const u8 gBattleText_PP[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}PP\nわざタイプ／");

const u8 gBattleText_FormatLocalized[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}");

const u8 gBattleText_ForgetMove[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}どの　わざを\nわすれさせたい？");

const u8 gBattleText_YesNo[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}はい\nいいえ");

const u8 gBattleText_SwitchWhich[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}いれかえる　わざを\nえらんで　ください");

const u8 gBattleText_Format2Localized[] = _("{PALETTE 0x05}{COLOR_HIGHLIGHT_SHADOW SKY_BLUE LIGHT_BLUE WHITE2}");

const u8 gBattleText_Unlabeled_257F[] = _("{ESCAPE}\l");

const u8 gBattleText_PlusLocalized[] = _("{ESCAPE}\p");

const u8 gBattleText_DashLocalized[] = _("ー");

const u8 gBattleText_HP[] = _("HP　　");

const u8 gBattleText_Attack[] = _("こうげき");

const u8 gBattleText_Defense[] = _("ぼうぎょ");

const u8 gBattleText_SpAtk[] = _("とくこう");

const u8 gBattleText_SpDef[] = _("とくぼう");

const u8 *const gBattleStatusTextTable[] =
{
    gBattleText_HP,
    gBattleText_SpAtk,
    gBattleText_Attack,
    gBattleText_SpDef,
    gBattleText_Defense,
    gBattleText_StatSpeed,
};

const u8 gBattleText_SafariBalls[] = _("{HIGHLIGHT RED}サファリボール");

const u8 gBattleText_SafariBallsLeft[] = _("{HIGHLIGHT RED}のこり　");

const u8 gBattleText_Unlabeled_25CF[] = _("{HIGHLIGHT RED}こ");

const u8 gBattleText_Sleep[] = _("ねむり");

const u8 gBattleText_PoisonStatus[] = _("どく");

const u8 gBattleText_Burn[] = _("やけど");

const u8 gBattleText_Paralysis[] = _("まひ");

const u8 gBattleText_IceStatus[] = _("こおり");

const u8 gBattleText_Confusion[] = _("こんらん");

const u8 gBattleText_Love[] = _("メロメロ");

const u8 gBattleText_Unlabeled_25F0[] = _("　");

const u8 gBattleText_Unlabeled_25F2[] = _("\l");

const u8 gBattleText_Unlabeled_25F4[] = _("\n");

const u8 gBattleText_Unlabeled_25F6[] = _("は\n");

const u8 gBattleText_Unlabeled_25F9[] = _("は\l");

const u8 gBattleText_BadEggNickname[] = _("ダメタマゴ");

const u8 gBattleText_Wally[] = _("ミツル");

const u8 gBattleText_Win[] = _("{HIGHLIGHT TRANSPARENT}かち");

const u8 gBattleText_Loss[] = _("{HIGHLIGHT TRANSPARENT}まけ");

const u8 gBattleText_Tie[] = _("{HIGHLIGHT TRANSPARENT}ひきわけ");

const u8 gBattleText_Format10[] = _("は");

const u8 gBattleText_Format11[] = _("の");

const u8 gBattleText_Unlabeled_261E[] = _("ノーマルわざ");

const u8 gBattleText_Unlabeled_2625[] = _("かくとうわざ");

const u8 gBattleText_Unlabeled_262C[] = _("ひこうわざ");

const u8 gBattleText_Unlabeled_2632[] = _("");

const u8 gBattleText_Unlabeled_2633[] = _("どくわざ");

const u8 gBattleText_Unlabeled_2638[] = _("");

const u8 gBattleText_Unlabeled_2639[] = _("");

const u8 gBattleText_Unlabeled_263A[] = _("じめんわざ");

const u8 gBattleText_Unlabeled_2640[] = _("");

const u8 gBattleText_Unlabeled_2641[] = _("いわわざ");

const u8 gBattleText_Unlabeled_2646[] = _("");

const u8 gBattleText_Unlabeled_2647[] = _("");

const u8 gBattleText_Unlabeled_2648[] = _("むしわざ");

const u8 gBattleText_Unlabeled_264D[] = _("");

const u8 gBattleText_Unlabeled_264E[] = _("");

const u8 gBattleText_Unlabeled_264F[] = _("ゴーストわざ");

const u8 gBattleText_Unlabeled_2656[] = _("はがねわざ");

const u8 gBattleText_Unlabeled_265C[] = _("");

const u8 gBattleText_Unlabeled_265D[] = _("はてなわざ");

const u8 gBattleText_Unlabeled_2663[] = _("");

const u8 gBattleText_Unlabeled_2664[] = _("ほのおわざ");

const u8 gBattleText_Unlabeled_266A[] = _("");

const u8 gBattleText_Unlabeled_266B[] = _("みずわざ");

const u8 gBattleText_Unlabeled_2670[] = _("");

const u8 gBattleText_Unlabeled_2671[] = _("");

const u8 gBattleText_Unlabeled_2672[] = _("くさわざ");

const u8 gBattleText_Unlabeled_2677[] = _("");

const u8 gBattleText_Unlabeled_2678[] = _("");

const u8 gBattleText_Unlabeled_2679[] = _("でんきわざ");

const u8 gBattleText_Unlabeled_267F[] = _("");

const u8 gBattleText_Unlabeled_2680[] = _("エスパーわざ");

const u8 gBattleText_Unlabeled_2687[] = _("こおりわざ");

const u8 gBattleText_Unlabeled_268D[] = _("");

const u8 gBattleText_Unlabeled_268E[] = _("ドラゴンわざ");

const u8 gBattleText_Unlabeled_2695[] = _("あくわざ");

const u8 gBattleText_Unlabeled_269A[] = _("");

const u8 gBattleText_Unlabeled_269B[] = _("");


const u16 gBattleMoveStringIds[] =
{
    0x000E, 0x0046, 0x004A, 0x006A, 0x006B, 0x006C, 0x006E, 0x006F,
    0x0079, 0x007B, 0x007D, 0x0094, 0x0096, 0x0097, 0x009B, 0x009C,
    0x009F, 0x00A4, 0x00AA, 0x00AD, 0x00B6, 0x00BF, 0x00CB, 0x00CD,
    0x00CF, 0x00D6, 0x00ED, 0x00F4, 0x00F5, 0x010A, 0x010F, 0x0112,
    0x0113, 0x011A, 0x0125, 0x0136, 0x013C, 0x0140, 0x0149, 0x014A,
    0x014E, 0x0154, 0x0000, 0x0064, 0x0069, 0x0075, 0x0085, 0x00AF,
    0x010D, 0x0153, 0x0000, 0x0060, 0x0061, 0x0066, 0x0068, 0x008C,
    0x0090, 0x00A5, 0x00B8, 0x010C, 0x0111, 0x0118, 0x0119, 0x0129,
    0x012A, 0x012C, 0x0139, 0x015A, 0x015B, 0x0000, 0x0001, 0x000A,
    0x000B, 0x0011, 0x0013, 0x0014, 0x0015, 0x001E, 0x0023, 0x0025,
    0x0027, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F, 0x0040, 0x0047,
    0x0051, 0x0059, 0x005A, 0x005B, 0x005C, 0x0067, 0x0076, 0x007A,
    0x0080, 0x0084, 0x008B, 0x0091, 0x00A3, 0x00A9, 0x00AB, 0x00AE,
    0x00C1, 0x00CC, 0x00D5, 0x00F9, 0x00FD, 0x00FF, 0x0100, 0x0103,
    0x0104, 0x0110, 0x011B, 0x0141, 0x0157, 0x0000,
};

extern const u8 *const gBattleStringsTable[];
extern const u8 *const gBattleStatTextTable[];
extern const u8 *const gBattleFlavorTextTable[];
extern const u8 *const gBattleStatusTextTable[];
extern const u16 gBattleMoveStringIds[];

/* Battle text compatibility aliases. */
/* END BATTLE MESSAGE DATA */
