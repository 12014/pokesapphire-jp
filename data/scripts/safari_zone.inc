gSafariZoneData005:: @ 81C340A
	setvar VAR_SAFARI_ZONE_STATE, 1
	special ExitSafariMode
	setwarp MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 255, 2, 5
	end

EventScript_1C341B: @ 81C341B
	setvar VAR_SAFARI_ZONE_STATE, 1
	special ExitSafariMode
	warp MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 255, 2, 5
	waitstate
	end

gSafariZoneData006:: @ 81C342D
	lockall
	msgbox sSafariZoneData001, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq EventScript_1C3443
	releaseall
	end

EventScript_1C3443:
	goto EventScript_1C341B

gSafariZoneData007:: @ 81C3448
	lockall
	playse SE_DING_DONG
	message sSafariZoneData002
	waitmessage
	waitbuttonpress
	releaseall
	goto EventScript_1C341B

gSafariZoneData008:: @ 81C3459
	lockall
	playse SE_DING_DONG
	message sSafariZoneData003
	waitmessage
	waitbuttonpress
	releaseall
	goto EventScript_1C341B

gFieldControlAvatarData014:: @ 81C346A
	lockall
	special SafariZoneGetPokeblockNameInFeeder
	compare VAR_RESULT, 0xFFFF
	goto_if_ne EventScript_1C34A9
	msgbox sSafariZoneData004, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq EventScript_1C348E
	releaseall
	end

EventScript_1C348E:
	fadescreen FADE_TO_BLACK
	special OpenPokeblockCaseOnFeeder
	waitstate
	compare VAR_RESULT, 0xFFFF
	goto_if_ne EventScript_1C34A0
	end

EventScript_1C34A0:
	message sSafariZoneData006
	waitmessage
	waitbuttonpress
	releaseall
	end

EventScript_1C34A9:
	message sSafariZoneData005
	waitmessage
	waitbuttonpress
	releaseall
	end
