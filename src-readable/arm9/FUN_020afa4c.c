// FUN_020afa4c - readable. matched: src/arm9/FUN_020afa4c.c
/* Accumulate boid separation/alignment/cohesion/bounds steering forces, clamp velocity, and update heading. */
#include <psz_ui_v7.h>

void BoidAgent_UpdateSteering(BoidAgent *agent, void *unused_ctx, void *flock_list)
{
    if (agent->idle_timer == 0) {
        VecFx32 accel_sum;

        if (BoidRng_NextFx() > BOID_IDLE_ROLL_THRESH)
            agent->idle_timer = BOID_IDLE_COOLDOWN;
        accel_sum = g_Vec3ZeroUnk;
        agent->prev_position = agent->position;
        Vec3_AddAssign(&agent->position, &agent->velocity);
        BoidAgent_GatherNeighbors(agent, flock_list);
        if (agent->neighbor_count > 0) {
            VecFx32 sep_vec;
            VecFx32 align_vec;
            VecFx32 coh_vec;

            BoidAgent_ComputeSeparation(&sep_vec, agent);
            Vec3_AddAssign(&accel_sum, &sep_vec);
            UiV7_VecMag(&accel_sum);
            BoidAgent_ComputeAlignment(&align_vec, agent);
            Vec3_AddAssign(&accel_sum, &align_vec);
            UiV7_VecMag(&accel_sum);
            BoidAgent_ComputeCohesion(&coh_vec, agent);
            Vec3_AddAssign(&accel_sum, &coh_vec);
            UiV7_VecMag(&accel_sum);
        }
        {
            VecFx32 bound_vec;
            BoidAgent_ComputeBounds(&bound_vec, agent);
            Vec3_AddAssign(&accel_sum, &bound_vec);
            UiV7_VecMag(&accel_sum);
        }
        accel_sum.y = 0;
        if (UiV7_VecMag(&accel_sum) > BOID_MAX_ACCEL) {
            Vec3_NormalizeInPlace(&accel_sum);
            Vec3_ScaleInPlace(&accel_sum, BOID_MAX_ACCEL);
        }
        agent->prev_velocity = agent->velocity;
        Vec3_AddAssign(&agent->velocity, &accel_sum);
        agent->speed = UiV7_VecMag(&agent->velocity);
        if (agent->speed > BOID_MAX_SPEED) {
            Vec3_NormalizeInPlace(&agent->velocity);
            Vec3_ScaleInPlace(&agent->velocity, BOID_MAX_SPEED);
            agent->speed = BOID_MAX_SPEED;
        }
        BoidAgent_UpdateHeading(agent);
        BoidAgent_ApplyTransform(agent);
    } else
        --agent->idle_timer;
}
