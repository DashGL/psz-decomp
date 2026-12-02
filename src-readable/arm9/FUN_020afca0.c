// FUN_020afca0 - readable. matched: src/arm9/FUN_020afca0.c
/* Average active flock neighbor positions and emit a normalized cohesion steering vector toward their centroid. */
#include <psz_ui_v6.h>

void FlockBoid_SteerCohesion(VecFx32 *out_steer, FlockBoidObj *boid)
{
    VecFx32 centroid = g_FieldPlayerDefaultPrevPos;
    s32 neighbor_idx;

    for (neighbor_idx = 0; neighbor_idx < boid->neighbor_count; neighbor_idx++) {
        FlockBoidObj *neighbor = g_FlockNeighborList[neighbor_idx];
        if (neighbor)
            UiV6_Vec3Accumulate(&centroid, &neighbor->pos);
    }
    if (boid->neighbor_count) {
        s32 count = boid->neighbor_count;
        s32 count_fx = UIV6_INT_TO_FX32_ROUND(count);
        UiV6_Vec3ScaleInPlace(&centroid, FX_Div(FLOCK_FX32_ONE, count_fx));
    }
    UiV6_Vec3Sub(out_steer, &centroid, &boid->pos);
    UiV6_Vec3NormalizeInPlace(out_steer);
    UiV6_Vec3ScaleInPlace(out_steer, FLOCK_COHESION_FORCE);
}
