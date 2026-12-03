// FUN_0206b994 - readable. matched: src/arm9/FUN_0206b994.c
/* Enters DS sleep mode: runs pre-sleep callbacks, blanks both screens across
 * VBlank ticks, dispatches the sleep command to ARM7, halts, and restores state.
 */
#define FB_SELF_0206B994
#include "psz_arm9_final_b.h"

void PM_GoSleepMode(u32 sources, u32 parameter, u16 additional) {
    u32 saved_interrupts, saved_mask;
    int power_off = 0;
    u32 display0, display1;
    u16 request, saved_enable;
    int old_mode, led_a, led_b;
    FbVu32 frame;

    FbPm_RunCallbackList(FB_PM_PRE_SLEEP_LIST());

    saved_enable = FB_PM_REG_IME;
    FB_PM_REG_IME = 0;
    saved_interrupts = FbOs_DisableInterrupts();
    saved_mask = FbOs_DisableIrqMask(0x3fffff);
    FbOs_SetIrqMask((FbOs_IsCardIrqEnabled() ? 8 : 0) | 0x40000);
    FbOs_RestoreInterrupts(saved_interrupts);
    FB_PM_DISCARD_IME();
    FB_PM_REG_IME = 1;

    if ((sources & 8) && FB_PM_SYS_BOOT_TYPE == 2)
        sources &= ~8u;
    if ((sources & 16) && !FbCard_IsCartridgePresent())
        sources &= ~16u;

    display0 = FB_PM_REG_DISPCNT;
    display1 = FB_PM_REG_SUB_DISPCNT;
    old_mode = FbPm_GetLcdPowerState();
    FbPm_GetLedState(&led_a, &led_b);
    FbPm_SetLcdPowerMode(2, 0);

    frame = FB_PM_SYS_VBLANK_COUNT;
    for (;;) {
        u32 cur_frame = FB_PM_SYS_VBLANK_COUNT;
        if (frame != cur_frame)
            break;
    }

    frame = FB_PM_SYS_VBLANK_COUNT;
    FB_PM_REG_DISPCNT &= ~0x30000u;
    FB_PM_REG_SUB_DISPCNT &= ~0x10000u;
    for (;;) {
        u32 cur_frame = FB_PM_SYS_VBLANK_COUNT;
        if (frame != cur_frame)
            break;
    }

    frame = FB_PM_SYS_VBLANK_COUNT;
    for (;;) {
        u32 cur_frame = FB_PM_SYS_VBLANK_COUNT;
        if (frame != cur_frame)
            break;
    }

    request = FB_U16(sources | (FB_U32(led_a) << 5) | (FB_U32(led_b) << 6));
    while (FbPm_SendSleepCmd(request, FB_U16(parameter | additional))) {}

    FbOs_HaltCpu();
    if ((sources & 8) && (FB_PM_REG_IF & 0x100000))
        power_off = 1;
    if (!power_off) {
        if (old_mode == 1)
            FbPm_RestoreLcdFull(1, 1, 1, 1);
        else
            FbPm_RestoreLcdBasic(1);
        FB_PM_REG_DISPCNT = display0;
        FB_PM_REG_SUB_DISPCNT = display1;
    }

    FbOs_SpinWait(0x708100);
    FbOs_DisableInterrupts();
    FbOs_SetIrqMask(saved_mask);
    FbOs_RestoreInterrupts(saved_interrupts);
    FB_PM_DISCARD_IME();
    FB_PM_REG_IME = saved_enable;

    if (power_off)
        FbPm_ForcePowerOff();
    FbPm_RunCallbackList(FB_PM_POST_SLEEP_LIST());
}
