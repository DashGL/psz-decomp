// FUN_0200dcd0 - readable. matched: src/arm9/FUN_0200dcd0.c
/* Toggle hardware pause state on a sequence player when its pause flag changes. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerPause(NnsSndSeqPlayer *seq_player, u8 pause_flag)
{
    if (!seq_player || pause_flag == seq_player->pause_flag)
        return;
    SND_PauseSeq(seq_player->player_no, pause_flag);
    seq_player->pause_flag = pause_flag;
}
