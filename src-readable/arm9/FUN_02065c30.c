// FUN_02065c30 - readable. matched: src/arm9/FUN_02065c30.c
/* Register an IRQ handler for every set bit in intr_bit, routing DMA and Timer bits via callback slots. */
#include "psz_nitro_arm_v5.h"

void OS_SetIrqFunction(u32 intr_bit, u32 function)
{
    s32 bit_idx;
    OSIrqCallbackInfo *cb_info;
    for (bit_idx = 0; bit_idx < OS_IRQ_TABLE_MAX; bit_idx++) {
        if (intr_bit & 1) {
            cb_info = 0;
            if (bit_idx >= OS_IRQ_DMA0_BIT && bit_idx <= OS_IRQ_DMA3_BIT)
                cb_info = &g_OsIrqCallbackInfo[bit_idx - OS_IRQ_DMA0_BIT];
            else if (bit_idx >= OS_IRQ_TIMER0_BIT && bit_idx <= OS_IRQ_TIMER3_BIT)
                cb_info = &g_OsIrqCallbackInfo[bit_idx + 1];
            else
                g_OsIrqTable[bit_idx] = function;
            if (cb_info) {
                cb_info->func = function;
                cb_info->arg = 0;
                cb_info->enable = 1;
            }
        }
        intr_bit >>= 1;
    }
}
