// FUN_020c1190 - readable. matched: src/arm9/FUN_020c1190.c
/* Look up a friend record by its 16-bit friend_id, optionally requiring buddy confirmation. */
#include <psz_engine_v3.h>

FriendRecord *FriendRoster_FindByFriendId(u32 friend_id, s32 buddy_only)
{
    s32 slot_idx;

    if (friend_id) {
        for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx) {
            const FriendKeyEntry *slot_entry = &g_FriendKeyTableD[slot_idx];
            if (DWC_IsValidFriendData(slot_entry) != 1)
                continue;
            if (buddy_only && DWC_IsFriendBuddy(slot_entry) != 1)
                continue;
            {
                FriendRecord *rec = &g_FriendRecordsD[slot_idx];
                if (rec->friend_id == friend_id)
                    return rec;
            }
        }
    }
    return 0;
}
