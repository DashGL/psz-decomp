// FUN_02041510 - readable. matched: src/arm9/FUN_02041510.c
// Resets a 14-byte SceneSkyHandles block (model, texture, and 5 anim slots) to 0xffff.

#include <psz_scene.h>

SceneSkyHandles *SceneSkyHandles_Reset(SceneSkyHandles *handles) {
    int i;
    handles->mdl_id = SCENE_HANDLE_NONE;
    handles->tex_id = SCENE_HANDLE_NONE;
    for (i = 0; i < SCENE_SKY_ANIM_SLOTS; i++)
        handles->anim_ids[i] = SCENE_HANDLE_NONE;
    return handles;
}
