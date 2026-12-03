// FUN_020c5018 - readable. matched: src/arm9/FUN_020c5018.c
/* Construct an async card-copy task, allocate and copy the save slot payload, or mark failure. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

UpperCardCopyTask *CardCopyTask_Ctor(UpperCardCopyTask *task, s32 slot_index, const void *src_payload,
                                     UpperCardDoneCb done_cb, void *parent_node, s32 commit_flag)
{
    s32 slot_bytes;
    TreeNode_BaseCtor(task, parent_node);
    UPPER7_SET_VTABLE(task, g_CardCopyTaskVtable);
    task->slot_index = slot_index;
    task->state = 2;
    task->payload_buf = 0;
    task->result_code = 0;
    task->done_cb = done_cb;
    task->commit_flag = commit_flag;
    slot_bytes = UPPER7_TO_S32(CardSave_GetSlotSize(task->slot_index));
    if (slot_bytes > 0) {
        task->payload_buf = Upper_AllocBytes(UPPER7_TO_U32(slot_bytes));
        if (task->payload_buf) {
            MI_CpuCopyFast(src_payload, task->payload_buf, UPPER7_TO_U32(slot_bytes));
            task->state = 0;
            return task;
        }
    }
    task->on_finish();
    return task;
}

#ifdef __cplusplus
}
#endif
