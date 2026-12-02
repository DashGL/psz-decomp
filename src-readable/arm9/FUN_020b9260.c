// FUN_020b9260 - readable. matched: src/arm9/FUN_020b9260.c
/* Build a percentage-scaled damage packet from src_actor and propagate its crit flag. */
#include <psz_engine_v2.h>

void DamageInfo_BuildScaled(DamageSourceActor *src_actor, DamagePacketOut *pkt)
{
    pkt->valid = 1;
    pkt->status_flags |= 1;
    pkt->primary_dmg = (src_actor->primary_power * src_actor->power_percent) / DAMAGE_SCALE_DENOM;
    pkt->secondary_dmg = (src_actor->secondary_power * src_actor->power_percent) / DAMAGE_SCALE_DENOM;
    if (src_actor->crit_flag == 1)
        pkt->effect_flags |= 1;
}
