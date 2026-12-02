// FUN_020b9730 - readable. matched: src/arm9/FUN_020b9730.c
/* Convert a damage ratio into a tiered gauge charge increment clamped at 10000. */
#include <psz_engine_v5.h>

void ActorGauge_AddDamageCharge(ActorGaugeState *actor, s32 dmg_amount, s32 max_hp)
{
    if (Actor_IsPlayerControlled(actor) &&
        ActorRank_GetLevel(actor->rank_state) >= ACTOR_GAUGE_MIN_LEVEL &&
        !Actor_IsIncapacitated(actor)) {
        ActorGaugeTable *gauge_tbl = Actor_GetGaugeTable(actor);

        if (gauge_tbl) {
            s32 dmg_ratio = (-dmg_amount * ACTOR_GAUGE_RATIO_SCALE) / max_hp;
            s32 diff_idx = Stage_GetDifficultyRank() - 1;

            if (dmg_ratio >= 0 && dmg_ratio <= ACTOR_GAUGE_RATIO_SCALE &&
                diff_idx >= 0 && diff_idx < 4) {
                s32 tier_idx;

                for (tier_idx = 0; tier_idx < ACTOR_GAUGE_TIER_COUNT; tier_idx++) {
                    if (gauge_tbl->ratio_thresholds[tier_idx] > dmg_ratio ||
                        tier_idx == ACTOR_GAUGE_TIER_COUNT - 1) {
                        s32 delta = (gauge_tbl->tier_weights[tier_idx] *
                                     gauge_tbl->level_scales[diff_idx] *
                                     gauge_tbl->global_scale) / ACTOR_GAUGE_RATIO_SCALE;
                        actor->charge_value += delta;
                        break;
                    }
                }
                if (actor->charge_value > ACTOR_GAUGE_MAX_VALUE)
                    actor->charge_value = ACTOR_GAUGE_MAX_VALUE;
            }
        }
    }
}
