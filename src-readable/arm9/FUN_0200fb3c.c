// FUN_0200fb3c - readable. matched: src/arm9/FUN_0200fb3c.c
/* Sound heap dispose callback that clears a sound archive file address if it still points to the freed buffer. */
#include <psz_sdk_arm.h>

void NNSi_SndArcDisposeCallback(void *mem_addr, NnsSndArc *target_arc, u32 file_id)
{
    NnsSndArc *prev_arc;
    OSIntrMode saved_irq;

    if (!target_arc)
        return;
    saved_irq = OS_DisableInterrupts();
    prev_arc = NNS_SndArcSetCurrent(target_arc);
    if (mem_addr == NNS_SndArcGetFileAddress(file_id))
        NNS_SndArcSetFileAddress(file_id, 0);
    NNS_SndArcSetCurrent(prev_arc);
    OS_RestoreInterrupts(saved_irq);
}
