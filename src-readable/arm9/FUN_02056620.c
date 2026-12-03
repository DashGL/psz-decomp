// FUN_02056620 - readable. matched: src/arm9/FUN_02056620.c
/* Check DMA alignment/TCM safety for a CARD ROM read and start hardware DMA with cache maintenance if eligible. */
#include "psz_arm_tail_v1.h"

int CARDi_TryStartRomDma(u32 *rom_stat_words)
{
    At1CardCommonWork *work = &g_CardCommonWork;
    u32 byte_len;
    int use_dma = 0;
    int aligned_page = 0;
    int safe_mem = 0;
    u32 dst_addr = work->dst_addr;
    u32 cache_misalign;
    int dma_ok = 0;

    cache_misalign = dst_addr & 0x1fu;
    byte_len = work->length;
    if (!cache_misalign && AT1_U32(work->dma_no) <= 3)
        dma_ok = 1;
    if (dma_ok) {
        u32 dtcm_base = OS_GetDtcmAddress();
        int blocked = 1;
        int hits_itcm = 0;
        u32 end_addr = dst_addr + byte_len;
        if (!(end_addr <= CARD_ITCM_START || dst_addr >= CARD_ITCM_END))
            hits_itcm = 1;
        if (!hits_itcm && (dtcm_base >= end_addr || dtcm_base + CARD_DTCM_SIZE <= dst_addr))
            blocked = 0;
        if (!blocked)
            safe_mem = 1;
    }
    if (safe_mem && ((work->src_addr | byte_len) & CARD_ROM_PAGE_MASK) == 0)
        aligned_page = 1;
    if (aligned_page && byte_len)
        use_dma = 1;
    rom_stat_words[1] = (AT1_CARD_ROM_LATENCY_WORD() & ~CARD_ROM_CTRL_BASE_MASK) | CARD_ROM_CTRL_CMD_BITS;
    if (use_dma) {
        int irq_state = AT1_OS_DisableInterrupts();
        if (byte_len < AT1_U32(work->rom_ctrl_normal))
            IC_InvalidateRange(dst_addr, byte_len);
        else
            IC_InvalidateAll();
        if (byte_len < AT1_U32(work->rom_ctrl_backup)) {
            if (cache_misalign) {
                dst_addr -= cache_misalign;
                AT1_DC_STORE_U32(dst_addr, 0x20);
                AT1_DC_STORE_U32(dst_addr + byte_len, 0x20);
                byte_len += 0x20;
            }
            AT1_DC_INV_U32(dst_addr, byte_len);
            DC_WaitWriteBufferEmpty();
        } else
            DC_FlushAll();
        AT1_OS_SET_IRQ_PTR(CARD_IRQ_MASK_DATA_TRANSFER, AT1_FN_PTR(CARDi_OnReadPageDmaDone));
        OS_ClearIrqCheckFlag(CARD_IRQ_MASK_DATA_TRANSFER);
        OS_EnableIrqMask(CARD_IRQ_MASK_DATA_TRANSFER);
        AT1_OS_RestoreInterrupts(irq_state);
        CARDi_StartDmaNextPage();
    }
    return use_dma;
}
