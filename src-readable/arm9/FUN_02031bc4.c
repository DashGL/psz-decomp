// FUN_02031bc4 - readable. matched: src/arm9/FUN_02031bc4.c
/* Clear active quest slot 1, enemy spawn state, kill tracker, and stage sub-manager. */
#include <psz_scene.h>

extern void *g_StageSubMgr;

void QuestManager_ResetSession(QuestManager *mgr)
{
    if (mgr->slots[1])
        QuestSlot_Clear(mgr->slots[1]);
    mgr->active_slot_idx = 0;
    if (mgr->field_enemy_mgr)
        EnemySpawnMgr_Reset(mgr->field_enemy_mgr);
    KillTracker_Reset(mgr->kill_tracker);
    StageSubMgr_Reset(g_StageSubMgr);
}
