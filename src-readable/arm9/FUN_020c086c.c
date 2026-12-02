// FUN_020c086c - readable. matched: src/arm9/FUN_020c086c.c
/* Reassign contiguous 1-based rank order values across all valid friend roster entries. */
#include <psz_engine_v3.h>

void FriendRoster_CompactRanks(void)
{
    s8 sorted_ranks[FRIEND_ROSTER_CAPACITY];
    s8 next_rank = 1;
    s32 slot_idx;

    MI_CpuFill8(sorted_ranks, 0, FRIEND_ROSTER_CAPACITY);
    for (;;) {
        s32 lowest_rank = FRIEND_RANK_SENTINEL;
        s32 best_slot = 0;

        for (slot_idx = FRIEND_ROSTER_CAPACITY - 1; slot_idx >= 0; --slot_idx) {
            if (DWC_IsValidFriendData(&g_FriendKeyTableD[slot_idx]) == 1 && sorted_ranks[slot_idx] == 0) {
                s32 cur_rank = g_FriendRecordsD[slot_idx].rank_order;
                if (lowest_rank > cur_rank) {
                    lowest_rank = cur_rank;
                    best_slot = slot_idx;
                }
            }
        }
        if (lowest_rank == FRIEND_RANK_SENTINEL)
            break;
        sorted_ranks[best_slot] = next_rank;
        next_rank = ENG3_RANK_INC(next_rank);
    }
    for (slot_idx = 0; slot_idx < FRIEND_ROSTER_CAPACITY; ++slot_idx)
        if (DWC_IsValidFriendData(&g_FriendKeyTableD[slot_idx]) == 1)
            g_FriendRosterBlockD.records[slot_idx].rank_order = sorted_ranks[slot_idx];
}
