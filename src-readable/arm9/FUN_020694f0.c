// FUN_020694f0 - readable. matched: src/arm9/FUN_020694f0.c
/* Enqueue an ARM7 sound command to start playback on a sequence player. */
#include <psz_nns_g3d.h>

void SND_StartSeq(u32 player_no)
{
    SND_PushCommand(SND_CMD_START_SEQ, player_no, 0, 0, 0);
}
