// FUN_02037404 - readable. matched: src/arm9/FUN_02037404.c
/* Spawn an enemy muzzle flash (49) and offset ranged projectile (56) with cylinder collision and confused-target mask. */
#include "psz_game_v9.h"

void Enemy_SpawnRangedAttack(G9EnemyProjCaster *caster, VecFx32 *origin, s32 yaw_angle,
                             u32 extra_val, u32 attack_idx, s32 fx_option)
{
    G9EnemyAttackDesc fx_desc;
    VecFx32 launch_pos;
    u32 col_vol[13];
    s32 attack_slot = G9Enemy_AllocAttackSlot(caster);
    u32 col_mask[3], col_shape[9];
    VecFx32 dir_vec;
    u32 col_opts[2], cyl_xz[2];
    u16 *fx_ids;
    void *spawned_fx;
    s32 trig_off, id_idx;
    if (attack_slot == -1)
        return;
    G9EffectParam_Init(&fx_desc);
    fx_desc.fx_kind = G9_ENEMY_MUZZLE_FX_KIND;
    fx_desc.owner_id = caster->actor_id;
    fx_desc.pos = *origin;
    fx_desc.yaw = G9_AS_U16(yaw_angle);
    G9Effect_Spawn(&fx_desc, 0, fx_option);
    launch_pos = *origin;
    trig_off = (yaw_angle >> 4) * 2;
    dir_vec.x = g_G9TrigTable[trig_off];
    dir_vec.y = 0;
    dir_vec.z = g_G9TrigTable[trig_off + 1];
    G9Vec3_AddInPlace(&launch_pos, &dir_vec);
    fx_desc.pos = launch_pos;
    fx_desc.fx_kind = G9_ENEMY_PROJ_FX_KIND;
    fx_desc.extra_val = extra_val;
    fx_ids = G9EnemySpec_GetAttackFxIds(g_G9TextTableMgr, **caster->spec_meta, attack_idx);
    fx_desc.fx_ids[0] = fx_ids[0];
    fx_desc.fx_ids[1] = fx_ids[1];
    for (id_idx = 0; id_idx < G9_ENEMY_PROJ_ID_COUNT; id_idx++)
        fx_desc.fx_ids[id_idx + 2] = fx_ids[id_idx + 2];
    G9EffectDesc_LoadPreset(&fx_desc, G9_ENEMY_PROJ_FX_KIND);
    fx_desc.step_rate = fx_desc.step_rate >> 1;
    spawned_fx = G9Effect_SpawnProjectileEx(&fx_desc, G9_ENEMY_PROJ_SPAWN_SUB);
    if (spawned_fx) {
        cyl_xz[0] = G9_AS_U32(origin->x);
        cyl_xz[1] = G9_AS_U32(origin->z);
        G9ColCyl_Init(col_shape, cyl_xz, G9_ENEMY_PROJ_COL_RADIUS);
        G9ColVol_Init(col_vol);
        col_vol[3] = col_shape[0];
        G9_COPY_COL_TAIL32(col_vol + 4, col_shape + 1);
        col_vol[2] = FX32_ONE;
        G9ColVol_SetFlags(col_vol, G9_ENEMY_PROJ_COL_FLAGS);
        col_mask[2] = 0;
        col_mask[0] = 2;
        if (caster->resist_ctx && G9EnemyResist_GetBase(caster->resist_ctx) == G9_STATUS_CONFUSED)
            col_mask[1] = 3;
        else
            col_mask[1] = 1;
        col_opts[0] = 0;
        col_opts[1] = caster->actor_id;
        G9Effect_RegisterHazardVol(spawned_fx, col_vol, col_mask, col_opts);
        G9Enemy_BindAttackEffect(caster, spawned_fx, attack_slot, 0);
    }
}
