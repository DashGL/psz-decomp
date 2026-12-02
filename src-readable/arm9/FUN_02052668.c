// FUN_02052668 - readable. matched: src/arm9/FUN_02052668.c
/* Apply a knockback impulse, angle cosine lookup, scaled power, and clamped mode [0..7]. */
#include <psz_combat.h>

void BattleKnockback_Apply(BattleKnockbackState *kb_state, s32 power_val, s32 angle_val, s32 kb_mode)
{
    if (power_val > 0) {
        s32 scaled_val = power_val;
        s32 unused_out;

        kb_state->power = power_val;
        kb_state->angle = angle_val;
        if (angle_val == KNOCKBACK_ANGLE_NONE)
            kb_state->cos_dir = KNOCKBACK_COS_DEFAULT;
        else
            kb_state->cos_dir = COMBAT_FX_COS_FROM_ANGLE(angle_val);
        BattleKnockback_ScaleValue(&unused_out, &scaled_val);
        kb_state->scaled_power = scaled_val;
        if (kb_mode >= 0 && kb_mode <= KNOCKBACK_MODE_MAX)
            kb_state->mode = kb_mode;
        else
            kb_state->mode = KNOCKBACK_MODE_MAX;
    }
}
