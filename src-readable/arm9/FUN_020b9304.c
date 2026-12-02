// FUN_020b9304 - readable. matched: src/arm9/FUN_020b9304.c
/* Build a damage packet with halved primary power and zero secondary power. */
#include <psz_engine_v2.h>

void DamageInfo_BuildHalfPrimary(DamageSourceActor *src_actor, DamagePacketOut *pkt)
{
    pkt->valid = 1;
    pkt->status_flags |= 1;
    pkt->primary_dmg = ENG2_HALF_U32(src_actor->primary_power);
    pkt->secondary_dmg = 0;
    pkt->effect_flags |= 1;
}
