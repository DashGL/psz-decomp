// FUN_0209f1dc - readable. matched: src/arm9/FUN_0209f1dc.c
/* Unregister a scene slot's model, effect, and collider handles, destroy owned buffers, and zero its name. */
#include <psz_ui_v6.h>

void StageSceneSlot_ReleaseAll(StageSceneSlotObj *slot)
{
    StageSceneMgrObj *scene_mgr;
    StageDestroyObj *sub_obj;
    s32 char_idx;

    UiV6_StageSlotPreRelease(slot);
    scene_mgr = g_SceneMgrUnk;
    if (scene_mgr) {
        if (UiV6_SceneUnregisterEffect(scene_mgr, slot->effect_handle))
            slot->effect_handle = STAGE_HANDLE_INVALID;
        UiV6_SceneDetachModel(scene_mgr, slot->model_handle);
        if (UiV6_SceneUnregisterModel(scene_mgr, slot->model_handle))
            slot->model_handle = STAGE_HANDLE_INVALID;
        if (UiV6_SceneUnregisterCol(scene_mgr, slot->col_handle))
            slot->col_handle = STAGE_HANDLE_INVALID;
    }
    slot->model_handle = STAGE_HANDLE_INVALID;
    slot->effect_handle = STAGE_HANDLE_INVALID;
    slot->col_handle = STAGE_HANDLE_INVALID;
    if (slot->extra_buf) {
        psz_delete_array(slot->extra_buf);
        slot->extra_buf = 0;
    }
    sub_obj = slot->sub_obj;
    if (sub_obj) {
        if (sub_obj)
            sub_obj->vtbl->destroy(sub_obj);
        slot->sub_obj = 0;
    }
    for (char_idx = 0; char_idx < STAGE_SCENE_NAME_LEN; char_idx++)
        slot->name_buf[char_idx] = 0;
    slot->active_flag = 0;
}
