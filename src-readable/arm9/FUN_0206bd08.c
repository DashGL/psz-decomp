// FUN_0206bd08 - readable. matched: src/arm9/FUN_0206bd08.c
/* Send an asynchronous PXI command to change the DS power LED pattern. */
#include <psz_nitro_arm_v2.h>

u32 PMi_SendLEDPatternCommandAsync(u32 pattern, PMCallback callback, void *arg)
{
    if (!PMi_TryLock())
        return PM_RESULT_BUSY;

    g_PMWorkRef.callback = callback;
    g_PMWorkRef.callback_arg = arg;
    PMi_SendPxiData(PM_PXI_CMD_LED_PATTERN_BASE | (pattern & 0xffu));
    return PM_RESULT_SUCCESS;
}
