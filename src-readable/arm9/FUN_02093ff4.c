// FUN_02093ff4 - readable. matched: src/arm9/FUN_02093ff4.c
/* Search the active quest rule table using the current profile difficulty and story flag. */
#include <psz_ui_v4.h>

s32 QuestRoute_FindMatchingRule(s32 rule_kind, s32 stage_idx)
{
    s32 match_id = QUEST_RULE_NONE;

    if (rule_kind != QUEST_RULE_NONE && QuestMgr_IsActive(QuestMgr_GetInstance())) {
        QuestRuleTable *rule_tbl = QuestMgr_GetRuleTable(QuestMgr_GetInstance());

        if (rule_tbl) {
            GameSettingsBlock *cfg = GameProfile_GetSettings(GameProfile_GetInstance());

            match_id = QuestRuleTable_Search(rule_tbl, rule_kind, cfg->difficulty, cfg->story_flag, stage_idx);
        }
    }
    return match_id;
}
