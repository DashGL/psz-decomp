// FUN_0206bcec - readable. matched: src/arm9/FUN_0206bcec.c
/* Return nonzero if LCD power is currently enabled in REG_POWCNT1. */
#include <psz_nitro_arm_v2.h>

s32 PM_GetLCDPower(void)
{
    return NITRO_BOOL(HW_REG_POWCNT1 & PM_LCD_POWER_BIT);
}
