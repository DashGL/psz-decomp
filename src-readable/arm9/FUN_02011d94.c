// FUN_02011d94 - readable. matched: src/arm9/FUN_02011d94.c
/* Carve an aligned used block out of an NNS_Fnd ExpHeap free block, reinserting any viable leading/trailing remainders. */
#include "psz_arm_tail_v1.h"

u32 NNSi_FndAllocUsedBlock(u32 list_addr, u32 old_block, u32 alloc_addr, u32 size, u16 direction)
{
    At1NnsFndRegion before_reg, after_reg, used_reg;
    u32 prev_block, hdr_addr, block_ptr;

    NNSi_FndGetBlockRegion(&before_reg, old_block);
    after_reg.tail = before_reg.tail;
    hdr_addr = alloc_addr - NNS_FND_EXPHEAP_BLOCK_HDR_SIZE;
    before_reg.tail = hdr_addr;
    after_reg.head = size + alloc_addr;

    prev_block = NNSi_FndRemoveMBlock(list_addr, old_block);

    if (before_reg.tail - before_reg.head < NNS_FND_EXPHEAP_MIN_FREE_SPLIT)
        before_reg.tail = before_reg.head;
    else {
        block_ptr = NNSi_FndInitMBlock(&before_reg, NNS_FND_EXPHEAP_SIG_FREE);
        prev_block = NNSi_FndAppendMBlock(list_addr, block_ptr, prev_block);
    }

    if (after_reg.tail - after_reg.head < NNS_FND_EXPHEAP_MIN_FREE_SPLIT)
        after_reg.head = after_reg.tail;
    else {
        block_ptr = NNSi_FndInitMBlock(&after_reg, NNS_FND_EXPHEAP_SIG_FREE);
        NNSi_FndAppendMBlock(list_addr, block_ptr, prev_block);
    }

    At1_FndFillAllocMemory(list_addr, before_reg.tail, after_reg.head - before_reg.tail);

    used_reg.head = hdr_addr;
    used_reg.tail = after_reg.head;
    block_ptr = NNSi_FndInitMBlock(&used_reg, NNS_FND_EXPHEAP_SIG_USED);

    At1_FndSetBlockDir(block_ptr, direction);
    At1_FndSetBlockAlign(block_ptr, AT1_U16(block_ptr - before_reg.tail));
    At1_FndSetBlockGroup(block_ptr, AT1_FND_HEAP_GROUP_ID(list_addr));

    NNSi_FndAppendMBlock(list_addr + 8, block_ptr, AT1_FND_HEAP_USED_TAIL(list_addr));
    return alloc_addr;
}
