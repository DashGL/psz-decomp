// FUN_020bf2bc - readable. matched: src/arm9/FUN_020bf2bc.c
/* Mark a collision hit node inactive and push it onto the pool's free list head. */
#include <psz_engine_v5.h>

void Col2D_FreeHitNode(Col2dPool *pool, Col2dHitNode *node)
{
    Col2dHitNode **head_slot;

    node->active = 0;
    head_slot = &pool->free_head;
    if (*head_slot)
        node->next = *head_slot;
    else
        node->next = 0;
    *head_slot = node;
}
