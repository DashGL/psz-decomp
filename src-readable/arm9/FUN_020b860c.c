// FUN_020b860c - readable. matched: src/arm9/FUN_020b860c.c
/* Submit a combat hit record, reset the actor state buffer, and release all three effect slots. */
#include <psz_engine_v2.h>

void CombatActor_ApplyHitAndClear(CombatHitActor *actor, const s16 *dmg_ptr)
{
    s32 slot_idx;

    CombatHit_Submit(actor->hit_ctx, actor->actor_slot, *dmg_ptr, 0, COMBAT_HIT_EVENT_KIND);
    ActorState_ResetBuf(actor->state_buf);
    for (slot_idx = 0; slot_idx < COMBAT_ACTOR_EFFECT_SLOTS; slot_idx++) {
        if (actor->fx_slots[slot_idx]) {
            ActorFx_ReleaseSlot(actor->fx_slots[slot_idx]);
            actor->fx_slots[slot_idx] = 0;
        }
    }
}
