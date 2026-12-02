// FUN_020bf138 - readable. matched: src/arm9/FUN_020bf138.c
/* Initialize the 2D collision pool arrays, construct shape objects, and link the hit-node free list. */
#include <psz_engine_v5.h>

Col2dPool *Col2D_PoolInit(Col2dPool *pool)
{
    s32 node_idx;

    ENG5_CLEAR_ARRAY(pool->shape_used, COL2D_POOL_NODE_COUNT);
    ENG5_CLEAR_ARRAY(pool->obj_used, COL2D_POOL_NODE_COUNT);
    crt_construct_array(pool->obj_buf, COL2D_POOL_NODE_COUNT, COL2D_POOL_OBJ_STRIDE,
                        Col2D_ShapeObjCtor, Col2D_ShapeObjDtor);
    MI_CpuFill8(pool->shape_used, 0, COL2D_POOL_NODE_COUNT);
    MI_CpuFill8(pool->shape_buf, 0, COL2D_POOL_SHAPE_BYTES);
    MI_CpuFill8(pool->obj_used, 0, COL2D_POOL_NODE_COUNT);
    MI_CpuFill8(pool->obj_buf, 0, COL2D_POOL_OBJ_BYTES);
    MI_CpuFill8(pool->nodes, 0, COL2D_POOL_NODE_BYTES);
    pool->free_head = pool->nodes;
    for (node_idx = 0; node_idx < COL2D_POOL_NODE_COUNT - 1; node_idx++)
        pool->nodes[node_idx].next = &pool->nodes[node_idx + 1];
    return pool;
}
