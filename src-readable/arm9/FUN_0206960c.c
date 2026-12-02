// FUN_0206960c - readable. matched: src/arm9/FUN_0206960c.c
/* Enqueue an 8-bit track parameter update at track field offset 9. */
#include <psz_nns_g3d.h>

void SND_SetTrackParam8(u32 player_no, u32 track_bitmask, u32 param_val, u32 unused_arg)
{
    SND_PushTrackParamCmd(player_no, track_bitmask, SND_TRACK_PARAM_8_OFF, param_val, SND_TRACK_PARAM_8_SIZE);
}
