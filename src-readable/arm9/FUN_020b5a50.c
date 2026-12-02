// FUN_020b5a50 - readable. matched: src/arm9/FUN_020b5a50.c
/* Collect active primary/secondary equipment pair entries and apply the requested action mode. */
#include <psz_engine_v5.h>

void EquipPair_DispatchAction(void *unused_ctx, s32 action_mode, EquipPairOwner *owner)
{
    void *active_entries[EQUIP_PAIR_SLOT_COUNT];
    s32 slot_idx;

    ENG5_CLEAR_ARRAY(active_entries, sizeof(active_entries));
    if (EquipPair_HasPrimary(owner))
        active_entries[0] = owner->primary_entry;
    if (EquipPair_HasSecondary(owner))
        active_entries[1] = owner->secondary_entry;
    for (slot_idx = 0; slot_idx < EQUIP_PAIR_SLOT_COUNT; slot_idx++) {
        if (active_entries[slot_idx]) {
            switch (action_mode) {
            case EQUIP_PAIR_MODE_DISABLE:
                EquipEntry_SetActive(active_entries[slot_idx], 0);
                break;
            case EQUIP_PAIR_MODE_ENABLE:
                EquipEntry_SetActive(active_entries[slot_idx], 1);
                break;
            case EQUIP_PAIR_MODE_RESET:
                EquipEntry_Reset(active_entries[slot_idx]);
                break;
            }
        }
    }
}
