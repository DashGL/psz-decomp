// FUN_020ea130 - readable. matched: src/arm9/FUN_020ea130.c
/* Copy 14 bytes from the caller buffer into the static DWC configuration buffer. */
#include "psz_upper_v1.h"

void DwcConfig_CopyToStaticBuf(const void *src)
{
    MI_CpuCopy8(src, UPPER_ADDR_PTR(DWC_STATIC_CONFIG_ADDR), DWC_STATIC_CONFIG_SIZE);
}
