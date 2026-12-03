// FUN_0207f540 - readable. matched: src/arm9/FUN_0207f540.c
/* Apply a hit's status ailment and up to two stat buff/debuff slots to an actor's status state object. */
#define G9_USE_ARM_ABS
#define G9_SELF_0207F540
#include "psz_game_v9.h"

void StatusState_ApplyHit(G9StatusStateObj *state, G9StatusHitPayload *payload)
{
    s32 ailment_type, ailment_lv, dur_sec, slot_idx, buff_val, should_replace, prev_val;
    G9StatusBuffSlot *slot;
    if (G9_ENUM_BOOL(payload->hit_flags & G9_STATUS_FLAG_CLEAR_ALL))
        G9Status_ClearAilment(&state->ailment_type);
    if (state->ailment_type == 1 && G9_ENUM_BOOL(payload->hit_flags & G9_STATUS_FLAG_CLEAR_KIND1))
        G9Status_ClearAilment(&state->ailment_type);
    ailment_type = payload->ailment_type;
    if (ailment_type != -1) {
        ailment_lv = payload->ailment_level;
        G9Status_ClearAilment(&state->ailment_type);
        state->ailment_type = ailment_type;
        state->ailment_rate = G9Status_GetAilmentRate(state, ailment_type, ailment_lv);
        dur_sec = payload->custom_dur;
        if (dur_sec > 0)
            state->ailment_timer = G9_FX_ROUND_FLOAT(dur_sec);
        else
            state->ailment_timer = G9Status_GetAilmentDur(state, ailment_type, ailment_lv);
        state->ailment_level = ailment_lv;
    }
    for (slot_idx = 0; slot_idx < G9_BUFF_SLOT_COUNT; ++slot_idx) {
        buff_val = payload->buff_levels[slot_idx];
        if (buff_val) {
            slot = &state->slots[slot_idx];
            should_replace = 0;
            prev_val = slot->level;
            if (prev_val * buff_val <= 0)
                should_replace = 1;
            else {
                s32 magnitude = G9Math_Abs(buff_val);
                if (magnitude >= G9Math_Abs(prev_val))
                    should_replace = 1;
            }
            if (should_replace) {
                slot->duration = 0;
                slot->level = buff_val;
                if (payload->custom_dur > 0) {
                    dur_sec = payload->buff_durs[slot_idx];
                    slot->duration = G9_FX_ROUND_FLOAT(dur_sec);
                } else
                    slot->duration = G9Status_GetBuffDur(state, slot_idx, buff_val);
            }
        }
    }
}
