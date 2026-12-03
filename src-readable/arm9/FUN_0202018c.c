// FUN_0202018c - readable. matched: src/arm9/FUN_0202018c.c
/* Return the next circular index in the VRAM transfer task queue. */
#include <psz_nns_arm_v2.h>

u16 NNSi_GfdGetNextVramTransferTaskIdx(NnsGfdVramTransferTaskQueue *queue, u32 idx)
{
    return (idx + 1u) % queue->capacity;
}
