// FUN_02083590 - readable. matched: src/arm9/FUN_02083590.c
/* Shuffle all entries of a RoomCandidateList in place when it contains more than one element. */
#include <psz_gameplay_v3.h>

void RoomCandidateList_Shuffle(RoomCandidateList *list)
{
    u32 idx;
    u32 total;
    if (list->count > 1) {
        for (idx = 0; idx < (total = list->count); idx++) {
            u32 swap_idx = Gp3_QuestRngNextMod(Gp3_QuestRngGetInstance(), total);
            u32 saved = list->items[idx];
            list->items[idx] = list->items[swap_idx];
            list->items[swap_idx] = saved;
        }
    }
}
