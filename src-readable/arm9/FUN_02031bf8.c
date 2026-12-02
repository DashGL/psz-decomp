// FUN_02031bf8 - readable. matched: src/arm9/FUN_02031bf8.c
/* Tick both quest slots (story/field and active mission) when allocated. */
#include <psz_scene.h>

void QuestManager_UpdateSlots(QuestManager *mgr)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_SLOT_COUNT; slot_idx++)
        if (mgr->slots[slot_idx])
            QuestSlot_Update(mgr->slots[slot_idx]);
}
