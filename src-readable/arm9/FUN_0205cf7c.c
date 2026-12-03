// FUN_0205cf7c - readable. matched: src/arm9/FUN_0205cf7c.c
/* Clear the 13-entry GX VRAM bank ownership table and disable all nine VRAMCNT registers. */
#include "psz_nitro_arm_v4.h"

void GX_InitVramState(void)
{
    u16 *bank_tbl = g_GxVramBankTable;
    Vu8 *vram_cnt = HW_REG_VRAMCNT_BASE;
    bank_tbl[0] = 0;
    bank_tbl[1] = 0;
    bank_tbl[2] = 0;
    bank_tbl[3] = 0;
    bank_tbl[4] = 0;
    bank_tbl[5] = 0;
    bank_tbl[6] = 0;
    bank_tbl[7] = 0;
    bank_tbl[8] = 0;
    bank_tbl[9] = 0;
    bank_tbl[10] = 0;
    bank_tbl[11] = 0;
    bank_tbl[12] = 0;
    HW_REG_VRAMCNT_A_D_U32 = 0;
    vram_cnt[4] = 0;
    vram_cnt[5] = 0;
    vram_cnt[6] = 0;
    HW_REG_VRAMCNT_H_I_U16 = 0;
}
