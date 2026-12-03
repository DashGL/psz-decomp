// FUN_020ea028 - readable. matched: src/arm9/FUN_020ea028.c
/* Read the 1024-byte extended Wi-Fi configuration block from NVRAM. */
#include "psz_upper_v4.h"

u32 DwcConfig_ReadExtendedBlock(void *out_buf)
{
    return Upper4_DwcNvram_ReadBlock(g_DwcNvramStateAlt.config_offset, DWC_NVRAM_EXTENDED_SIZE, out_buf) != 0;
}
