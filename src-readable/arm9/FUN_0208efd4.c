// FUN_0208efd4 - readable. matched: src/arm9/FUN_0208efd4.c
/* Release a session slot's payload buffer and record entry for a valid slot index in [0..16]. */
#include <psz_net.h>

void SessionSlotTable_ReleaseSlot(SessionSlotPayload **slots, s32 slot_idx)
{
    if (slot_idx < 0)
        return;
    if (slot_idx >= SESSION_SLOT_COUNT)
        return;
    {
        SessionSlotPayload **slot_ptr = &slots[slot_idx];
        SessionSlotPayload *entry = *slot_ptr;
        void *payload;
        SessionSlotPayload *reloaded;

        if (!entry)
            return;
        payload = entry->buf;
        if (payload) {
            if (payload) {
                psz_delete_array(payload);
                slots[slot_idx]->buf = 0;
            }
        }
        reloaded = *slot_ptr;
        if (reloaded) {
            psz_delete(reloaded);
            *slot_ptr = 0;
        }
    }
}
