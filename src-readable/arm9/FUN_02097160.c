// FUN_02097160 - readable. matched: src/arm9/FUN_02097160.c
/* Choose the next NPC action from the blackboard evaluator and update the selected target actor on hit. */
#include <psz_ui_v6.h>

s32 NpcBehavior_SelectNextAction(NpcBehaviorCtrl *ctrl, s32 *out_action)
{
    s32 action_count = UiV6_NpcDataGetActionCount(UiV6_NpcDataMgrGet(), ctrl->member_idx);
    s32 other_param = UiV6_NpcDataGetOtherParam(UiV6_NpcDataMgrGet(), ctrl->member_idx);
    s32 chosen_actor = -1;
    NpcPartyOwnerRef *party_mgr = ctrl->party_mgr;
    s32 self_id = ctrl->actor_box->actor_id;
    s32 member_kind = UiV6_NpcPartyGetMemberKind(party_mgr, ctrl->member_idx);
    s32 chosen_action = UiV6_NpcBlackboardChooseAction(
        party_mgr->blackboard, &chosen_actor, self_id, ctrl->target_id, action_count, other_param,
        member_kind, party_mgr->behavior_param, 1u << party_mgr->tactic_bit, &ctrl->behavior_state);

    if (chosen_action >= 0 && chosen_action < action_count) {
        *out_action = chosen_action;
        UiV6_NpcBehaviorSetTarget(ctrl, chosen_actor);
        return 1;
    }
    return 0;
}
