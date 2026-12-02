// FUN_020384c4 - readable. matched: src/arm9/FUN_020384c4.c
/* Query attribute 17 for a player actor's PA slot via the global player manager. */
#include <psz_stage_v4.h>

u32 PlayerActor_QueryPAAttribute(PlayerActorV4 *actor)
{
    void *mgr = g_PlayerManagerV4;
    if (mgr)
        return PlayerManager_GetPAEntryV4(mgr, actor->pa_slot_idx, 17);
    return 0;
}
