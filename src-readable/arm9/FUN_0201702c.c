// FUN_0201702c - readable. matched: src/arm9/FUN_0201702c.c
/* Map a hardware OAM shape and size pair to its packed NitroSystem OAM size code. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G2dGetOamSizeCode(const NnsV2G2dOamSizeKey *size_key)
{
    return g_NnsG2dOamSizeTable[size_key->shape][size_key->size];
}
