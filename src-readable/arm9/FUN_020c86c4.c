// FUN_020c86c4 - readable. matched: src/arm9/FUN_020c86c4.c
/* Register a named task handler and its GT2 lifecycle callbacks with GameSpy Core. */
#include "psz_upper_v7.h"

s32 GsCore_RegisterTask(const GsCoreTag16 *header_tag, const GsCoreTag16 *task_name, s32 on_shutdown_cb,
                        s32 on_accept_cb, s32 on_closed_cb, s32 on_recv_cb, s32 on_connect_cb, s32 user_param)
{
    GsCoreState *core = GsCore_GetContext();
    GsCoreTaskEntry task_entry;
    if (!core->initialized)
        return GS_CORE_ERR_NOT_INIT;
    if (!header_tag->bytes[0])
        return GS_CORE_ERR_BAD_PARAM;
    if (!task_name->bytes[0])
        return GS_CORE_ERR_BAD_PARAM;
    task_entry.on_accept_cb = on_accept_cb;
    task_entry.on_closed = UPPER7_TO_VOIDPTR(on_closed_cb);
    task_entry.on_shutdown_cb = on_shutdown_cb;
    task_entry.on_recv = UPPER7_TO_VOIDPTR(on_recv_cb);
    task_entry.on_connect_cb = on_connect_cb;
    task_entry.header_tag = *header_tag;
    task_entry.task_name = *task_name;
    task_entry.pending_msgs = GsArray_New(4, 1, 0);
    if (!task_entry.pending_msgs)
        return GS_CORE_ERR_MEM;
    task_entry.user_param = user_param;
    GsArray_Append(core->task_array, &task_entry);
    return GS_CORE_ERR_OK;
}
