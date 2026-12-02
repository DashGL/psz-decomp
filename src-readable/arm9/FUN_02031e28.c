// FUN_02031e28 - readable. matched: src/arm9/FUN_02031e28.c
/* Set active_slot_idx to 1 if mission slot 1 holds active progress, else 0. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

void QuestManager_SyncActiveSlot(QuestManager *mgr)
{
    if (mgr->slots[1]) {
        int has_prog = QuestSlot_HasProgressBool(mgr->slots[1]);

        if (has_prog) {
            mgr->active_slot_idx = 1;
            return;
        }
        mgr->active_slot_idx = 0;
    }
}

#ifdef __cplusplus
}
#endif
