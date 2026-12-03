// FUN_0206bbd4 - readable. matched: src/arm9/FUN_0206bbd4.c
/* Power the DS LCD panels on or off with a 7-frame VBlank cooldown, LED pattern, and amp mute. */
#include "psz_nitro_arm_v5.h"

s32 PMi_SetLCDPower(s32 power_on, s32 led_pattern, s32 skip_wait, s32 sync_led)
{
    switch (power_on) {
    case 1:
        if (skip_wait == 0 && N5_HW_VBLANK_COUNT - g_PmWork.lcd_off_vcount <= PM_LCD_COOLDOWN_FRAMES)
            return 0;
        if (led_pattern) {
            if (sync_led)
                PM_SetLEDPattern(led_pattern);
            else
                PM_SetLEDPatternAsync(led_pattern, 0, 0);
        }
        N5_REG_POWCNT1 |= PM_POWCNT1_LCD_BIT;
        PMi_SetAmpGain(g_PmWork.saved_amp_gain);
        break;
    case 0:
        PMi_SetAmpGain(0);
        N5_REG_POWCNT1 &= ~PM_POWCNT1_LCD_BIT;
        g_PmWork.lcd_off_vcount = N5_HW_VBLANK_COUNT;
        if (led_pattern) {
            if (sync_led)
                PM_SetLEDPattern(led_pattern);
            else
                PM_SetLEDPatternAsync(led_pattern, 0, 0);
        }
        break;
    }
    return 1;
}
