// FUN_020aa520 - readable. matched: src/arm9/FUN_020aa520.c
/* Populate an actor hit packet with halved base power and zeroed accuracy. */
#include <psz_ui_v2.h>

void ActorHitInfo_FillHalfPower(ActorCombatStats *actor, ActorHitPacket *packet)
{
    packet->active = 1;
    packet->status_flags |= ACTOR_HIT_FLAG_ENABLED;
    packet->power = UiV2_HalfU16(actor->base_power);
    packet->accuracy = 0;
    packet->hit_flags |= ACTOR_HIT_FLAG_ENABLED;
}
