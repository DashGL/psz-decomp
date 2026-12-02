// FUN_020c0ed0 - readable. matched: src/arm9/FUN_020c0ed0.c
/* Locate an active friend slot by key, backfill a missing 64-bit ID, and update its comment text. */
#include <psz_engine_v5.h>

s32 FriendRoster_UpdateByKey(const FriendKey12 *friend_key, u64 friend_id,
                             const void *comment_text)
{
    s32 slot_idx;

    if (DwcFriendKey_IsValid(friend_key) == 1) {
        for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx) {
            if (DwcFriendKey_IsValid(&g_FriendKeyTable[slot_idx]) == 1 &&
                DwcFriendKey_Equals(friend_key, &g_FriendKeyTable[slot_idx]) == 1) {
                FriendRecord *record = &g_FriendRecordTable[slot_idx];

                if (!record->friend_id && friend_id)
                    record->friend_id = friend_id;
                FriendRecord_SetComment(record, comment_text);
                return 1;
            }
        }
    }
    return 0;
}
