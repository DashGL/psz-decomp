// FUN_020a360c - readable. matched: src/arm9/FUN_020a360c.c
/* Advance a stage pulse-gate's timer during opening or closing states, play its cue SFX, and tick its effect. */
#include <psz_ui_v5.h>

void StagePulseGateObj_Update(StagePulseGateObj *gate)
{
    VecFx32 open_sfx_pos, close_sfx_pos;

    if (gate->gate_state == STAGE_PULSE_STATE_OPENING) {
        if (!gate->cfg->disabled_flag) {
            gate->pulse_timer++;
            if (gate->pulse_timer > STAGE_PULSE_BASE_TICKS * (STAGE_PULSE_MAX_TIER - gate->cfg->speed_tier) &&
                !(gate->pulse_flags & STAGE_PULSE_FLAG_ON)) {
                open_sfx_pos = gate->pos;
                StageSfx_PlayAtPos(STAGE_PULSE_SFX_GROUP, STAGE_PULSE_SFX_ID, &open_sfx_pos);
                gate->pulse_flags |= STAGE_PULSE_FLAG_ON;
            }
        }
        if (!StageAudio_IsMuted())
            StageEffectObj_Tick(gate->effect_sub);
    } else if (gate->gate_state == STAGE_PULSE_STATE_CLOSING) {
        if (!gate->cfg->disabled_flag) {
            gate->pulse_timer++;
            if (gate->pulse_timer > STAGE_PULSE_BASE_TICKS * (STAGE_PULSE_MAX_TIER - gate->cfg->speed_tier) &&
                (gate->pulse_flags & STAGE_PULSE_FLAG_ON)) {
                close_sfx_pos = gate->pos;
                StageSfx_PlayAtPos(STAGE_PULSE_SFX_GROUP, STAGE_PULSE_SFX_ID, &close_sfx_pos);
                gate->pulse_flags &= ~STAGE_PULSE_FLAG_ON;
            }
        }
    }
    StageObj_UpdateBase(gate);
}
