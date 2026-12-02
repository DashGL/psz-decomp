// FUN_0200dc28 - readable. matched: src/arm9/FUN_0200dc28.c
/* Free an internal sequence player by forwarding to the sequence shutdown routine. */
#include <psz_sdk_arm.h>

void NNSi_SndPlayerFreeSeqPlayer(NnsSndSeqPlayer *seq_player)
{
    NNSi_SndPlayerShutdownSeq(seq_player);
}
