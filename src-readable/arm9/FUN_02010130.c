// FUN_02010130 - readable. matched: src/arm9/FUN_02010130.c
/* Initialize the SDAT stream subsystem, task pool, mutex, all 4 stream players, buffers, and worker thread. */
#include "psz_sdk_arm_v4.h"

u32 NNS_SndArcStrmInit(u32 thread_prio, void *snd_heap)
{
    s32 task_idx, player_idx;
    NnsV4SndArcStrmPlayer *player;

    if (g_NnsV4SndArcStrmState[0])
        return NNS_SndArcStrmSetupPlayer(snd_heap);
    g_NnsV4SndArcStrmState[0] = 1;
    NNS_V4_FndInitList(g_NnsV4SndArcStrmTaskList, 0);
    for (task_idx = 0; task_idx < NNS_V4_SND_STRM_TASK_COUNT; task_idx++)
        NNS_V4_FndAppendListObject(g_NnsV4SndArcStrmTaskList,
                                   g_NnsV4SndArcStrmTasks + task_idx * NNS_V4_SND_STRM_TASK_STRIDE);
    NITRO_V4_OsInitMutex(g_NnsV4SndArcStrmMutex);
    g_NnsV4SndArcStrmState[2] = SDK_V4_U32(g_NnsV4SndArcStrmThreadHook);
    for (player_idx = 0; player_idx < NNS_V4_SND_ARC_STRM_PLAYER_NUM; player_idx++) {
        player = &g_NnsV4SndArcStrmPlayers[player_idx];
        player->state_flags &= ~1u;
        NITRO_V4_FsInitFile(SDK_V4_PTR(player->fs_file));
        NNS_V4_SndStrmInit(player);
        player->player_no = player_idx;
        player->num_channels = 0;
        player->buffer = 0;
        player->buf_size = 0;
        player->handle_ptr = 0;
    }
    NNS_SndArcStrmSetupPlayer(snd_heap);
    return NNS_V4_SndArcStrmStartThread(g_NnsV4SndArcStrmThread, thread_prio);
}
