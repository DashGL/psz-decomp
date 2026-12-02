// FUN_0209685c - readable. matched: src/arm9/FUN_0209685c.c
/* Search a value-key pair table for target_key and return its value or -1. */
#include <psz_world_fx.h>

s32 FieldChatMap_FindValueByKey(FieldChatValKeyMap *map_tbl, s32 target_key)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < map_tbl->count; entry_idx++) {
        if (target_key == map_tbl->entries[entry_idx].key)
            return map_tbl->entries[entry_idx].value;
    }
    return -1;
}
