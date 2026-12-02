// FUN_0209d2f4 - readable. matched: src/arm9/FUN_0209d2f4.c
/* Spawn an explosion effect on trigger phase 0 and apply distance-attenuated camera shake to the active camera. */
#include <psz_ui_v6.h>

void StageObject_TriggerExplosionShake(StageBaseObj *obj, s32 phase)
{
    if (phase == 0) {
        VecFx32 fx_pos = obj->pos;
        FieldPlayerActor *player;

        UiV6_SpawnStageFxAt(STAGE_EXPLODE_FX_GROUP, STAGE_EXPLODE_FX_ID, &fx_pos);
        player = UiV6_GetLocalPlayerActor();
        if (player) {
            VecFx32 player_pos = player->pos;
            VecFx32 delta_pos;
            VecFx32 obj_pos = obj->pos;
            s32 dist;
            s32 falloff;
            s32 shake_strength;

            delta_pos.x = player_pos.x - obj_pos.x;
            delta_pos.y = player_pos.y - obj_pos.y;
            delta_pos.z = player_pos.z - obj_pos.z;
            dist = VEC_Mag(&delta_pos);
            falloff = 0;
            if (dist > STAGE_SHAKE_DIST_BASE)
                falloff = dist - STAGE_SHAKE_DIST_BASE;
            shake_strength = STAGE_SHAKE_STRENGTH_BASE - falloff;
            {
                StageSceneMgrObj *scene_mgr = g_SceneCamMgrDat;
                if (scene_mgr) {
                    StageCamObj *cam = scene_mgr->cameras[scene_mgr->active_cam_idx];
                    if (cam)
                        cam->vtbl->apply_shake(cam, shake_strength, STAGE_SHAKE_FRAMES);
                }
            }
        }
    }
}
