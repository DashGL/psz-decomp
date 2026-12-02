// FUN_020974c4 - readable. matched: src/arm9/FUN_020974c4.c
/* Select a target actor for an NPC according to its configured search mode and commit the target ID. */
#include <psz_ui_v6.h>

s32 NpcBehavior_SelectTargetByMode(NpcBehaviorCtrl *ctrl)
{
    s32 target_id = -1;
    VecFx32 leader_pos;

    switch (ctrl->target_mode) {
    case NPC_TARGET_MODE_LEADER_NEAR:
        if (UiV6_ActorGetPosition(UiV6_GetLeaderActorId(), &leader_pos)) {
            s32 radius_sq_leader;
            UiV6_Fx32MulVal(&radius_sq_leader, &ctrl->search_radius, &ctrl->search_radius);
            target_id = UiV6_NpcPartyFindTargetA(ctrl->party_mgr, ctrl->member_idx, &leader_pos, &radius_sq_leader);
        }
        break;
    case NPC_TARGET_MODE_SELF_NEAR: {
        s32 radius_sq_self;
        UiV6_Fx32MulVal(&radius_sq_self, &ctrl->search_radius, &ctrl->search_radius);
        target_id = UiV6_NpcPartyFindTargetA(ctrl->party_mgr, ctrl->member_idx, &ctrl->anchor_pos, &radius_sq_self);
        break;
    }
    case NPC_TARGET_MODE_ALT: {
        s32 radius_sq_alt;
        UiV6_Fx32MulVal(&radius_sq_alt, &ctrl->search_radius, &ctrl->search_radius);
        target_id = UiV6_NpcPartyFindTargetB(ctrl->party_mgr, ctrl->member_idx, &ctrl->anchor_pos, &radius_sq_alt);
        break;
    }
    default: {
        s32 radius_sq_def;
        UiV6_Fx32MulVal(&radius_sq_def, &ctrl->search_radius, &ctrl->search_radius);
        target_id = UiV6_NpcPartyFindTargetA(ctrl->party_mgr, ctrl->member_idx, &ctrl->anchor_pos, &radius_sq_def);
        break;
    }
    }
    UiV6_NpcBehaviorSetTarget(ctrl, target_id);
    return target_id != -1;
}
