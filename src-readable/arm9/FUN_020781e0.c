// FUN_020781e0 - readable. matched: src/arm9/FUN_020781e0.c
/* Set a quest spawn point's position and yaw angle and mark the spawn point valid. */
#include <psz_gameplay_v3.h>

void QuestSpawnPoint_SetTransform(QuestSpawnPoint *spawn, VecFx32 *pos, u32 yaw)
{
    spawn->pos = *pos;
    spawn->yaw = yaw;
    spawn->flags |= QUEST_SPAWN_FLAG_VALID;
}
