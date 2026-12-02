// FUN_020b92c8 - readable. matched: src/arm9/FUN_020b92c8.c
/* Build a direct unscaled damage packet from src_actor's primary and secondary power. */
#include <psz_engine_v2.h>

void DamageInfo_BuildDirect(DamageSourceActor *src_actor, DamagePacketOut *pkt)
{
    pkt->valid = 1;
    pkt->status_flags |= 1;
    pkt->primary_dmg = src_actor->primary_power;
    pkt->secondary_dmg = src_actor->secondary_power;
    pkt->effect_flags |= 1;
}
