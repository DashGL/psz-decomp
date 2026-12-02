// FUN_02069558 - readable. matched: src/arm9/FUN_02069558.c
/* Enqueue an ARM7 sound command to stop a sequence player with an optional fade-out. */
#include <psz_nns_g3d.h>

void SND_StopSeq(u32 player_no, u32 fade_frames)
{
    SND_PushCommand(SND_CMD_STOP_SEQ, player_no, fade_frames, 0, 0);
}
