// FUN_020c0f50 - readable. matched: src/arm9/FUN_020c0f50.c
/* Return 1 if a matching confirmed buddy entry exists in the 64-slot friend key table. */
#include <psz_engine_v3.h>

s32 FriendRoster_HasBuddyEntry(const void *key_data)
{
    s32 slot_idx;

    if (DWC_IsValidFriendData(key_data) == 1) {
        for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx) {
            const FriendKeyEntry *slot_entry = &g_FriendKeyTable[slot_idx];
            if (DWC_IsValidFriendData(slot_entry) == 1 && DWC_IsEqualFriendData(key_data, slot_entry) == 1 && DWC_IsFriendBuddy(slot_entry) == 1)
                return 1;
        }
    }
    return 0;
}
