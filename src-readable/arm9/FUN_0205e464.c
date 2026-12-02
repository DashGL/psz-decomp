// FUN_0205e464 - readable. matched: src/arm9/FUN_0205e464.c
/* Compute the sub-engine BG3 character tile VRAM pointer when BG3 uses tile graphics. */
#include <psz_nns_g3d.h>

void *G2S_GetBG3CharPtr(void)
{
    vu32 *sub_regs = NNS3D_REG_SUB_BASE;
    s32 bg_mode = *sub_regs & GX_DISPCNT_BGMODE_MASK;
    u16 bg3_cnt = NNS3D_REG_BGCNT_AT(sub_regs, G2_BG3CNT_HALFWORD_IDX);

    if (bg_mode < 3 || (bg_mode < 6 && !(bg3_cnt & G2_BGCNT_DCBMP_BIT)))
        return NNS3D_TO_PTR(NNS3D_SUB_BG_VRAM_BASE
                            + ((NNS3D_U32_VAL(bg3_cnt & G2_BGCNT_CHAR_BASE_MASK) >> G2_BGCNT_CHAR_BASE_SHIFT) << 14));
    return 0;
}
