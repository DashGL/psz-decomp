// FUN_020af8e0 - readable. matched: src/arm9/FUN_020af8e0.c
/* Construct a flock/particle boid object with template zero vectors and randomized initial position and velocity. */
#include <psz_ui_v6.h>

FlockBoidObj *FlockBoid_Ctor(FlockBoidObj *boid)
{
    s32 rand_delta;

    boid->vtable = g_FlockBoidVtable;
    boid->boid_id = -1;
    boid->radius = FLOCK_BOID_INIT_RADIUS;
    boid->pos = g_ZeroVecFx32Unk;
    boid->vel = g_ZeroVecFx32Unk;
    boid->accel = g_ZeroVecFx32Unk;
    boid->state_val = 0;
    boid->speed = 0;
    boid->neighbor_count = 0;
    boid->steer_a = 0;
    boid->leader = 0;
    boid->leader_dist = FLOCK_BOID_MAX_DIST;
    boid->target_pos = g_ZeroVecFx32Unk;
    boid->home_pos = g_ZeroVecFx32Unk;
    boid->timer_a = 0;
    boid->timer_b = 0;
    rand_delta = UiV6_FlockRandFx() - FLOCK_BOID_RAND_HALF;
    boid->pos.x = UIV6_FX32_MUL_ROUND(rand_delta, FLOCK_BOID_POS_SCALE);
    rand_delta = UiV6_FlockRandFx() - FLOCK_BOID_RAND_HALF;
    boid->pos.z = UIV6_FX32_MUL_ROUND(rand_delta, FLOCK_BOID_POS_SCALE);
    boid->vel.x = UiV6_FlockRandFx() - FLOCK_BOID_RAND_HALF;
    boid->vel.z = UiV6_FlockRandFx() - FLOCK_BOID_RAND_HALF;
    boid->speed = VEC_Mag(&boid->vel);
    return boid;
}
