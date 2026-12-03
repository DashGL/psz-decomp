// FUN_0206b768 - readable. matched: src/arm9/FUN_0206b768.c
/* Map LCD target and on/off state to a PM backlight command code and dispatch it asynchronously. */
#include "psz_nitro_arm_v5.h"

u32 PM_SetBackLightAsync(u32 target, u32 enabled, u32 callback, u32 arg)
{
    u32 pm_cmd = 0;
    if (target == PM_TARGET_TOP) {
        if (enabled == 1)
            pm_cmd = PM_CMD_BL_TOP_ON;
        if (enabled == 0)
            pm_cmd = PM_CMD_BL_TOP_OFF;
    } else if (target == PM_TARGET_BOTTOM) {
        if (enabled == 1)
            pm_cmd = PM_CMD_BL_BOTTOM_ON;
        if (enabled == 0)
            pm_cmd = PM_CMD_BL_BOTTOM_OFF;
    } else if (target == PM_TARGET_ALL) {
        if (enabled == 1)
            pm_cmd = PM_CMD_BL_ALL_ON;
        if (enabled == 0)
            pm_cmd = PM_CMD_BL_ALL_OFF;
    }
    if (!pm_cmd)
        return PM_RESULT_INVALID_PARAM;
    return PMi_SendPxiCommand(pm_cmd, callback, arg);
}
