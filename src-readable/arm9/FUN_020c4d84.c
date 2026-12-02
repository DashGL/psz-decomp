// FUN_020c4d84 - readable. matched: src/arm9/FUN_020c4d84.c
/* Populate SaveCardManager.slot_hdr with checksum and payload size and write it to slot_idx. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_WriteSlotHeader(SaveCardManager *mgr, s32 slot_idx, u32 checksum)
{
    u32 slot_offset = 0;
    u32 slot_size = 0;

    if (!SaveCardMgr_GetSlotBounds(mgr, slot_idx, &slot_offset, &slot_size)) {
        mgr->last_error = SAVE_ERR_BAD_SLOT;
        return 0;
    }
    mgr->slot_hdr.checksum = checksum;
    mgr->slot_hdr.payload_size = slot_size - SAVE_SLOT_HDR_BYTES;
    return SaveCard_WriteRaw(mgr, slot_offset, &mgr->slot_hdr, SAVE_SLOT_HDR_BYTES);
}
