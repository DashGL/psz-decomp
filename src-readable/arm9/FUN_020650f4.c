// FUN_020650f4 - readable. matched: src/arm9/FUN_020650f4.c
/* Verify no other DMA channel (0..2) uses a conflicting auto-start timing mode, halting if so. */
#include "psz_nitro_arm_v5.h"

void MIi_CheckAnotherAutoDMA(s32 skip_chan, u32 timing_mode)
{
    s32 chan;
    for (chan = 0; chan < 3; chan++) {
        if (chan != skip_chan) {
            u32 cnt_val = N5_REG_DMA_CNT_STRIDE(chan);
            if (cnt_val & MI_DMA_ENABLE_BIT) {
                u32 chan_mode = cnt_val & MI_DMA_TIMING_MASK;
                if (chan_mode != timing_mode
                    && !(chan_mode == MI_DMA_TIMING_V_BLANK && timing_mode == MI_DMA_TIMING_H_BLANK)
                    && !(chan_mode == MI_DMA_TIMING_H_BLANK && timing_mode == MI_DMA_TIMING_V_BLANK)) {
                    if (chan_mode == MI_DMA_TIMING_DISP || chan_mode == MI_DMA_TIMING_DISP_MMEM
                        || chan_mode == MI_DMA_TIMING_CARD || chan_mode == MI_DMA_TIMING_CARTRIDGE
                        || chan_mode == MI_DMA_TIMING_GXFIFO || chan_mode == MI_DMA_TIMING_V_BLANK
                        || chan_mode == MI_DMA_TIMING_H_BLANK)
                        OS_Terminate();
                }
            }
        }
    }
}
