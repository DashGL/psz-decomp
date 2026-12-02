// FUN_02031fc0 - readable. matched: src/arm9/FUN_02031fc0.c
/* Route a QuestRecordArg to field_enemy_mgr or city_npc_mgr via handler A. */
#include <psz_scene.h>

void QuestManager_DispatchRecordA(QuestManager *mgr, const QuestRecordArg *arg)
{
    if (QuestRecord_IsFieldRouteBool(arg)) {
        void *enemy_mgr = mgr->field_enemy_mgr;
        if (enemy_mgr)
            EnemySpawnMgr_HandleA(enemy_mgr, arg);
    } else {
        void *npc_mgr = mgr->city_npc_mgr;
        if (npc_mgr)
            EnemySpawnMgr_HandleA(npc_mgr, arg);
    }
}
