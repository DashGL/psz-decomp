// FUN_02020b34 - readable. matched: src/arm9/FUN_02020b34.c
/* Unpack a texture VRAM key and return its region to the normal or 4x4 free list. */
#include <psz_nns_arm_v2.h>

s32 NNS_GfdFreeLnkTexVram(u32 tex_key)
{
    u32 vram_addr = NNS2_TEX_KEY_ADDR(tex_key);
    u32 byte_len = NNS2_TEX_KEY_SIZE(tex_key);
    u32 is_4x4 = NNS2_TEX_KEY_IS4X4(tex_key);

    if (byte_len) {
        s32 freed;
        if (is_4x4)
            freed = NNSi_GfdFreeLnkVram(&g_GfdTex4x4FreeList, &g_GfdTexNodePool, vram_addr, byte_len);
        else
            freed = NNSi_GfdFreeLnkVram(&g_GfdTexVramMgr.free_list_normal, &g_GfdTexNodePool, vram_addr, byte_len);
        if (freed)
            return NNS_GFD_FREE_OK;
        return NNS_GFD_FREE_ERR_FAILED;
    }
    return NNS_GFD_FREE_ERR_INVALID_KEY;
}
