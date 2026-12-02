// FUN_020aa9e4 - readable. matched: src/arm9/FUN_020aa9e4.c
/* Populate an ActorHitInfo with power and accuracy scaled by actor->power_scale_pct. */
#include <psz_shop_ui.h>

void ActorAttack_BuildScaledHit(ActorStatObj *actor, ActorHitInfo *out_hit)
{
    out_hit->active = 1;
    out_hit->status_flags |= ACTOR_HIT_FLAG_ACTIVE;
    out_hit->scaled_power = (actor->base_power * actor->power_scale_pct) / ACTOR_HIT_PCT_DIVISOR;
    out_hit->scaled_accuracy = (actor->base_accuracy * actor->power_scale_pct) / ACTOR_HIT_PCT_DIVISOR;
    if (actor->hit_option == 1)
        out_hit->hit_flags |= ACTOR_HIT_FLAG_ACTIVE;
}
