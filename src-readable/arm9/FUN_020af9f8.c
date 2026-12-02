// FUN_020af9f8 - readable. matched: src/arm9/FUN_020af9f8.c
/* Snapshot the boid position, randomize its vertical velocity, damp velocity, and integrate position. */
#include <psz_ui_v3.h>

void BoidActor_StepRandomVelocity(BoidActor *boid)
{
    boid->prev_position = boid->position;
    boid->velocity.y = UiV3_MulFx12Round(BoidRng_NextSigned(), BOID_VERTICAL_VEL_SCALE);
    VecFx32_Scale(&boid->velocity, BOID_VELOCITY_DAMP_SCALE);
    VecFx32_AddAssign(&boid->position, &boid->velocity);
}
