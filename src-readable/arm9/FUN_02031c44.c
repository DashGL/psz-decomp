// FUN_02031c44 - readable. matched: src/arm9/FUN_02031c44.c
/* Return 1 when neither quest slot has pending state flags. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

int QuestManager_AreSlotsIdle(QuestManager *mgr)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_SLOT_COUNT; slot_idx++) {
        QuestSlot *slot = mgr->slots[slot_idx];
        if (slot) {
            int idle = QuestSlot_IsIdleBool(slot);
            if (!idle)
                return 0;
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
