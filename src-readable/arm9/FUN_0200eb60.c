// FUN_0200eb60 - readable. matched: src/arm9/FUN_0200eb60.c
/* Set the active current NitroSystem sound archive pointer and return the previous one. */
#include <psz_sdk_arm.h>

NnsSndArc *NNS_SndArcSetCurrent(NnsSndArc *new_arc)
{
    NnsSndArc *prev_arc = g_NnsSndArcCurrentSwap;

    g_NnsSndArcCurrentSwap = new_arc;
    return prev_arc;
}
