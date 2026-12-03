// FUN_02010c04 - readable. matched: src/arm9/FUN_02010c04.c
/* Hardware stream callback: recycle stale queued read tasks if backlogged, enqueue new fill task, wake thread. */
#include "psz_sdk_arm_v4.h"

void NNSi_SndArcStrmCallback(s32 status, s32 num_ch, void **buf_list, s32 buf_len, s32 unused_fmt, void *user_arg)
{
    NnsV4SndArcStrmRefPlayer *player = user_arg;
    NnsV4SndArcStrmTask *task;
    NnsV4SndArcStrmThreadCtx *thread_ctx;
    s32 ch_idx;

    if (player->task_count >= 2) {
        NnsV4SndArcStrmTask *stale;
        s32 clear_ch;
        for (stale = NNS_V4_FndGetNextListObject(g_NnsV4SndArcStrmQueueList, 0);
             stale;
             stale = NNS_V4_FndGetNextListObject(g_NnsV4SndArcStrmQueueList, stale)) {
            if (stale->strm_player == player)
                break;
        }
        for (clear_ch = 0; clear_ch < stale->num_channels; clear_ch++)
            NITRO_V4_MiCpuClear8(stale->buf_list[clear_ch], 0, stale->buf_len);
        NNS_V4_FndRemoveListObject(g_NnsV4SndArcStrmQueueList, stale);
        player->task_count--;
        NNS_V4_SndArcStrmFreeTask(stale);
    }
    task = NNS_V4_SndArcStrmAllocTask();
    task->strm_player = player;
    task->status = status;
    task->num_channels = num_ch;
    for (ch_idx = 0; ch_idx < num_ch; ch_idx++)
        task->buf_list[ch_idx] = buf_list[ch_idx];
    task->buf_len = buf_len;
    thread_ctx = SDK_V4_PTR(g_NnsV4SndArcStrmThread);
    if (!status && g_NnsV4SndArcStrmState[1])
        thread_ctx = SDK_V4_PTR(g_NnsV4SndArcStrmState[1]);
    player->task_count++;
    NNS_V4_FndAppendListObject(thread_ctx->task_list, task);
    NITRO_V4_OsWakeupThread(thread_ctx->thread_queue);
}
