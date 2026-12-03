// FUN_0201cbf0 - readable. matched: src/arm9/FUN_0201cbf0.c
/* Initialize NitroSystem G3D, hardware G3X, global 3D state, and GXFIFO half-empty interrupt mode. */
#include <psz_sdk_arm_v2.h>

u32 NNS_G3dInit(void)
{
    u32 gxstat_val;

    G3X_Init();
    NNS_G3dGlbInit();
    gxstat_val = (NNS_V2_REG_GXSTAT & NNS_G3D_GXSTAT_FIFO_IRQ_MASK) | NNS_G3D_GXSTAT_FIFO_IRQ_HALF;
    NNS_V2_REG_GXSTAT = gxstat_val;
    return gxstat_val;
}
