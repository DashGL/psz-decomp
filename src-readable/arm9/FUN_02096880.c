// FUN_02096880 - readable. matched: src/arm9/FUN_02096880.c
/* Search a key-value pair table for target_key and return its slot or fallback 5. */
#include <psz_world_fx.h>

s32 FieldChatMap_FindSlotByKey(FieldChatKeyValMap *map_tbl, s32 target_key)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < map_tbl->count; entry_idx++) {
        if (target_key == map_tbl->entries[entry_idx].key)
            return map_tbl->entries[entry_idx].value;
    }
    return FIELD_CHAT_SLOT_FALLBACK;
}
