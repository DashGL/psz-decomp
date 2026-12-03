// FUN_02020aa4 - readable. matched: src/arm9/FUN_02020aa4.c
/* Allocate a normal or 4x4-compressed texture VRAM block and return its packed NNSGfdTexKey. */
#include <psz_nns_arm_v2.h>

u32 NNS_GfdAllocLnkTexVram(u32 byte_len, u32 is_4x4)
{
    u32 vram_addr;
    u32 alloc_bytes;
    s32 allocated;

    if (byte_len == 0)
        alloc_bytes = NNS_GFD_TEX_ALLOC_MIN_BYTES;
    else
        alloc_bytes = (byte_len + NNS_GFD_TEX_ALLOC_ALIGN_MASK) & ~NNS_GFD_TEX_ALLOC_ALIGN_MASK;
    if (alloc_bytes >= NNS_GFD_TEX_ALLOC_MAX_BYTES)
        return 0;
    if (is_4x4)
        allocated = NNSi_GfdAllocLnkVram(&g_GfdTex4x4FreeList, &g_GfdTexNodePool, &vram_addr, alloc_bytes);
    else
        allocated = NNSi_GfdAllocLnkVram(&g_GfdTexVramMgr.free_list_normal, &g_GfdTexNodePool, &vram_addr, alloc_bytes);
    if (!allocated)
        return 0;
    return NNS2_PACK_TEX_KEY(vram_addr, alloc_bytes, is_4x4);
}
