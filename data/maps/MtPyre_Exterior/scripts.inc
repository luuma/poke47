MtPyre_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Exterior_OnTransition
	.byte 0

MtPyre_Exterior_OnTransition:
	call MtPyre_Exterior_EventScript_CheckEnterFromSummit
	end

MtPyre_Exterior_EventScript_CheckEnterFromSummit::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_1, 12, MtPyre_Exterior_EventScript_EnterFromSummit
	return

MtPyre_Exterior_EventScript_EnterFromSummit::
	setweather WEATHER_FOG_HORIZONTAL
	return

MtPyre_Exterior_EventScript_FogTrigger::
	setweather WEATHER_FOG_HORIZONTAL
	doweather
	end

MtPyre_Exterior_EventScript_SunTrigger::
	setweather WEATHER_SUNNY
	doweather
	end

MtPyre_Exterior_Spiritomb::
        lock
        goto_if_set FLAG_KEYSTONE_ON_ALTAR, MtPyre_Exterior_Spiritomb_NoKeystone
        msgbox mtpyre_doyoutakekeystone, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, MtPyre_Exterior_Spiritomb_Nothing
        setweather WEATHER_SHADE
	doweather
        giveitem ITEM_ODD_KEYSTONE
        release
        end


MtPyre_Exterior_Spiritomb_NoKeystone::
        checkitem ITEM_ODD_KEYSTONE
        goto_if_eq VAR_RESULT, FALSE, MtPyre_Exterior_Spiritomb_Nothing
        goto_if_unset FLAG_SPIRITOMB_CHARGED, MtPyre_Exterior_Spiritomb_OddKeystoneInBackpackWaits
        release
        end

MtPyre_Exterior_Spiritomb_OddKeystoneInBackpackWaits::
MtPyre_Exterior_Spiritomb_Nothing::
MtPyre_SpiritombSign::
	msgbox MtPyre_Text_SpiritombSign, MSGBOX_SIGN
	end

mtpyre_doyoutakekeystone:
	.string "There is an odd keystone here.\n"
	.string "Take it?$"

MtPyre_Text_SpiritombSign:
	.string "The sign is old, barely legible.\p"
	.string "SPEAK TO OLD MAN WHO TEACHES\n"
	.string "POKéMON CAPTURE.\p"
	.string "ITEM IN SIXTH SLOT.\p"
	.string "SURF EDGE OF SOUTHWEST\n"
	.string "ISLAND SETTLEMENT$"
