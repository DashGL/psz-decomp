// FUN_02020204 - readable. matched: src/arm9/FUN_02020204.c
/* Execute a 3D texture palette transfer to VRAM via GX_Begin/Load/EndLoadTexPltt. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferTexPltt(const void *src, u32 dst_addr, u32 byte_len)
{
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(src, dst_addr, byte_len);
    GX_EndLoadTexPltt();
}
