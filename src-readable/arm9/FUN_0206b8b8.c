// FUN_0206b8b8 - readable. matched: src/arm9/FUN_0206b8b8.c
/* Synchronously force the Nintendo DS console to power off via ARM7 PMIC command. */
#include <psz_nitro_arm_v2.h>

u32 PM_ForceToPowerOff(void)
{
    u32 sync_res;
    u32 send_status = PM_ForceToPowerOffAsync(PMi_SyncCallback, &sync_res);

    if (send_status)
        return send_status;

    PMi_WaitBusy();
    return sync_res;
}
