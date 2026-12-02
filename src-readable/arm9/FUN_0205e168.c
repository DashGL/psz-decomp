// FUN_0205e168 - readable. matched: src/arm9/FUN_0205e168.c
/* Compute the sub-engine BG2 screen or bitmap base VRAM pointer for the active BG mode. */
#include <psz_nns_g3d.h>

void *G2S_GetBG2ScrPtr(void)
{
    vu32 *sub_regs = NNS3D_REG_SUB_BASE;
    u32 bg_mode = *sub_regs & GX_DISPCNT_BGMODE_MASK;
    u16 bg2_cnt = NNS3D_REG_BGCNT_AT(sub_regs, G2_BG2CNT_HALFWORD_IDX);
    u32 scr_block = (NNS3D_U32_VAL(bg2_cnt) & G2_BGCNT_SCR_BASE_MASK) >> G2_BGCNT_SCR_BASE_SHIFT;

    switch (bg_mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return NNS3D_TO_PTR(NNS3D_SUB_BG_VRAM_BASE + (scr_block << 11));
    case 5:
        if (bg2_cnt & G2_BGCNT_DCBMP_BIT)
            return NNS3D_TO_PTR((scr_block << 14) + NNS3D_SUB_BG_VRAM_BASE);
        return NNS3D_TO_PTR(NNS3D_SUB_BG_VRAM_BASE + (scr_block << 11));
    case 6:
        return 0;
    default:
        return 0;
    }
}
