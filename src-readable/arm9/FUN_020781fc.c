// FUN_020781fc - readable. matched: src/arm9/FUN_020781fc.c
/* Return a pointer to the quest spawn point position when its valid bit is set, else null. */
#include <psz_gameplay_v2.h>

VecFx32 *QuestSpawnPoint_GetPos(QuestSpawnPoint *spawn_pt)
{
    if (spawn_pt->flags & QUEST_SPAWN_FLAG_VALID)
        return &spawn_pt->pos;
    return 0;
}
