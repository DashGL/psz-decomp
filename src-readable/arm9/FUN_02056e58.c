// FUN_02056e58 - readable. matched: src/arm9/FUN_02056e58.c
/* Send a command word on the CARD pull-out PXI FIFO channel, spinning with SVC_WaitByLoop on full. */
#include "psz_nitro_arm_v3.h"

void CARDi_SendPxi(u32 word_val, u32 spin_delay)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CARD_PULLOUT, word_val, FALSE))
        SVC_WaitByLoop(spin_delay);
}
