// FUN_020e9730 - readable. matched: src/arm9/FUN_020e9730.c
/* Allocate and append a reliable payload node to the transport send queue within 32KB cap. */
#include "psz_upper_v6.h"

s32 DwcTransport_EnqueueSend(s32 gt2_conn, const void *payload, s32 byte_len)
{
    DwcSendQueueNode **tail_link = &g_DwcSendQueueHeadPtr;
    if (g_DwcSendQueue.total_bytes + byte_len > DWC_TRANSPORT_SEND_QUEUE_CAP)
        return 0;
    if (g_DwcSendQueue.head) {
        DwcSendQueueNode *walk = g_DwcSendQueue.head;
        do {
            tail_link = &walk->next;
            walk = walk->next;
        } while (walk);
    }
    *tail_link = Upper6_DwcMem_Alloc(DWC_MEM_TYPE_MATCH, DWC_TRANSPORT_SEND_NODE_SIZE);
    if (*tail_link == 0)
        return 0;
    (*tail_link)->payload = Upper6_DwcMem_Alloc(DWC_MEM_TYPE_MATCH, byte_len);
    if ((*tail_link)->payload == 0) {
        Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, *tail_link, DWC_TRANSPORT_SEND_NODE_SIZE);
        *tail_link = 0;
        return 0;
    }
    (*tail_link)->gt2_conn = gt2_conn;
    (*tail_link)->size = byte_len;
    (*tail_link)->next = 0;
    MI_CpuCopy8(payload, (*tail_link)->payload, byte_len);
    g_DwcSendQueue.total_bytes += byte_len;
    return 1;
}
