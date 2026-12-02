// FUN_020afbdc - readable. matched: src/arm9/FUN_020afbdc.c
/* Compute a distance-clamped separation/attraction steering vector between a boid and its leader. */
#include <psz_ui_v6.h>

void FlockBoid_SteerSeparation(VecFx32 *out_steer, FlockBoidObj *boid)
{
    s32 force_mag = FX_Div(boid->leader_dist, FLOCK_STEER_DIST_REF);

    UiV6_Vec3Sub(out_steer, &boid->leader->pos, &boid->pos);
    if (force_mag < FLOCK_STEER_MIN_FORCE)
        force_mag = FLOCK_STEER_MIN_FORCE;
    if (force_mag > FLOCK_STEER_MAX_FORCE)
        force_mag = FLOCK_STEER_MAX_FORCE;
    UiV6_Vec3NormalizeInPlace(out_steer);
    if (boid->leader_dist < FLOCK_STEER_DIST_REF)
        UiV6_Vec3ScaleInPlace(out_steer, -force_mag);
    else if (boid->leader_dist > FLOCK_STEER_DIST_REF)
        UiV6_Vec3ScaleInPlace(out_steer, force_mag);
    else
        UiV6_Vec3ScaleInPlace(out_steer, 0);
}
