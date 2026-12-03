// FUN_020dcc3c - readable. matched: src/arm9/FUN_020dcc3c.c
/* Return the required byte size (0x1ca0) for the DWC backup memory work buffer. */
#include "psz_upper_v1.h"

u32 DwcBm_GetWorkSize(void)
{
    return DWC_BM_WORK_BUFFER_SIZE;
}
