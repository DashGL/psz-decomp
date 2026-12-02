// FUN_0203f878 - readable. matched: src/arm9/FUN_0203f878.c
/* Allocate and initialize the global 40-byte enemy resource cache and store it in g_StageSubMgrV4. */
#include <psz_stage_v4.h>

s32 StageSubMgr_CreateGlobal(void)
{
    void *cache = psz_new(STAGE_ENEMY_CACHE_SIZE);
    if (cache)
        cache = EnemyResourceCache_CtorV4(cache);
    g_StageSubMgrV4 = cache;
    return 1;
}
