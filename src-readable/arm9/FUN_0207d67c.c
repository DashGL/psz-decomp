// FUN_0207d67c - readable. matched: src/arm9/FUN_0207d67c.c
/* Pull all enemy actors (IDs 4..515) within the trap's configured radius horizontally toward the trap center. */
#include "psz_game_v8.h"

void HazardTrap_PullActors(void *trap_ptr)
{
    G8HazardTrapExt *trap = G8_AS_HAZARD_TRAP(trap_ptr);
    int pull_radius = FX32_ONE;
    int tier_idx = trap->radius_tier;
    int actor_idx;
    if (tier_idx >= 0 && tier_idx < 3)
        pull_radius = g_G8PullRadiusTable[tier_idx] << FX32_SHIFT;
    for (actor_idx = G8_PULL_ACTOR_FIRST; actor_idx <= G8_PULL_ACTOR_LAST; actor_idx++) {
        void *handle = G8Roster_GetActorId(g_G8ActorRoster, actor_idx);
        G8EnemyActorPos *enemy;
        if (!handle)
            continue;
        enemy = G8Roster_GetEnemyObj(handle);
        if (!enemy)
            continue;
        {
            VecFx32 diff_vec, pull_step, enemy_pos, next_pos;
            VecFx32 *pos_ptr = &enemy->pos;
            if (!pos_ptr)
                continue;
            enemy_pos = *pos_ptr;
            if (!G8Sphere_ContainsPoint(&trap->pos, &enemy_pos, pull_radius))
                continue;
            {
                int dx_raw, dz_raw, abs_x, abs_z, mag_x, mag_z, step_x, step_z;
                G8Vec3_Sub(&diff_vec, &trap->pos, pos_ptr);
                dx_raw = diff_vec.x;
                abs_x = dx_raw;
                if (dx_raw < 0)
                    abs_x = -dx_raw;
                dz_raw = diff_vec.z;
                abs_z = dz_raw;
                if (dz_raw < 0)
                    abs_z = -dz_raw;
                mag_x = G8Math_DivS32(abs_x * G8_PULL_STEP_NUMER, abs_x + abs_z);
                mag_z = G8Math_DivS32(abs_z * G8_PULL_STEP_NUMER, abs_x + abs_z);
                step_x = G8Math_DivS32(abs_x, dx_raw) * mag_x;
                step_z = G8Math_DivS32(abs_z, dz_raw) * mag_z;
                pull_step.x = step_x;
                pull_step.y = 0;
                pull_step.z = step_z;
                G8Vec3_Add(&next_pos, &enemy->pos, &pull_step);
                G8EnemyActor_SetPos(enemy, &next_pos);
            }
        }
    }
}
