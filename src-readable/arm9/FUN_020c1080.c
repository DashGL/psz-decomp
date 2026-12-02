// FUN_020c1080 - readable. matched: src/arm9/FUN_020c1080.c
/* Evict the unlocked friend roster entry with the highest rank value and clear its slot. */
#include <psz_engine_v3.h>

s32 FriendRoster_EvictOldestUnlocked(void)
{
    s32 victim_idx = -1;
    s32 highest_rank = -1;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx) {
        if (DWC_IsValidFriendData(&g_FriendKeyTableData[slot_idx]) == 1) {
            FriendRecord *rec = &g_FriendRecordsData[slot_idx];
            if (rec->lock_flag == 0 && highest_rank < rec->rank_order) {
                victim_idx = slot_idx;
                highest_rank = rec->rank_order;
            }
        }
    }
    if (victim_idx != -1) {
        DWC_DeleteBuddyFriendData(&g_FriendKeyTableData[victim_idx]);
        FriendRecord_Clear(&g_FriendRecordsData[victim_idx]);
        return 1;
    }
    return 0;
}
