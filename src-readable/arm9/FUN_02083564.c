// FUN_02083564 - readable. matched: src/arm9/FUN_02083564.c
/* Find the non-null RoomCandidate with the lowest signed priority below 10. */
#include <psz_save.h>

RoomCandidate *RoomList_FindBestPriority(RoomCandidateList *list)
{
    RoomCandidate *chosen = 0;
    s32 lowest_prio = ROOM_PRIORITY_LIMIT;
    u32 idx = 0;

    for (; idx < list->count; idx++) {
        RoomCandidate *cand = list->entries[idx];

        if (cand && cand->priority < lowest_prio) {
            chosen = cand;
            lowest_prio = cand->priority;
        }
    }
    return chosen;
}
