// FUN_0203ae74 - readable. matched: src/arm9/FUN_0203ae74.c
/* Accumulate a knockback velocity impulse into PlayerActor::knockback_vel. */
#include <psz_player.h>

void PlayerActor_AddKnockbackVel(PlayerActor *actor, VecFx32 *impulse)
{
    VecFx32 cur_vel;
    VecFx32 add_vel;
    VecFx32 sum_vel;

    vec3_copy(&cur_vel, &actor->knockback_vel);
    vec3_copy(&add_vel, impulse);
    vec3_set(&sum_vel, cur_vel.x + add_vel.x, cur_vel.y + add_vel.y, cur_vel.z + add_vel.z);
    add_vel = sum_vel;
    actor->knockback_vel.x = add_vel.x;
    actor->knockback_vel.y = add_vel.y;
    actor->knockback_vel.z = add_vel.z;
}
