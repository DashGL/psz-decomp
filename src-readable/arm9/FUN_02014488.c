// FUN_02014488 - readable. matched: src/arm9/FUN_02014488.c
/* Draw a 2D cell through the active renderer, temporarily applying auto-Z offset stepping when enabled. */
#include <psz_sdk_arm_v2.h>

void NNS_G2dDrawCell(void *cell_data)
{
    if (g_NnsG2dRndState.cur_rnd->z_offset_step) {
        s32 saved_step = NNSi_G2dGetAutoZOffsetStep();
        NNSi_G2dSetAutoZOffsetEnable(1);
        NNSi_G2dSetAutoZOffsetStep(g_NnsG2dRndState.cur_rnd->z_offset_step);
        NNSi_G2dDrawCellImpl(cell_data);
        NNSi_G2dSetAutoZOffsetEnable(0);
        NNSi_G2dSetAutoZOffsetStep(saved_step);
        NNSi_G2dResetAutoZOffset();
        return;
    }
    NNSi_G2dDrawCellImpl(cell_data);
}
