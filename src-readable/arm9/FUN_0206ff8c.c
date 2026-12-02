// FUN_0206ff8c - readable. matched: src/arm9/FUN_0206ff8c.c
/* Start special wait animation 20 and enter wait state 8 when trigger_id equals 1. */
#include <psz_field_ai.h>

void PlayerAction_EnterSpecialWait(FieldPlayerActor *actor, u32 reserved_a, u32 reserved_b, s32 trigger_id)
{
    if (trigger_id == FIELD_PLAYER_WAIT_TRIGGER && !PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_EMOTE, actor->run_anim_speed, FIELD_PLAYER_BLEND_STD))
            actor->state = FIELD_PLAYER_STATE_WAIT;
    }
}
