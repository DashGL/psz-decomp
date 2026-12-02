// FUN_020b6200 - readable. matched: src/arm9/FUN_020b6200.c
/* Populate five unit-slot descriptors from the provider, zero-filling empty slots. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 EquipUnit_CollectAllSlots(EquipStatObj *provider, EquipItemRecord *out_slots)
{
    s32 populated = 0;
    u32 slot_idx;

    for (slot_idx = 0; slot_idx < EQUIP_UNIT_SLOT_COUNT; slot_idx++) {
        EquipItemRecord *entry = &out_slots[slot_idx];

        if (provider->GetUnitSlot(entry, slot_idx))
            populated++;
        else {
            entry->key.bytes[0] = 0xff;
            entry->key.bytes[1] = 0xff;
            entry->key.bytes[2] = 0xff;
            entry->key.bytes[3] = 0xff;
            for (s32 word_idx = 0; word_idx < 3; word_idx++)
                entry->payload[word_idx] = 0;
        }
    }
    return populated;
}

#ifdef __cplusplus
}
#endif
