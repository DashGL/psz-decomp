// FUN_02031f48 - readable. matched: src/arm9/FUN_02031f48.c
/* Query either the field enemy spawn manager or city NPC manager for entry_idx. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern AreaManagerState *g_AreaManager;

int QuestManager_QuerySpawnSlot(QuestManager *mgr, void *query_arg, int entry_idx)
{
    int is_field = AreaMgr_IsFieldBool(g_AreaManager);

    if (is_field) {
        void *enemy_mgr = mgr->field_enemy_mgr;
        if (enemy_mgr)
            return EnemySpawnMgr_Query(enemy_mgr, query_arg, entry_idx, mgr->current_block_id);
    } else {
        void *npc_mgr = mgr->city_npc_mgr;
        if (npc_mgr)
            return EnemySpawnMgr_Query(npc_mgr, query_arg, entry_idx, mgr->current_block_id);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
