// FUN_020684c0 - readable. matched: src/arm9/FUN_020684c0.c
/* Handle incoming PXI reset notifications from ARM7, setting the reset flag or terminating on error. */
#include <psz_nitro_arm_v2.h>

void OSi_CommonCallback(int tag, u32 data, int err)
{
    u16 cmd_id = (data & OS_RESET_PXI_CMD_MASK) >> OS_RESET_PXI_CMD_SHIFT;

    if (cmd_id == OS_RESET_PXI_CMD_RESET) {
        g_OSResetState.reset_received = 1;
        return;
    }
    OS_Terminate();
}
