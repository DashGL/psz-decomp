// FUN_0206ffbc - readable. matched: src/arm9/FUN_0206ffbc.c
/* Release all three attached status effects on a player actor and return to idle state. */
#include <psz_gameplay_v5.h>

void PlayerActor_ClearStatusSlots(PlayerActor *actor)
{
    s32 slot_idx;

    if (!PlayerActor_IsActionLocked(actor)) {
        if (PlayerActor_PlayBlendedAction(actor, 0, actor->anim_bank_b, 4)) {
            for (slot_idx = 0; slot_idx < PLAYER_STATUS_SLOTS; ++slot_idx) {
                if (actor->status_fx_slots[slot_idx]) {
                    FieldEffect_Release(actor->status_fx_slots[slot_idx]);
                    actor->status_fx_slots[slot_idx] = 0;
                }
            }
            actor->status_cooldown = PLAYER_STATUS_COOLDOWN_RESET;
            actor->actor_flags &= ~PLAYER_FLAG_STATUS_ACTIVE;
            actor->state = 0;
        }
    }
}
