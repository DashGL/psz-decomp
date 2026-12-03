// FUN_0205728c - readable. matched: src/arm9/FUN_0205728c.c
/* Enable or disable ARM9 MPU access permissions for the GBA cartridge region. */
#include "psz_nitro_arm_v4.h"

void CTRDG_Enable(u32 enable)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    g_CtrdgEnabled = enable;
    if (!CTRDG_IsExisting())
        OSi_SetCartridgeRegionAccess(CTRDG_MPU_REGION_MASK,
            enable ? CTRDG_MPU_ACCESS_RW : CTRDG_MPU_ACCESS_NONE);
    OS_RestoreInterrupts(prev_irq);
}
