// FUN_02096fa4 - readable. matched: src/arm9/FUN_02096fa4.c
/* Score NPC target distance thresholds and update target-validity flags (25 and 26) in the blackboard. */
#include <psz_ui_v6.h>

void NpcBehavior_EvalDistanceAndTarget(NpcBehaviorCtrl *ctrl)
{
    s32 radius_sq;
    s32 dist_score;
    s32 thresh_idx;

    UiV6_Fx32MulVal(&radius_sq, &ctrl->engage_dist, &ctrl->engage_dist);
    dist_score = UiV6_ActorDistSqToPoint(&ctrl->anchor_pos, &radius_sq);
    for (thresh_idx = 0; thresh_idx < NPC_BB_DIST_THRESH_COUNT; thresh_idx++) {
        if (dist_score >= g_NpcDistThresholds[thresh_idx])
            UiV6_NpcBlackboardAddScore(ctrl->party_mgr->blackboard, ctrl->actor_box->actor_id,
                NPC_BB_KEY_DIST_NEAR, 1);
    }
    {
        s32 flag_ok = 0;
        void *target_actor = UiV6_ActorLookupById(ctrl->target_id);
        if (target_actor && !UiV6_ActorIsDeadOrGone(target_actor) && !UiV6_ActorHasStatus(target_actor, -1))
            flag_ok = 1;
        if (flag_ok)
            UiV6_NpcBlackboardSetFlag(ctrl->party_mgr->blackboard, ctrl->actor_box->actor_id, NPC_BB_KEY_TARGET_VALID);
        else
            UiV6_NpcBlackboardClearFlag(ctrl->party_mgr->blackboard, ctrl->actor_box->actor_id, NPC_BB_KEY_TARGET_VALID);
        flag_ok = 0;
        target_actor = UiV6_ActorLookupById(ctrl->target_id);
        if (target_actor && !UiV6_ActorIsDeadOrGone(target_actor) &&
            UiV6_ActorQueryFlag(target_actor, NPC_BB_STATUS_CHECK_A) == 1 &&
            !UiV6_ActorQueryFlag(target_actor, NPC_BB_STATUS_CHECK_B))
            flag_ok = 1;
        if (flag_ok)
            UiV6_NpcBlackboardSetFlag(ctrl->party_mgr->blackboard, ctrl->actor_box->actor_id, NPC_BB_KEY_TARGET_READY);
        else
            UiV6_NpcBlackboardClearFlag(ctrl->party_mgr->blackboard, ctrl->actor_box->actor_id, NPC_BB_KEY_TARGET_READY);
    }
}
