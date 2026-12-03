// FUN_02020e00 - readable. matched: src/arm9/FUN_02020e00.c
/* Allocate a linked-list palette VRAM block and encode its address and size into a key. */
#include "psz_nns_arm_v4.h"

u32 NNS_GfdAllocLnkPlttVram(u32 byte_size, u32 is_4color)
{
    u32 alloc_addr;
    u32 ok;
    u32 aligned_size;

    if (byte_size == 0)
        aligned_size = NNS_GFD_PLTT_MIN_SIZE;
    else
        aligned_size = NNS4_ALIGN_UP_8(byte_size);
    if (aligned_size >= NNS_GFD_PLTT_MAX_SIZE)
        return 0;
    if (is_4color) {
        ok = NNSi_GfdAllocLnkVramAligned(&g_NnsGfdPlttVramFreeHead, &g_NnsGfdPlttVramPoolHead, &alloc_addr, aligned_size, NNS_GFD_PLTT_ALIGN_4COLOR);
        if (alloc_addr + aligned_size > NNS_GFD_PLTT_4COLOR_LIMIT) {
            NNSi_GfdFreeLnkVram(&g_NnsGfdPlttVramFreeHead, &g_NnsGfdPlttVramPoolHead, alloc_addr, aligned_size);
            return 0;
        }
    } else
        ok = NNSi_GfdAllocLnkVramAligned(&g_NnsGfdPlttVramFreeHead, &g_NnsGfdPlttVramPoolHead, &alloc_addr, aligned_size, NNS_GFD_PLTT_ALIGN_DEFAULT);
    if (!ok)
        return 0;
    return NNS4_PACK_PLTT_KEY(alloc_addr, aligned_size);
}
