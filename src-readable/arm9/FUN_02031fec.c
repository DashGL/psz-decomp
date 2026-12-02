// FUN_02031fec - readable. matched: src/arm9/FUN_02031fec.c
/* Route a QuestRecordArg to field_enemy_mgr or city_npc_mgr via handler B. */
#include <psz_scene.h>

void QuestManager_DispatchRecordB(QuestManager *mgr, const QuestRecordArg *arg)
{
    if (QuestRecord_IsFieldRouteBool(arg)) {
        void *enemy_mgr = mgr->field_enemy_mgr;
        if (enemy_mgr)
            EnemySpawnMgr_HandleB(enemy_mgr, arg);
    } else {
        void *npc_mgr = mgr->city_npc_mgr;
        if (npc_mgr)
            EnemySpawnMgr_HandleB(npc_mgr, arg);
    }
}
