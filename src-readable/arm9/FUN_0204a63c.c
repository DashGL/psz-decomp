// FUN_0204a63c - readable. matched: src/arm9/FUN_0204a63c.c
/* Release all AuraFxNodes in the active list matching owner_key and a flag bit. */
#include <psz_combat.h>

void AuraFxMgr_StopByKeyAndFlag(AuraFxMgr *mgr, u32 owner_key, u32 bit_shift)
{
    AuraFxNode *cur_node = mgr->head;
    u32 flag_mask = 1u << bit_shift;

    while (cur_node) {
        AuraFxNode *next_node = cur_node->next;

        if (cur_node->owner_key == owner_key && (cur_node->flags & flag_mask))
            AURAFX_SAFE_RELEASE(cur_node);
        cur_node = next_node;
    }
}
