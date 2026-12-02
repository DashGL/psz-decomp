// FUN_0203e55c - readable. matched: src/arm9/FUN_0203e55c.c
/* If casting, release all active player effect slots and return to idle, then set aux flag 8. */
#include <psz_stage_ext.h>

void PlayerActor_AbortCastEffects(PlayerActorExt *actor)
{
    if (StageExt_PlayerIsCasting(actor)) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < PLAYER_EFFECT_SLOT_COUNT; slot_idx++) {
            if (actor->effect_slots[slot_idx]) {
                StageExt_PlayerReleaseFx(actor->effect_slots[slot_idx]);
                actor->effect_slots[slot_idx] = 0;
            }
        }
        StageExt_PlayerStopAndIdle(actor);
    }
    actor->aux_flags |= PLAYER_AUX_FLAG_ACTIVE;
}
