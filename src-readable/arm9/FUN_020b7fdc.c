// FUN_020b7fdc - readable. matched: src/arm9/FUN_020b7fdc.c
/* Dispatch a party status query through the 27-entry handler table for actor_id. */
#include <psz_engine_v2.h>

s32 PartyStatus_DispatchQuery(s32 handler_idx, s32 actor_id)
{
    void *actor = ActorMgr_ResolveById(actor_id);

    if (handler_idx >= 0 && handler_idx < PARTY_STATUS_DISPATCH_COUNT &&
        g_PartyStatusHandlers[handler_idx].fn)
        return g_PartyStatusHandlers[handler_idx].fn(actor, g_PartyStatusHandlers[handler_idx].effect_id);
    return 0;
}
