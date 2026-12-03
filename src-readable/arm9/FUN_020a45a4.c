// FUN_020a45a4 - readable. matched: src/arm9/FUN_020a45a4.c
/* Enable additional visible plane bits (bits 8..12) in the main display control register REG_DISPCNT. */
#include <psz_ui_v7.h>

void G2_SetVisiblePlaneMask(u32 plane_mask)
{
    vu32 *dispcnt_reg = UIV7_MMIO_U32_PTR(0x04000000);
    u32 cur_planes = (*dispcnt_reg & DISPCNT_PLANE_MASK) >> DISPCNT_PLANE_SHIFT;

    *dispcnt_reg = (*dispcnt_reg & DISPCNT_PLANE_CLEAR_MASK) | ((plane_mask | cur_planes) << DISPCNT_PLANE_SHIFT);
}
