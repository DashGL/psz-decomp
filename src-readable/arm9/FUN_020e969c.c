// FUN_020e969c - readable. matched: src/arm9/FUN_020e969c.c
/* Install the GT2 packet dump callback onto the DWC transport layer. */
#include "psz_upper_v1.h"

s32 DwcTransport_InstallGt2Dump(void)
{
    return DwcTransport_SetDumpHandler(Gti2_DumpCallback);
}
