// FUN_020c4aac - readable. matched: src/arm9/FUN_020c4aac.c
/* Checksum, XOR-encrypt in place, write a save slot payload to cartridge backup, and decrypt back. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_WriteSlot(SaveCardManager *mgr, s32 slot_idx, u8 *buf)
{
    u32 card_offset = 0;
    u32 payload_size = 0;
    s32 write_ok;

    if (!SaveCardMgr_ResolveSlotPayload(mgr, slot_idx, &card_offset, &payload_size)) {
        SaveCardErrCallback notify_err = mgr->error_cb;
        if (notify_err)
            notify_err(0);
        return 0;
    }
    if (!SaveCardMgr_WriteSlotHeader(mgr, slot_idx, SaveCard_CalcChecksum(mgr, buf, payload_size)))
        return 0;
    SaveCardMgr_XorCryptBuffer(mgr, buf, buf, payload_size);
    write_ok = SaveCard_WriteRaw(mgr, card_offset, buf, payload_size);
    SaveCardMgr_XorCryptBuffer(mgr, buf, buf, payload_size);
    return write_ok;
}
