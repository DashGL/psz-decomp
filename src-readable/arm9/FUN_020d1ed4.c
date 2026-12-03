// FUN_020d1ed4 - readable. matched: src/arm9/FUN_020d1ed4.c
/* Store a pair of GPI argument words in static scratch slots 2..3 and return their address. */
#include "psz_upper_v1.h"

void *Gpi_StoreTempPair(u32 first, u32 second)
{
    u32 *slots = g_GpiTempPairBuf;
    slots[2] = first;
    slots[3] = second;
    return slots + 2;
}
