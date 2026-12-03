// FUN_02047958 - readable. matched: src/arm9/FUN_02047958.c
/* Advance a linear projectile along its heading, update its cylinder collider, test stage walls, and execute hit queries. */
#include "psz_game_v9.h"

s32 LinearProjFx_StepFlight(G9LinearProjFx *proj)
{
    s32 base_result = G9Effect_UpdateBase(proj);
    if (!base_result && G9Effect_IsActive(proj)) {
        u32 hit_query[13];
        VecFx32 next_pos;
        u32 cyl_xz[2];
        s32 trig_idx = G9_AS_S32(proj->yaw) >> 4;
        s32 dx = g_G9TrigTable[trig_idx * 2] * G9_AS_S32(proj->speed);
        s32 dz = g_G9TrigTable[trig_idx * 2 + 1] * G9_AS_S32(proj->speed);
        vec3_set(&next_pos, (dx >> FX32_SHIFT) + proj->pos.x, proj->pos.y, (dz >> FX32_SHIFT) + proj->pos.z);
        proj->pos = next_pos;
        if (proj->col_handle != ~0u) {
            G9HitOwnerFlagObj *owner;
            s32 did_hit;
            cyl_xz[0] = G9_AS_U32(proj->pos.x);
            cyl_xz[1] = G9_AS_U32(proj->pos.z);
            G9ColCyl_Init(proj->cyl_shape, cyl_xz, G9_AS_S32(proj->col_radius));
            G9ColMgr_UpdateShape(G9ColMgr_GetInstance(), proj->col_handle, 0, proj->cyl_shape);
            if ((proj->flags & G9_PROJ_FLAG_STOP_ON_WALL) || (proj->flags & G9_PROJ_FLAG_TRACK_WALL)) {
                if (!G9StageCol_CheckWall(&proj->pos, G9_PROJ_WALL_MARGIN)) {
                    if (proj->flags & G9_PROJ_FLAG_STOP_ON_WALL)
                        return 1;
                    if (proj->flags & G9_PROJ_FLAG_TRACK_WALL)
                        proj->wall_entered = 1;
                } else if ((proj->flags & G9_PROJ_FLAG_TRACK_WALL) && proj->wall_entered)
                    proj->wall_exited = 1;
            }
            if (G9_AS_S32(proj->attack_power) >= 7 && G9_AS_S32(proj->attack_power) <= 15)
                proj->wall_exited = 0;
            owner = G9_AS_HIT_OWNER_FLAG(G9Actor_GetEntityById(proj->owner_id));
            if (owner)
                owner->wall_hit_flag = G9_AS_S8(proj->wall_exited);
            G9HitQuery_Init(hit_query);
            hit_query[0] = proj->owner_id;
            hit_query[1] = proj->col_handle;
            hit_query[2] = G9_AS_U32(proj->pos.y);
            hit_query[3] = proj->attack_power;
            if (proj->flags & G9_PROJ_FLAG_STOP_ON_HIT)
                hit_query[7] = 1;
            did_hit = G9HitQuery_Execute(hit_query);
            if (owner)
                owner->wall_hit_flag = 0;
            if (did_hit && (proj->flags & G9_PROJ_FLAG_STOP_ON_HIT))
                return 1;
        }
    }
    return base_result;
}
