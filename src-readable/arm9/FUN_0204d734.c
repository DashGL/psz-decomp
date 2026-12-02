// FUN_0204d734 - readable. matched: src/arm9/FUN_0204d734.c
/* Deleting destructor for WeaponFxHolder: release both AuraFxNode slots and free self. */
#include <psz_combat.h>

WeaponFxHolder *WeaponFxHolder_DeletingDtor(WeaponFxHolder *holder)
{
    s32 slot_idx;

    holder->vtable = g_WeaponFxHolderVtbl;
    for (slot_idx = 0; slot_idx < WEAPON_FX_SLOT_COUNT; slot_idx++) {
        if (holder->slots[slot_idx]) {
            AuraFx_ReleaseNode(holder->slots[slot_idx]);
            holder->slots[slot_idx] = 0;
        }
    }
    psz_delete(holder);
    return holder;
}
