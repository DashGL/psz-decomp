// FUN_02096920 - readable. matched: src/arm9/FUN_02096920.c
/* Set the bit for trigger_idx in both the seen and pending halfword masks. */
#include <psz_world_fx.h>

void FieldChatMgr_SetTriggerBit(FieldChatMgr *mgr, u32 trigger_idx)
{
    u32 bit_mask = 1u << trigger_idx;

    mgr->seen_mask |= bit_mask;
    mgr->pending_mask |= bit_mask;
}
