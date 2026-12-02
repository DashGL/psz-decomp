// FUN_0204a5d0 - readable. matched: src/arm9/FUN_0204a5d0.c
/* Find and unlink a target AuraFxNode from the AuraFxMgr doubly-linked list. */
#include <psz_combat.h>

s32 AuraFxMgr_RemoveNode(AuraFxMgr *mgr, AuraFxNode *target)
{
    s32 unlinked = 0;

    if (target) {
        AuraFxNode *cursor;
        AuraFxNode *list_head;

        list_head = mgr->head;
        cursor = list_head;
        while (cursor != target && cursor)
            cursor = cursor->next;
        if (cursor) {
            if (target == list_head) {
                mgr->head = list_head->next;
                if (mgr->head)
                    mgr->head->prev = 0;
            } else {
                if (target->next)
                    target->next->prev = target->prev;
                if (target->prev)
                    target->prev->next = target->next;
            }
            unlinked = 1;
        }
    }
    return unlinked;
}
