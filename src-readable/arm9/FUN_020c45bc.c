// FUN_020c45bc - readable. matched: src/arm9/FUN_020c45bc.c
/* Construct the backup save task manager, initialize CRC32 and slot layout, lock/identify card, and verify header. */
#include "psz_game_v10.h"

G10SaveTask *SaveTask_Create(G10SaveTask *task, int init_param, int backup_type, const void *slot_spec, int slot_count, u32 max_bytes, void (*fail_cb)(int))
{
    u8 hdr_buf[G10_SAVE_HEADER_BYTES];
    u32 layout_offset;
    int hdr_status;

    task->vtable = &G10_SaveVtable;
    task->init_param = init_param;
    task->op_mode = 0;
    task->reserved_0c = 0;
    task->lock_id = G10_SAVE_LOCK_INVALID;
    task->backup_type = backup_type;
    task->reserved_18 = 0;
    task->on_read_fail = fail_cb;
    task->active_slot = -1;
    task->last_result = 0;
    task->retry_limit = 5;
    task->card_ready = 0;
    task->formatted_flag = 0;
    task->slot_table = 0;
    task->reserved_38 = 0;
    task->expected_crc = 0;
    task->reserved_40 = 0;
    task->result_out_ptr = 0;
    task->max_save_bytes = max_bytes;
    task->write_buf = 0;
    task->write_len = 0;
    task->read_buf = 0;
    task->read_len = 0;
    task->reserved_45c = 0;
    G10_SaveTaskSingleton = task;
    G10_MathInitCrc32Table(task->crc_table, G10_CRC32_POLY_REV);
    G10_WifiSyncBarrier(0);
    task->slot_table = G10_WifiAllocRecvBuf((slot_count + 2) << 3);
    layout_offset = G10_SAVE_HEADER_BYTES;
    G10_SaveRegisterLayout(task, G10_SaveHeaderSpec, 2, &layout_offset);
    G10_SaveRegisterLayout(task, slot_spec, slot_count, &layout_offset);
    if (layout_offset > max_bytes) {
        task->op_mode = G10_SAVE_STATE_ERROR;
        task->last_result = G10_SAVE_ERR_OVERFLOW;
        return task;
    }
    task->lock_id = G10_OsGetLockId();
    if (task->lock_id == G10_SAVE_LOCK_INVALID) {
        task->op_mode = G10_SAVE_STATE_ERROR;
        task->last_result = G10_SAVE_ERR_LOCK_FAIL;
        return task;
    }
    G10_CardLockBackup(G10_AS_U16(task->lock_id));
    if (!G10_CardIdentifyBackup(backup_type)) {
        task->op_mode = G10_SAVE_STATE_ERROR;
        task->last_result = G10_CardGetResultCode();
        G10_CardUnlockBackup(G10_AS_U16(task->lock_id));
        if (task->on_read_fail)
            task->on_read_fail(1);
        return task;
    }
    G10_CardUnlockBackup(G10_AS_U16(task->lock_id));
    if (!G10_SaveReadHeaderSync(task, 0, hdr_buf, G10_SAVE_HEADER_BYTES)) {
        task->op_mode = G10_SAVE_STATE_ERROR;
        task->last_result = G10_CardGetResultCode();
        if (task->on_read_fail)
            task->on_read_fail(1);
        return task;
    }
    task->card_ready = 1;
    hdr_status = G10_SaveCheckHeader(task, hdr_buf);
    if (hdr_status != 1 && hdr_status != 2)
        task->formatted_flag = G10_SELECT_BOOL(G10_SaveProbeFormat(0));
    G10_WifiSyncRelease(0);
    return task;
}
