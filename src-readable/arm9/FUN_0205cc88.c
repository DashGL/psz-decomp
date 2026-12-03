// FUN_0205cc88 - readable. matched: src/arm9/FUN_0205cc88.c
/* Power on the 2D/3D display cores, acquire VRAM lock ID, clear main/sub 2D registers, and reset BG affine scale. */
#include "psz_arm_tail_v1.h"

void GX_Init(void)
{
    AT1_REG_POWCNT |= 0x8000;
    AT1_REG_POWCNT = (AT1_REG_POWCNT & ~0x020e) | 0x020e;
    AT1_REG_POWCNT |= 1;
    GXi_InitVramState();
    while (!g_GxInitLockWord) {
        int lock_id = OS_GetLockID();
        if (lock_id == -3)
            OS_Terminate();
        g_GxInitLockWord = lock_id;
    }
    AT1_REG_DISPSTAT = 0;
    AT1_REG_DISPCNT = 0;
    if (g_GxDefaultDmaNo[1] != -1) {
        MI_DmaFill32(g_GxDefaultDmaNo[1], AT1_MAIN_2D_REG_BASE, 0, 0x60);
        AT1_REG_MASTER_BRIGHT = 0;
        MI_DmaFill32(g_GxDefaultDmaNo[1], AT1_SUB_2D_REG_BASE, 0, 0x70);
    } else {
        AT1_MI_CpuFill32(0, AT1_MAIN_2D_REG_BASE, 0x60);
        AT1_REG_MASTER_BRIGHT = 0;
        AT1_MI_CpuFill32(0, AT1_SUB_2D_REG_BASE, 0x70);
    }
    AT1_REG_BG2PA = 0x100;
    AT1_REG_BG2PD = 0x100;
    AT1_REG_BG3PA = 0x100;
    AT1_REG_BG3PD = 0x100;
    AT1_REG_DB_BG2PA = 0x100;
    AT1_REG_DB_BG2PD = 0x100;
    AT1_REG_DB_BG3PA = 0x100;
    AT1_REG_DB_BG3PD = 0x100;
}
