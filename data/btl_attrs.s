@ the second big chunk of data

#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/pokemon.h"
	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata.btl_attrs_before_ability

	.align 2
gBattleMainData031:: @ 81F9674
	.4byte REG_BG3HOFS
	.4byte ((DMA_ENABLE | DMA_START_HBLANK | DMA_REPEAT | DMA_DEST_RELOAD) << 16) | 1
	.4byte 1

	.section .battle_compat_late
	.align 2
gBattleBgData002:: @ 81F9680
	.4byte gLinkBattlePlayerNameWindow
	.2byte 0x20
	.byte 0x13
	.byte 0x10
	.4byte BG_VRAM + 0xE104

	.4byte gLinkBattleOpponentNameWindow
	.2byte 0x40
	.byte 0x13
	.byte 0x10
	.4byte BG_VRAM + 0xF104

	.4byte gLinkBattlePlayerNameWindow
	.2byte 0x60
	.byte 0x13
	.byte 0x30
	.4byte BG_VRAM + 0xE204

	.4byte gLinkBattleOpponentNameWindow
	.2byte 0x80
	.byte 0x13
	.byte 0x30
	.4byte BG_VRAM + 0xF204

	.4byte gLinkBattlePlayerNameWindow
	.2byte 0x20
	.byte 0x13
	.byte 0x18
	.4byte BG_VRAM + 0xE1C4

	.4byte gLinkBattleOpponentNameWindow
	.2byte 0x40
	.byte 0x13
	.byte 0x18
	.4byte BG_VRAM + 0xF1C4

gData2Data001:: @ 81F96C8
	.string "ヌケニン$" @ "Nukenin" (Shedinja)

	.section .rodata.btl_attrs_before_ability
	.align 2
gBattleBgSpriteTemplate003:: @ 81F96D0
	spr_template 0, 0, gDummyOamData, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SetSpriteCallbackBattle


	.align 2
gOamData_AffineNormal_ObjNormal_64x64:: @ 81F96E8
	.2byte 0x0100
	.2byte 0xC000
	.2byte 0x0800

	.align 2
gOamData_AffineNormal_ObjNormal_64x64_2:: @ 81F96F0
	.2byte 0x0100
	.2byte 0xC000
	.2byte 0x2800

	.align 2
gBtlAttrsSpriteAnim001:: @ 81F96F8
	obj_image_anim_frame 0, 5
	obj_image_anim_jump 0

	.align 2
gBtlAttrsSpriteAnimTable001:: @ 81F9700
	.4byte gBtlAttrsSpriteAnim001

	.align 2
gBtlAttrsSpriteAffineAnim001:: @ 81F9704
	obj_rot_scal_anim_frame 0xFFF0, 0x0, 0, 4
	obj_rot_scal_anim_frame 0x0, 0x0, 0, 60
	obj_rot_scal_anim_jump 1

	.align 2
gBtlAttrsSpriteAffineAnimTable001:: @ 81F971C
	.4byte gBtlAttrsSpriteAffineAnim001

@ 81F9720
	.include "data/type_effectiveness.inc"

@ 81F9870
	.global gTypeNames
gTypeNames::
	.include "data/text/type_names_local.inc"

@ 81F98F0
	.global gTrainerMoney
gTrainerMoney::
	.include "data/text/trainer_money_local.inc"

@ 81F99CC
	.section .rodata.btl_attrs_after_ability
	.align 2
gBattleMainData032:: @ 81FA640
	.4byte HandleAction_UseMove
	.4byte HandleAction_UseItem
	.4byte HandleAction_Switch
	.4byte HandleAction_Run
	.4byte HandleAction_WatchesCarefully
	.4byte HandleAction_SafariZoneBallThrow
	.4byte HandleAction_ThrowPokeblock
	.4byte HandleAction_GoNear
	.4byte HandleAction_SafriZoneRun
	.4byte HandleAction_Action9
	.4byte HandleAction_RunBattleScript
	.4byte HandleAction_Action11
	.4byte HandleAction_ActionFinished
	.4byte HandleAction_NothingIsFainted

	.align 2
gBattleMainData033:: @ 81FA678
	.4byte BattleStartClearTurnFlags
	.4byte HandleEndTurn_BattleWon
	.4byte HandleEndTurn_BattleLost
	.4byte HandleEndTurn_BattleLost
	.4byte HandleEndTurn_RanFromBattle
	.4byte HandleEndTurn_FinishBattle
	.4byte HandleEndTurn_MonFled
	.4byte HandleEndTurn_FinishBattle
	.4byte HandleEndTurn_FinishBattle

	.section .battle_compat
gStatusConditionString_Poison:: @ 81FA69C
	.string "どく$$$$$$"

gStatusConditionString_Sleep:: @ 81FA6A4
	.string "ねむり$$$$$"

gStatusConditionString_Paralysis:: @ 81FA6AC
	.string "まひ$$$$$$"

gStatusConditionString_Burn:: @ 81FA6B4
	.string "やけど$$$$$"

gStatusConditionString_Ice:: @ 81FA6BC
	.string "こおり$$$$$"

gStatusConditionString_Confusion:: @ 81FA6C4
	.string "こんらん$$$$"

gStatusConditionString_Love:: @ 81FA6CC
	.string "メロメロ$$$$"

	.align 2
gBattleStatusFlagTextTable:: @ 81FA6D4
	.4byte gStatusConditionString_Poison, BattleText_PoisonStatus
	.4byte gStatusConditionString_Sleep, BattleText_Sleep
	.4byte gStatusConditionString_Paralysis, BattleText_Paralysis
	.4byte gStatusConditionString_Burn, BattleText_Burn
	.4byte gStatusConditionString_Ice, BattleText_IceStatus
	.4byte gStatusConditionString_Confusion, BattleText_Confusion
	.4byte gStatusConditionString_Love, BattleText_Love

	.section .rodata.btl_attrs_after_ability
	.align 2
gBattleMainData034:: @ 81FA70C
	.byte 0, 0, 0
	.byte 3, 5, 0
	.byte 2, 3, 0
	.byte 1, 2, 0
	.byte 1, 1, 0

gBattleMainData035:: @ 81FA71B
	.byte 4, 3, 2, 1

gBattleMainData036:: @ 81FA71F
	.byte 4, 4, 4, 4

	.align 1
gSoundMovesTable:: @ 81FA724
	.2byte   0x2D
	.2byte   0x2E
	.2byte   0x2F
	.2byte   0x30
	.2byte   0x67
	.2byte   0xAD
	.2byte   0xFD
	.2byte  0x13F
	.2byte  0x140
	.2byte  0x130
	.2byte 0xFFFF
	.2byte 0x0000
