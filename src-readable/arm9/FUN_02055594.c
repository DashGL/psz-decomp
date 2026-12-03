// FUN_02055594 - readable. matched: src/arm9/FUN_02055594.c
/* End a Wireless Manager data-sharing session via the internal teardown helper. */
#include "psz_nitro_arm_v3.h"

s32 WM_EndDataSharing(WMDataSharingInfo *ds_info)
{
    return WMi_EndDataSharing(ds_info);
}
