// FUN_02012410 - readable. matched: src/arm9/FUN_02012410.c
/* Validate and word-align a buffer, then initialize a NitroSystem frame heap inside it. */
#include <psz_sdk_arm.h>

void *NNS_FndCreateFrmHeapEx(u32 start_addr, u32 total_size, u32 opt_flags)
{
    u32 end_addr = SDK_ARM_ALIGN_DOWN_4(total_size + start_addr);

    start_addr = SDK_ARM_ALIGN_UP_4(start_addr);
    if (start_addr > end_addr || end_addr - start_addr < NNS_FND_FRM_HEAP_MIN_SIZE)
        return 0;
    return NNSi_FndInitFrmHeap(start_addr, end_addr, opt_flags);
}
