// FUN_020e9e9c - readable. matched: src/arm9/FUN_020e9e9c.c
/* Read the 768-byte primary Wi-Fi configuration block from NVRAM. */
#include "psz_upper_v4.h"

u32 DwcConfig_ReadPrimaryBlock(void *out_buf)
{
    return Upper4_DwcNvram_ReadBlock(g_DwcNvramStateAlt.config_offset, DWC_NVRAM_PRIMARY_SIZE, out_buf) != 0;
}
