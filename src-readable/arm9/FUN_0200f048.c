// FUN_0200f048 - readable. matched: src/arm9/FUN_0200f048.c
/* Create a NitroSystem sound heap backed by a frame heap inside the caller's memory buffer. */
#include <psz_sdk_arm.h>

NnsSndHeap *NNS_SndHeapCreate(u32 start_addr, u32 total_size)
{
    u32 end_addr = start_addr + total_size;
    u32 aligned_base = SDK_ARM_ALIGN_UP_4(start_addr);
    void *frm_heap;

    if (aligned_base > end_addr)
        return 0;
    total_size = end_addr - aligned_base;
    if (total_size < NNS_SND_HEAP_MIN_SIZE)
        return 0;
    frm_heap = NNS_FndCreateFrmHeapEx(aligned_base + NNS_SND_HEAP_MIN_SIZE,
        total_size - NNS_SND_HEAP_MIN_SIZE, 0);
    if (!frm_heap)
        return 0;
    if (NNSi_SndHeapInit(SDK_ARM_PTR(aligned_base), frm_heap))
        return SDK_ARM_PTR(aligned_base);
    NNS_FndDestroyFrmHeap(frm_heap);
    return 0;
}
