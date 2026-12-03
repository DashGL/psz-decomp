// FUN_02054c4c - readable. matched: src/arm9/FUN_02054c4c.c
/* Tear down an active wireless data-sharing session by clearing its port callback and flags. */
#include "psz_nitro_arm_v3.h"

s32 WMi_EndDataSharing(WMDataSharingInfo *ds_info)
{
    if (!ds_info)
        return WM_ERRCODE_INVALID_PARAM;
    if (!ds_info->state)
        return WM_ERRCODE_ILLEGAL_STATE;
    WM_SetPortCallback(ds_info->port, 0, 0);
    ds_info->state = 0;
    ds_info->send_flag = 0;
    return WM_ERRCODE_SUCCESS;
}
