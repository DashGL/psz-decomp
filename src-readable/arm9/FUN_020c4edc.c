// FUN_020c4edc - readable. matched: src/arm9/FUN_020c4edc.c
/* Return the usable payload byte size of slot_idx, or SAVE_SIZE_INVALID if unavailable. */
#include <psz_engine_v3.h>

u32 SaveCard_GetSlotPayloadSize(s32 slot_idx)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr) {
        u32 slot_offset = 0;
        u32 slot_size = 0;
        if (SaveCardMgr_GetSlotBounds(mgr, slot_idx, &slot_offset, &slot_size))
            return slot_size - SAVE_SLOT_HDR_BYTES;
    }
    return SAVE_SIZE_INVALID;
}
