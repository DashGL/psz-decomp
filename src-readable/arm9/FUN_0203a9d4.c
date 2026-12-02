// FUN_0203a9d4 - readable. matched: src/arm9/FUN_0203a9d4.c
/* Return the 4-bit weapon category code from the equipped weapon item. */
#include <psz_player.h>

u32 PlayerActor_GetWeaponCategory(const PlayerActor *actor)
{
    return actor->weapon_item.data.words[0] & PLAYER_WEAPON_CAT_MASK;
}
