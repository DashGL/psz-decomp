// FUN_0209e8a0 - readable. matched: src/arm9/FUN_0209e8a0.c
/* Drive interaction-based progress counters or camera focus transitions, then run the base stage object update. */
#include <psz_ui_v6.h>

void StageInteractObj_TickAndCamera(StageInteractObj *obj)
{
    s32 action = obj->action_code;
    s32 kind = obj->desc->kind;

    if (kind < STAGE_INTERACT_KIND_LIMIT) {
        s32 mode_tag = g_StageInteractKindMap[kind];
        if (mode_tag == g_StageInteractModeTags[1] || mode_tag == g_StageInteractModeTags[4]) {
            if (action == STAGE_INTERACT_ACT_DEC) {
                if (obj->counter_val > 0) {
                    --obj->counter_val;
                    UiV6_StageInteractSetProgress(UiV6_StageInteractMgrGet(), obj->counter_val);
                }
            } else if (action == STAGE_INTERACT_ACT_INC) {
                if (obj->counter_val < STAGE_INTERACT_COUNTER_MAX) {
                    ++obj->counter_val;
                    UiV6_StageInteractSetProgress(UiV6_StageInteractMgrGet(), obj->counter_val);
                }
                kind = obj->desc->kind;
                if (kind < STAGE_INTERACT_KIND_LIMIT) {
                    mode_tag = g_StageInteractKindMap[kind];
                    if (mode_tag == g_StageInteractModeTags[1] || mode_tag == g_StageInteractModeTags[4])
                        UiV6_StageInteractNotifySub(obj->effect_sub);
                }
            }
            if (action == STAGE_INTERACT_ACT_ALT_DEC && obj->counter_val > 0) {
                --obj->counter_val;
                UiV6_StageInteractSetProgress(UiV6_StageInteractMgrGet(), obj->counter_val);
            }
        } else if (action == STAGE_INTERACT_ACT_INC) {
            if (UiV6_StageInteractIsInRange(obj)) {
                if (!(obj->cam_flags & STAGE_INTERACT_CAM_FLAG)) {
                    if (g_SceneMgrUnk)
                        UiV6_SceneCamEnterFocus(g_SceneMgrUnk, 1, STAGE_INTERACT_CAM_SPEED);
                    obj->cam_flags |= STAGE_INTERACT_CAM_FLAG;
                }
            } else if (obj->cam_flags & STAGE_INTERACT_CAM_FLAG) {
                if (g_SceneMgrUnk)
                    UiV6_SceneCamRestoreFocus(g_SceneMgrUnk, 1, obj->cam_target, STAGE_INTERACT_CAM_SPEED);
                obj->cam_flags &= ~STAGE_INTERACT_CAM_FLAG;
            }
        }
    }
    UiV6_StageObjBaseUpdate(obj);
}
