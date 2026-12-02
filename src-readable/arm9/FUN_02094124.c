// FUN_02094124 - readable. matched: src/arm9/FUN_02094124.c
/* Match a QuestRuleRecord against tag, either key, and optional secondary_id; return result_id or -1. */
#include <psz_msg_ui.h>

int QuestRule_MatchEntry(QuestRuleRecord *rule, int expected_tag, u32 key_a, u32 key_b, int secondary_id)
{
    if (rule->tag == expected_tag && (rule->match_a == key_a || rule->match_b == key_b)) {
        int required_sub = rule->secondary_id;

        if (required_sub < 0 || required_sub == secondary_id)
            return rule->result_id;
    }
    return -1;
}
