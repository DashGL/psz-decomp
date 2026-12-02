// FUN_0200e5d8 - readable. matched: src/arm9/FUN_0200e5d8.c
/* Initialize NitroSystem sound capture state globals to inactive. */
#include <psz_sdk_arm.h>

void NNSi_SndCaptureInit(void)
{
    g_NnsSndCaptureWorkA = 0;
    g_NnsSndCaptureWorkB = 0;
}
