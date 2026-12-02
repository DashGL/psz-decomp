// FUN_02031f10 - readable. matched: src/arm9/FUN_02031f10.c
/* On entering a field block, notify enemy spawn manager, reset kills, and stage sub-mgr. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void *g_StageSubMgr;

void QuestManager_OnEnterField(QuestManager *mgr, const QuestRecordArg *record)
{
    int is_field = QuestRecord_IsFieldBool(record);

    if (is_field) {
        void *enemy_mgr = mgr->field_enemy_mgr;
        if (enemy_mgr)
            EnemySpawnMgr_OnEnter(enemy_mgr, record);
        KillTracker_Reset(mgr->kill_tracker);
        StageSubMgr_OnFieldEnter(g_StageSubMgr, record);
    }
}

#ifdef __cplusplus
}
#endif
