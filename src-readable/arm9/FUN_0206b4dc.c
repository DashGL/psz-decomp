// FUN_0206b4dc - readable. matched: src/arm9/FUN_0206b4dc.c
/* Negotiate sleep entry with ARM7 over PXI, power off LCDs, and transmit wake-up trigger config. */
#include <psz_nitro_arm_v2.h>

s32 PM_GoSleepMode(s32 trigger, s32 logic)
{
    if (!PMi_TryLock())
        return PM_RESULT_BUSY;

    g_PMWork.sleep_ack = 0;
    PMi_SendPxiData(PM_PXI_CMD_SLEEP_PRE);
    while (PM_IS_WAITING_SLEEP_ACK(g_PMWork)) {}

    g_PMWork.sleep_ack = 0;
    g_PMWork.wakeup_ack = 0;
    PMi_SetLCDPower(PM_SLEEP_LCD_OFF, PM_SLEEP_LED_BLINK_LOW, PM_NO_SKIP_WAIT, PM_WAIT_SYNC);
    PMi_SendPxiData((trigger & 0xff) | PM_PXI_CMD_SLEEP_TRIGGER_BASE);
    PMi_SendPxiData(NITRO_U16(logic) | PM_PXI_CMD_PARAM_BASE);
    return PM_RESULT_SUCCESS;
}
