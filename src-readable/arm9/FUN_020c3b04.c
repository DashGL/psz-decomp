// FUN_020c3b04 - readable. matched: src/arm9/FUN_020c3b04.c
/* Allocate and construct the 780-byte ResourceNodePool singleton if absent. */
#include <psz_engine_v3.h>

void ResNodePool_CreateInstance(void)
{
    if (!g_ResNodePool) {
        ResourceNodePool *created = psz_new(RES_POOL_ALLOC_SIZE);
        if (created)
            created = ResNodePool_Ctor(created);
        g_ResNodePool = created;
    }
}
