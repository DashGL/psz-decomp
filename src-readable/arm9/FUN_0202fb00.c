// FUN_0202fb00 - readable. matched: src/arm9/FUN_0202fb00.c
/* Allocate a free slot from the WCM AP list pool and link it at the tail of the active list. */
#pragma opt_strength_reduction off
#include "psz_nns_arm_v4.h"

WcmApListNode4 *WCMi_AllocApListSlot(void)
{
    WcmWork4 *work = WCMi_GetSystemWork4();
    WcmApListPool4 *pool = work->ap_list_pool;
    WcmApListNode4 *slot = 0;
    u32 buf_size, max_slots, slot_idx;
    WcmApListNode4 *entries;

    if (!pool)
        return slot;
    buf_size = work->ap_list_buf_size;
    if (buf_size <= WCM_AP_LIST_HDR_BYTES)
        return slot;
    max_slots = (buf_size - WCM_AP_LIST_HDR_BYTES) / WCM_AP_LIST_ENTRY_BYTES;
    if (!max_slots)
        return slot;
    if (max_slots <= pool->count)
        return slot;
    slot_idx = 0;
    if (slot_idx < max_slots) {
        entries = pool->entries;
        do {
            slot = &entries[slot_idx];
            if (!slot->state)
                break;
            slot_idx++;
        } while (slot_idx < max_slots);
    }
    if (slot_idx < max_slots) {
        slot->state = 1;
        slot->index = pool->count;
        slot->next = 0;
        slot->prev = pool->tail;
        pool->tail = slot;
        if (slot->prev)
            slot->prev->next = slot;
        else
            pool->head = slot;
        pool->count++;
    }
    return slot;
}
