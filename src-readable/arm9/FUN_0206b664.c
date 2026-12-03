// FUN_0206b664 - readable. matched: src/arm9/FUN_0206b664.c
/* Acquire the PM lock and send an asynchronous PMIC register write command over PXI. */
#include "psz_nitro_arm_v4.h"

u32 PMi_WriteRegisterAsync(u32 reg_addr, u32 reg_val, u32 callback, u32 callback_arg)
{
    if (!PMi_TryLock())
        return PM_RESULT_BUSY;
    g_PmWork.callback = callback;
    g_PmWork.callback_arg = callback_arg;
    PMi_SendPxiData(PM_PXI_WRITE_REG_CMD_BASE | (reg_addr & PM_PXI_BYTE_MASK));
    PMi_SendPxiData(PM_PXI_DATA_PACKET_BASE | (reg_val & PM_PXI_HALF_MASK));
    return PM_RESULT_SUCCESS;
}
