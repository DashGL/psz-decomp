// FUN_0200fbbc - readable. matched: src/arm9/FUN_0200fbbc.c
/* Dispose a loaded NNS_SndArc sound bank by unregistering cache entries, invalidating range, and destroying it. */
#include "psz_arm_tail_v1.h"

void NNSi_SndArcDisposeBank(void *base, u32 byte_len, void *heap_addr, void *cb_arg)
{
    NNSi_SndArcDisposeCommon(base, heap_addr, cb_arg);
    SND_InvalidateBankData(base, AT1_ADD_BYTES(base, byte_len));
    SND_DestroyBank(base);
}
