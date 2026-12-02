// FUN_0204d7e4 - readable. matched: src/arm9/FUN_0204d7e4.c
/* Release active weapon effect slots, optionally update holder, and reapply owner equipment. */
#include <psz_combat.h>

void WeaponFxHolder_RefreshEquip(WeaponFxHolder *holder, s32 run_update)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < WEAPON_FX_SLOT_COUNT; slot_idx++) {
        if (holder->slots[slot_idx]) {
            AuraFx_ReleaseNode(holder->slots[slot_idx]);
            holder->slots[slot_idx] = 0;
        }
    }
    if (run_update)
        WeaponFxHolder_Update(holder);
    if (holder->owner) {
        BattleItemEntry equip_copy;

        BattleItemEntry_Clear(&equip_copy);
        if (holder->owner)
            BattleItemEntry_Copy(&equip_copy, &holder->owner->equip_item);
        WeaponFxHolder_ApplyEquip(holder, &equip_copy);
    }
}
