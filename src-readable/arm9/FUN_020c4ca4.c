// FUN_020c4ca4 - readable. matched: src/arm9/FUN_020c4ca4.c
/* Lock cartridge backup, synchronously write bytes for FLASH or EEPROM media, and record any error. */
#include <psz_engine_v5.h>

s32 CardBackup_WriteSync(SaveMgr *mgr, u32 card_off, u32 src_addr, u32 byte_len)
{
    s32 transfer_ok = 0;

    mgr->last_error = 0;
    CARD_LockBackup(ENG5_U16_FROM_S32(mgr->lock_id));
    if (ENG5_U8_EQ_BOOL(CARD_GetBackupMediaType(), CARD_MEDIA_FLASH)) {
        transfer_ok = CARD_TransferBackup(src_addr, card_off, byte_len, 0, 0, 0,
                                          CARD_CMD_WRITE_FLASH, CARD_WRITE_RETRY, CARD_WRITE_MODE);
        if (!transfer_ok)
            mgr->last_error = CARD_GetResultCode();
    } else if (ENG5_U8_EQ_BOOL(CARD_GetBackupMediaType(), CARD_MEDIA_EEPROM)) {
        transfer_ok = CARD_TransferBackup(src_addr, card_off, byte_len, 0, 0, 0,
                                          CARD_CMD_WRITE_EEPROM, CARD_WRITE_RETRY, CARD_WRITE_MODE);
        if (!transfer_ok)
            mgr->last_error = CARD_GetResultCode();
    }
    CARD_UnlockBackup(ENG5_U16_FROM_S32(mgr->lock_id));
    return transfer_ok;
}
