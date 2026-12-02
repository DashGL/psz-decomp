// FUN_02031c74 - readable. matched: src/arm9/FUN_02031c74.c
/* Return the QuestProgressRecord for the currently active quest slot, or 0. */
#include <psz_scene.h>

QuestProgressRecord *QuestManager_GetProgress(QuestManager *mgr)
{
    QuestSlot *slot = mgr->slots[mgr->active_slot_idx];

    if (slot)
        return slot->progress;
    return 0;
}
