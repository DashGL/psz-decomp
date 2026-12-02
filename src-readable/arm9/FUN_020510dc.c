// FUN_020510dc - readable. matched: src/arm9/FUN_020510dc.c
/* Return 1 when the enemy wave entry has not yet been marked taken (bit 0 clear), else 0. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

int EnemyWaveEntry_IsAvailable(EnemyWaveEntry *wave_entry)
{
    int is_taken = GP2_BOOL(wave_entry->flags & ENEMY_POOL_WAVE_FLAG_TAKEN);
    if (!is_taken)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
