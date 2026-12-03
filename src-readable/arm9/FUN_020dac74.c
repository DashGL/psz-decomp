// FUN_020dac74 - readable. matched: src/arm9/FUN_020dac74.c
/* Return the DWC AC sub-buffer pointer corresponding to the lowest matching flag bit. */
#include "psz_upper_v5.h"

void *DwcAc_GetSubBuffer(u32 mask)
{
    if (mask & DWC_AC_SUBBUF_WORK)
        return g_DwcAcSubBuffers[3];
    if (mask & DWC_AC_SUBBUF_SLOT0)
        return g_DwcAcSubBuffers[0];
    if (mask & DWC_AC_SUBBUF_WCM)
        return g_DwcAcSubBuffers[1];
    if (mask & DWC_AC_SUBBUF_SLOT2)
        return g_DwcAcSubBuffers[2];
    if (mask & DWC_AC_SUBBUF_SCAN)
        return g_DwcAcSubBuffers[4];
    return 0;
}
