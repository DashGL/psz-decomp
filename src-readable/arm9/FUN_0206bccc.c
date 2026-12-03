// FUN_0206bccc - readable. matched: src/arm9/FUN_0206bccc.c
/* Turn DS LCD power on or off synchronously without altering the LED blink pattern. */
#include <psz_nitro_arm_v2.h>

s32 PM_SetLCDPower(s32 sw)
{
    return PMi_SetLCDPower(PM_LCD_POWER_ARG_SELECT(sw), 0, PM_NO_SKIP_WAIT, PM_WAIT_SYNC);
}
