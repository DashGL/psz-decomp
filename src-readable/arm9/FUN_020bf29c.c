// FUN_020bf29c - readable. matched: src/arm9/FUN_020bf29c.c
/* Pop an inactive hit node from the collision pool's free list and mark it active. */
#include <psz_engine_v4.h>

Col2DHitNode *Col2DPool_AllocHitNode(Col2DPool *pool)
{
    Col2DHitNode *head_node = pool->free_hit_head;
    Col2DHitNode *allocated = 0;

    if (head_node) {
        Col2DHitNode *rest = head_node->next;

        allocated = head_node;
        head_node->next = 0;
        head_node->active = 1;
        pool->free_hit_head = rest;
    }
    return allocated;
}
