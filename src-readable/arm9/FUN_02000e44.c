// FUN_02000e44 - readable. matched: src/arm9/FUN_02000e44.c
/* Convert the global single-precision NaN constant to double-precision bits. */
#include <psz_sdk_arm_v3.h>

u64 MSL_GetNaNDouble(void)
{
    return MSL_FloatBitsToDoubleBits(g_MslNanF32Bits[0]);
}
