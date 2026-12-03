// FUN_02053424 - readable. matched: src/arm9/FUN_02053424.c
/* Clear the active bit in the shared wireless V-Alarm status flag if set. */
#include "psz_nitro_arm_v3.h"

void WMi_ClearSharedVAlarmFlag(void)
{
    Vu16 *flag_reg = HW_WM_VALARM_SHARED_FLAG_PTR;
    u32 cur_val = *flag_reg;
    if (cur_val & WM_VALARM_ACTIVE_BIT)
        *flag_reg = cur_val & ~WM_VALARM_ACTIVE_BIT;
}
