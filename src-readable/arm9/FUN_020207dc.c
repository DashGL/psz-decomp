// FUN_020207dc - readable. matched: src/arm9/FUN_020207dc.c
/* Allocate a VRAM block from a linked free list with default zero alignment. */
#include <psz_nns_arm_v2.h>

s32 NNSi_GfdAllocLnkVram(NnsGfdLnkVramBlock **free_list, NnsGfdLnkVramBlock **node_pool, u32 *out_addr, u32 byte_len)
{
    return NNSi_GfdAllocLnkVramAligned(free_list, node_pool, out_addr, byte_len, 0);
}
