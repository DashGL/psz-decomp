// FUN_0204d708 - readable. matched: src/arm9/FUN_0204d708.c
/* Destroy a WeaponFxHolder by releasing both AuraFxNode slots. */
#include <psz_combat.h>

WeaponFxHolder *WeaponFxHolder_Dtor(WeaponFxHolder *holder)
{
    s32 slot_idx;

    holder->vtable = g_WeaponFxHolderVtbl;
    for (slot_idx = 0; slot_idx < WEAPON_FX_SLOT_COUNT; slot_idx++) {
        if (holder->slots[slot_idx]) {
            AuraFx_ReleaseNode(holder->slots[slot_idx]);
            holder->slots[slot_idx] = 0;
        }
    }
    return holder;
}
