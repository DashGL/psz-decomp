// FUN_0200d5e0 - readable. matched: src/arm9/FUN_0200d5e0.c
/* Clear locked sound-capture channel bits in the NitroSystem sound resource manager. */
#include <psz_sdk_arm.h>

void NNS_SndUnlockCapture(u32 cap_bit_flag)
{
    *g_NnsSndCaptureMask &= ~cap_bit_flag;
}
