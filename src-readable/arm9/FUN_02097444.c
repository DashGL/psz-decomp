// FUN_02097444 - readable. matched: src/arm9/FUN_02097444.c
/* Evaluate leader-follow (state 4) or combat-assist (state 2) triggers for an NPC behavior controller. */
#include <psz_ui_v6.h>

s32 NpcBehavior_PollFollowOrAssist(NpcBehaviorCtrl *ctrl)
{
    s32 assist_spec;
    u8 assist_pair[2];
    s32 cur_state = ctrl->behavior_state;

    if (cur_state == NPC_BEHAVIOR_STATE_FOLLOW) {
        UiV6_NpcBehaviorSetTarget(ctrl, UiV6_GetLeaderActorId());
        if (UiV6_NpcBehaviorTryTrigger(ctrl, g_NpcFollowDefaultSpec))
            return 1;
    } else if (cur_state == NPC_BEHAVIOR_STATE_ASSIST) {
        if (UiV6_IsFieldCombatActive()) {
            assist_pair[0] = g_NpcAssistDefaultPair[2];
            assist_pair[1] = g_NpcAssistDefaultPair[3];
            UiV6_NpcBehaviorSetTarget(ctrl, UiV6_GetLeaderActorId());
            UiV6_NpcBehaviorBuildAssist(&assist_spec, ctrl, assist_pair);
            if (!UiV6_NpcBehaviorTryTrigger(ctrl, &assist_spec))
                UiV6_NpcBehaviorApplyAssist(ctrl, assist_pair);
            return 1;
        }
    }
    return 0;
}
