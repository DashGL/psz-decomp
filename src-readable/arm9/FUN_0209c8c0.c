// FUN_0209c8c0 - readable. matched: src/arm9/FUN_0209c8c0.c
/* Scan an AI condition rule array for the first matching, off-cooldown rule that selects a valid target. */
#include <psz_ui_v5.h>

s32 AiCondition_ScanMatchingRule(void *ai_ctx, s32 *out_target_id, s32 subject_arg, s32 filter_arg, s32 rule_count, AiConditionRule *rules, s16 *last_ticks, s16 cur_tick, s32 mask_bits, s32 mode_arg)
{
    s32 now_tick = cur_tick;
    s32 rule_idx;

    for (rule_idx = 0; rule_idx < rule_count; rule_idx++) {
        AiConditionRule *rule = &rules[rule_idx];
        if ((rule->flag_bits & mask_bits) &&
            AiCondition_CheckMask(ai_ctx, mode_arg, rule) &&
            now_tick - last_ticks[rule_idx] > rule->cooldown_limit) {
            s32 subject_val = AiCondition_EvalSubject(ai_ctx, subject_arg, rule);
            if (subject_val != AI_COND_TARGET_NONE) {
                *out_target_id = AiCondition_SelectTarget(ai_ctx, subject_val, filter_arg, rule);
                if (*out_target_id != AI_COND_TARGET_NONE)
                    break;
            }
        }
    }
    return rule_idx;
}
