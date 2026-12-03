// FUN_0206b80c - readable. matched: src/arm9/FUN_0206b80c.c
/* Wait the hardware delay, turn off active backlights and LCD power, and request system power-off. */
#include "psz_nitro_arm_v5.h"

s32 PM_ForceToPowerOffAsync(s32 callback, s32 arg)
{
    OS_SpinWait(PM_POWER_OFF_SPIN_CYCLES);
    if (PM_GetLCDPower() != 1) {
        s32 top_on;
        s32 bottom_on;
        PM_GetBackLight(&top_on, &bottom_on);
        if (top_on)
            PM_SetBackLight(PM_TARGET_TOP, 0);
        if (bottom_on)
            PM_SetBackLight(PM_TARGET_BOTTOM, 0);
        while (!PM_SetLCDPower(1))
            OS_SpinWait(PM_POWER_OFF_SPIN_CYCLES);
    }
    return PMi_SendPxiCommand(PM_CMD_FORCE_POWER_OFF, callback, arg);
}
