// FUN_02020230 - readable. matched: src/arm9/FUN_02020230.c
/* Execute a 3D clear-image color buffer transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferClearImageColor(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadClearImageRaw(src, dst_addr);
    GX_LoadClearImageColor(src, byte_len);
    GX_EndLoadClearImage();
}
