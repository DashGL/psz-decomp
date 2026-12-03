// FUN_02056df8 - readable. matched: src/arm9/FUN_02056df8.c
/* Verify a card ROM ID against the boot header ID and trigger the pull-out handler on mismatch. */
#include "psz_nitro_arm_v3.h"

void CARD_CheckPulledOut(s32 card_id)
{
    Vs32 boot_id;
    boot_id = HW_CARD_BOOT_ROM_ID();
    if (card_id == boot_id)
        return;
    {
        OSIntrMode prev_irq = OS_DisableInterrupts();
        CARDi_OnPulledOutPxi(PXI_FIFO_TAG_CARD_PULLOUT, CARD_PULLOUT_PXI_EVENT, 0);
        OS_RestoreInterrupts(prev_irq);
    }
}
