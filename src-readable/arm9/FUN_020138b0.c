// FUN_020138b0 - readable. matched: src/arm9/FUN_020138b0.c
/* Allocate and commit an affine matrix slot in the NNS_G2d renderer core for the active matrix stack group. */
#include "psz_arm_tail_v1.h"

void NNSi_G2dRndCoreCommitAffineMtx(void)
{
    At1G2dAffineEntry *entry = &g_G2dRndCoreAffineEntries[AT1_U16(g_G2dRndCoreStateWords[3])];
    u16 group_id;
    u16 slot_idx;

    if (!AT1_BOOL(entry->state == 1 || entry->state == 2))
        return;
    slot_idx = *AT1_U16_PTR(&g_G2dRndCoreStateWords[0]);
    if (slot_idx < 0x1f)
        *AT1_U16_PTR(&g_G2dRndCoreStateWords[0]) = slot_idx + 1;
    group_id = entry->group_id;
    entry->affine_idx = slot_idx;
    AT1_MI_CpuFillFast(AT1_U32(-1), g_G2dRndCoreAffineSlots[slot_idx].oam_refs, 0x10);
    {
        int *mtx_src = At1_G2dGetCurrentMtx();
        At1G2dAffineSlot *slot = &g_G2dRndCoreAffineSlots[g_G2dRndCoreAffineEntries[AT1_U16(g_G2dRndCoreStateWords[3])].affine_idx];
        int stack_idx;
        slot->pa = mtx_src[0];
        slot->pb = mtx_src[1];
        slot->pc = mtx_src[2];
        slot->pd = mtx_src[3];
        for (stack_idx = AT1_U16(AT1_VOL_U32(g_G2dRndCoreStateWords[3])); stack_idx >= 0; stack_idx--) {
            if (g_G2dRndCoreAffineEntries[stack_idx].group_id != group_id)
                return;
            g_G2dRndCoreAffineEntries[stack_idx].state = 3;
            g_G2dRndCoreAffineEntries[stack_idx].affine_idx = slot_idx;
        }
    }
}
