// FUN_020bf0f8 - readable. matched: src/arm9/FUN_020bf0f8.c
/* Destroy all 96 shape objects in the global 2D collision pool and free the pool. */
#include <psz_engine_v4.h>

void Col2DPool_Destroy(void)
{
    Col2DPool *pool = g_Col2DPool;

    if (pool) {
        if (pool) {
            crt_destroy_array(
                pool->obj_records, COL2D_POOL_OBJ_COUNT, COL2D_POOL_OBJ_STRIDE, Col2DShapeObj_Dtor);
            psz_delete(pool);
        }
        g_Col2DPool = 0;
    }
}
