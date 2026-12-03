// FUN_0203cc8c - readable. matched: src/arm9/FUN_0203cc8c.c
/* Update the active camera target position, follow yaw, snap behavior, and lock mode from the local player. */
#define FB_SELF_0203CC8C
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void LocalPlayer_UpdateCameraTarget(FbCamPlayer *player)
{
    char *raw = FB_CHAR_PTR(player);
    char *manager = FB_CHAR_PTR(g_FbPlayerMgrPtr);
    FbCameraObj *camera;
    char *part_or_warp;
    u32 action_state;

    if (!manager)
        return;
    camera = FB_CAM_ACTIVE(manager);
    if (!camera)
        return;

    if (FB_LP_U32(raw, 0x250) & 1)
        FB_CAM_FLAGS(camera) |= 2;
    else
        FB_CAM_FLAGS(camera) &= ~2u;

    if (FB_LP_U32(raw, 140)) {
        if (FbModel_HasRootMotion(FB_PTR(FB_LP_U32(raw, 140)), 0)) {
            FbTransform43 node_xform;
            FbMat33U32 node_mat;
            FbVec3U32 cur_target;

            FbVec3_CopyInto(&cur_target, camera->GetTargetPos());
            if (FbModel_GetNodeTransform(FB_PTR(FB_LP_U32(raw, 140)), 0, &node_xform, &node_mat) == 1) {
                part_or_warp = FbPlayer_GetAnimPart(raw, FB_LP_U32(raw, 208));
                action_state = FB_LP_U32(raw, 576);
                if (action_state == 12 && part_or_warp) {
                    if (!FB_CAM_PART_FLAG_A(part_or_warp) && !FB_CAM_PART_FLAG_B(part_or_warp)) {
                        camera->SetTargetPos(node_xform.w[9], cur_target.y, node_xform.w[11]);
                        camera->SetFollowYaw(FB_LP_U16(raw, 194));
                    } else {
                        camera->SetTargetPos(FB_LP_U32(raw, 156), cur_target.y, FB_LP_U32(raw, 164));
                        camera->SetFollowYaw(FB_LP_U16(raw, 194));
                    }
                } else if (action_state - 9 <= 2) {
                    camera->SetTargetPos(node_xform.w[9], cur_target.y, node_xform.w[11]);
                    camera->SetFollowYaw(FB_LP_U16(raw, 192));
                } else {
                    camera->SetTargetPos(node_xform.w[9], cur_target.y, node_xform.w[11]);
                    camera->SetFollowYaw(FB_LP_U16(raw, 194));
                }
            }
            if (FbPlayer_CanSnapCamera(raw) && FbInput_IsPressed(512) && !FbInput_IsPressed(1024) && !FB_LP_U32(raw, 0xe28)) {
                FbVec3U32 lock_pos;

                if (FbPlayer_FindLockTarget(raw, &lock_pos) == 1)
                    FbPlayer_FacePosition(raw, FB_MAKE_VEC3_RET(lock_pos.x, lock_pos.y, lock_pos.z));
                camera->SnapYaw(FB_U16(FB_LP_U16(raw, 192) + 32768));
            }
        } else if (FbPlayer_CanSnapCamera(raw) && FbInput_IsPressed(512) && !FbInput_IsPressed(1024) && !FB_LP_U32(raw, 0xe28)) {
            FbVec3U32 lock_pos;

            if (FbPlayer_FindLockTarget(raw, &lock_pos) == 1)
                FbPlayer_FacePosition(raw, FB_MAKE_VEC3_RET(lock_pos.x, lock_pos.y, lock_pos.z));
            camera->SetTargetPos(FB_LP_U32(raw, 180), FB_LP_U32(raw, 184), FB_LP_U32(raw, 188));
            camera->SnapYaw(FB_U16(FB_LP_U16(raw, 192) + 32768));
        } else if (player->IsAiming()) {
            camera->SetTargetPos(FB_LP_U32(raw, 180), FB_LP_U32(raw, 184), FB_LP_U32(raw, 188));
            camera->SetFollowYaw(FB_LP_U16(raw, 194));
            camera->SetAimYaw(FB_U16(FB_LP_U16(raw, 318) + 32768));
        } else {
            if (FB_LP_U32(raw, 576) == 28 || FB_LP_U32(raw, 576) == 22)
                camera->SetTargetPos(FB_LP_U32(raw, 156), FB_LP_U32(raw, 160), FB_LP_U32(raw, 164));
            else
                camera->SetTargetPos(FB_LP_U32(raw, 180), FB_LP_U32(raw, 184), FB_LP_U32(raw, 188));
            camera->SetFollowYaw(FB_LP_U16(raw, 194));
            if (FB_LP_U32(raw, 576) == 19)
                camera->SnapYaw(FB_U16(FB_LP_U16(raw, 192) + 32768));
        }
        if (FbPlayer_ShouldLockCamMode(raw) == 1)
            camera->EnableLockMode();
        else
            camera->DisableLockMode();
    } else if (FB_LP_U32(raw, 576) == 27) {
        part_or_warp = FB_CHAR_PTR(FB_LP_U32(raw, 464));
        if (part_or_warp && FB_CAM_WARP_STATE(part_or_warp) == 3) {
            FbVec3U32 warp_pos = FB_CAM_WARP_POS(part_or_warp);

            camera->SetTargetPos(warp_pos.x, warp_pos.y, warp_pos.z);
        }
    }
}

#ifdef __cplusplus
}
#endif
