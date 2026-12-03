// FUN_0206b7e4 - readable. matched: src/arm9/FUN_0206b7e4.c
/* Synchronously switch the top, bottom, or both DS LCD backlights on or off. */
#include <psz_nitro_arm_v2.h>

u32 PM_SetBackLight(u32 target, u32 sw)
{
    u32 sync_res;
    u32 send_status = PM_SetBackLightAsync(target, sw, PMi_SyncCallback, &sync_res);

    if (send_status)
        return send_status;

    PMi_WaitBusy();
    return sync_res;
}
