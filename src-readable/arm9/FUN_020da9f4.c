// FUN_020da9f4 - readable. matched: src/arm9/FUN_020da9f4.c
/* Return the connected AP type byte from DWC auto-connect status, or 255 if not connected. */
#include "psz_upper_v3.h"

u32 DwcAc_GetApType(void)
{
    u32 ap_type = DWC_AC_AP_TYPE_UNKNOWN;
    u32 cur_status = DwcAc_GetStatus();
    if (cur_status >= DWC_AC_STATUS_MIN_CONNECTED && cur_status <= DWC_AC_STATUS_MAX_CONNECTED) {
        DwcAcStatusInfo *info = g_DwcAcStateTable[3];
        ap_type = info->ap_type;
    }
    return ap_type;
}
