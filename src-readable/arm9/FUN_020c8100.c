// FUN_020c8100 - readable. matched: src/arm9/FUN_020c8100.c
/* Dispatch an incoming GT2 event to the first GameSpy Core task handler or the default handler. */
#include "psz_upper_v7.h"

void GsCore_OnGt2Received(void *gt2_conn, s32 event_code)
{
    GsCoreState *core = GsCore_GetContext();
    s32 task_count = GsArray_GetLength(core->task_array);
    s32 task_idx = 0;
    for (; task_idx < task_count; task_idx++) {
        GsCoreTaskEntry *task = GsArray_Nth(core->task_array, task_idx);
        if (task->on_recv) {
            task->on_recv(Gt2_GetRemoteIp(gt2_conn), Gt2_GetRemotePort(gt2_conn), event_code, task->user_param);
            return;
        }
    }
    if (core->default_on_recv)
        core->default_on_recv(Gt2_GetRemoteIp(gt2_conn), Gt2_GetRemotePort(gt2_conn), event_code, core->default_param);
}
