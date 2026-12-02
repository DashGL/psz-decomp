// FUN_0206fdc0 - readable. matched: src/arm9/FUN_0206fdc0.c
/* Accept emote trigger 1..4, start emote animation 20, set emote flags, and enter state 18. */
#include <psz_field_ai.h>

int PlayerAction_TryEnterEmote(FieldPlayerActor *actor, u32 reserved_a, u32 reserved_b, u32 emote_id)
{
    if (emote_id >= FIELD_PLAYER_EMOTE_MIN && emote_id < FIELD_PLAYER_EMOTE_LIMIT &&
        !PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_EMOTE, actor->run_anim_speed, FIELD_PLAYER_BLEND_STD)) {
            actor->emote_trigger = emote_id;
            if (actor->emote_timer < 0)
                actor->emote_timer = 0;
            actor->actor_flags |= FIELD_PLAYER_FLAG_EMOTE;
            actor->state = FIELD_PLAYER_STATE_EMOTE;
            actor->actor_flags |= FIELD_PLAYER_FLAG_ACTION_LOCK;
            return 1;
        }
    }
    return 0;
}
