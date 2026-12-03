// FUN_02010504 - readable. matched: src/arm9/FUN_02010504.c
/* Allocate or preempt a sound archive stream player slot by priority and attach it to handle. */
#include <psz_sdk_arm_v3.h>

NnsV3SndArcStrmPlayer *NNSi_SndArcStrmAllocPlayer(NnsV3SndArcStrmPlayer **handle, s32 player_no, s32 prio)
{
    NnsV3SndArcStrmPlayer *player;

    if (*handle)
        NNS_SndArcStrmStopByHandle(handle);
    player = &g_NnsSndArcStrmPlayers[player_no];
    if (!player->play_id)
        return 0;
    if (player->active_flag) {
        if (prio < player->priority)
            return 0;
        NNSi_SndArcStrmStopPlayer(player);
    }
    player->priority = prio;
    player->active_flag = 1;
    player->handle = handle;
    *handle = player;
    return player;
}
