// FUN_020af9d8 - readable. matched: src/arm9/FUN_020af9d8.c
/* Record a boid actor's reference origin and add the displacement vector to its current position. */
#include <psz_ui_v3.h>

void BoidActor_StepPosition(BoidActor *boid, const VecFx32 *delta)
{
    boid->origin = *delta;
    VecFx32_AddAssign(&boid->position, delta);
}
