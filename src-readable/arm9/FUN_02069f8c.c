// FUN_02069f8c - readable. matched: src/arm9/FUN_02069f8c.c
/* Register the sound PXI FIFO receive callback and wait until ARM7 sound driver is ready. */
#include <psz_nns_g3d.h>

void SND_CommandInit(void)
{
    PXI_SetFifoRecvCallback(SND_PXI_FIFO_TAG, NNS3D_FN_TO_PTR(SND_PxiRecvCallback));
    if (SND_IsCommandReady() == 0)
        return;
    while (PXI_IsCallbackReady(SND_PXI_FIFO_TAG, MI_PROCESSOR_ARM7) == 0)
        OS_SpinWait(SND_PXI_SPIN_CYCLES);
}
