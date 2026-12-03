// FUN_020c7ef4 - readable. matched: src/arm9/FUN_020c7ef4.c
/* Broadcast a GT2 connection close event to GameSpy Core tasks and remove the connection entry. */
#include "psz_upper_v7.h"

void GsCore_OnGt2Closed(void *gt2_conn, s32 close_reason)
{
    GsCoreState *core = GsCore_GetContext();
    s32 task_count;
    s32 task_idx;
    GsCoreConnEntry conn_key;

    if (UPPER7_TO_U32(close_reason - 2) <= 1)
        close_reason = 2;
    else if (close_reason == 4)
        close_reason = 3;
    task_count = GsArray_GetLength(core->task_array);
    for (task_idx = 0; task_idx < task_count; task_idx++) {
        GsCoreTaskEntry *task = GsArray_Nth(core->task_array, task_idx);
        if (task->on_closed) {
            s32 remote_ip = Gt2_GetRemoteIp(gt2_conn);
            s32 remote_port = Gt2_GetRemotePort(gt2_conn);
            task->on_closed(remote_ip, remote_port, close_reason, task->user_param);
        }
    }
    if (core->default_on_closed) {
        s32 remote_ip = Gt2_GetRemoteIp(gt2_conn);
        s32 remote_port = Gt2_GetRemotePort(gt2_conn);
        core->default_on_closed(remote_ip, remote_port, close_reason, core->default_param);
    }
    conn_key.gt2_conn = UPPER7_TO_S32(gt2_conn);
    {
        s32 conn_idx = GsArray_Search(core->conn_array, &conn_key, UPPER7_FN_TO_VOIDPTR(GsCore_CompareConnHandle), 0, 0);
        if (conn_idx != -1)
            GsArray_FreeAndDeleteAt(core->conn_array, conn_idx);
    }
}
