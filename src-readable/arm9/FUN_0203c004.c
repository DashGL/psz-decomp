// FUN_0203c004 - readable. matched: src/arm9/FUN_0203c004.c
/* Process pending reset flag bits on a player actor, restoring guard timers, chain, combo, and charge. */
#include <psz_stage_v5.h>

void PlayerActor_ProcessResetFlagsV5(PlayerActorV5 *actor)
{
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_RESET_GUARD)) {
        actor->guard_timers[0] = PLAYER_V5_GUARD_INIT_VAL;
        actor->guard_timers[1] = PLAYER_V5_GUARD_INIT_VAL;
        actor->guard_timers[2] = PLAYER_V5_GUARD_INIT_VAL;
        actor->guard_timers[3] = PLAYER_V5_GUARD_INIT_VAL;
        actor->flags &= ~PLAYER_V5_FLAG_RESET_GUARD;
    }
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_RESET_CHAIN)) {
        actor->chain_val = actor->chain_cap;
        actor->flags &= ~PLAYER_V5_FLAG_RESET_CHAIN;
    }
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_RESET_COMBO)) {
        actor->cur_combo_val = actor->base_combo_val;
        actor->flags &= ~PLAYER_V5_FLAG_RESET_COMBO;
    }
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_CLEAR_PENDING))
        actor->flags &= ~PLAYER_V5_FLAG_CLEAR_PENDING;
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_RESET_CHARGE)) {
        actor->charge_val = PLAYER_V5_CHARGE_INIT_VAL;
        actor->flags &= ~PLAYER_V5_FLAG_RESET_CHARGE;
    }
    if (STAGE_V5_HAS_FLAG(actor->flags, PLAYER_V5_FLAG_RESET_LOCK)) {
        actor->flags &= ~PLAYER_V5_FLAG_RESET_LOCK;
        actor->flags &= ~PLAYER_V5_FLAG_ALT_ACTION;
    }
}
