// FUN_0205723c - readable. matched: src/arm9/FUN_0205723c.c
/* Send a command word on the CTRDG PXI FIFO channel, retrying until accepted. */
#include "psz_nitro_arm_v3.h"

void CTRDGi_SendtoPxi(u32 word_val)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_CTRDG, word_val, FALSE))
        SVC_WaitByLoop(1);
}
