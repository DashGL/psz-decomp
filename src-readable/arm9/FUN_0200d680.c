// FUN_0200d680 - readable. matched: src/arm9/FUN_0200d680.c
/* Configure the maximum simultaneous playable sequence count for a sound player slot. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetPlayableSeqCount(u32 player_no, u32 max_seq_count)
{
    g_NnsSndPlayerPlayable[player_no].playable_count = SDK_ARM_U16(max_seq_count);
}
