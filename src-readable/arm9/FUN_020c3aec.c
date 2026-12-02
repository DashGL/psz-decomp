// FUN_020c3aec - readable. matched: src/arm9/FUN_020c3aec.c
/* Return the categorized ResourceNodePool singleton, creating it on first use. */
#include <psz_engine_v3.h>

ResourceNodePool *ResNodePool_GetOrCreate(void)
{
    if (!g_ResNodePool)
        ResNodePool_CreateInstance();
    return g_ResNodePool;
}
