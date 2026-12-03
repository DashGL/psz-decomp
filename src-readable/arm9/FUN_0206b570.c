// FUN_0206b570 - readable. matched: src/arm9/FUN_0206b570.c
/* Acquire the PM lock and send an asynchronous 24-bit PMIC utility command over PXI. */
#include "psz_nitro_arm_v4.h"

u32 PMi_SendUtilityCommandAsync(u32 util_cmd, u32 callback, u32 callback_arg)
{
    if (!PMi_TryLock())
        return PM_RESULT_BUSY;
    g_PmWork.callback = callback;
    g_PmWork.callback_arg = callback_arg;
    PMi_SendPxiData(PM_PXI_UTILITY_CMD_BASE | ((util_cmd >> PM_PXI_HI_SHIFT) & PM_PXI_BYTE_MASK));
    PMi_SendPxiData(PM_PXI_DATA_PACKET_BASE | (util_cmd & PM_PXI_HALF_MASK));
    return PM_RESULT_SUCCESS;
}
