#include "global.h"
#include "amie_refresh.h"

const struct AmieZone AmieRefreshPetZones[PET_ZONES_COUNT][NUM_AMIE_PET_AREAS] =
{
    [PET_ZONES_BASIC] =
    {
        {
            .type = PET_TYPE_NONE,
        },
    },
    [PET_ZONES_CHARMELEON] =
    {
        { // Tail fire
            .type = PET_TYPE_BURN,
            .leftX = 150,
            .rightX = 184,
            .topY = 70,
            .bottomY = 100,
        },
        { // Body
            .type = PET_TYPE_GOOD,
            .leftX = 70,
            .rightX = 170,
            .topY = 90,
            .bottomY = 150,
        },
        { // Head
            .type = PET_TYPE_GOOD,
            .leftX = 70,
            .rightX = 120,
            .topY = 60,
            .bottomY = 91,
        },
    },
    [PET_ZONES_TURTWIG] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 16,
            .topY = 38,
            .rightX = 29,
            .bottomY = 43,
        },
        { // HEAD
            .type = PET_TYPE_GOOD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 14,
            .topY = 23,
            .rightX = 35,
            .bottomY = 40,
        },
        { // LEAF
            .type = PET_TYPE_BAD,
            .leftX = 22,
            .topY = 11,
            .rightX = 39,
            .bottomY = 20,
        },
        { // SHELL
            .type = PET_TYPE_GOOD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 35,
            .topY = 35,
            .rightX = 46,
            .bottomY = 45,
        },
    },
    [PET_ZONES_GROTLE] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 14,
            .topY = 42,
            .rightX = 26,
            .bottomY = 48,
        },
        { // HEAD
            .type = PET_TYPE_BAD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 8,
            .topY = 7,
            .rightX = 53,
            .bottomY = 21,
        },
        { // HEAD
            .type = PET_TYPE_BAD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 27,
            .topY = 20,
            .rightX = 51,
            .bottomY = 25,
        },
        { // LEAF
            .type = PET_TYPE_GOOD,
            .leftX = 13,
            .topY = 20,
            .rightX = 56,
            .bottomY = 37,
        },
        { // SHELL
            .type = PET_TYPE_GOOD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 8,
            .topY = 34,
            .rightX = 20,
            .bottomY = 46,
        },
    },
    [PET_ZONES_TORTERRA] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 12,
            .topY = 48,
            .rightX = 25,
            .bottomY = 53,
        },
        { // TRUNK
            .type = PET_TYPE_GOOD,
            .leftX = 38,
            .topY = 16,
            .rightX = 49,
            .bottomY = 31,
        },
        { // TREE
            .type = PET_TYPE_BAD,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 26,
            .topY = 4,
            .rightX = 63,
            .bottomY = 20,
        },
        { // POINTS
            .type = PET_TYPE_CUT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 9,
            .topY = 13,
            .rightX = 25,
            .bottomY = 24,
        },
        { // POINTS
            .type = PET_TYPE_CUT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 6,
            .topY = 43,
            .rightX = 11,
            .bottomY = 45,
        },
        { // POINTS
            .type = PET_TYPE_CUT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 26,
            .topY = 44,
            .rightX = 34,
            .bottomY = 36,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 6,
            .topY = 25,
            .rightX = 59,
            .bottomY = 44,
        },
    },
    [PET_ZONES_CHIMCHAR] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 22,
            .topY = 36,
            .rightX = 30,
            .bottomY = 39,
        },

        { // EYES
            .type = PET_TYPE_BAD,
            .leftX = 20,
            .topY = 27,
            .rightX = 34,
            .bottomY = 34,
        },
        { // HEAD, EARS NOSE
            .type = PET_TYPE_GOOD,
            .leftX = 17,
            .topY = 17,
            .rightX = 42,
            .bottomY = 34,
        },
        { // HEAD TIP
            .type = PET_TYPE_GOOD,
            .leftX = 28,
            .topY = 10,
            .rightX = 35,
            .bottomY = 17,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 29,
            .topY = 39,
            .rightX = 38,
            .bottomY = 43,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 40,
            .topY = 47,
            .rightX = 30,
            .bottomY = 42,
        },
        { // TAIL
            .type = PET_TYPE_BURN,
            .leftX = 38,
            .topY = 37,
            .rightX = 46,
            .bottomY = 46,
        },
    },
    [PET_ZONES_MONFERNO] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 26,
            .topY = 28,
            .rightX = 33,
            .bottomY = 33,
        },
        { // HEAD, EARS NOSE
            .type = PET_TYPE_GOOD,
            .leftX = 20,
            .topY = 12,
            .rightX = 42,
            .bottomY = 35,
        },
        { // HAND2
            .type = PET_TYPE_BAD,
            .leftX = 10,
            .topY = 10,
            .rightX = 22,
            .bottomY = 20,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 19,
            .topY = 35,
            .rightX = 33,
            .bottomY = 46,
        },
        { // EYES
            .type = PET_TYPE_GOOD,
            .leftX = 22,
            .topY = 23,
            .rightX = 34,
            .bottomY = 26,
        },
        { // HAND
            .type = PET_TYPE_BAD,
            .leftX = 44,
            .topY = 17,
            .rightX = 53,
            .bottomY = 27,
        },
        { // TAIL
            .type = PET_TYPE_BURN,
            .leftX = 47,
            .topY = 6,
            .rightX = 55,
            .bottomY = 36,
        },
    },
    [PET_ZONES_INFERNAPE] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 15,
            .topY = 34,
            .rightX = 24,
            .bottomY = 35,
        },
        { // HAND
            .type = PET_TYPE_BAD,
            .leftX = 17,
            .topY = 51,
            .rightX = 27,
            .bottomY = 61,
        },
        { // HAND
            .type = PET_TYPE_BAD,
            .leftX = 7,
            .topY = 4,
            .rightX = 25,
            .bottomY = 12,
        },
        { // LEG
            .type = PET_TYPE_GOOD,
            .leftX = 37,
            .topY = 45,
            .rightX = 53,
            .bottomY = 62,
        },
        { // BOD 3
            .type = PET_TYPE_GOOD,
            .leftX = 25,
            .topY = 34,
            .rightX = 42,
            .bottomY = 46,
        },
        { // BOD 2
            .type = PET_TYPE_GOOD,
            .leftX = 10,
            .topY = 22,
            .rightX = 30,
            .bottomY = 36,
        },
        { // BOD 1
            .type = PET_TYPE_GOOD,
            .leftX = 23,
            .topY = 19,
            .rightX = 36,
            .bottomY = 48,
        },
        { // HAND
            .type = PET_TYPE_BAD,
            .leftX = 44,
            .topY = 17,
            .rightX = 53,
            .bottomY = 27,
        },
        { // HEAD FIRE
            .type = PET_TYPE_BURN,
            .leftX = 14,
            .topY = 8,
            .rightX = 55,
            .bottomY = 23,
        },
    },
    [PET_ZONES_PIPLUP] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 25,
            .topY = 29,
            .rightX = 31,
            .bottomY = 33,
        },
        { // BEAK
            .type = PET_TYPE_BAD,
            .leftX = 25,
            .topY = 29,
            .rightX = 31,
            .bottomY = 33,
        },
        { // EYE
            .type = PET_TYPE_BAD,
            .leftX = 34,
            .topY = 26,
            .rightX = 35,
            .bottomY = 30,
        },
        { // EYE
            .type = PET_TYPE_BAD,
            .leftX = 21,
            .topY = 26,
            .rightX = 22,
            .bottomY = 30,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 20,
            .topY = 15,
            .rightX = 43,
            .bottomY = 45,
        },
    },
    [PET_ZONES_PRINPLUP] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 26,
            .topY = 20,
            .rightX = 30,
            .bottomY = 24,
        },
        { // BEAK
            .type = PET_TYPE_BAD,
            .leftX = 25,
            .topY = 18,
            .rightX = 34,
            .bottomY = 23,
        },
        { // HELM1
            .type = PET_TYPE_CUT,
            .leftX = 24,
            .topY = 6,
            .rightX = 25,
            .bottomY = 13,
        },
        { // HELM2
            .type = PET_TYPE_CUT,
            .leftX = 33,
            .topY = 6,
            .rightX = 39,
            .bottomY = 9,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 12,
            .topY = 27,
            .rightX = 43,
            .bottomY = 51,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 42,
            .topY = 27,
            .rightX = 56,
            .bottomY = 41,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 23,
            .topY = 10,
            .rightX = 39,
            .bottomY = 27,
        },
    },
    [PET_ZONES_EMPOLEON] =
    {
        { // HEAD
            .type = PET_TYPE_EAT,//GOOD BAD BURN FREEZE SHOCK GOOP CUT NONE
            .leftX = 30,
            .topY = 15,
            .rightX = 37,
            .bottomY = 17,
        },
        { // BEAK
            .type = PET_TYPE_BAD,
            .leftX = 28,
            .topY = 8,
            .rightX = 42,
            .bottomY = 17,
        },
        { // HELM1
            .type = PET_TYPE_CUT,
            .leftX = 32,
            .topY = 1,
            .rightX = 42,
            .bottomY = 5,
        },
        { // CLAW
            .type = PET_TYPE_CUT,
            .leftX = 5,
            .topY = 26,
            .rightX = 10,
            .bottomY = 31,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 19,
            .topY = 20,
            .rightX = 54,
            .bottomY = 51,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 1,
            .topY = 19,
            .rightX = 19,
            .bottomY = 36,
        },
        { // BOD
            .type = PET_TYPE_GOOD,
            .leftX = 48,
            .topY = 26,
            .rightX = 63,
            .bottomY = 50,
        },
    }

};

const struct AmieZone AmieRefreshFeedZones[FEED_ZONES_COUNT] =
{
    [FEED_ZONE_BASIC] =
    {
        .leftX = 0,
    },
    [FEED_ZONE_CHARMELEON] =
    {
        .leftX = 60,
        .rightX = 110,
        .topY = 90,
        .bottomY = 120,
    },
};
