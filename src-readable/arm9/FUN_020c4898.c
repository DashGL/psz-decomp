// FUN_020c4898 - readable. matched: src/arm9/FUN_020c4898.c
/* Validate card readiness and slot bounds, read the slot header, and output payload range. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_ResolveSlotPayload(SaveCardManager *mgr, s32 slot_idx, u32 *out_offset, u32 *out_size)
{
    u32 cur_state = mgr->card_state;

    if (cur_state == SAVE_STATE_UNFORMATTED)
        return 0;
    if (cur_state != SAVE_STATE_READY) {
        mgr->last_error = SAVE_ERR_NOT_READY;
        return 0;
    }
    if (!SaveCardMgr_GetSlotBounds(mgr, slot_idx, out_offset, out_size)) {
        mgr->last_error = SAVE_ERR_BAD_SLOT;
        return 0;
    }
    if (!SaveCardMgr_ReadSlotHeader(mgr, slot_idx))
        return 0;
    *out_offset += SAVE_SLOT_HDR_BYTES;
    *out_size -= SAVE_SLOT_HDR_BYTES;
    return 1;
}
