// FUN_02068850 - readable. matched: src/arm9/FUN_02068850.c
/* Register or clear a PXI FIFO receive callback for a tag and update the shared ready bitmap. */
#include <psz_nitro_arm_v2.h>

void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    u32 *ready_words = PXI_CALLBACK_READY_WORDS;

    g_PXIFifoCallbacks[fifotag] = callback;
    if (callback)
        ready_words[PXI_CALLBACK_READY_WORD_IDX] |= (1 << fifotag);
    else
        ready_words[PXI_CALLBACK_READY_WORD_IDX] &= ~(1 << fifotag);

    OS_RestoreInterrupts(prev_irq);
}
