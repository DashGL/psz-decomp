// FUN_02012168 - readable. matched: src/arm9/FUN_02012168.c
/* Validate and word-align a buffer, then initialize a NitroSystem expanded heap inside it. */
#include <psz_sdk_arm.h>

void *NNS_FndCreateExpHeapEx(u32 start_addr, u32 total_size, u32 opt_flags)
{
    u32 end_addr = SDK_ARM_ALIGN_DOWN_4(total_size + start_addr);

    start_addr = SDK_ARM_ALIGN_UP_4(start_addr);
    if (start_addr > end_addr || end_addr - start_addr < NNS_FND_EXP_HEAP_MIN_SIZE)
        return 0;
    return NNSi_FndInitExpHeap(start_addr, end_addr, opt_flags);
}
