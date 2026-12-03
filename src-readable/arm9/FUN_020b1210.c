// FUN_020b1210 - readable. matched: src/arm9/FUN_020b1210.c
/* Drive the Photon Blast actor's 5-state machine (load model, intro, active, camera finish) and sync model transform. */
#include "psz_game_v10.h"

void PhotonBlast_UpdateState(G10PhotonBlast *pb)
{
    u32 joint_mtx[12], basis_mtx[9], dbg_a, dbg_b, dbg_c, dbg_d;
    G10PbModelObj *model;
    int kind;

    switch (pb->pb_state) {
    case 0:
        break;
    case 1:
        if (!G10_PbMgrDat || !G10_PbMgrIsReady(G10_PbMgrDat, pb->party_slot))
            break;
        if (pb->model)
            G10_PbReleaseModel(pb);
        G10_PbLoadModel(pb);
        model = pb->model;
        if (model) {
            if (pb->blast_kind != 4)
                model->render_flags &= ~1u;
            else
                G10_PbModelStartAnim(model);
            pb->frame_timer = 0;
            pb->pb_state = 2;
        } else {
            dbg_a = 0;
            dbg_b = 0;
            dbg_c = 0;
            dbg_d = 0;
            G10_PbQueryMemDebug(&dbg_a, &dbg_b, &dbg_c, &dbg_d);
        }
        break;
    case 2:
        if (!G10_PbIsIntroRunning(pb)) {
            pb->frame_timer = 0;
            if (G10_AS_U32(pb->owner_id) == G10_AS_U32(G10_LocalPlayerGetId())) {
                G10CameraMgr *cam_mgr = G10_CamMgrDat;
                if (cam_mgr) {
                    G10CameraObj *camera = cam_mgr->cameras[cam_mgr->active_idx];
                    if (camera) {
                        kind = pb->blast_kind;
                        if (kind == 3)
                            camera->vtable->set_zoom(camera, 0x7800);
                        else if (kind == 1)
                            camera->vtable->set_zoom(camera, 0xc000);
                        else
                            camera->vtable->set_zoom(camera, 0x8000);
                    }
                }
            }
            pb->pb_state = 3;
        } else {
            kind = pb->blast_kind;
            if (kind != 4 && pb->frame_timer == 4 && (model = pb->model)) {
                if (kind != 4) {
                    model->render_flags |= 1;
                    G10_PbModelStartAnim(pb->model);
                }
                G10_PbSpawnVfx(pb, 121, &pb->pos, G10_PB_SCALE_ONE);
            }
            G10_PbUpdateIntro(pb);
        }
        break;
    case 3:
        G10_PbUpdateActive(pb);
        break;
    case 4:
        model = pb->model;
        if (model && G10_ENUM_BOOL(model->anim_state == 2) == G10_BOOL_FALSE) {
            G10CameraMgr *cam_mgr = G10_CamMgrDat;
            if (cam_mgr) {
                G10CameraObj *camera = cam_mgr->cameras[cam_mgr->active_idx];
                if (camera)
                    camera->vtable->set_zoom(camera, 0x5000);
            }
            pb->pb_state = 5;
        }
        break;
    }
    G10_PbUpdateCommon(pb);
    model = pb->model;
    if (model) {
        if (G10_ModelGetJointTransform(model, 0, joint_mtx, basis_mtx) == 1) {
            pb->joint_pos.x = joint_mtx[9];
            pb->joint_pos.z = joint_mtx[11];
        }
        if (G10_ModelHasRootMotion(pb->model, 0)) {
            pb->pos.x = pb->joint_pos.x;
            pb->pos.z = pb->joint_pos.z;
        }
        G10_ModelSetPos(pb->model, pb->pos.x, pb->pos.y, pb->pos.z);
        G10_ModelSetYaw(pb->model, pb->yaw);
    }
    pb->prev_pos.x = pb->pos.x;
    pb->prev_pos.y = pb->pos.y;
    pb->prev_pos.z = pb->pos.z;
}
