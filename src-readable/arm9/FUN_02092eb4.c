// FUN_02092eb4 - readable. matched: src/arm9/FUN_02092eb4.c
/* Evaluate condition predicate cond_kind (0..7) against a StageTriggerObj and its targets. */
#include <psz_msg_ui.h>

int StageTrigger_EvalCondition(StageTriggerObj *trigger, int cond_kind)
{
    if (cond_kind == 0) {
        if (QuestPortalTarget_IsReady(trigger->target_a))
            return 1;
    } else if (cond_kind == 3) {
        if (QuestPortalTarget_IsReady(trigger->target_c))
            return 1;
    } else if (cond_kind == 4) {
        if (!QuestPortalTarget_IsReady(trigger->target_c))
            return 1;
    } else if (cond_kind == 2) {
        if (MsgUi_BoolEnum(*trigger->status_ptr & UI_TRIGGER_FLAG_B))
            return 1;
    } else if (cond_kind == 1) {
        if (QuestPortalTarget_IsReady(trigger->target_b))
            return 1;
    } else if (cond_kind == 5) {
        if (trigger->extra_flags & UI_TRIGGER_FLAG_B)
            return 1;
    } else if (cond_kind == 6) {
        if (QuestPortalTarget_IsReady(trigger->target_d))
            return 1;
    } else if (cond_kind == 7) {
        if (!QuestPortalTarget_IsReady(trigger->target_d))
            return 1;
    }
    return 0;
}
