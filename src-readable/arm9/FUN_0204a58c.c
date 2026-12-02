// FUN_0204a58c - readable. matched: src/arm9/FUN_0204a58c.c
/* Prepend a doubly-linked AuraFxNode chain onto the AuraFxMgr active list. */
#include <psz_combat.h>

s32 AuraFxMgr_PrependChain(AuraFxMgr *mgr, AuraFxNode *node)
{
    s32 inserted = 0;

    if (node) {
        if (!mgr->head) {
            while (node->prev)
                node = node->prev;
            mgr->head = node;
        } else {
            AuraFxNode *entry_node = node;

            while (node->next)
                node = node->next;
            node->next = mgr->head;
            mgr->head->prev = node;
            node = entry_node;
            while (node->prev)
                node = node->prev;
            mgr->head = node;
        }
        inserted = 1;
    }
    return inserted;
}
