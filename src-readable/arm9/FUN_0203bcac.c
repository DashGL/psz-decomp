// FUN_0203bcac - readable. matched: src/arm9/FUN_0203bcac.c
/* Map a weapon type index [0, 18) to its animation group ID, defaulting to 3. */
#include <psz_player.h>

extern u32 g_WeaponAnimGroupTable[];

u32 PlayerActor_GetWeaponAnimGroup(PlayerActor *actor, int weapon_idx)
{
    if (weapon_idx >= 0 && weapon_idx < PLAYER_ANIM_GROUP_COUNT)
        return g_WeaponAnimGroupTable[weapon_idx];
    return PLAYER_ANIM_GROUP_DEFAULT;
}
