// FUN_020695f0 - readable. matched: src/arm9/FUN_020695f0.c
/* Enqueue a 16-bit track parameter update at track field offset 12. */
#include <psz_nns_g3d.h>

void SND_SetTrackParam16(u32 player_no, u32 track_bitmask, u32 param_val, u32 unused_arg)
{
    SND_PushTrackParamCmd(player_no, track_bitmask, SND_TRACK_PARAM_16_OFF, param_val, SND_TRACK_PARAM_16_SIZE);
}
