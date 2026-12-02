// FUN_0200de38 - readable. matched: src/arm9/FUN_0200de38.c
/* Force-stop a sequence player, muting fadeout volume first before stopping and shutting down. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerForceStopSeq(NnsSndSeqPlayer *seq_player)
{
    if (seq_player->status == NNS_SND_PLAYER_STATUS_FADEOUT)
        SND_SetPlayerVolume(seq_player->player_no, NNS_SND_PLAYER_MIN_VOLUME_DB);
    SND_StopSeq(seq_player->player_no);
    NNSi_SndPlayerShutdownSeq(seq_player);
}
