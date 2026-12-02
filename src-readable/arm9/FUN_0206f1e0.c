// FUN_0206f1e0 - readable. matched: src/arm9/FUN_0206f1e0.c
/* Transition a living, unlocked player actor into stagger state (state 15) facing hit_heading. */
#include <psz_gameplay_v5.h>

void PlayerActor_StartStagger(PlayerActor *actor, u16 hit_heading)
{
    u32 cur_state = actor->state;

    if (cur_state != PLAYER_STATE_DEAD_B && cur_state != PLAYER_STATE_DEAD_A &&
        !PlayerActor_IsActionLocked(actor)) {
        actor->heading = hit_heading;
        actor->target_heading = hit_heading;
        if (PlayerActor_PlayAction(actor, PLAYER_ACTION_STAGGER, actor->anim_bank_b, 0)) {
            actor->actor_flags &= ~PLAYER_FLAG_STATUS_LOCK;
            PlayerActor_ApplyHitReaction(actor, 1, actor->stat_block);
            PlayerActor_ResetAnimPhase(actor, 0);
            actor->state = PLAYER_STATE_STAGGER;
        }
    }
}
