// FUN_020ea5e4 - readable. matched: src/arm9/FUN_020ea5e4.c
/* Commit pending NVRAM writes over PXI channel 4 command 7. */
#include "psz_upper_v6.h"

s32 DwcNvram_CommitWrite(void)
{
    while (Upper6_Pxi_IsCallbackReady(DWC_NVRAM_PXI_CHANNEL, 1) == 0) {}
    Upper6_Pxi_SetFifoRecvCb(DWC_NVRAM_PXI_CHANNEL, Upper6_DwcNvram_PxiCallback);
    while (1) {
        if (Upper6_DwcNvram_PxiSendCmd(DWC_NVRAM_PXI_CMD_COMMIT, 0, 0, 0) == 1)
            break;
        Upper6_SpinWaitLoops(DWC_NVRAM_SPIN_CYCLES);
    }
    return 1;
}
