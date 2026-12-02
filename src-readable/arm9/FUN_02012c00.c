// FUN_02012c00 - readable. matched: src/arm9/FUN_02012c00.c
/* Store the active cell VRAM transfer state slot count in the G2D transfer manager global. */
#include <psz_sdk_arm.h>

void NNS_G2dSetCellTransferState(s32 state_count)
{
    g_NnsG2dTransferState[1] = state_count;
}
