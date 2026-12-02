// FUN_020b7c20 - readable. matched: src/arm9/FUN_020b7c20.c
/* Resolve actor_id to its actor pointer when actor_id is valid, else return null. */
#include <psz_engine_v2.h>

void *TargetUnit_ResolveById(s32 actor_id)
{
    if (ActorId_IsValid(actor_id))
        return ActorMgr_ResolveById(actor_id);
    return 0;
}
