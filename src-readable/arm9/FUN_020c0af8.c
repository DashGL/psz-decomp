// FUN_020c0af8 - readable. matched: src/arm9/FUN_020c0af8.c
/* Scan a 64-bit friend-key table from back to front and return the matching slot index. */
#include <psz_engine_v3.h>

s32 FriendKey_FindIndex(u64 key, const u64 *table, s32 count)
{
    if (key) {
        s32 slot_idx;
        for (slot_idx = count - 1; slot_idx >= 0; slot_idx--)
            if (table[slot_idx] == key)
                return slot_idx;
    }
    return -1;
}
