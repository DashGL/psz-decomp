// FUN_020afbac - readable. matched: src/arm9/FUN_020afbac.c
/* Copy a boid actor's velocity, evaluate its speed ratio, and normalize and scale the direction. */
#include <psz_ui_v3.h>

void BoidActor_CalcNormalizedDir(VecFx32 *out_dir, BoidActor *boid)
{
    *out_dir = boid->velocity;
    FX_Div(boid->speed_metric - BOID_SPEED_BIAS, BOID_SPEED_DIVISOR);
    VecFx32_Normalize(out_dir);
    VecFx32_Scale(out_dir, BOID_DIR_SCALE);
}
