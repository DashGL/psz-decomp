// FUN_02035598 - readable. matched: src/arm9/FUN_02035598.c
/* Load difficulty-indexed enemy stats, apply multiplayer/boosted multipliers, and attach the sub-object. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void Enemy_InitStatsAndSubObj(FbEnemyObj *enemy)
{
    int difficulty = g_FbDifficultyState[13];
    FbEnemyStatRec *stat_rec = &enemy->info->stat_table[difficulty];

    enemy->stats[0] = stat_rec->stats[0];
    enemy->stats[1] = stat_rec->stats[1];
    enemy->stats[2] = stat_rec->stats[2];
    enemy->stats[3] = stat_rec->stats[3];
    enemy->stats[4] = stat_rec->stats[4];
    enemy->stats[5] = stat_rec->stats[5];
    enemy->stats[6] = stat_rec->stats[6];
    enemy->stats[7] = stat_rec->stats[7];
    enemy->stats[8] = stat_rec->stats[8];
    enemy->stats[9] = stat_rec->stats[9];
    enemy->stats[10] = stat_rec->stats[10];
    enemy->stats[11] = stat_rec->stats[11];
    enemy->exp_reward = stat_rec->exp_reward;

    if (FbGameMode_GetState()->is_multiplayer == 1) {
        u16 *scale = FbEnemyScaleMgr_GetMulti(FbEnemyScaleMgr_Get(), FB_BOOL_ARG(enemy->IsBoss()));
        if (scale) {
            enemy->stats[0] = (enemy->stats[0] * scale[0]) / 100;
            enemy->stats[1] = (enemy->stats[1] * scale[1]) / 100;
            enemy->stats[2] = (enemy->stats[2] * scale[1]) / 100;
            enemy->stats[3] = (enemy->stats[3] * scale[2]) / 100;
            enemy->stats[4] = (enemy->stats[4] * scale[1]) / 100;
            enemy->stats[5] = (enemy->stats[5] * scale[1]) / 100;
            enemy->stats[6] = (enemy->stats[6] * scale[3]) / 100;
            enemy->stats[7] = (enemy->stats[7] * scale[4]) / 100;
            enemy->stats[8] = (enemy->stats[8] * scale[5]) / 100;
            enemy->stats[9] = (enemy->stats[9] * scale[6]) / 100;
            enemy->stats[10] = (enemy->stats[10] * scale[8]) / 100;
            enemy->exp_reward = (enemy->exp_reward * scale[9]) / 100;
        }
    }

    if (enemy->IsBoosted()) {
        enemy->stats[0] = (enemy->stats[0] * 250) / 100;
        enemy->stats[1] = (enemy->stats[1] * 120) / 100;
        enemy->stats[2] = (enemy->stats[2] * 120) / 100;
        enemy->stats[3] = (enemy->stats[3] * 120) / 100;
        enemy->stats[4] = (enemy->stats[4] * 120) / 100;
        enemy->stats[5] = (enemy->stats[5] * 120) / 100;
        enemy->stats[6] = (enemy->stats[6] * 150) / 100;
        enemy->stats[7] = (enemy->stats[7] * 100) / 100;
        enemy->stats[8] = (enemy->stats[8] * 130) / 100;
        enemy->stats[9] = (enemy->stats[9] * 300) / 100;
        enemy->stats[10] = (enemy->stats[10] * 250) / 100;
        enemy->exp_reward = (enemy->exp_reward * 110) / 100;
    }

    enemy->hp_copy = enemy->stats[0];
    FbEnemy_InitVisuals(enemy);
    FbEnemy_InitBehavior(enemy);
    enemy->sub_obj = enemy->CreateSubObj();
    enemy->sub_obj->AttachOwner(enemy);
}

#ifdef __cplusplus
}
#endif
