// FUN_02069f68 - readable. matched: src/arm9/FUN_02069f68.c
/* Handle an ARM7 sound PXI notification by dispatching the sound alarm with IRQs masked. */
#include "psz_nitro_arm_v4.h"

void SND_PxiRecvCallback(void *unused_tag, u32 alarm_msg)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    SND_AlarmDispatch(alarm_msg);
    OS_RestoreInterrupts(prev_irq);
}
