// FUN_020ea56c - readable. matched: src/arm9/FUN_020ea56c.c
/* Flush source memory and write a block to NVRAM via PXI channel 4. */
#include "psz_upper_v6.h"

void DwcNvram_WriteBlock(s32 nvram_offset, s32 byte_len, const void *src_buf)
{
    while (Upper6_Pxi_IsCallbackReady(DWC_NVRAM_PXI_CHANNEL, 1) == 0) {}
    Upper6_Pxi_SetFifoRecvCb(DWC_NVRAM_PXI_CHANNEL, Upper6_DwcNvram_PxiCallback);
    Upper6_DcStoreRange(UPPER6_TO_VOIDPTR(src_buf), byte_len);
    while (1) {
        if (Upper6_DwcNvram_PxiSendCmd(DWC_NVRAM_PXI_CMD_WRITE, nvram_offset, byte_len, UPPER6_TO_VOIDPTR(src_buf)) == 1)
            break;
        Upper6_SpinWaitLoops(DWC_NVRAM_SPIN_CYCLES);
    }
}
