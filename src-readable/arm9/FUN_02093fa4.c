// FUN_02093fa4 - readable. matched: src/arm9/FUN_02093fa4.c
/* Resolve a quest rule by kind and stage index and execute its associated route action. */
#include <psz_ui_v4.h>

s32 QuestRoute_TriggerRuleEvent(s32 rule_kind, s32 stage_idx, void *event_desc, s32 exec_mode, void *extra_data)
{
    s32 rule_id = QuestRoute_FindMatchingRule(rule_kind, stage_idx);

    if (rule_id >= 0) {
        s32 route_flag = 0;
        s32 owner_id = QUEST_RULE_NONE;

        if (rule_kind == QUEST_RULE_KIND_EVENT_A || rule_kind == QUEST_RULE_KIND_EVENT_C) {
            if (exec_mode)
                route_flag = 1;
        } else if (rule_kind != QUEST_RULE_KIND_EVENT_B)
            owner_id = g_QuestCtxDat->owner_id;
        if (QuestRoute_ExecRuleAction(rule_id, event_desc, exec_mode, route_flag, owner_id, extra_data))
            return 1;
    }
    return 0;
}
