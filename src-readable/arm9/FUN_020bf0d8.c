// FUN_020bf0d8 - readable. matched: src/arm9/FUN_020bf0d8.c
/* Allocate and construct the 16708-byte global 2D collision object/hit-node pool. */
#include <psz_engine_v4.h>

s32 Col2DPool_Create(void)
{
    Col2DPool *pool = psz_new(COL2D_POOL_ALLOC_SIZE);

    if (pool)
        pool = Col2DPool_Ctor(pool);
    g_Col2DPool = pool;
    return 1;
}
