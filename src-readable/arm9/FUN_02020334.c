// FUN_02020334 - readable. matched: src/arm9/FUN_02020334.c
/* Execute a main-engine 2D BG extended palette transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferMainBgExtPltt(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(src, dst_addr, byte_len);
    GX_EndLoadBGExtPltt();
}
