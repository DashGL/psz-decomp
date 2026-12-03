// FUN_020db87c - readable. matched: src/arm9/FUN_020db87c.c
/* Return the DWC AutoConnect unsupported-operation error code (-6). */
#include "psz_upper_v1.h"

s32 DwcAc_ReturnErrUnsupported(void)
{
    return DWC_AC_ERR_UNSUPPORTED;
}
