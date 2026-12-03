// FUN_020b7974 - readable. matched: src/arm9/FUN_020b7974.c
/* Update camera eye, target, and up vectors from its attached transform node, or dispatch detached fallback update. */
#include "psz_arm9_final_d.h"

extern "C" void FdCam_UpdateFromAttachedNode(FdAttachCamera *cam)
{
    if (!cam->attached_node)
        cam->on_detached_update();
    else {
        MtxFx43 world_mtx;
        MtxFx33 rot_mtx;
        if (FdNode_GetTransformMtx(cam->attached_node, 0, &world_mtx, &rot_mtx)) {
            VecFx32 local_eye = {0};
            VecFx32 world_eye;
            MTX_MultVec43(&local_eye, &world_mtx, &local_eye);
            vec3_copy(&world_eye, &local_eye);
            VecFx32 local_fwd = FdCam_ForwardAxisDat;
            VecFx32 world_fwd;
            MTX_MultVec33(&local_fwd, &rot_mtx, &local_fwd);
            vec3_copy(&world_fwd, &local_fwd);
            VecFx32 local_up = FdCam_UpAxisDat;
            VecFx32 world_up;
            VecFx32 target_pos;
            MTX_MultVec33(&local_up, &rot_mtx, &local_up);
            vec3_copy(&world_up, &local_up);
            FdVec3_Set(&cam->eye_pos, &world_eye);
            target_pos.x = world_eye.x + world_fwd.x;
            target_pos.y = world_eye.y + world_fwd.y;
            target_pos.z = world_eye.z + world_fwd.z;
            FdVec3_Set(&cam->target_pos, &target_pos);
            FdVec3_Set(&cam->up_vec, &world_up);
        }
    }
}
