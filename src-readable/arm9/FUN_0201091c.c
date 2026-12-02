// FUN_0201091c - readable. matched: src/arm9/FUN_0201091c.c
/* Stop an active archive stream player, close its backing source, cancel queued tasks, and free it. */
#include <psz_sdk_arm.h>

void NNSi_SndArcStrmStopAndFree(NnsSndArcStrmPlayer *strm_player)
{
    if (!SDK_ARM_IS_BIT0_SET(strm_player->state.raw))
        return;
    NNSi_SndArcStrmStopStream(strm_player);
    strm_player->close_fn(strm_player);
    NNSi_SndArcStrmRemoveLoadTask(&g_NnsSndArcStrmTaskList, strm_player);
    if (g_NnsSndArcStrmWork.thread_ctx)
        NNSi_SndArcStrmRemoveLoadTask(&g_NnsSndArcStrmWork.thread_ctx->task_list, strm_player);
    NNSi_SndArcStrmFree(strm_player);
}
