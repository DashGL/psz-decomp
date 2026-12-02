// FUN_0204c5ec - readable. matched: src/arm9/FUN_0204c5ec.c
/* Return 1 when the WeaponActor has a Slicer equipped and its active word is non-zero. */
#include <psz_combat.h>

s32 WeaponActor_IsSlicerActive(WeaponActor *actor)
{
    BattleItemKey key_copy;
    s32 is_active = 0;

    key_copy = actor->equip_item.key;
    if (CombatItem_HasSubCategory(&key_copy, COMBAT_WEAPON_SUBCAT_SLICER) && actor->active_word)
        is_active = 1;
    return is_active;
}
