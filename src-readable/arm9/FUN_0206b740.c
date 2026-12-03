// FUN_0206b740 - readable. matched: src/arm9/FUN_0206b740.c
/* Synchronously set the DS power LED blink mode via ARM7 PXI. */
#include <psz_nitro_arm_v2.h>

u32 PMi_SetLED(u32 led_mode)
{
    u32 sync_res;
    u32 send_status = PMi_SetLEDAsync(led_mode, PMi_SyncCallback, &sync_res);

    if (send_status)
        return send_status;

    PMi_WaitBusy();
    return sync_res;
}
