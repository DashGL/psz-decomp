// FUN_02031e4c - readable. matched: src/arm9/FUN_02031e4c.c
/* Clear mission slot 1 if allocated and revert active_slot_idx to 0. */
#include <psz_scene.h>

void QuestManager_ClearSlot1(QuestManager *mgr)
{
    if (mgr->slots[1])
        QuestSlot_Clear(mgr->slots[1]);
    mgr->active_slot_idx = 0;
}
