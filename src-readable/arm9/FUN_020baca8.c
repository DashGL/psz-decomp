// FUN_020baca8 - readable. matched: src/arm9/FUN_020baca8.c
/* Clear member flags, reset all wireless sub-queues and primary queue, and zero tx/rx state. */
#include <psz_engine_v2.h>

void WmSession_ResetQueues(WmSession *session)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < WM_MEMBER_SLOT_COUNT; slot_idx++)
        session->member_flags[slot_idx] = 0;
    for (slot_idx = 0; slot_idx < WM_SUBQUEUE_COUNT; slot_idx++)
        NetRing_Reset(session->sub_queues[slot_idx]);
    NetRing_Reset(session->primary_queue);
    session->tx_state = 0;
    session->rx_state = 0;
}
