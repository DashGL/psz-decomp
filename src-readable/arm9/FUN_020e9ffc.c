// FUN_020e9ffc - readable. matched: src/arm9/FUN_020e9ffc.c
/* Read the NVRAM header at offset 32 and compute the Wi-Fi config base offset. */
#include "psz_upper_v4.h"

u32 DwcConfig_InitNvramOffset(u16 *header_words)
{
    if (!Upper4_DwcNvram_ReadBlock(DWC_NVRAM_HEADER_OFFSET, DWC_NVRAM_HEADER_SIZE, header_words))
        return 0;
    g_DwcNvramState.config_offset = (UPPER4_TO_U32(header_words[0]) << 3) - DWC_NVRAM_CONFIG_BIAS;
    return 1;
}
