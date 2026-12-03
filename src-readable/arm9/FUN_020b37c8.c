// FUN_020b37c8 - readable. matched: src/arm9/FUN_020b37c8.c
/* Update an individual Mag follower across follow, touch-screen rub interaction, and spin-out exit states. */
#include "psz_game_v10.h"

void MagFollower_Update(G10MagFollower *flw, VecFx32 *target_pos, int started)
{
    VecFx32 world_pos, delta, cam_pos, cam_copy, cur_pos, look_diff, next_anchor, fall_pos;
    int approach_mode, dx, dy;
    u16 yaw, touch_x, touch_y;
    G10CameraObj *active_cam;

    if (!flw->model)
        return;
    switch (flw->state) {
    case 0:
        flw->rub_frames = 0;
        if (!flw->move_mode)
            G10_FollowerUpdateIdle(flw, started);
        else
            G10_FollowerUpdateChase(flw, started);
        approach_mode = 0x21;
        G10_VecApproachTarget(&next_anchor, &flw->anchor_pos, target_pos, &approach_mode);
        flw->anchor_pos = next_anchor;
        G10_Vec3Add(&world_pos, &flw->anchor_pos, &flw->offset_vec);
        G10_FollowerSetPos(flw->model, &world_pos);
        G10_Vec3Sub(&delta, &world_pos, &flw->prev_pos);
        flw->prev_pos = world_pos;
        G10_FollowerSetYaw(flw->model, G10_FxAtan2Idx(-delta.x, -delta.z));
        break;
    case 1:
        if (!G10_TouchGetScreenPos(&touch_x, &touch_y))
            flw->state = 0;
        yaw = 0;
        if (G10_CamMgrUnk) {
            active_cam = G10_CamMgrUnk->cameras[G10_CamMgrUnk->active_idx];
            if (active_cam) {
                cam_pos = active_cam->eye;
                cam_copy.x = cam_pos.x;
                cam_copy.y = cam_pos.y;
                cam_copy.z = cam_pos.z;
                G10_Vec3Add(&cur_pos, &flw->anchor_pos, &flw->offset_vec);
                G10_Vec3Sub(&look_diff, &cam_copy, &cur_pos);
                yaw = G10_FxAtan2Idx(-look_diff.x, -look_diff.z);
                G10_FollowerSetYaw(flw->model, yaw);
            }
        }
        dx = flw->last_touch_x - touch_x;
        dy = flw->last_touch_y - touch_y;
        flw->last_touch_x = touch_x;
        flw->last_touch_y = touch_y;
        if (dx * dx + dy * dy >= G10_FOLLOWER_RUB_DIST_SQ) {
            ++flw->rub_frames;
            if (flw->rub_frames >= G10_FOLLOWER_RUB_TRIGGER_FRAMES) {
                flw->spin_yaw = yaw;
                flw->state = 2;
            }
        }
        break;
    case 2:
        flw->spin_yaw += G10_FOLLOWER_SPIN_STEP;
        G10_FollowerSetYaw(flw->model, G10_AS_U16(flw->spin_yaw));
        flw->offset_vec.y -= G10_FOLLOWER_FALL_STEP;
        G10_Vec3Add(&fall_pos, &flw->anchor_pos, &flw->offset_vec);
        G10_FollowerSetPos(flw->model, &fall_pos);
        if (flw->offset_vec.y < G10_FOLLOWER_FALL_MIN_Y) {
            G10_FollowerHide(flw->model);
            flw->state = 3;
        }
        break;
    case 3:
        break;
    }
}
