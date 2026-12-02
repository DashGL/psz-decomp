// FUN_0203d2a4 - readable. matched: src/arm9/FUN_0203d2a4.c
/* Return 1 when the player actor has an active anchor and its lock-on target resolves to a live object. */
#include <psz_stage_v4.h>

s32 PlayerActor_HasValidLockTarget(PlayerActorV4 *actor)
{
    void *target = PartyActorMgr_ResolveObjV4(PartyActorMgr_GetSlotV4(g_PartyActorMgrV4, actor->lock_target_id));
    if (PlayerActor_HasAnchorV4(actor) == 1 && target)
        return 1;
    return 0;
}
