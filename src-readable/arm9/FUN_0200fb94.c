// FUN_0200fb94 - readable. matched: src/arm9/FUN_0200fb94.c
/* Append a block descriptor to the heap list and commit the [base, base + size) memory span. */
#include "psz_arm9_final_a.h"

void FaHeap_InsertAndCloseRange(u32 block_base, u32 block_size, u32 flags, u32 align_mode)
{
    FaHeap_AppendRange(block_base, flags, align_mode);
    FaHeap_CommitRange(block_base, block_base + block_size);
}
