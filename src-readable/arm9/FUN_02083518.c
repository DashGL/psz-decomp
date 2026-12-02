// FUN_02083518 - readable. matched: src/arm9/FUN_02083518.c
/* Pop and return the last entry from a RoomCandidateList, clearing its slot, or return 0 if empty. */
#include <psz_gameplay_v3.h>

u32 RoomCandidateList_Pop(RoomCandidateList *list)
{
    u32 remaining = list->count;
    if (remaining) {
        u32 popped;
        remaining--;
        list->count = remaining;
        popped = list->items[remaining];
        list->items[remaining] = 0;
        return popped;
    }
    return 0;
}
