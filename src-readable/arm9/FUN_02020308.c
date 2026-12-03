// FUN_02020308 - readable. matched: src/arm9/FUN_02020308.c
/* Execute a main-engine 2D OBJ extended palette transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferMainObjExtPltt(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt(src, dst_addr, byte_len);
    GX_EndLoadOBJExtPltt();
}
