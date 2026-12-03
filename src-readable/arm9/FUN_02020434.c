// FUN_02020434 - readable. matched: src/arm9/FUN_02020434.c
/* Execute a sub-engine 2D BG extended palette transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferSubBgExtPltt(const void *src, u32 dst_addr, u32 byte_len)
{
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(src, dst_addr, byte_len);
    GXS_EndLoadBGExtPltt();
}
