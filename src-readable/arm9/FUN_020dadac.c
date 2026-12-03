// FUN_020dadac - readable. matched: src/arm9/FUN_020dadac.c
/* Persist both the 12-byte header and 3352-byte body DWC auto-connect work buffers to NVRAM. */
#include "psz_upper_v3.h"

void DwcAc_SaveWorkBuffers(void)
{
    DwcAc_SaveNvramBlock(DWC_AC_SUBBUF_NETCHECK, g_DwcAcStateTable[2], DWC_AC_SAVE_HEADER_LEN);
    DwcAc_SaveNvramBlock(DWC_AC_SUBBUF_AP_CONFIG, g_DwcAcStateTable[4], DWC_AC_SAVE_BODY_LEN);
}
