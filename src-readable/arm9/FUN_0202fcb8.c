// FUN_0202fcb8 - readable. matched: src/arm9/FUN_0202fcb8.c
/* Move an AP list node to the tail of the WCM AP list, assigning a new index if newly inserted. */
#include "psz_nns_arm_v4.h"

void WCMi_TouchApListNode(WcmApListNode4 *node)
{
    WcmWork4 *work = WCMi_GetSystemWork4();
    WcmApListPool4 *pool = work->ap_list_pool;
    WcmApListNode4 *iter;

    if (!node || !pool)
        return;
    if (work->ap_list_buf_size <= WCM_AP_LIST_HDR_BYTES)
        return;
    for (iter = pool->head; iter; iter = iter->next) {
        if (iter == node) {
            if (iter->prev)
                iter->prev->next = iter->next;
            else
                pool->head = iter->next;
            if (iter->next)
                iter->next->prev = iter->prev;
            else
                pool->tail = iter->prev;
            break;
        }
    }
    node->next = 0;
    node->prev = pool->tail;
    pool->tail = node;
    if (node->prev)
        node->prev->next = node;
    else
        pool->head = node;
    if (!iter) {
        node->index = pool->count;
        pool->count++;
    }
}
