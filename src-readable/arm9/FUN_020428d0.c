// FUN_020428d0 - readable. matched: src/arm9/FUN_020428d0.c
/* Roll the 64-bit stage RNG and select one of ten randomized branch parameter layouts when triggered. */
#include <psz_stage_v5.h>

void StageEvent_PickRandomBranchV5(StageEventRandStateV5 *ev_state)
{
    if (ev_state->trigger_kind == AI_EVENT_TRIGGER_KIND) {
        u32 roll;
        STAGE_V5_RNG_NEXT_MOD10(roll);
        if (roll < 6) {
            ev_state->mode_val = roll;
            ev_state->main_a = ev_state->src_val;
            ev_state->main_b = ev_state->src_arg;
            ev_state->main_c = 0;
            ev_state->main_d = 0;
        } else if (roll <= 7) {
            u32 signed_val = ev_state->src_val;
            if (roll != 6)
                signed_val = 0u - signed_val;
            ev_state->alt_a_val = signed_val;
            ev_state->alt_a_arg = ev_state->src_arg;
            ev_state->alt_a_zero = 0;
        } else {
            u32 signed_val = ev_state->src_val;
            if (roll != 8)
                signed_val = 0u - signed_val;
            ev_state->alt_b_val = signed_val;
            ev_state->alt_b_arg = ev_state->src_arg;
            ev_state->alt_b_zero = 0;
        }
    }
}
