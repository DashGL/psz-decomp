// FUN_0200d6a0 - readable. matched: src/arm9/FUN_0200d6a0.c
/* Configure the allocatable hardware channel bitmask for a sound player slot. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetAllocatableChannel(u32 player_no, u32 ch_bit_flag)
{
    g_NnsSndPlayerChMask[player_no].alloc_ch_bitflag = ch_bit_flag;
}
