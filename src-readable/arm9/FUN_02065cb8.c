// FUN_02065cb8 - readable. matched: src/arm9/FUN_02065cb8.c
/* Return the registered interrupt handler or DMA/Timer callback for the lowest set IRQ bit. */
#include <psz_nitro_arm_v2.h>

OSIrqFunction OS_GetIrqFunction(u32 irq_mask)
{
    s32 irq_bit;
    Vu32 *table_slot = g_OSDtcmBase;

    for (irq_bit = 0; irq_bit < OS_IRQ_TABLE_COUNT; irq_bit++, irq_mask >>= 1, table_slot++) {
        if (irq_mask & 1u) {
            if (irq_bit >= OS_IRQ_DMA_FIRST && irq_bit <= OS_IRQ_DMA_LAST)
                return OS_IRQ_FN_FROM_CB(g_OSIrqCallbackTable[irq_bit - OS_IRQ_DMA_FIRST].func);
            if (irq_bit >= OS_IRQ_TIMER_FIRST && irq_bit <= OS_IRQ_TIMER_LAST)
                return OS_IRQ_FN_FROM_CB(g_OSIrqCallbackTable[irq_bit + 1].func);
            return OS_IRQ_FN_FROM_WORD(*table_slot);
        }
    }
    return 0;
}
