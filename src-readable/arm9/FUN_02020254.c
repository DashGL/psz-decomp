// FUN_02020254 - readable. matched: src/arm9/FUN_02020254.c
/* Execute a 3D clear-image depth buffer transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferClearImageDepth(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadClearImageRaw(src, dst_addr);
    GX_LoadClearImageDepth(src, byte_len);
    GX_EndLoadClearImage();
}
