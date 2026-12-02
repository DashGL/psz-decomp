// FUN_02098414 - readable. matched: src/arm9/FUN_02098414.c
/* Zero each allocated AI slot buffer across all five categories using counts from NpcDataMgr. */
#include <psz_net_ext.h>

void NpcAiMgr_ClearSlotBuffers(NpcAiMgr *ai_mgr)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < NPC_SLOT_COUNT; slot_idx++) {
        NpcAiSlotBufView *slot_view = NET_EXT_SLOT_BUF_VIEW(ai_mgr, slot_idx);

        if (slot_view->slot_buf) {
            u32 byte_len = NpcDataMgr_GetSlotCount(NpcDataMgr_GetInstance(), slot_idx) * 2;

            MI_CpuFill16(0, slot_view->slot_buf, byte_len);
        }
    }
}
