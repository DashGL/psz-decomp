// FUN_02010b68 - readable. matched: src/arm9/FUN_02010b68.c
/* Handle archive stream completion: verify play_id, stop the player, clear state, and free channels. */
#include <psz_sdk_arm_v3.h>

void NNSi_SndArcStrmOnEnd(s32 play_id, s32 status, NnsV3SndArcStrmPlayer *player)
{
    if (play_id != player->play_id)
        return;
    OS_LockMutex(&g_NnsSndArcStrmMutex);
    if (g_NnsSndArcStrmWork.thread)
        OS_LockMutex(g_NnsSndArcStrmWork.thread->mutex);
    NNSi_SndArcStrmStopPlayer(player);
    player->play_id = 0;
    player->mem_buf = 0;
    player->active_byte = 0;
    if (player->strm_id > 0) {
        NNS_SndStrmFreeChannel(player);
        player->strm_id = 0;
    }
    OS_UnlockMutex(&g_NnsSndArcStrmMutex);
    if (g_NnsSndArcStrmWork.thread)
        OS_UnlockMutex(g_NnsSndArcStrmWork.thread->mutex);
}
