// FUN_0200eb78 - readable. matched: src/arm9/FUN_0200eb78.c
/* Return the currently active NitroSystem sound archive pointer. */
#include <psz_sdk_arm.h>

NnsSndArc *NNS_SndArcGetCurrent(void)
{
    return g_NnsSndArcCurrent;
}
