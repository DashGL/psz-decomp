// FUN_02056cdc - readable. matched: src/arm9/FUN_02056cdc.c
/* Initialize PXI and register the Game Card pull-out notification handler on FIFO tag 14. */
#include "psz_nitro_arm_v3.h"

void CARDi_InitPulledOutCallback(void)
{
    PXI_Init();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CARD_PULLOUT, N3_PTR(N3_U32_ADDR(CARDi_OnPulledOutPxi)));
    g_CardPulloutPxiState = 0;
}
