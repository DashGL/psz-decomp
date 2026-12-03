// FUN_0206a05c - readable. matched: src/arm9/FUN_0206a05c.c
/* Check whether the sound emulator command status register is ready (always 1 on retail DS). */
#include "psz_nitro_arm_v4.h"

u32 SND_IsCommandReady(void)
{
    OSIntrMode prev_irq;
    u32 reg_status;
    if (!OS_IsRunOnEmulator())
        return 1;
    prev_irq = OS_DisableInterrupts();
    HW_REG_EMULATOR_SND_STATUS = SND_EMU_CMD_POLL_VALUE;
    reg_status = HW_REG_EMULATOR_SND_STATUS;
    OS_RestoreInterrupts(prev_irq);
    return reg_status != 0;
}
