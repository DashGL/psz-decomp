// FUN_0204a6ac - readable. matched: src/arm9/FUN_0204a6ac.c
/* Extend timers once on active AuraFxNodes matching owner_key and flag bit, marking extended. */
#include <psz_combat.h>

void AuraFxMgr_ExtendDurationByKey(AuraFxMgr *mgr, u32 owner_key, u32 bit_shift, s32 delta_ticks)
{
    AuraFxNode *cur_node = mgr->head;
    u32 flag_mask = 1u << bit_shift;

    while (cur_node) {
        AuraFxNode *next_node = cur_node->next;

        if (cur_node->owner_key == owner_key &&
            (cur_node->flags & flag_mask) &&
            !(cur_node->flags & AURAFX_FLAG_EXTENDED)) {
            if (cur_node->duration >= 0) {
                cur_node->duration += delta_ticks;
                if (cur_node->sub_duration >= 0)
                    cur_node->sub_duration += delta_ticks;
            }
            cur_node->flags |= AURAFX_FLAG_EXTENDED;
        }
        cur_node = next_node;
    }
}
