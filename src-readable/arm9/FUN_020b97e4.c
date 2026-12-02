// FUN_020b97e4 - readable. matched: src/arm9/FUN_020b97e4.c
/* Return the actor's override stat when bit 16 is set, or query its base stat block. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 ActorState_GetOverrideOrBaseStat(ActorGaugeState *actor)
{
    if (ENG5_IS_BIT_SET(actor->state_flags, ACTOR_FLAG_STAT_OVERRIDE))
        return actor->override_stat;
    return ActorBase_GetStat(actor->base_stats);
}

#ifdef __cplusplus
}
#endif
