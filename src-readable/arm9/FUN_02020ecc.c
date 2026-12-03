// FUN_02020ecc - readable. matched: src/arm9/FUN_02020ecc.c
/* Unpack a palette VRAM key and return its region to the palette free list. */
#include <psz_nns_arm_v2.h>

u32 NNS_GfdFreeLnkPlttVram(u32 pltt_key)
{
    return NNS2_BOOL_INV_ENUM(
        NNSi_GfdFreeLnkVram(&g_GfdPlttVramMgr.free_list, &g_GfdPlttNodePool,
                            NNS2_PLTT_KEY_ADDR(pltt_key), NNS2_PLTT_KEY_SIZE(pltt_key)) == 0);
}
