// FUN_020c3b28 - readable. matched: src/arm9/FUN_020c3b28.c
/* Clear all categories in the ResourceNodePool singleton and free the instance. */
#include <psz_engine_v3.h>

void ResNodePool_DestroyInstance(void)
{
    ResourceNodePool *pool = g_ResNodePool;

    if (pool) {
        ENG3_DESTROY_RES_POOL(pool);
        g_ResNodePool = 0;
    }
}
