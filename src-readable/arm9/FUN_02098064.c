// FUN_02098064 - readable. matched: src/arm9/FUN_02098064.c
/* Forward all four AI slot query arguments directly to the core slot query helper. */
#include <psz_net_ext.h>

s32 NpcAiMgr_ForwardQuery4(void *ai_mgr, s32 slot_idx, u32 flags, void *out_buf)
{
    return NpcAiMgr_QuerySlotCore(ai_mgr, slot_idx, flags, out_buf);
}
