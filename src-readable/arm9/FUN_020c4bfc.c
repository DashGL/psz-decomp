// FUN_020c4bfc - readable. matched: src/arm9/FUN_020c4bfc.c
/* Lock cartridge backup, synchronously read bytes for FLASH or EEPROM media, and record any error. */
#include <psz_engine_v5.h>

s32 CardBackup_ReadSync(SaveMgr *mgr, u32 card_off, u32 dst_addr, u32 byte_len)
{
    s32 transfer_ok = 0;

    mgr->last_error = 0;
    CARD_LockBackup(ENG5_U16_FROM_S32(mgr->lock_id));
    if (ENG5_U8_EQ_BOOL(CARD_GetBackupMediaType(), CARD_MEDIA_FLASH)) {
        transfer_ok = CARD_TransferBackup(card_off, dst_addr, byte_len, 0, 0, 0,
                                          CARD_CMD_READ, CARD_READ_RETRY, 0);
        if (!transfer_ok)
            mgr->last_error = CARD_GetResultCode();
    } else if (ENG5_U8_EQ_BOOL(CARD_GetBackupMediaType(), CARD_MEDIA_EEPROM)) {
        transfer_ok = CARD_TransferBackup(card_off, dst_addr, byte_len, 0, 0, 0,
                                          CARD_CMD_READ, CARD_READ_RETRY, 0);
        if (!transfer_ok)
            mgr->last_error = CARD_GetResultCode();
    }
    CARD_UnlockBackup(ENG5_U16_FROM_S32(mgr->lock_id));
    return transfer_ok;
}
