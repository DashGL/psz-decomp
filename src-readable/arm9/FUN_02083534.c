// FUN_02083534 - readable. matched: src/arm9/FUN_02083534.c
/* Return the RoomCandidate at slot_idx when slot_idx < list->count, else null. */
#include <psz_save.h>

RoomCandidate *RoomList_GetEntry(RoomCandidateList *list, u32 slot_idx)
{
    if (slot_idx < list->count)
        return list->entries[slot_idx];
    return 0;
}
