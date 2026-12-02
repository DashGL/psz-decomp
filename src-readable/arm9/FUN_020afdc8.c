// FUN_020afdc8 - readable. matched: src/arm9/FUN_020afdc8.c
/* Update a boid actor's 16-bit heading from its negated planar velocity with a half-turn offset. */
#include <psz_ui_v3.h>

void BoidActor_UpdateHeading(BoidActor *boid)
{
    boid->heading = FX_Atan2Idx(0u - boid->velocity.x, 0u - boid->velocity.z);
    boid->heading += SHOP_ANGLE_HALF_TURN;
}
