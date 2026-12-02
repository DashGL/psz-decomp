// FUN_0203f894 - readable. matched: src/arm9/FUN_0203f894.c
/* Destroy and free the singleton EnemyResourceCache if present. */
#include <psz_enemy.h>

#define g_EnemyResourceCache DAT_02108d5c
extern EnemyResourceCache *DAT_02108d5c;

void EnemyResourceCache_Destroy(void)
{
    EnemyResourceCache *cache = g_EnemyResourceCache;

    if (cache) {
        if (cache) {
            EnemyResourceCache_Dtor(cache);
            psz_delete(cache);
        }
        g_EnemyResourceCache = 0;
    }
}
