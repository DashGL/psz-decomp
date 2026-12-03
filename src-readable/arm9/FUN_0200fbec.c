// FUN_0200fbec - readable. matched: src/arm9/FUN_0200fbec.c
/* Dispose a loaded NNS_SndArc wave archive by unregistering cache entries, invalidating range, and destroying it. */
#include "psz_arm_tail_v1.h"

void NNSi_SndArcDisposeWaveArc(void *base, u32 byte_len, void *heap_addr, void *cb_arg)
{
    NNSi_SndArcDisposeCommon(base, heap_addr, cb_arg);
    SND_InvalidateWaveData(base, AT1_ADD_BYTES(base, byte_len));
    SND_DestroyWaveArc(base);
}
