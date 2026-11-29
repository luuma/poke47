#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"


SINGLE_BATTLE_TEST("POKE47: Null Omnistab", s16 damage)
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_SILVALLY; }
    PARAMETRIZE { species = SPECIES_TYPE_NULL; }

    GIVEN {
        PLAYER(species);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {MOVE(player, MOVE_X_SCISSOR); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.5), results[1].damage); // 
    }
}

SINGLE_BATTLE_TEST("POKE47: Null Ignores Sand and hail")
{
    GIVEN {
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_NONE); }
        OPPONENT(SPECIES_FERROTHORN);
    } WHEN {
        TURN { MOVE(player, MOVE_SANDSTORM); MOVE(opponent, MOVE_LEECH_SEED);}
        TURN { MOVE(player, MOVE_HAIL);}
    } SCENE {
        NONE_OF { HP_BAR(player); }
        HP_BAR(opponent);
        NONE_OF { HP_BAR(player); }
    }
}


SINGLE_BATTLE_TEST("POKE47: Null not ground immune")
{
    GIVEN {
        PLAYER(SPECIES_TYPE_NULL) { Ability(ABILITY_NONE); }
        OPPONENT(SPECIES_FERROTHORN);
    } WHEN {
        TURN { MOVE(opponent, MOVE_EARTHQUAKE);}
    } SCENE {
        HP_BAR(player);
    }
}

SINGLE_BATTLE_TEST("POKE47: wonderland sets wonder room")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SIGILYPH) { Ability(ABILITY_WONDERLAND); MaxHP(263); HP(262); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WONDER_ROOM); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_WONDERLAND);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WONDER_ROOM, opponent);
        MESSAGE("Wonder Room wore off, and all switched base stats returned to normal!");
    }
}

SINGLE_BATTLE_TEST("POKE47: Overgrow retaliate boost")
{
    s16 damage[2];
    GIVEN {
        PLAYER(SPECIES_WYNAUT) { HP(1); }
        PLAYER(SPECIES_IVYSAUR) { Ability(ABILITY_OVERGROW); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_MEGA_DRAIN); }// FFSSSSS lmao
        TURN { MOVE(player, MOVE_MEGA_DRAIN); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &damage[0]);
        HP_BAR(opponent, captureDamage: &damage[1]);
    } THEN {
        EXPECT_MUL_EQ(damage[1], Q_4_12(1.5), damage[0]);
    }
}

SINGLE_BATTLE_TEST("POKE47: trickland sets trick room")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MARSHADOW) { Ability(ABILITY_TRICKLAND); MaxHP(263); HP(262); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TRICK_ROOM); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_TRICKLAND);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRICK_ROOM, opponent);
        MESSAGE("The twisted dimensions returned to normal!");
    }
}

SINGLE_BATTLE_TEST("POKE47: opposite day sets inverse")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_INKAY) { Ability(ABILITY_OPPOSITE_DAY); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYBEAM); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_OPPOSITE_DAY);
        MESSAGE("It's super effective!");
    }
}

SINGLE_BATTLE_TEST("POKE47: opposite day lasts 5 turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_INKAY) { Ability(ABILITY_OPPOSITE_DAY); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PSYBEAM); }
        TURN { }
        TURN { }
        TURN { }
        TURN { }
        TURN { MOVE(opponent, MOVE_PSYBEAM);  }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_OPPOSITE_DAY);
        MESSAGE("It's super effective!");
        MESSAGE("The twisted dimensions returned to normal!");
        MESSAGE("It's not very effective…");
    }
}

WILD_BATTLE_TEST("POKE47: Ball Fetch triples catchrate")
{
    u32 expectedOdds;
    u32 recordedOdds;

    u32 ability;
    PARAMETRIZE(expectedOdds = 50, ability = ABILITY_GUARD_DOG);
    PARAMETRIZE(expectedOdds = 150, ability = ABILITY_BALL_FETCH);

    GIVEN {
        WITH_CONFIG(B_LOW_LEVEL_CATCH_BONUS, GEN_9);
        WITH_CONFIG(B_MISSING_BADGE_CATCH_MALUS, GEN_7);
        PLAYER(SPECIES_STOUTLAND) {Ability(ability);};
        OPPONENT(SPECIES_CLEFFA) {Level(30);}
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL); }
    } SCENE {
        CATCHING_CHANCE(&recordedOdds);
    } THEN {
        EXPECT_EQ(expectedOdds, recordedOdds);
    }
}


SINGLE_BATTLE_TEST("POKE47: ITEM GET")
{
    GIVEN {
        PLAYER(SPECIES_TRUBBISH) { Ability(ABILITY_ITEM_GET); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { MOVE(player, MOVE_FLING); }
        TURN { MOVE(player, MOVE_FLING); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ITEM_GET);
        HP_BAR(opponent); // FLING HIT

        HP_BAR(opponent); // fling hit
    }
}

SINGLE_BATTLE_TEST("POKE47: HONEY GATHER and Paralysis Flung Honey")
{
    GIVEN {
        PLAYER(SPECIES_VESPIQUEN) { Ability(ABILITY_HONEY_GATHER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { MOVE(player, MOVE_FLING); }
        TURN { MOVE(player, MOVE_FLING); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HONEY_GATHER);
        HP_BAR(opponent); // FLING HIT
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_PRZ, opponent);
        HP_BAR(opponent); // fling hit
    }
}


SINGLE_BATTLE_TEST("POKE47: DOUBLE Wallop does hit twice under 3/4 hp")
{
    GIVEN {
        PLAYER(SPECIES_CRABOMINABLE) { Ability(ABILITY_DOUBLE_WALLOP); MaxHP(200); HP(200);}
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(149);}
    } WHEN {
        TURN { MOVE(player, MOVE_POWER_UP_PUNCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POWER_UP_PUNCH, player);
        MESSAGE("Crabominable's Attack rose!");
        MESSAGE("Crabominable's Attack rose!");
	//MESSAGE("The Pokémon was hit 2 times!"); SIGH. 
    }
}


SINGLE_BATTLE_TEST("POKE47: DOUBLE Wallop doesnt hit twice over 3/4 hp")
{
    GIVEN {
        PLAYER(SPECIES_CRABOMINABLE) { Ability(ABILITY_DOUBLE_WALLOP); MaxHP(200); HP(130);}
        OPPONENT(SPECIES_WOBBUFFET)  { MaxHP(200); HP(151);}
    } WHEN {
        TURN { MOVE(player, MOVE_POWER_UP_PUNCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POWER_UP_PUNCH, player);
        MESSAGE("Crabominable's Attack rose!");
        NONE_OF {MESSAGE("The Pokémon was hit 2 time(s)!"); }
    }
}

SINGLE_BATTLE_TEST("POKE47: Whiteout sets up hail for 8 turns with Icy Rock (Gen6-8)")
{
    GIVEN {
        PLAYER(SPECIES_KYUREM) { Moves(MOVE_CELEBRATE); Ability(ABILITY_WHITEOUT); Item(ITEM_ICY_ROCK); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_WHITEOUT);
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail is crashing down.");
        MESSAGE("The hail stopped.");
    }
}

SINGLE_BATTLE_TEST("POKE47: Constrictor Binding Band does 3/4")
{
    GIVEN {
        PLAYER(SPECIES_CARNIVINE) { Moves(MOVE_WRAP, MOVE_CELEBRATE); Ability(ABILITY_CONSTRICTOR); Item(ITEM_BINDING_BAND); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_WRAP); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WRAP, player);
        HP_BAR(opponent); // Direct damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        MESSAGE("The opposing Wobbuffet fainted!");
    }
}




SINGLE_BATTLE_TEST("POKE47: 7 TURN constrictor withOUT grip claw")
{
    GIVEN {
        PLAYER(SPECIES_CARNIVINE) { Moves(MOVE_WRAP, MOVE_CELEBRATE); Ability(ABILITY_CONSTRICTOR); }
        OPPONENT(SPECIES_WOBBUFFET){  Moves(MOVE_CELEBRATE); Item(ITEM_LEFTOVERS); }
    } WHEN {
        TURN { MOVE(player, MOVE_WRAP); }
        TURN { }
        TURN { }
        TURN { }
        TURN {  }
        TURN { }
        TURN {  }
        TURN {  }
        TURN {  }
        TURN {  }
        TURN {  }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WRAP, player);
        HP_BAR(opponent); // Direct damage

        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage

        HP_BAR(opponent); // Residual Damage heal from leftovers
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage the tenth turn

        NOT HP_BAR(opponent); // Residual Damage
    }
}


SINGLE_BATTLE_TEST("POKE47: Ice Bod passes and heals like leftovers.")
{
    GIVEN {
        PLAYER(SPECIES_CARNIVINE) { Moves(MOVE_WRAP, MOVE_CELEBRATE); Ability(ABILITY_CONSTRICTOR); }
        OPPONENT(SPECIES_AVALUGG){  Moves(MOVE_CELEBRATE); Ability(ABILITY_ICE_BODY); }
    } WHEN {
        TURN { MOVE(player, MOVE_WRAP);}
        TURN { }
        TURN { }
        TURN { }
        TURN {  }
        TURN { }
        TURN {  }
        TURN {  }
        TURN {  }
        TURN {  }
        TURN {  }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WRAP, player);
        HP_BAR(opponent); // Direct damage

        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage

        HP_BAR(opponent); // Residual Damage heal from leftovers
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage
        HP_BAR(opponent); // Residual Damage the tenth turn

        NOT HP_BAR(opponent); // Residual Damage
    }
}

SINGLE_BATTLE_TEST("POKE47: Showboater halves incoming damage while it hasn't yet acted, starting from switchin", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_DEFIANT; }
    PARAMETRIZE { ability = ABILITY_GRAND_DEBUT; }
    u32 j = 3*i;
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(145); }
        PLAYER(SPECIES_PASSIMIAN) { Ability(ability); Speed(140); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(145); }
    } WHEN {
        TURN {MOVE(opponent, MOVE_BOOMBURST); SWITCH(player, 1);}
        TURN {MOVE(opponent, MOVE_BOOMBURST); MOVE(player, MOVE_CELEBRATE); }
        TURN {MOVE(opponent, MOVE_BOOMBURST); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[j].damage);
        HP_BAR(player, captureDamage: &results[j+1].damage);
        HP_BAR(player, captureDamage: &results[j+2].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.5), results[3].damage); // badabing
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.5), results[4].damage); // badabing
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1), results[5].damage); // 
    }
}

SINGLE_BATTLE_TEST("POKE47: Showboater halves incoming damage while it hasn't yet acted, starting from battle begin", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_DEFIANT; }
    PARAMETRIZE { ability = ABILITY_GRAND_DEBUT; }
    u32 j = 3*i;
    GIVEN {
        PLAYER(SPECIES_PASSIMIAN) { Ability(ability); Speed(146); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(145); }
    } WHEN {
        TURN {MOVE(opponent, MOVE_BOOMBURST); MOVE(player, MOVE_COUNTER); }
        TURN {MOVE(opponent, MOVE_BOOMBURST); MOVE(player, MOVE_COUNTER); }
        TURN {MOVE(opponent, MOVE_BOOMBURST); MOVE(player, MOVE_COUNTER); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[j].damage);
        HP_BAR(player, captureDamage: &results[j+1].damage);
        HP_BAR(player, captureDamage: &results[j+2].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.5), results[3].damage); // 
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1), results[4].damage); // 
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1), results[5].damage); // 
    }
}


SINGLE_BATTLE_TEST("POKE47: FOCus boost test fails 1 million times.")
{
    GIVEN {
        PLAYER(SPECIES_WATCHOG) { Ability(ABILITY_FOCUS_BOOST); MaxHP(263); HP(262); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ABILITY_POPUP(player, ABILITY_FOCUS_BOOST);
       // MESSAGE("Watchog's Staring Contest raised its Accuracy!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ABILITY_POPUP(player, ABILITY_FOCUS_BOOST);
       // MESSAGE("Watchog's Staring Contest raised its Accuracy!");

    } THEN {
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE + 2);
    }
}


SINGLE_BATTLE_TEST("POKE47: fPREcast raises satk EXClusively on form change.")
{
    GIVEN {
        PLAYER(SPECIES_DEERLING) { Ability(ABILITY_FORECAST); MaxHP(263); HP(262); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {MOVE(opponent, MOVE_SUNNY_DAY); }
        TURN {MOVE(opponent, MOVE_SUNNY_DAY); }
        TURN { MOVE(opponent, MOVE_RAIN_DANCE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FORECAST);
        ABILITY_POPUP(player, ABILITY_FORECAST);
        ABILITY_POPUP(player, ABILITY_FORECAST);
        ABILITY_POPUP(player, ABILITY_FORECAST);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("POKE47: Pressure causes opponent's moves to use up 2 additional PP")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_POUND, 35}); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_PRESSURE); }
    } WHEN {
        TURN { MOVE(player, MOVE_POUND); }
    } THEN {
        EXPECT_EQ(player->pp[0], 32);
    }
}

DOUBLE_BATTLE_TEST("POKE47: Pressure's +2PP effect stacks with multiple Pokémon")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_SWIFT, 20}); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_PRESSURE); }
        OPPONENT(SPECIES_WYNAUT) { Ability(ABILITY_PRESSURE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SWIFT); }
    } THEN {
        EXPECT_EQ(playerLeft->pp[0], 15);
    }
}



SINGLE_BATTLE_TEST("POKE47: Ice Body prevents damage from hail")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_HAIL; }
    PARAMETRIZE { move = MOVE_SNOWSCAPE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); }
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_SKILL_SWAP); }
    } SCENE {
        NONE_OF { HP_BAR(player); }
    }
}

SINGLE_BATTLE_TEST("POKE47: Ice Body recovers 1/16th of Max HP in hail, not more.")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_HAIL; }
    PARAMETRIZE { move = MOVE_SNOWSCAPE; }
    GIVEN {
        PLAYER(SPECIES_GLALIE) { Ability(ABILITY_ICE_BODY); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ICE_BODY);
        HP_BAR(player, damage: -(100 / 16));
        MESSAGE("Glalie's Ice Body healed it a little bit!");
    }
}

SINGLE_BATTLE_TEST("POKE47: Comatose tweaked move effects: pSYcho shift.")
{
    GIVEN {
        PLAYER(SPECIES_MUSHARNA) { Ability(ABILITY_COMATOSE); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHO_SHIFT);}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PSYCHO_SHIFT, player);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, opponent);
    }
}

SINGLE_BATTLE_TEST("POKE47: Comatose tweaked move effects: rest.")
{
    GIVEN {
        PLAYER(SPECIES_MUSHARNA) { Ability(ABILITY_COMATOSE); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REST);}
        TURN { MOVE(player, MOVE_PSYWAVE);}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REST, player);
        HP_BAR(player, damage: -99);
	NOT ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PSYWAVE, player);
    }
}

SINGLE_BATTLE_TEST("POKE47: Comatose check that's unique to comatose.")
{
    GIVEN {
        PLAYER(SPECIES_MUSHARNA) { Ability(ABILITY_ROUGH_SKIN); HP(1); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHO_SHIFT);}
        TURN { MOVE(player, MOVE_REST);}
        TURN { }
    } SCENE {
	NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_PSYCHO_SHIFT, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REST, player);
	ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, player);
    }
}


SINGLE_BATTLE_TEST("POKE47: Linger makes stats persist on switch.")
{
    GIVEN {
        PLAYER(SPECIES_TREVENANT) { Ability(ABILITY_LINGER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_SPICY_EXTRACT);}
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("2 sent out Wynaut!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("POKE47: Linger makes volatiles persist on switch.")
{
    s16 damage;
    s16 healed;

    GIVEN {
        PLAYER(SPECIES_TREVENANT) {Ability(ABILITY_LINGER); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_LEECH_SEED); }
        TURN { SWITCH(opponent, 1); }
        TURN { }
    } SCENE {
        MESSAGE("2 sent out Wynaut!");
        HP_BAR(opponent);
        HP_BAR(player);
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-1), healed);
    }
}


SINGLE_BATTLE_TEST("POKE47: Linger. Compare to baton pass.")
{
    s16 damage;
    s16 healed;

    GIVEN {
        PLAYER(SPECIES_TREVENANT) {Ability(ABILITY_LINGER); HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_LEECH_SEED); MOVE(opponent, MOVE_BATON_PASS); SEND_OUT(opponent, 1);}
    } SCENE {
        MESSAGE("2 sent out Wynaut!");
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-1), healed);
    }
}

SINGLE_BATTLE_TEST("POKE47: Linger persistence on faint.")
{
    GIVEN {
        PLAYER(SPECIES_TREVENANT) {Ability(ABILITY_LINGER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_CURSE); MOVE(opponent, MOVE_MEMENTO); SEND_OUT(opponent, 1);}
        TURN { }
    } SCENE {
        MESSAGE("2 sent out Wynaut!");
        HP_BAR(opponent);
    }
}


SINGLE_BATTLE_TEST("POKE47: Linger persistence on faint.")
{

    GIVEN {
        OPPONENT(SPECIES_TREVENANT) {Ability(ABILITY_LINGER); HP(1); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponent, MOVE_LEECH_SEED); MOVE(player, MOVE_MEMENTO); SEND_OUT(player, 1);}
        TURN { }
    } SCENE {
        MESSAGE("Your opponent's weak! Get 'em, Wynaut!");
        HP_BAR(player);
        HP_BAR(opponent);
    }
}


SINGLE_BATTLE_TEST("POKE47: Linger DOESN't pass e.g. aqua ring.")
{

    GIVEN {
        OPPONENT(SPECIES_FINNEON);
        OPPONENT(SPECIES_WYNAUT) {HP(1);}
        PLAYER(SPECIES_TREVENANT) {Ability(ABILITY_LINGER); HP(1);}
    } WHEN {
        TURN { MOVE(opponent, MOVE_AQUA_RING);}
        TURN { MOVE(opponent, MOVE_MEMENTO); SEND_OUT(opponent, 1);}
        TURN { }
    } SCENE {
        MESSAGE("2 sent out Wynaut!");
        NONE_OF {HP_BAR(opponent);}
    }
}


SINGLE_BATTLE_TEST("POKE47: Beam Refractor means Razor Wind doesn't need to charge in Sun")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_BEAM_REFRACTOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); MOVE(player, MOVE_RAZOR_WIND); }
    } SCENE {
        if (B_UPDATED_MOVE_DATA >= GEN_5) {
            NOT MESSAGE("Wobbuffet whipped up a whirlwind!");
            MESSAGE("Wobbuffet used Razor Wind!");
        } else
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        if (B_UPDATED_MOVE_DATA < GEN_5)
            MESSAGE("Wobbuffet whipped up a whirlwind!");
        else
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        if (B_UPDATED_MOVE_DATA < GEN_5)
            MESSAGE("Wobbuffet used Razor Wind!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("POKE47: Beam Refractor, outside sun, means Razor Wind needs a charging turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_BEAM_REFRACTOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RAZOR_WIND); }
        TURN { SKIP_TURN(player); }
    } SCENE {
        // Charging turn
        if (B_UPDATED_MOVE_DATA >= GEN_5) {
            NOT MESSAGE("Wobbuffet whipped up a whirlwind!");
            MESSAGE("Wobbuffet used Razor Wind!");
        } else {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        }
        if (B_UPDATED_MOVE_DATA < GEN_5)
            MESSAGE("Wobbuffet whipped up a whirlwind!");
        else
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        // Attack turn
        MESSAGE("Wobbuffet used Razor Wind!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RAZOR_WIND, player);
        HP_BAR(opponent);
    }
}

SINGLE_BATTLE_TEST("POKE47: Beam Refractor skips hyper beam recharge")
{
    GIVEN {
        PLAYER(SPECIES_GIGALITH) { Ability(ABILITY_BEAM_REFRACTOR); }
        OPPONENT(SPECIES_WOBBUFFET) { }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); MOVE(player, MOVE_HYPER_BEAM); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_HYPER_BEAM, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    }
}


SINGLE_BATTLE_TEST("POKE47: Beam Refractor makes spatks use atk", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_WEAK_ARMOR; }
    PARAMETRIZE { ability = ABILITY_BEAM_REFRACTOR;}
    u32 j = 2*i;
    GIVEN {
        PLAYER(SPECIES_GIGALITH) { Ability(ability); ; SpAttack(75); Attack(150);}
        OPPONENT(SPECIES_WOBBUFFET) { }
    } WHEN {
        TURN {MOVE(player, MOVE_TRI_ATTACK);}
        TURN {MOVE(player, MOVE_STRENGTH);}
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[j].damage);
        HP_BAR(opponent, captureDamage: &results[j+1].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, UQ_4_12(0.5), results[0].damage); // 
        EXPECT_MUL_EQ(results[1].damage, UQ_4_12(1), results[2].damage); // 
        EXPECT_MUL_EQ(results[1].damage, UQ_4_12(1), results[3].damage); // 
    }
}

DOUBLE_BATTLE_TEST("POKE47: Incendiary 50% traps target in Fire Spin")
{
    PASSES_RANDOMLY(50, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_FLAREON) { Ability(ABILITY_INCENDIARY);  }
        PLAYER(SPECIES_SIZZLIPEDE);
        PLAYER(SPECIES_SIZZLIPEDE);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_FLAME_CHARGE, target: opponentLeft); }
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        // turn 1
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, playerLeft);
        MESSAGE("The opposing Wobbuffet is hurt by Fire Spin!");
        HP_BAR(opponentLeft);
        NONE_OF {
            MESSAGE("The opposing Wynaut is hurt by Fire Spin!");
            HP_BAR(opponentRight);
        }
        // turn 2 - Fire Spin continues even after Flareon switches out
        MESSAGE("The opposing Wobbuffet is hurt by Fire Spin!");
        HP_BAR(opponentLeft);
        NONE_OF {
            MESSAGE("The opposing Wynaut is hurt by Fire Spin!");
            HP_BAR(opponentRight);
        }
    }
}


DOUBLE_BATTLE_TEST("POKE47: Incendiary 50% traps all enemy targets in Fire Spin")
{
    PASSES_RANDOMLY(50, 100, RNG_POISON_TOUCH);
    GIVEN {
        PLAYER(SPECIES_FLAREON) { Ability(ABILITY_INCENDIARY);  }
        PLAYER(SPECIES_SIZZLIPEDE);
        PLAYER(SPECIES_SIZZLIPEDE);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LAVA_PLUME); }
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        // turn 1
        MESSAGE("The opposing Wobbuffet is hurt by Fire Spin!");
        HP_BAR(opponentLeft);
        MESSAGE("The opposing Wynaut is hurt by Fire Spin!");
        HP_BAR(opponentRight);
        // turn 2 - Fire Spin continues even after Flareon switches out
        MESSAGE("The opposing Wobbuffet is hurt by Fire Spin!");
        HP_BAR(opponentLeft);
        MESSAGE("The opposing Wynaut is hurt by Fire Spin!");
        HP_BAR(opponentRight);
    }
}


DOUBLE_BATTLE_TEST("POKE47: Electric Terrain lightning rod raises sp Attack by one stage if setup by its partner")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ELECTIVIRE) { Ability(ABILITY_LIGHTNING_ROD); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_ELECTRIC_TERRAIN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponentLeft);
        ABILITY_POPUP(opponentRight, ABILITY_LIGHTNING_ROD);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponentRight);
        MESSAGE("The opposing Electivire's Sp. Atk rose!");
    } THEN {
        EXPECT_EQ(opponentRight->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("POKE47: Electric Terrain lightning rod raises sp Attack by one stage on switchin")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_ELECTIVIRE) { Ability(ABILITY_LIGHTNING_ROD); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); }
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
        ABILITY_POPUP(opponent, ABILITY_LIGHTNING_ROD);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The opposing Electivire's Sp. Atk rose!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("POKE47: Electric Terrain motor drive raises speed by one stage on switchin")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_ELECTIVIRE) { Ability(ABILITY_MOTOR_DRIVE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); }
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
        ABILITY_POPUP(opponent, ABILITY_MOTOR_DRIVE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The opposing Electivire's Speed rose!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}


SINGLE_BATTLE_TEST("POKE47: Electric Terrain VOLT absorb restores 1/4hp on switchin")
{
    s16 health;

    PARAMETRIZE { health = 75; }
    PARAMETRIZE { health = 100; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_LANTURN) { Ability(ABILITY_VOLT_ABSORB);  HP(health); MaxHP(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); }
        TURN { SWITCH(opponent, 1); }
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
        if (health == 75) {
            ABILITY_POPUP(opponent, ABILITY_VOLT_ABSORB);
            HP_BAR(opponent, damage: -25);
        } else {
            NONE_OF {
            ABILITY_POPUP(opponent, ABILITY_VOLT_ABSORB);
            HP_BAR(opponent, damage: -25); 
            }
        }
    }
}

SINGLE_BATTLE_TEST("POKE47: Electric Terrain VOLT absorb restores 1/4hp on use")
{
    s16 health;

    PARAMETRIZE { health = 80; }
    PARAMETRIZE { health = 100; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_LANTURN) { Ability(ABILITY_VOLT_ABSORB);  HP(health); MaxHP(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); }
        TURN {}
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
        if (health == 80) {
            ABILITY_POPUP(opponent, ABILITY_VOLT_ABSORB);
            HP_BAR(opponent, damage: -20);
        } else {
            NONE_OF {
            ABILITY_POPUP(opponent, ABILITY_VOLT_ABSORB);
            HP_BAR(opponent, damage: -25); 
            }
        }
    }
}


DOUBLE_BATTLE_TEST("POKE47: lifelink restores 1/2 health per KO, night OR evening")
{
    GIVEN {
        PLAYER(SPECIES_UMBREON) { Ability(ABILITY_LIFELINK); HP(1); MaxHP(100); }
        PLAYER(SPECIES_SKARMORY) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); SEND_OUT(opponentLeft, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        MESSAGE("The opposing Abra fainted!");
        MESSAGE("The opposing Abra fainted!");
        ABILITY_POPUP(playerLeft, ABILITY_LIFELINK);
        HP_BAR(playerLeft, damage: -99);
    }
}

DOUBLE_BATTLE_TEST("POKE47: lifelink restores 1/3 health per KO, day")
{
    GIVEN {
        PLAYER(SPECIES_UMBREON) { Ability(ABILITY_LIFELINK); HP(1); MaxHP(100); }
        PLAYER(SPECIES_SKARMORY) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_EARTHQUAKE); SEND_OUT(opponentLeft, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        MESSAGE("The opposing Abra fainted!");
        MESSAGE("The opposing Abra fainted!");
        ABILITY_POPUP(playerLeft, ABILITY_LIFELINK);
        HP_BAR(playerLeft, damage: -66);
    }
}


DOUBLE_BATTLE_TEST("POKE47: lifelink restores no HP when heal blocked")
{
    GIVEN {
        PLAYER(SPECIES_UMBREON) { Ability(ABILITY_LIFELINK); HP(1); MaxHP(100); }
        PLAYER(SPECIES_SKARMORY) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA) { HP(1); }
        OPPONENT(SPECIES_ABRA);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_HEAL_BLOCK, target: playerLeft); 
MOVE(playerLeft, MOVE_EARTHQUAKE); 
SEND_OUT(opponentLeft, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, playerLeft);
        MESSAGE("The opposing Abra fainted!");
        MESSAGE("The opposing Abra fainted!");
        NONE_OF {
            ABILITY_POPUP(playerLeft, ABILITY_LIFELINK);
            HP_BAR(playerLeft);
        }
    }
}


/// ANALYTIC. NOT MOve relearner sadly.