// FUN_020c0f9c - readable. matched: src/arm9/FUN_020c0f9c.c
/* Find the slot index matching key_data in the 64-slot friend key table, or -1 if absent. */
#include <psz_engine_v3.h>

s32 FriendRoster_FindEntryIndex(const void *key_data)
{
    if (DWC_IsValidFriendData(key_data) == 1) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; slot_idx++) {
            FriendKeyEntry *slot_entry = &g_FriendKeyTableData[slot_idx];
            if (DWC_IsValidFriendData(slot_entry) == 1 && DWC_IsEqualFriendData(key_data, slot_entry) == 1)
                return slot_idx;
        }
    }
    return -1;
}
