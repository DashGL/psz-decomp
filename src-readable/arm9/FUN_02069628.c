// FUN_02069628 - readable. matched: src/arm9/FUN_02069628.c
/* Enqueue an ARM7 sound command to set mute state on selected sequence tracks. */
#include <psz_nns_g3d.h>

void SND_SetTrackMute(u32 player_no, u32 track_bitmask, u32 mute_flag)
{
    SND_PushCommand(SND_CMD_TRACK_MUTE, player_no, track_bitmask, mute_flag, 0);
}
