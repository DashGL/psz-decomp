// FUN_02053860 - readable. matched: src/arm9/FUN_02053860.c
/* Return the local station's AID while active in MP parent, MP child, or DCF child state. */
#include "psz_nitro_arm_v5.h"

u16 WM_GetAID(void)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    if (WMi_CheckInitialized())
        return 0;
    DC_InvalidateRange(arm9_work->status, 2);
    switch (arm9_work->status->state) {
    case WM_STATE_MP_PARENT:
        DC_InvalidateRange(&arm9_work->status->mp_child_bitmap, 2);
        if (arm9_work->status->mp_child_bitmap == 0)
            return 0;
    case WM_STATE_MP_CHILD:
    case WM_STATE_DCF_CHILD:
        DC_InvalidateRange(&arm9_work->status->aid, 2);
        return arm9_work->status->aid;
    default:
        return 0;
    }
}
