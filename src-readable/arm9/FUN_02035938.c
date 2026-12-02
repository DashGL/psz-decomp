// FUN_02035938 - readable. matched: src/arm9/FUN_02035938.c
/* Resolve the actor's target party actor and invoke its virtual slot 15 notification. */
#include <psz_stage_col.h>

void StageActor_DispatchTargetSlot15(StageActor *actor)
{
    StageActorTarget *target = PartyActorMgr_ResolveObj(PartyActorMgr_GetSlot(g_PartyActorMgr, actor->target_actor_id));
    if (target)
        target->vtable->on_notify(target, actor);
}
