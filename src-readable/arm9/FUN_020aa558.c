// FUN_020aa558 - readable. matched: src/arm9/FUN_020aa558.c
/* Populate an actor hit packet using the actor's secondary power and accuracy fields. */
#include <psz_ui_v2.h>

void ActorHitInfo_FillSubStats(ActorCombatStats *actor, ActorHitPacket *packet)
{
    packet->active = 1;
    packet->status_flags |= ACTOR_HIT_FLAG_ENABLED;
    packet->power = actor->sub_power;
    packet->accuracy = actor->sub_accuracy;
    packet->hit_flags |= ACTOR_HIT_FLAG_ENABLED;
}
