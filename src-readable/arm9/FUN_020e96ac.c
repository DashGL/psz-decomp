// FUN_020e96ac - readable. matched: src/arm9/FUN_020e96ac.c
/* Flush queued reliable transport packets with up to 3 retries and free sent nodes. */
#include "psz_upper_v6.h"

s32 DwcTransport_FlushSendQueue(Upper6_SendFlushFn send_fn)
{
    DwcSendQueueNode *walk = g_DwcSendQueue.head;
    DwcSendQueueNode *head_node;
    while (walk) {
        s32 attempt = 0;
        for (; attempt < DWC_TRANSPORT_FLUSH_RETRIES; attempt++) {
            if (send_fn(walk->gt2_conn, walk->payload, walk->size, 1) == 0) {
                g_DwcSendQueue.total_bytes -= walk->size;
                Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, walk->payload, walk->size);
                walk->payload = 0;
                walk->size = 0;
                walk->gt2_conn = 0;
                break;
            }
        }
        if (attempt == DWC_TRANSPORT_FLUSH_RETRIES)
            break;
        walk = walk->next;
    }
    head_node = g_DwcSendQueue.head;
    while (head_node) {
        if (head_node->payload)
            break;
        g_DwcSendQueue.head = head_node->next;
        Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, head_node, 0);
        head_node = g_DwcSendQueue.head;
    }
    if (head_node)
        return 0;
    return 1;
}
