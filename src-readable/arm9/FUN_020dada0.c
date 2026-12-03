// FUN_020dada0 - readable. matched: src/arm9/FUN_020dada0.c
/* Remap DWC auto-connect AP indices greater than 2 down by subtracting 3 (truncated to 8 bits). */
#include "psz_upper_v3.h"

u32 DwcAc_MapApIndex(u32 ap_index)
{
    if (ap_index > DWC_AC_AP_INDEX_DIRECT_MAX)
        ap_index = UPPER_TO_U8(ap_index - DWC_AC_AP_INDEX_OFFSET);
    return ap_index;
}
