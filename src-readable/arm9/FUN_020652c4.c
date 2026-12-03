// FUN_020652c4 - readable. matched: src/arm9/FUN_020652c4.c
/* Send the next chunk (up to 472 bytes) of an asynchronous GX command stream to REG_GXFIFO. */
#include "psz_nitro_arm_v5.h"

void MIi_SendGXCommandAsyncContinue(void)
{
    u32 cur_src;
    u32 chunk_len = g_MiGxDmaState.remaining;
    if (chunk_len == 0)
        return;
    if (chunk_len >= MI_GX_DMA_MAX_CHUNK_BYTES)
        chunk_len = MI_GX_DMA_MAX_CHUNK_BYTES;
    cur_src = g_MiGxDmaState.src_addr;
    g_MiGxDmaState.remaining -= chunk_len;
    g_MiGxDmaState.src_addr = cur_src + chunk_len;
    if (g_MiGxDmaState.remaining == 0) {
        OSi_SetDmaCallback(g_MiGxDmaState.dma_no, N5_FN_PTR(MIi_SendGXCommandAsyncDone), 0);
        MIi_DmaSetParams_src32(g_MiGxDmaState.dma_no, N5_CONST_PTR(cur_src),
                               N5_PTR(N5_REG_GXFIFO_ADDR), MI_DMA_GX_CHUNK_IRQ_CTRL | (chunk_len >> 2));
        OS_ResetRequestIrqMask(OS_IE_GXFIFO);
    } else {
        MIi_DmaSetParams_src32(g_MiGxDmaState.dma_no, N5_CONST_PTR(cur_src),
                               N5_PTR(N5_REG_GXFIFO_ADDR), MI_DMA_GX_CHUNK_CTRL | (chunk_len >> 2));
        OS_ResetRequestIrqMask(OS_IE_GXFIFO);
    }
}
