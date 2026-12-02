// FUN_020698c0 - readable. matched: src/arm9/FUN_020698c0.c
/* Enqueue an ARM7 track parameter command with byte width packed into the high byte of arg0. */
#include <psz_nns_g3d.h>

void SND_PushTrackParamCmd(u32 player_no, u32 track_bitmask, u32 field_offset, u32 field_val, u32 field_size)
{
    SND_PushCommand(SND_CMD_TRACK_PARAM, player_no | (field_size << 24), track_bitmask, field_offset, field_val);
}
