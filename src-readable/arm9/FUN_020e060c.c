// FUN_020e060c - readable. matched: src/arm9/FUN_020e060c.c
/* Reallocate a DWC aligned memory block, preserving bytes up to the smaller size. */
#include "psz_upper_v6.h"

void *DwcMem_ReallocEx(s32 alloc_type, void *old_ptr, u32 old_size, u32 new_size, s32 alignment)
{
    void *new_block = Upper6_DwcMem_AllocEx(alloc_type, new_size, alignment);
    if (new_block == 0)
        return 0;
    if (old_ptr) {
        old_size = Upper6_DwcMem_GetBlockSize(old_ptr);
        if (old_size <= new_size)
            new_size = old_size;
        MI_CpuCopy8(old_ptr, new_block, new_size);
        Upper6_DwcMem_Free(alloc_type, old_ptr, old_size);
    }
    return new_block;
}
