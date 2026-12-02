// FUN_020c4d50 - readable. matched: src/arm9/FUN_020c4d50.c
/* Read the 8-byte checksum/length header for slot_idx into SaveCardManager.slot_hdr. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_ReadSlotHeader(SaveCardManager *mgr, s32 slot_idx)
{
    u32 slot_offset = 0;
    u32 slot_size = 0;

    if (!SaveCardMgr_GetSlotBounds(mgr, slot_idx, &slot_offset, &slot_size)) {
        mgr->last_error = SAVE_ERR_BAD_SLOT;
        return 0;
    }
    return SaveCard_ReadRaw(mgr, slot_offset, &mgr->slot_hdr, SAVE_SLOT_HDR_BYTES);
}
