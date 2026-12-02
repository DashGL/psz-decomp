// FUN_02083544 - readable. matched: src/arm9/FUN_02083544.c
/* Pick a uniformly random entry from a non-empty RoomCandidateList using the quest RNG. */
#include <psz_gameplay_v3.h>

u32 RoomCandidateList_PickRandom(RoomCandidateList *list)
{
    u32 total = list->count;
    if (total)
        return list->items[Gp3_QuestRngNextMod(Gp3_QuestRngGetInstance(), total)];
    return 0;
}
