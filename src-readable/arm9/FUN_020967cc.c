// FUN_020967cc - readable. matched: src/arm9/FUN_020967cc.c
/* Test whether a chat trigger ID is within the active rank cap and marked pending. */
#include <psz_world_fx.h>

s32 FieldChatMgr_IsTriggerPending(FieldChatMgr *mgr, s32 trigger_id)
{
    if (FieldChatMgr_GetTriggerRank(mgr, trigger_id) < mgr->max_rank)
        return WORLDFX_BIT_TEST_BOOL(mgr->pending_mask, trigger_id);
    return 0;
}
