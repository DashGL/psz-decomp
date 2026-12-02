// FUN_020c4a0c - readable. matched: src/arm9/FUN_020c4a0c.c
/* Read a save slot from cartridge backup, decrypt it, and verify its checksum. */
#include <psz_engine_v5.h>

s32 SaveMgr_ReadAndVerifySlot(SaveMgr *mgr, s32 slot_id, void *dst_buf)
{
    s32 card_off = 0;
    u32 byte_len = 0;
    s32 computed_crc;

    if (!SaveMgr_ResolveSlotRange(mgr, slot_id, &card_off, &byte_len)) {
        SaveErrCallback err_cb = mgr->err_callback;

        if (err_cb)
            err_cb(1);
        return 0;
    }
    byte_len >>= mgr->size_shift;
    if (!CardBackup_ReadSync(mgr, card_off, ENG5_PTR_TO_U32(dst_buf), byte_len))
        return 0;
    SaveMgr_DecryptBuffer(mgr, dst_buf, dst_buf, byte_len);
    computed_crc = SaveMgr_ComputeChecksum(mgr, dst_buf, byte_len);
    if (!mgr->size_shift && mgr->expected_crc != computed_crc) {
        mgr->last_error = SAVE_ERR_CHECKSUM_MISMATCH;
        return 0;
    }
    return 1;
}
