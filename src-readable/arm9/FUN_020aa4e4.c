// FUN_020aa4e4 - readable. matched: src/arm9/FUN_020aa4e4.c
/* Populate an actor hit packet using the actor's full base power and base accuracy. */
#include <psz_ui_v2.h>

void ActorHitInfo_FillBaseStats(ActorCombatStats *actor, ActorHitPacket *packet)
{
    packet->active = 1;
    packet->status_flags |= ACTOR_HIT_FLAG_ENABLED;
    packet->power = actor->base_power;
    packet->accuracy = actor->base_accuracy;
    packet->hit_flags |= ACTOR_HIT_FLAG_ENABLED;
}
