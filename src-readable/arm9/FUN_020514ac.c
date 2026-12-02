// FUN_020514ac - readable. matched: src/arm9/FUN_020514ac.c
/* Return 1 when the enemy spawn entry has not yet been marked taken (bit 0 clear), else 0. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

int EnemySpawnEntry_IsAvailable(EnemySpawnEntry *spawn_entry)
{
    int is_taken = GP2_BOOL(spawn_entry->flags & ENEMY_POOL_SPAWN_FLAG_TAKEN);
    if (!is_taken)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
