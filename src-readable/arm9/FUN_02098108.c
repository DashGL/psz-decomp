// FUN_02098108 - readable. matched: src/arm9/FUN_02098108.c
/* Forward an alternate slot query to the shared NpcAiMgr_QuerySlotData helper. */
#include <psz_net_ext.h>

s32 NpcAiMgr_QuerySlotAlt(void *ai_mgr, s32 slot_key, void *out_buf)
{
    return NpcAiMgr_QuerySlotData(ai_mgr, slot_key, out_buf);
}
