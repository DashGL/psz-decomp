// FUN_02069538 - readable. matched: src/arm9/FUN_02069538.c
/* Enqueue an ARM7 sound command to start a previously prepared sequence player. */
#include <psz_nns_g3d.h>

void SND_StartPreparedSeq(u32 player_no)
{
    SND_PushCommand(SND_CMD_START_PREPARED_SEQ, player_no, 0, 0, 0);
}
