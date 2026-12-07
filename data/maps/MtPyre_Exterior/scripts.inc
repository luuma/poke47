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


@ Basic behavior

MtPyre_Exterior_Spiritomb::
        lock
        goto_if_set FLAG_KEYSTONE_ON_ALTAR, MtPyre_Exterior_Spiritomb_TakeBack
        msgbox mtpyre_roomforkeystone
        checkitem ITEM_ODD_KEYSTONE
        goto_if_eq VAR_RESULT, TRUE, MtPyre_Exterior_Spiritomb_Place
        release
        end


MtPyre_Exterior_Spiritomb_TakeBack::
        msgbox mtpyre_doyoutakekeystone, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, MtPyre_Exterior_Spiritomb_ReleaseEnd
        giveitem ITEM_ODD_KEYSTONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
        clearflag FLAG_KEYSTONE_ON_ALTAR
MtPyre_Exterior_Spiritomb_ReleaseEnd::
        release
        end

MtPyre_Exterior_Spiritomb_Place::
        msgbox mtpyre_placekeystone, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, MtPyre_Exterior_Spiritomb_ReleaseEnd
        removeitem ITEM_ODD_KEYSTONE
        goto_if_set FLAG_SPIRITOMB_CHARGED, MtPyre_Exterior_Spiritomb_KeystoneChargedEvent
        setflag FLAG_KEYSTONE_ON_ALTAR
        release
        end

MtPyre_Exterior_Spiritomb_KeystoneChargedEvent::
        setweather WEATHER_SHADE
	doweather
	waitse
        clearflag FLAG_NORMAN_TALKED_TODAY
        clearflag FLAG_SPIRITOMB_CHARGED
	playmoncry SPECIES_SPIRITOMB, CRY_MODE_ENCOUNTER
	message mtpyre_spiritombcry
	waitmessage
	waitmoncry
	setwildbattle SPECIES_SPIRITOMB, 31
	dowildbattle
        setweather WEATHER_FOG_HORIZONTAL
	doweather
        release
        end

MtPyre_SpiritombSign::
	msgbox MtPyre_Text_SpiritombSign, MSGBOX_SIGN
	end

mtpyre_roomforkeystone:
	.string "There is room for an odd stone.\n"
	.string "Two dots, and  a crack between them.$"

mtpyre_placekeystone: 
	.string "Place the ODD KEYSTONE?$"

mtpyre_doyoutakekeystone:
	.string "The stone seems to have no power.\n"
	.string "Take it back?$"

MtPyre_Text_SpiritombSign:
	.string "The sign is old, barely legible.\p"
	.string "SPEAK TO OLD MAN WHO HELPS\n"
	.string "TEACH POKéMON CAPTURE\p"
	.string "ITEM IN SIXTH SLOT\p"
	.string "SURF EDGE OF SOUTHWEST\n"
	.string "ISLAND SETTLEMENT$"
 
mtpyre_spiritombcry:
	.string "qÁF qÁF qÁF!$"

