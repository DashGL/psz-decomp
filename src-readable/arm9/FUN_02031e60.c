// FUN_02031e60 - readable. matched: src/arm9/FUN_02031e60.c
/* Start a quest descriptor on slot_idx (0 or 1) with an active-flag indicator. */
#include <psz_scene.h>

void QuestManager_StartSlotQuest(QuestManager *mgr, void *quest_desc, int slot_idx,
                                 int active_flag, void *extra)
{
    int is_active = active_flag == 1;

    if (slot_idx >= 0 && slot_idx < QUEST_SLOT_COUNT) {
        QuestSlot *slot = mgr->slots[slot_idx];
        if (slot)
            QuestSlot_Start(slot, quest_desc, is_active, extra);
    }
}
