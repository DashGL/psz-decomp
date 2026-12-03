// FUN_020d7f88 - readable. matched: src/arm9/FUN_020d7f88.c
/* Expire active ServerBrowsing queries older than 2500 ms and fire timeout callbacks. */
#include "psz_upper_v8.h"

void Sb_CheckQueryTimeouts(SbQueryEngine *qe)
{
    u32 cur_time = Gs_CurrentTime();
    if (qe->active_list.head) {
        do {
            if (cur_time <= qe->active_list.head->query_start_or_ping + SB_QUERY_TIMEOUT_MS)
                break;
            qe->active_list.head->state |= SB_FLAG_TIMED_OUT;
            qe->active_list.head->query_start_or_ping = SB_QUERY_TIMEOUT_MS;
            qe->active_list.head->state &= SB_FLAG_CLEAR_TIMEOUT_BITS;
            qe->list_callback(qe, 1, qe->active_list.head, qe->instance);
            Sb_QueryQueuePop(&qe->active_list.head);
        } while (qe->active_list.head);
    }
}
