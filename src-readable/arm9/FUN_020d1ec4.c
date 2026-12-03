// FUN_020d1ec4 - readable. matched: src/arm9/FUN_020d1ec4.c
/* Store a temporary GPI argument word in static scratch storage and return its address. */
#include "psz_upper_v1.h"

void *Gpi_StoreTempArg(u32 value)
{
    g_GpiTempArgVal = value;
    return g_GpiTempArgBuf;
}
