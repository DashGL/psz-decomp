// FUN_020567ac - readable. matched: src/arm9/FUN_020567ac.c
/* Read 512-byte game-card ROM pages by CPU polling into the destination buffer or page cache. */
#include "psz_arm_tail_v1.h"
#pragma optimize_for_size on

void CARDi_ReadRomPageCpu(At1CardRomStat *rom_stat)
{
    At1CardCommonWork *work = &g_CardCommonWork;

    while (1) {
        u32 src_off = work->src_addr;
        u32 page_addr = src_off & ~CARD_ROM_PAGE_MASK;
        u32 *dst_words;
        u32 ctrl_status;

        if (page_addr != src_off || (AT1_U32(dst_words = AT1_CARD_DST_U32_PTR(work)) & 3) || work->length < CARD_ROM_PAGE_SIZE) {
            rom_stat->cache_page_addr = page_addr;
            dst_words = rom_stat->cache_buf;
        }
        CARDi_SetRomCommand((page_addr >> 8) | CARD_ROM_CMD_READ_PAGE, page_addr << 24);
        {
            int word_idx = 0;
            u32 bytes_read = 0;
            AT1_REG_ROMCTRL_S32 = rom_stat->rom_ctrl;
            do {
                ctrl_status = AT1_REG_ROMCTRL;
                if (ctrl_status & CARD_ROMCTRL_DATA_READY) {
                    u32 data_word = AT1_REG_GCDATAIN;
                    if (bytes_read < CARD_ROM_PAGE_SIZE) {
                        dst_words[word_idx] = data_word;
                        bytes_read += 4;
                        word_idx++;
                    }
                }
            } while (ctrl_status & CARD_ROMCTRL_BUSY);
        }
        if (dst_words == AT1_CARD_DST_U32_PTR(work)) {
            g_CardCommonWork.src_addr += CARD_ROM_PAGE_SIZE;
            g_CardCommonWork.dst_addr += CARD_ROM_PAGE_SIZE;
            g_CardCommonWork.length -= CARD_ROM_PAGE_SIZE;
            if (!g_CardCommonWork.length)
                break;
        } else if (!CARDi_CopyFromCache(rom_stat))
            break;
    }
}
