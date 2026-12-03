// FUN_02032a9c - readable. matched: src/arm9/FUN_02032a9c.c
/* Match area trigger rules against the current area key and save progress level, toggling quest HUD flags. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void AreaEvent_ApplyTriggerRules(void *flow_ctx, s8 *area_key)
{
    if (!G9AreaSync_IsReady(g_G9AreaSyncBuf))
        return;
    {
        bool valid_key = false;
        if (area_key[0] == G9_TRIGGER_KEY_TYPE_AREA)
            valid_key = true;
        if (!valid_key)
            return;
    }
    G9AreaEventDesc *event_desc = G9_AS_AREA_EVENT_DESC(G9AreaEventMgr_GetActive(G9AreaEventMgr_GetInstance()));
    if (!event_desc)
        return;
    G9AreaTriggerRule *rules = event_desc->rules;
    if (!rules)
        return;
    u32 rule_count;
    s32 off_id, on_id;
    s32 selector = area_key[1];
    s32 sub_id = area_key[2];
    bool sub_flag = G9GameFlow_CheckSubFlag(flow_ctx, sub_id);
    G9SaveProgressSlot *save_slot = G9_AS_SAVE_PROGRESS(G9SaveMgr_GetActiveSlot(G9SaveMgr_GetInstance()));
    rule_count = event_desc->rule_count;
    u32 rule_idx = 0;
    bool is_zero = (sub_id == 0);
    s32 progress_lvl = save_slot->progress_level;
    for (; rule_idx < rule_count; rule_idx++) {
        G9AreaTriggerRule *rule = &rules[rule_idx];
        if (rule->Match(selector, is_zero, sub_flag, progress_lvl)) {
            s32 flag_idx;
            for (flag_idx = 0; flag_idx < G9_TRIGGER_FLAG_SLOTS; flag_idx++) {
                off_id = rule->off_ids[flag_idx];
                if (off_id >= 0)
                    G9QuestHud_SetFlag(G9QuestHud_GetInstance(), off_id, 0);
            }
            for (flag_idx = 0; flag_idx < G9_TRIGGER_FLAG_SLOTS; flag_idx++) {
                on_id = rule->on_ids[flag_idx];
                if (on_id >= 0)
                    G9QuestHud_SetFlag(G9QuestHud_GetInstance(), on_id, 1);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
