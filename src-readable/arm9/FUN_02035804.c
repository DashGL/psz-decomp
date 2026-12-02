// FUN_02035804 - readable. matched: src/arm9/FUN_02035804.c
/* Advance a stage actor for one frame, running active state/event/anim subsystems unless paused. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageActor_UpdateTickV5(StageActorTickCppV5 *actor)
{
    u32 is_active;

    StageActor_PreUpdateMoveV5(actor);
    STAGE_V5_CALC_ACTIVE(actor->pause_count, is_active);
    actor->OnTick();
    StageActor_ApplyKnockbackStepV5(actor);
    if (is_active)
        StageStateMachine_UpdateV5(actor->state_ctrl);
    if (is_active)
        StageActor_TickEventsV5(actor);
    StageActor_TickPartsV5(actor);
    StageActor_TickCollidersV5(actor);
    if (is_active)
        StageActor_TickAnimV5(actor);
    StageActor_TickCombatV5(actor);
    StageActor_PostUpdateV5(actor);
    actor->flags &= ~STAGE_ACTOR_FLAG_DIRTY_MOVE;
}

#ifdef __cplusplus
}
#endif
