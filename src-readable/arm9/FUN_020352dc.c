// FUN_020352dc - readable. matched: src/arm9/FUN_020352dc.c
/* Construct an enemy actor object, install its vtable and defaults, register it, bind its spec, and run init passes. */
#include "psz_game_v9.h"

void *EnemyActor_Ctor(G9EnemyActorObj *enemy, u32 actor_id, u32 res_id)
{
    G9EntityBase_Ctor(enemy);
    enemy->vtable = g_G9EnemyActorVtable;
    enemy->state_08 = 0;
    enemy->actor_id = actor_id;
    enemy->ai_ctrl_10 = 0;
    enemy->enemy_spec = 0;
    enemy->pos = g_G9ZeroVec3;
    enemy->yaw = 0;
    enemy->base_scale = FX32_ONE;
    vec3_set(&enemy->scale_vec, FX32_ONE, FX32_ONE, FX32_ONE);
    enemy->pitch = 0;
    enemy->field_5c = 0;
    enemy->field_60 = 0;
    G9EnemyResist_Init(enemy->resist_ctx, actor_id);
    enemy->target_slot = -1;
    enemy->field_8c = 0;
    enemy->enemy_kind = G9EnemyRes_ResolveKind(res_id);
    enemy->status_mask = G9_ENEMY_INIT_MASK;
    enemy->field_98 = 0;
    enemy->field_9c = 0;
    enemy->field_a0 = 0;
    enemy->field_a4 = 0;
    enemy->field_a8 = 0;
    enemy->field_ac = 0;
    enemy->field_b0 = 0;
    enemy->ai_phase = G9_ENEMY_INIT_MODE;
    enemy->field_b8 = 0;
    enemy->field_bc = 0;
    enemy->active_move = -1;
    enemy->field_c4 = 0;
    enemy->field_c8 = 0;
    enemy->field_cc = 0;
    enemy->field_d0 = G9_ENEMY_INIT_PARAM;
    enemy->entity_flags |= G9_ENEMY_FLAG_REGISTERED;
    G9EnemyMgr_Register(g_G9EnemyLookupMgr, actor_id, enemy);
    enemy->enemy_spec = G9EnemySpecMgr_GetSpec(g_G9TextTableMgr, res_id);
    G9Enemy_InitStats(enemy);
    G9Enemy_InitParts(enemy);
    G9Enemy_InitMotion(enemy);
    G9Enemy_InitAi(enemy);
    return enemy;
}
