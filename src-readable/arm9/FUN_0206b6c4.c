// FUN_0206b6c4 - readable. matched: src/arm9/FUN_0206b6c4.c
/* Synchronously write a value to a PMIC register via ARM7 PXI. */
#include <psz_nitro_arm_v2.h>

u32 PMi_WriteRegister(u32 reg_id, u32 value)
{
    u32 sync_res;
    u32 send_status = PMi_WriteRegisterAsync(reg_id, value, PMi_SyncCallback, &sync_res);

    if (send_status)
        return send_status;

    PMi_WaitBusy();
    return sync_res;
}
