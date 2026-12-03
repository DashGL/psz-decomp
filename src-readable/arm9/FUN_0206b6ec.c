// FUN_0206b6ec - readable. matched: src/arm9/FUN_0206b6ec.c
/* Translate a PM LED mode enum into a utility command and send it asynchronously to ARM7. */
#include <psz_nitro_arm_v2.h>

u32 PMi_SetLEDAsync(u32 led_mode, PMCallback callback, void *arg)
{
    u32 util_cmd;

    switch (led_mode) {
    case PM_LED_ON_MODE:
        util_cmd = PM_UTIL_LED_ON;
        break;
    case PM_LED_BLINK_HIGH_MODE:
        util_cmd = PM_UTIL_LED_BLINK_HIGH;
        break;
    case PM_LED_BLINK_LOW_MODE:
        util_cmd = PM_UTIL_LED_BLINK_LOW;
        break;
    default:
        util_cmd = 0;
        break;
    }
    if (!util_cmd)
        return PM_RESULT_ERROR;

    return PMi_SendUtilityCommandAsync(util_cmd, callback, arg);
}
