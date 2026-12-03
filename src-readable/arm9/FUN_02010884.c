// FUN_02010884 - readable. matched: src/arm9/FUN_02010884.c
/* Lock stream mutexes, stop and cancel an active archive stream player, and release it. */
#include <psz_sdk_arm_v3.h>

void NNSi_SndArcStrmStopPlayer(NnsV3SndArcStrmPlayer *player)
{
    OS_LockMutex(&g_NnsSndArcStrmMutex);
    if (g_NnsSndArcStrmWork.thread)
        OS_LockMutex(g_NnsSndArcStrmWork.thread->mutex);
    if (NNS_V3_STRM_PLAYER_IS_STARTED(player))
        NNS_SndStrmStopAsync(player);
    if (NNS_V3_STRM_PLAYER_IS_ACTIVE(player))
        player->cancel_cb(player);
    NNSi_SndArcStrmReleasePlayer(player);
    OS_UnlockMutex(&g_NnsSndArcStrmMutex);
    if (g_NnsSndArcStrmWork.thread)
        OS_UnlockMutex(g_NnsSndArcStrmWork.thread->mutex);
}
