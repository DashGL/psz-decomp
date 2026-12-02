// FUN_0205e37c - readable. matched: src/arm9/FUN_0205e37c.c
/* Compute the main-engine BG2 character tile VRAM pointer when BG2 is not in bitmap mode. */
#include <psz_nns_g3d.h>

void *G2_GetBG2CharPtr(void)
{
    vu32 *main_regs = NNS3D_REG_MAIN_BASE;
    s32 bg_mode = *main_regs & GX_DISPCNT_BGMODE_MASK;
    u16 bg2_cnt = NNS3D_REG_BGCNT_AT(main_regs, G2_BG2CNT_HALFWORD_IDX);

    if (bg_mode < 5 || !(bg2_cnt & G2_BGCNT_DCBMP_BIT))
        return NNS3D_TO_PTR(NNS3D_MAIN_BG_VRAM_BASE
                            + (((NNS3D_REG_DISPCNT_MAIN & GX_DISPCNT_CHAR_STEP_MASK) >> GX_DISPCNT_CHAR_STEP_SHIFT) << 16)
                            + ((NNS3D_U32_VAL(bg2_cnt & G2_BGCNT_CHAR_BASE_MASK) >> G2_BGCNT_CHAR_BASE_SHIFT) << 14));
    return 0;
}
