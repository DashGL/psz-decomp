// FUN_0205cdd4 - readable. matched: src/arm9/FUN_0205cdd4.c
/* Enable or disable the VBlank interrupt bit in REG_DISPSTAT and return the previous state. */
#include <psz_nns_g3d.h>

u32 GX_VBlankIntr(s32 enable)
{
    vu16 *dispstat = &NNS3D_REG_DISPSTAT;
    u32 prev_irq = *dispstat & GX_DISPSTAT_VBLANK_IRQ;

    if (enable)
        *dispstat = *dispstat | GX_DISPSTAT_VBLANK_IRQ;
    else
        *dispstat = *dispstat & ~GX_DISPSTAT_VBLANK_IRQ;
    return prev_irq;
}
