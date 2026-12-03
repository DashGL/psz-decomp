// FUN_0206b63c - readable. matched: src/arm9/FUN_0206b63c.c
/* Synchronously read a PMIC register value via ARM7 PXI. */
#include <psz_nitro_arm_v2.h>

u32 PMi_ReadRegister(u32 reg_id, u16 *out_val)
{
    u32 sync_res;
    u32 send_status = PMi_ReadRegisterAsync(reg_id, out_val, PMi_SyncCallback, &sync_res);

    if (send_status)
        return send_status;

    PMi_WaitBusy();
    return sync_res;
}
