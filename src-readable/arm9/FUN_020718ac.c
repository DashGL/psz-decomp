// FUN_020718ac - readable. matched: src/arm9/FUN_020718ac.c
/* Initialize all 20 field node pool slots, reset pool counters, and register the global instance. */
#include <psz_gameplay_v3.h>

FieldNodePool *FieldNodePool_Ctor(FieldNodePool *pool)
{
    FieldNodeSlot *cur = pool->slots;
    FieldNodeSlot *end = pool->slots + FIELD_NODE_POOL_COUNT;
    do {
        Gp3_FieldNodeInit(cur);
        cur++;
    } while (cur < end);
    pool->area_id = FIELD_NODE_AREA_NONE;
    pool->active_count = 0;
    g_FieldNodePool = pool;
    return pool;
}
