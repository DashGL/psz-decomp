// FUN_020afd94 - readable. matched: src/arm9/FUN_020afd94.c
/* Measure the distance between two distinct boids, returning a sentinel if beyond detection radius. */
#include <psz_ui_v3.h>

fx32 BoidActor_MeasureDistance(BoidActor *boid, BoidActor *other)
{
    fx32 dist;
    VecFx32 diff_vec;

    if (boid == other)
        return BOID_DIST_SENTINEL;
    VecFx32_Sub(&diff_vec, &boid->position, &other->position);
    dist = VEC_Mag(&diff_vec);
    if (boid->detect_radius <= dist)
        dist = BOID_DIST_SENTINEL;
    return dist;
}
