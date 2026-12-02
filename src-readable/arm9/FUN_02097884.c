// FUN_02097884 - readable. matched: src/arm9/FUN_02097884.c
/* Load an NPC action preset's optional state fields and refresh its active action config when changed. */
#include <psz_ui_v6.h>

void NpcBehavior_ApplyActionPreset(NpcBehaviorCtrl *ctrl, s32 preset_idx, s32 force_reload)
{
    s16 preset_fields[4];
    s32 action_cfg[4];
    s32 action_changed = 0;
    s32 action_id;

    if (!UiV6_NpcDataLoadPresetFields(UiV6_NpcDataMgrGet(), preset_fields, ctrl->member_idx, preset_idx))
        return;
    if (preset_fields[0] != -1) {
        s32 radius_val;
        ctrl->behavior_state = preset_fields[0];
        UiV6_NpcDataLoadSearchRadius(&radius_val, UiV6_NpcDataMgrGet(), ctrl->member_idx, ctrl->behavior_state);
        ctrl->search_radius = radius_val;
    }
    if (preset_fields[1] != -1)
        ctrl->sub_state = preset_fields[1];
    if (preset_fields[2] != -1)
        ctrl->target_mode = preset_fields[2];
    action_id = preset_fields[3];
    if (action_id == -1)
        return;
    action_changed = 0;
    if (ctrl->action_id != action_id || force_reload) {
        if (UiV6_NpcDataLoadActionCfg(UiV6_NpcDataMgrGet(), action_cfg, ctrl->member_idx, action_id)) {
            if (UiV6_NpcActorApplyActionCfg(ctrl->actor_box, action_cfg, force_reload)) {
                action_changed = 1;
                ctrl->action_id = action_id;
            } else if (force_reload) {
                action_changed = 1;
                ctrl->action_id = action_id;
            }
        }
    }
    if (action_changed) {
        s32 engage_val;
        ctrl->state_flags |= NPC_BEHAVIOR_FLAG_ACTION_DIRTY;
        UiV6_NpcDataLoadEngageDist(&engage_val, UiV6_NpcDataMgrGet(), ctrl->member_idx, action_id);
        ctrl->engage_dist = engage_val;
    }
}
