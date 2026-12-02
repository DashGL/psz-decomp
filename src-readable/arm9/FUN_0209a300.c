// FUN_0209a300 - readable. matched: src/arm9/FUN_0209a300.c
/* Release an active collision handle on a stage hit collider and invoke its registered proxy callback. */
#include <psz_ui_v5.h>

void StageHitProxy_ReleaseAndNotify(StageHitCollider *collider)
{
    StageHitTarget *target;

    if ((collider->state_flags & STAGE_HIT_FLAG_ACTIVE_A) || (collider->state_flags & STAGE_HIT_FLAG_ACTIVE_B))
        CollisionSys_ReleaseHandle(CollisionSys_GetInstance(), collider->hit_handle);
    target = StageHitTarget_FromEntry(StageHitRegistry_Find(g_StageHitRegistry, collider->proxy_id));
    if (target)
        target->vtable->slots[5](target);
}
