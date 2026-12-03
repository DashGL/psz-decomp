// FUN_0200f404 - readable. matched: src/arm9/FUN_0200f404.c
/* Load an SDAT bank and all its dependent wave archives into a sound heap, returning 1 on success. */
#include "psz_sdk_arm_v4.h"

u32 NNS_SndArcLoadBank(u32 bank_no, u32 snd_heap)
{
    return NNSi_SndArcLoadBankEx(bank_no, NNS_V4_SND_ARC_LOAD_ALL, snd_heap, 1, 0) == 0;
}
