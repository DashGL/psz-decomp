// FUN_020ea514 - readable. matched: src/arm9/FUN_020ea514.c
/* Read a byte range from NVRAM via PXI channel 4 with data cache invalidation. */
#include "psz_upper_v6.h"

s32 DwcNvram_ReadBlock(s32 nvram_offset, s32 byte_len, void *dst_buf)
{
    Upper6_DcInvalidateRange(dst_buf, byte_len);
    while (Upper6_Pxi_IsCallbackReady(DWC_NVRAM_PXI_CHANNEL, 1) == 0) {}
    Upper6_Pxi_SetFifoRecvCb(DWC_NVRAM_PXI_CHANNEL, Upper6_DwcNvram_PxiCallback);
    for (;;) {
        if (Upper6_DwcNvram_PxiSendCmd(DWC_NVRAM_PXI_CMD_READ, nvram_offset, UPPER6_TO_U16(byte_len), dst_buf) == 1)
            break;
        Upper6_SpinWaitLoops(DWC_NVRAM_SPIN_CYCLES);
    }
    Upper6_DcInvalidateRange(dst_buf, byte_len);
    return 1;
}
