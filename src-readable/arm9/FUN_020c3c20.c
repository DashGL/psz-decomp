// FUN_020c3c20 - readable. matched: src/arm9/FUN_020c3c20.c
/* Clear a resource pool category, reinitialize all eight nodes, and reset its head pointer. */
#include <psz_engine_v3.h>

void ResNodePool_ResetCategory(ResourceNodePool *pool, u32 category)
{
    s32 slot_idx;
    ResourceNode *cat_nodes;

    ResNodePool_ClearCategory(pool, category);
    slot_idx = 0;
    cat_nodes = pool->categories[category];
    do {
        ResNode_Init(&cat_nodes[slot_idx]);
        slot_idx++;
    } while (slot_idx < RES_POOL_SLOTS_PER_CAT);
    pool->category_heads[category] = cat_nodes;
}
