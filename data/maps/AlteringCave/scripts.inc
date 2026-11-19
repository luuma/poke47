AlteringCave_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AlteringCave_OnTransition
	.byte 0

AlteringCave_OnTransition:
	setflag FLAG_ALTERING_CAVE_ENCOUNTER_OBJECT
    call_if_set FLAG_ALTERING_CAVE_ENC, AlteringCave_EncounterClearflag
	setflag FLAG_LANDMARK_ALTERING_CAVE
	end

AlteringCave_EncounterClearflag:
    callnative alteringcavevartolocalidALTERINGCAVEENCOUNTER
	return


AlteringCave_Encounter::
	lock
	faceplayer
	waitse
	playmoncry VAR_ALTERING_CAVE_ENC, CRY_MODE_NORMAL
	waitmoncry
	callnative ScrCmd_AlteringCaveLegendary
	special BattleSetup_StartLegendaryBattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AlteringCave_EncounterGone
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AlteringCave_EncounterGone
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AlteringCave_EncounterGone
	goto AlteringCave_EncounterCaught
	release
	end

AlteringCave_EncounterGone:
        setflag FLAG_ALTERING_CAVE_ENCOUNTER_OBJECT
	copyvar VAR_0x8004, VAR_ALTERING_CAVE_ENC
	goto Common_EventScript_LegendaryFlewAway
	end


AlteringCave_EncounterCaught:
        removeobject VAR_LAST_TALKED
        setflag FLAG_ALTERING_CAVE_ENCOUNTER_OBJECT
        clearflag FLAG_ALTERING_CAVE_ENC
	release
	end

