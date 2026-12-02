// FUN_02031f88 - readable. matched: src/arm9/FUN_02031f88.c
/* Forward current GameConfig difficulty and spawn parameters to the field enemy manager. */
#include <psz_scene.h>

extern u8 g_GameConfig[];

void QuestManager_ApplyEnemyScale(QuestManager *mgr, void *arg_a, void *arg_b,
                                  void *arg_c, void *arg_d)
{
    u32 difficulty = GameConfig_GetDifficulty(g_GameConfig);
    void *enemy_mgr = mgr->field_enemy_mgr;

    if (enemy_mgr)
        EnemySpawnMgr_SetScale(enemy_mgr, arg_a, arg_b, arg_c, difficulty, arg_d, 0);
}
