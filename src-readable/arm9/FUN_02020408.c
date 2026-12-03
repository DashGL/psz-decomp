// FUN_02020408 - readable. matched: src/arm9/FUN_02020408.c
/* Execute a sub-engine 2D OBJ extended palette transfer to VRAM. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferSubObjExtPltt(const void *src, u32 dst_addr, u32 byte_len)
{
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(src, dst_addr, byte_len);
    GXS_EndLoadOBJExtPltt();
}
