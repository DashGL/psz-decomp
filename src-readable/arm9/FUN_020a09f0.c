// FUN_020a09f0 - readable. matched: src/arm9/FUN_020a09f0.c
/* Unregister a stage scene node's handles, restore its camera index, destroy children, and zero its pose. */
#include <psz_ui_v6.h>

void StageSceneNode_Teardown(StageSceneNodeObj *node)
{
    StageSceneMgrObj *scene_mgr = g_SceneMgrUnk;
    StageDestroyObj *child;
    VecFx32 zero_pos;

    if (scene_mgr) {
        if (node->extra_handle) {
            UiV6_SceneReleaseExtra(scene_mgr, node->extra_handle);
            node->extra_handle = 0;
        }
        if (node->effect_handle != STAGE_HANDLE_INVALID) {
            UiV6_SceneUnregisterEffect(scene_mgr, node->effect_handle);
            node->effect_handle = STAGE_HANDLE_INVALID;
            node->effect_ref = 0;
        }
        if (node->model_handle != STAGE_HANDLE_INVALID) {
            UiV6_SceneUnregisterModel(scene_mgr, node->model_handle);
            node->model_handle = STAGE_HANDLE_INVALID;
            node->model_ref = 0;
        }
        if (node->saved_cam_idx != STAGE_SCENE_CAM_MODE_NONE) {
            scene_mgr->active_cam_idx = node->saved_cam_idx;
            node->saved_cam_idx = STAGE_SCENE_CAM_MODE_NONE;
        }
    }
    child = node->child_a;
    if (child) {
        if (child)
            child->vtbl->destroy(child);
        node->child_a = 0;
    }
    child = node->child_b;
    if (child) {
        if (child)
            child->vtbl->destroy(child);
        node->child_b = 0;
    }
    zero_pos.x = 0;
    zero_pos.y = 0;
    zero_pos.z = 0;
    node->saved_pos = zero_pos;
    node->saved_yaw = 0;
}
