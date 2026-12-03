// FUN_020201d8 - readable. matched: src/arm9/FUN_020201d8.c
/* Execute a 3D texture image transfer to VRAM via GX_Begin/Load/EndLoadTex. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferTex(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadTex();
    GX_LoadTex(src, dst_addr, byte_len);
    GX_EndLoadTex();
}
