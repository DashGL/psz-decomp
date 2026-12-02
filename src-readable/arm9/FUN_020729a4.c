// FUN_020729a4 - readable. matched: src/arm9/FUN_020729a4.c
/* Insert or update a keyed payload entry in the fixed-capacity field cache table. */
#include <psz_gameplay_v5.h>

void FieldCache_InsertOrUpdate(FieldCacheTable *cache, s32 key_a, s32 key_b, void *src_data, s32 data_len, s32 entry_tag)
{
    FieldCacheEntry *target_slot = 0;
    s32 scan_idx = 0;

    for (; scan_idx < cache->capacity; scan_idx++) {
        FieldCacheEntry *entry = FieldCache_GetEntry(cache, scan_idx);

        if (entry->key_a == key_a && entry->key_b == key_b) {
            target_slot = entry;
            break;
        }
        if (!target_slot) {
            u32 is_used = (GP5_VOL_LOAD_FIRST_S32(entry) != -1);
            if (!is_used)
                target_slot = entry;
        }
    }
    if (target_slot) {
        target_slot->key_a = key_a;
        target_slot->key_b = key_b;
        target_slot->payload_size = GP5_AS_U16(data_len);
        target_slot->tag = GP5_AS_U16(entry_tag);
        if (data_len)
            MI_CpuCopy8(src_data, target_slot->payload, data_len);
    }
}
