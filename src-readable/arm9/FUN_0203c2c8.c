// FUN_0203c2c8 - readable. matched: src/arm9/FUN_0203c2c8.c
/* Map paired weapon-kind IDs 5..26 to compact group indices 0..10, else -1. */
#include <psz_player.h>

int PlayerActor_MapKindToIndex(PlayerActor *actor, u32 weapon_kind)
{
    switch (weapon_kind) {
    case 5:
    case 6:
        return 0;
    case 7:
    case 8:
        return 1;
    case 9:
    case 10:
        return 2;
    case 11:
    case 12:
        return 3;
    case 13:
    case 14:
        return 4;
    case 15:
    case 16:
        return 5;
    case 17:
    case 18:
        return 6;
    case 19:
    case 20:
        return 7;
    case 21:
    case 22:
        return 8;
    case 23:
    case 24:
        return 9;
    case 25:
    case 26:
        return 10;
    default:
        return -1;
    }
}
