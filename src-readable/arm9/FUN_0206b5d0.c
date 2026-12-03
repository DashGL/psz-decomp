// FUN_0206b5d0 - readable. matched: src/arm9/FUN_0206b5d0.c
/* Initiate an asynchronous PMIC register read over PXI and bind its result slot and callback. */
#include <psz_nitro_arm_v2.h>

u32 PMi_ReadRegisterAsync(u32 reg_id, u16 *out_val, PMCallback callback, void *arg)
{
    if (!PMi_TryLock())
        return PM_RESULT_BUSY;

    g_PMWork.callback = callback;
    g_PMWork.callback_arg = arg;
    g_PMRegReadSlots[reg_id].ready = 0;
    g_PMRegReadSlots[reg_id].out_ptr = out_val;
    PMi_SendPxiData(PM_PXI_CMD_READ_REG_BASE | (reg_id & 0xffu));
    return PM_RESULT_SUCCESS;
}
