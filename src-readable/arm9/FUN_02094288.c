// FUN_02094288 - readable. matched: src/arm9/FUN_02094288.c
/* Scan all entries in a quest rule table and return the first matching rule ID, or -1 if none. */
#include <psz_ui_v4.h>

s32 QuestRuleTable_Search(QuestRuleTable *rule_tbl, s32 rule_kind, s32 difficulty, s32 story_flag, s32 stage_idx)
{
    s32 entry_idx;

    if (rule_kind == QUEST_RULE_NONE)
        return QUEST_RULE_NONE;
    if (rule_tbl->rule_count && rule_tbl->rules) {
        for (entry_idx = 0; entry_idx < rule_tbl->rule_count; entry_idx++) {
            s32 matched_id = QuestRule_MatchEntry(&rule_tbl->rules[entry_idx], rule_kind, difficulty, story_flag, stage_idx);

            if (matched_id >= 0)
                return matched_id;
        }
    }
    return QUEST_RULE_NONE;
}
