// FUN_020564fc - readable. matched: src/arm9/FUN_020564fc.c
/* Trigger a 512-byte Game Card ROM page DMA transfer and issue the 0xb7 read command. */
#include "psz_nitro_arm_v3.h"
#pragma opt_propagation off

void CARDi_OnReadRomPage(void)
{
    CardCommon *card_work = &g_CardCommon;
    CardRomCtrlWork *rom_ctrl = &g_CardRomCtrl;
    u32 page_addr;

    MI_CardDmaCopy32(card_work->dma_channel, HW_REG_CARDDATA_PTR, card_work->dma_dst, CARD_ROM_PAGE_SIZE);
    page_addr = card_work->rom_page_addr;
    CARDi_WriteRomCommand((page_addr >> 8) | CARD_ROM_CMD_READ_PAGE, page_addr << 24);
    HW_REG_ROMCTRL_VOL = rom_ctrl->rom_ctrl_val;
}
