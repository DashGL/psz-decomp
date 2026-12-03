// FUN_0206a238 - readable. matched: src/arm9/FUN_0206a238.c
/* Zero status fields and set all player track slots and global variables to -1 in SNDSharedWork. */
#include "psz_nitro_arm_v5.h"

void SND_InitSharedWork(SNDSharedWork *work)
{
    s32 player_idx;
    s32 track_idx;
    work->player_status = 0;
    work->channel_status = 0;
    work->capture_status = 0;
    work->finish_cmd_tag = 0;
    for (player_idx = 0; player_idx < SND_PLAYER_COUNT; player_idx++) {
        work->players[player_idx].active_flag = 0;
        for (track_idx = 0; track_idx < SND_TRACK_COUNT; track_idx++)
            work->players[player_idx].track_no[track_idx] = -1;
    }
    for (player_idx = 0; player_idx < SND_PLAYER_COUNT; player_idx++)
        work->global_vars[player_idx] = -1;
    DC_FlushRange(work, sizeof(*work));
}
