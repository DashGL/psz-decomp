// FUN_02056990 - readable. matched: src/arm9/FUN_02056990.c
/* Lock the cartridge ROM subsystem and initiate a synchronous or asynchronous ROM read via DMA or task thread. */
#define FB_SELF_02056990
#include "psz_arm9_final_b.h"

void CARD_ReadRomAsyncCore(u32 dma_channel, int rom_offset, int dst_addr, int byte_len, int callback, int callback_arg, int is_async)
{
    char *dma_state = g_FbCardRomDmaState;
    FbCardRomWork *work = &g_FbCardRomWork;
    int irq_state;

    FbCard_InitCheck();
    irq_state = FbOs_DisableInterrupts();
    while (work->flags & 4)
        FbOs_SleepThread(&work->thread_queue);
    work->flags |= 4;
    work->callback = callback;
    work->callback_arg = callback_arg;
    FbOs_RestoreInterrupts(irq_state);

    work->dma_channel = dma_channel;
    work->dst_addr = dst_addr;
    work->src_offset = rom_offset + g_FbCardRomOffset;
    work->length = byte_len;
    if (dma_channel <= 3)
        FbMi_WaitDma(dma_channel);

    if (FbCard_TryFastDmaRead(dma_state)) {
        if (!is_async)
            FbCard_WaitRomAsync();
    } else if (is_async)
        FbCard_SetTask(FbCard_RomReadTask);
    else {
        work->cur_thread = g_FbOsThreadInfo.current;
        FbCard_RomReadTask(work);
    }
}
