// FUN_020ba678 - readable. matched: src/arm9/FUN_020ba678.c
/* Step an async file-load task: start read when queued, decompress/flush on completion, and teardown. */
#include "psz_upper_v7.h"

#ifdef __cplusplus
extern "C" {
#endif

void AsyncLoadTask_Step(UpperAsyncLoadTask *task)
{
    s32 decomp_ctx[5];
    switch (task->state) {
    case 0:
        if (task->parent->active_task == task)
            AsyncLoadTask_StartRead(task);
        break;
    case 1:
        if (!UPPER7_BIT0_SET(task->busy_flags)) {
            task->state = 2;
            if (task->src_buf) {
                LzDecomp_InitCtx(decomp_ctx);
                LzDecomp_Decompress(decomp_ctx, task->dst_buf, task->src_buf, task->unpacked_size, task->compress_mode);
                DC_FlushRange(UPPER7_TO_VOIDPTR(task->dst_buf), task->unpacked_size);
            }
            if (task->done_cb)
                task->done_cb(task->cb_arg);
            task->on_complete();
            AsyncLoadTask_KickTeardown(task);
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
