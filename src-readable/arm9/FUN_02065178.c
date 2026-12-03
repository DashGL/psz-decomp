// FUN_02065178 - readable. matched: src/arm9/FUN_02065178.c
/* Validate that a DMA0 transfer neither starts nor ends in forbidden MMIO or GBA ROM memory. */
#include "psz_nitro_arm_v4.h"

void MIi_CheckDma0SourceAddress(u32 channel, u32 src_addr, u32 count, u32 src_dir)
{
    if (channel)
        return;
    {
        u32 start_bank = src_addr & MI_DMA_ADDR_BANK_MASK;
        u32 end_bank;
        switch (src_dir) {
        case MI_DMA_SRC_INC:
            src_addr += count;
            break;
        case MI_DMA_SRC_DEC:
            src_addr -= count;
            break;
        }
        end_bank = src_addr & MI_DMA_ADDR_BANK_MASK;
        if (start_bank == MI_DMA_BANK_MMIO || start_bank >= MI_DMA_BANK_GBA_ROM
                || end_bank == MI_DMA_BANK_MMIO || end_bank >= MI_DMA_BANK_GBA_ROM)
            OSi_TerminateDma0Fault(end_bank, src_addr, count);
    }
}
