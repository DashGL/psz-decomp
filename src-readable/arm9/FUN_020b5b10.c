// FUN_020b5b10 - readable. matched: src/arm9/FUN_020b5b10.c
/* Forward param_val for event ID 24 to the global actor event manager. */
#include <psz_engine_v2.h>

void ActorObj_SetParam24(void *ctx, u32 target_id, u32 param_val)
{
    ActorEventMgr_SetParam(ActorEventMgr_GetInstance(), target_id, ACTOR_NOTIFY_EVENT_ID, param_val);
}
