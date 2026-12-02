// FUN_020718f8 - readable. matched: src/arm9/FUN_020718f8.c
/* Ensure the global FieldNodePool is allocated and constructed, then refresh it for the current area. */
#include <psz_gameplay_v3.h>

void FieldNodePool_EnsureAndRefresh(void)
{
    if (!g_FieldNodePool) {
        FieldNodePool *pool = psz_new(sizeof(FieldNodePool));
        if (pool)
            pool = FieldNodePool_Ctor(pool);
        g_FieldNodePool = pool;
    }
    FieldNodePool_RefreshArea(g_FieldNodePool);
}
