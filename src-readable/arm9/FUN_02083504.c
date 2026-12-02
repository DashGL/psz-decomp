// FUN_02083504 - readable. matched: src/arm9/FUN_02083504.c
/* Push a room candidate value onto the 20-entry stack when space remains. */
#include <psz_gameplay_v2.h>

void RoomCandidateStack_Push(RoomCandidateStack *stack, u32 entry_val)
{
    u32 cur_count = stack->count;
    if (cur_count < ROOM_CAND_LIST_MAX) {
        stack->entries[cur_count] = entry_val;
        stack->count++;
    }
}
