// FUN_020b66ec - readable. matched: src/arm9/FUN_020b66ec.c
/* Extract the grind MST bonus for technique-casting weapon subtypes. */
#include <psz_engine_v5.h>
#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipWeapon_GetGrindMstBonus(void *unused_ctx, EquipWeaponDesc *weapon)
{
    if (EquipItem_HasCategory(weapon, EQUIP_CAT_WEAPON)) {
        if (EquipWeapon_IsTechRange(weapon->subtype))
            return ENG5_WEAPON_GRIND_BONUS(weapon->attr_word);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
