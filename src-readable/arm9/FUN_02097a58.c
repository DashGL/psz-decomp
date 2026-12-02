// FUN_02097a58 - readable. matched: src/arm9/FUN_02097a58.c
/* Scan the 3-entry status rule table and transition the NPC action controller on the first active effect. */
#include <psz_net_ext.h>

extern NpcStatusRule g_NpcStatusRuleTable[NPC_STATUS_RULE_COUNT];

s32 NpcActionCtrl_TryStatusTransition(NpcActionCtrl *ctrl)
{
    s32 rule_idx;

    for (rule_idx = 0; rule_idx < NPC_STATUS_RULE_COUNT; rule_idx++)
        if (PartyStatus_HasEffect(g_NpcStatusRuleTable[rule_idx].status_id, ctrl->actor_ref->actor_slot))
            break;
    if (rule_idx >= 0 && rule_idx < NPC_STATUS_RULE_COUNT) {
        ctrl->next_state = g_NpcStatusRuleTable[rule_idx].target_state;
        ctrl->next_param = g_NpcStatusRuleTable[rule_idx].status_id;
        NpcActionCtrl_ApplyTransition(ctrl);
        return 1;
    }
    return 0;
}
