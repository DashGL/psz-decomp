// FUN_020c4fe4 - readable. matched: src/arm9/FUN_020c4fe4.c
/* Overwrite the 8-byte header of save slot_idx with zeroes. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_EraseSlotHeader(SaveCardManager *mgr, s32 slot_idx)
{
    u32 slot_offset = 0;
    u32 slot_size = 0;

    if (SaveCardMgr_GetSlotBounds(mgr, slot_idx, &slot_offset, &slot_size)) {
        SaveSlotHeader zero_hdr;
        zero_hdr.checksum = 0;
        zero_hdr.payload_size = 0;
        return SaveCard_WriteRaw(mgr, slot_offset, &zero_hdr, SAVE_SLOT_HDR_BYTES);
    }
    return 0;
}
