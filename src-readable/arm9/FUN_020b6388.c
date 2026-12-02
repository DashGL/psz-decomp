// FUN_020b6388 - readable. matched: src/arm9/FUN_020b6388.c
/* Extract the grind ATP bonus for melee and ranged weapon subtypes. */
#include <psz_engine_v5.h>
#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipWeapon_GetGrindAtpBonus(void *unused_ctx, EquipWeaponDesc *weapon)
{
    if (EquipItem_HasCategory(weapon, EQUIP_CAT_WEAPON)) {
        u8 weapon_type = weapon->subtype;

        if (EquipWeapon_IsMeleeRange(weapon_type) || EquipWeapon_IsRangedRange(weapon_type))
            return ENG5_WEAPON_GRIND_BONUS(weapon->attr_word);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
