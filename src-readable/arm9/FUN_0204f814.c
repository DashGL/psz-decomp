// FUN_0204f814 - readable. matched: src/arm9/FUN_0204f814.c
/* Copy a synchronized technique slot bank unless targeted at the local slot from another sender. */
#include <psz_stage_ext.h>

void TechBank_SyncIfEligible(TechBankSyncReq *sync_req)
{
    s32 local_slot = StageExt_PartyValidateSlot(StageExt_NetGetLocalSlot());
    s32 should_sync;
    if (sync_req->target_slot == STAGE_EXT_TO_U32(local_slot)) {
        if (local_slot == sync_req->sender_slot)
            should_sync = 1;
        else
            should_sync = 0;
    } else
        should_sync = 1;
    if (should_sync)
        StageExt_TechSlotCopyBank(sync_req->target_slot, sync_req->bank_src, sync_req->bank_meta);
}
