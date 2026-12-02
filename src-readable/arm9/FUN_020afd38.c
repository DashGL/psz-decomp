// FUN_020afd38 - readable. matched: src/arm9/FUN_020afd38.c
/* Invert a boid actor's velocity when its X or Z coordinate leaves its planar home bounds. */
#include <psz_ui_v3.h>

void BoidActor_BounceInBounds(BoidActor *boid)
{
    fx32 min_x = boid->origin.x - BOID_BOUND_HALF_EXTENT;
    fx32 max_x = boid->origin.x + BOID_BOUND_HALF_EXTENT;
    fx32 max_z = boid->origin.z + BOID_BOUND_HALF_EXTENT;
    fx32 min_z = boid->origin.z - BOID_BOUND_HALF_EXTENT;
    fx32 pos_x = boid->position.x;
    fx32 pos_z = boid->position.z;

    if (max_x < pos_x)
        VecFx32_Scale(&boid->velocity, BOID_BOUNCE_INVERT_SCALE);
    else if (pos_x < min_x)
        VecFx32_Scale(&boid->velocity, BOID_BOUNCE_INVERT_SCALE);
    else if (max_z < pos_z)
        VecFx32_Scale(&boid->velocity, BOID_BOUNCE_INVERT_SCALE);
    else if (pos_z < min_z)
        VecFx32_Scale(&boid->velocity, BOID_BOUNCE_INVERT_SCALE);
}
