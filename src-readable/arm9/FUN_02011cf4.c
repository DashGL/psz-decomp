// FUN_02011cf4 - readable. matched: src/arm9/FUN_02011cf4.c
/* Initialize an expanded-heap memory block header covering the specified memory region. */
#include <psz_sdk_arm.h>

NnsFndExpMBlock *NNSi_FndExpHeapInitMBlock(const NnsFndMemRegion *mem_region, u32 sig_tag)
{
    NnsFndExpMBlock *mblock = SDK_ARM_PTR(mem_region->start);

    mblock->signature = SDK_ARM_U16(sig_tag);
    mblock->attribute = 0;
    mblock->size = mem_region->end - SDK_ARM_U32(mblock + 1);
    mblock->prev = 0;
    mblock->next = 0;
    return mblock;
}
