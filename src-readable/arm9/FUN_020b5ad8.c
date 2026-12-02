// FUN_020b5ad8 - readable. matched: src/arm9/FUN_020b5ad8.c
/* Notify the global actor event manager with event ID 24 for target_id. */
#include <psz_engine_v2.h>

void ActorObj_NotifyFlag24(void *ctx, u32 target_id)
{
    ActorEventMgr_NotifyFlag(ActorEventMgr_GetInstance(), target_id, ACTOR_NOTIFY_EVENT_ID);
}
