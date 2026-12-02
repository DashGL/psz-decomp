// FUN_020834f0 - readable. matched: src/arm9/FUN_020834f0.c
/* Clear all 20 RoomCandidateList slots and reset its entry count to zero. */
#include <psz_save.h>

RoomCandidateList *RoomList_Init(RoomCandidateList *list)
{
    s32 idx;

    list->count = 0;
    for (idx = 0; idx < ROOM_LIST_CAPACITY; idx++)
        list->entries[idx] = 0;
    return list;
}
