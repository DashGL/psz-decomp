// FUN_0200fc1c - readable. matched: src/arm9/FUN_0200fc1c.c
/* Dispose an NNS_SndArc wave-archive table entry by unregistering cache entries and destroying the archive. */
#include "psz_arm_tail_v1.h"

void NNS_SndWaveArcTableDispose(void *wave_arc, u32 unused_len, void *heap_addr, void *cb_arg)
{
    NNSi_SndArcDisposeCommon(wave_arc, heap_addr, cb_arg);
    SND_DestroyWaveArc(wave_arc);
}
